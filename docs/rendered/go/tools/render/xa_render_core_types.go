// [Alien pure view (go) | 218 fns, 0 structs | 0 effectful]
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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

// Walk every form for an `int`, `num` or `number` symbol outside call-head and quoted positions,
// returning `(values uses-int uses-num)` straight from the AST (comments and strings never count).
func xarNumTypeUses(forms any) any {
	return xarNumUsesLoop(forms, nil, nil)
}

// Worklist walk of `xar-num-type-uses`.
// local
func xarNumUsesLoop(todo any, ui any, un any) any {
	if (todo == nil) {
		return alValues(ui, un)
	} else if (!pairp(todo)) {
		return alValues(ui, un)
	} else {
		x := alHead(todo)
		if symbolp(x) {
			k := xarNumKindOfType(x)
			return xarNumUsesLoop(
				alTail(todo),
				alOr(ui, func() any { return alEq(k, alSym("int")) }),
				alOr(un, func() any { return alEq(k, alSym("num")) }),
			)
		} else if (pairp(x) && symbolp(alHead(x)) && alTruthy(xarStrEq2(alStr(alHead(x)), "quote", "quasiquote"))) {
			return xarNumUsesLoop(alTail(todo), ui, un)
		} else if (pairp(x) && symbolp(alHead(x))) {
			return xarNumUsesLoop(xarAppendFast(xarStripNonlist0(alTail(x)), alTail(todo)), ui, un)
		} else if pairp(x) {
			return xarNumUsesLoop(xarAppendFast(xarStripNonlist0(x), alTail(todo)), ui, un)
		} else {
			return xarNumUsesLoop(alTail(todo), ui, un)
		}
	}
}

// Proper-list prefix of a possibly dotted list.
// local
func xarStripNonlist0(xs any) any {
	if pairp(xs) {
		return alCons(alHead(xs), xarStripNonlist0(alTail(xs)))
	} else {
		return nil
	}
}

// Header name of a definition form, lowercased, or `""`.
// local
func xarNpDefName(f any) string {
	h := alHead(alTail(f))
	if symbolp(h) {
		return stringDowncase(alStr(h))
	} else if (pairp(h) && symbolp(alHead(h))) {
		return stringDowncase(alStr(alHead(h)))
	} else {
		return ""
	}
}

// True for a `def`/`def-`/`defun`/`defun-local` form with a parameter list.
// local
func xarNpDefP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		(alTruthy(xarStrEq2(alStr(alHead(f)), "def", "def-")) ||
			alTruthy(xarStrEq2(alStr(alHead(f)), "defun", "defun-local"))) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))))
}

// Return kind and per-parameter kinds of a definition, the call-site facts the pass needs.
// local
func xarNpSig(f any) any {
	params := alHead(alTail(alTail(f)))
	rest := alTail(alTail(alTail(f)))
	rk := func() any {
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			alTruthy(xarStrEq2(alStr(alHead(rest)), "->", "|->|")) &&
			pairp(alTail(rest))) {
			return xarNumKindOfType(alHead(alTail(rest)))
		} else {
			return nil
		}
	}()
	return []any{rk, xarNpParamKinds(params, nil)}
}

// Kinds of a parameter list (stopping at `&rest`, whose collected list is never numeric).
// local
func xarNpParamKinds(params any, acc any) any {
	if (!pairp(params)) {
		return reverse(acc)
	} else if (symbolp(alHead(params)) && alEqual(stringDowncase(alStr(alHead(params))), "&rest")) {
		return reverse(acc)
	} else if (pairp(alHead(params)) && pairp(alTail(alHead(params)))) {
		return xarNpParamKinds(alTail(params), alCons(xarNumKindOfType(alHead(alTail(alHead(params)))), acc))
	} else {
		return xarNpParamKinds(alTail(params), alCons(nil, acc))
	}
}

// Collect `fn-low -> #(ret-kind param-kinds)` for every definition (top level and in modules).
// local
func xarNpFtbl(forms any, tbl any) any {
	if (!pairp(forms)) {
		return tbl
	} else if alTruthy(xarNpDefP(alHead(forms))) {
		return xarNpFtbl(alTail(forms), alPut(tbl, xarNpDefName(alHead(forms)), xarNpSig(alHead(forms))))
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(alStr(alHead(alHead(forms))), "module")) {
		return xarNpFtbl(alTail(forms), xarNpFtbl(alTail(alTail(alHead(forms))), tbl))
	} else {
		return xarNpFtbl(alTail(forms), tbl)
	}
}

// Bind typed parameters to their numeric kinds and shadow untyped ones.
// local
func xarNpBindParams(params any, env any) any {
	if (!pairp(params)) {
		return env
	} else if symbolp(alHead(params)) {
		return xarNpBindParams(alTail(params), alDel(env, stringDowncase(alStr(alHead(params)))))
	} else if (pairp(alHead(params)) && symbolp(alHead(alHead(params))) && pairp(alTail(alHead(params)))) {
		k := xarNumKindOfType(alHead(alTail(alHead(params))))
		nm := stringDowncase(alStr(alHead(alHead(params))))
		return xarNpBindParams(
			alTail(params),
			func() any { if (k == nil) { return alDel(env, nm) }; return alPut(env, nm, k) }(),
		)
	} else {
		return xarNpBindParams(alTail(params), env)
	}
}

// Helper symbol for one checked operation (`al-int-add`, `al-num-mul`, ...).
// local
func xarNpOpSym(kind string, op string) any {
	return alSym(alCat("al-", kind, "-", xarNpOpName(op)))
}

// Name of an arithmetic operator inside a helper symbol.
// local
func xarNpOpName(op string) string {
	if alEqual(op, "+") {
		return "add"
	} else if alEqual(op, "-") {
		return "sub"
	} else {
		return "mul"
	}
}

// Fold operands left-associatively into nested binary helper calls.
// local
func xarNpFold(hs any, args any) any {
	if (alTail(args) == nil) {
		return alHead(args)
	} else {
		return xarNpFold(hs, alCons([]any{hs, alHead(args), alHead(alTail(args))}, alTail(alTail(args))))
	}
}

// Wrap a Rust value bound for a `num` slot in `al-num-from` unless it is already a `num`.
// local
func xarNpNumArg(e any, k any, lang string) any {
	if (alEqual(lang, "rust") && (!(alEq(k, alSym("num"))))) {
		return []any{alSym("al-num-from"), e}
	} else {
		return e
	}
}

// Rewrite a list of expressions, returning `(values exprs kinds)`.
// local
func xarNpList(xs any, env any, ftbl any, lang string, accE any, accK any) (any, any) {
	if (!pairp(xs)) {
		return reverse(accE), reverse(accK)
	} else {
		e, k := xarNpExpr(alHead(xs), env, ftbl, lang)
		return xarNpList(alTail(xs), env, ftbl, lang, alCons(e, accE), alCons(k, accK))
	}
}

// Rewrite call arguments for a callee whose parameters have numeric kinds (Rust `num` slots).
// local
func xarNpCallArgs(es any, ks any, pks any, lang string, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xarNpCallArgs(
			alTail(es),
			alTail(ks),
			func() any { if pairp(pks) { return alTail(pks) }; return nil }(),
			lang,
			alCons(func() any { if (pairp(pks) && alEq(alHead(pks), alSym("num"))) { return xarNpNumArg(alHead(es), alHead(ks), lang) }; return alHead(es) }(), acc),
		)
	}
}

// Rewrite `let`/`let*`/`par-let` bindings, threading numeric kinds into the body environment.
// local
func xarNpBindings(bs any, env0 any, env any, ftbl any, lang string, seq bool, acc any) (any, any) {
	if (!pairp(bs)) {
		return reverse(acc), env
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xarNpBindings(alTail(bs), env0, env, ftbl, lang, seq, alCons(b, acc))
		} else {
			lhs := alHead(b)
			typed := (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs)))
			nm := func() any {
				if alTruthy(typed) {
					return stringDowncase(alStr(alHead(lhs)))
				} else if symbolp(lhs) {
					return stringDowncase(alStr(lhs))
				} else {
					return ""
				}
			}()
			dk := func() any { if alTruthy(typed) { return xarNumKindOfType(alHead(alTail(lhs))) }; return nil }()
			ie, ik := xarNpExpr(
	alHead(alTail(b)),
	func() any { if alTruthy(seq) { return env }; return env0 }(),
	ftbl,
	lang,
)
			k := func() any { if alTruthy(typed) { return dk }; return ik }()
			ie2 := func() any { if alEq(dk, alSym("num")) { return xarNpNumArg(ie, ik, lang) }; return ie }()
			env2 := func() any {
				if alEqual(nm, "") {
					return env
				} else if (k == nil) {
					return alDel(env, nm)
				} else {
					return alPut(env, nm, k)
				}
			}()
			return xarNpBindings(
				alTail(bs),
				env0,
				env2,
				ftbl,
				lang,
				seq,
				alCons(alCons(lhs, alCons(ie2, alTail(alTail(b)))), acc),
			)
		}
	}
}

// Rewrite one expression, returning `(values expr kind)`: arithmetic touching a `num` operand calls
// the checked `al-num-*` helpers in every non-JS target, arithmetic touching an `int` operand calls the
// checked `al-int-*` helpers in the fixed-width targets (Rust, Go, C++20), and Rust `num` slots get
// explicit conversions. JavaScript and TypeScript need none: BigInt and Number already behave so.
func xarNpExpr(e any, env any, ftbl any, lang string) any {
	if (symbolp(e) && (!(e == nil)) && (!(alEq(e, true)))) {
		return alValues(e, alMapGetOr(env, stringDowncase(alStr(e)), nil))
	} else if (!pairp(e)) {
		return alValues(e, nil)
	} else if (!symbolp(alHead(e))) {
		es, _ := xarNpList(e, env, ftbl, lang, nil, nil)
		return alValues(es, nil)
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		if alTruthy(xarStrEq2(hn, "quote", "quasiquote")) {
			return alValues(e, nil)
		} else if ((alEqual(hn, "+") || alEqual(hn, "-") || alEqual(hn, "*")) &&
			pairp(alTail(e)) &&
			alTruthy(xarProperListP(e))) {
			es, ks := xarNpList(alTail(e), env, ftbl, lang, nil, nil)
			hasNum := xarStrInListP(
				"num",
				xarMapList(
					ks,
					func(k any) any {
						if (k == nil) {
							return ""
						} else {
							return alStr(k)
						}
					},
				),
			)
			hasInt := xarStrInListP(
				"int",
				xarMapList(
					ks,
					func(k any) any {
						if (k == nil) {
							return ""
						} else {
							return alStr(k)
						}
					},
				),
			)
			fixed := xarStrEq2(lang, "rust", "go")
			intOk := alOr(fixed, func() any { return alEqual(lang, "cpp") })
			args := func() any { if (alEqual(hn, "-") && (alTail(es) == nil)) { return alCons(0, es) }; return es }()
			if alTruthy(hasNum) {
				return alValues(xarNpFold(xarNpOpSym("num", hn), args), alSym("num"))
			} else if (alTruthy(hasInt) && alTruthy(intOk)) {
				return alValues(xarNpFold(xarNpOpSym("int", hn), args), alSym("int"))
			} else if alTruthy(hasInt) {
				return alValues(alCons(alHead(e), es), alSym("int"))
			} else {
				return alValues(alCons(alHead(e), es), nil)
			}
		} else if (alEqual(lang, "go") &&
			(alTruthy(xarStrEq2(hn, "<", ">")) || alTruthy(xarStrEq2(hn, "<=", ">="))) &&
			pairp(alTail(e)) &&
			pairp(alTail(alTail(e))) &&
			(alTail(alTail(alTail(e))) == nil)) {
			es, ks := xarNpList(alTail(e), env, ftbl, lang, nil, nil)
			if (alEq(alHead(ks), alSym("num")) || alEq(alHead(alTail(ks)), alSym("num"))) {
				return alValues(alCons(alSym(alCat("al-num-", func() any {
					if alEqual(hn, "<") {
						return "lt"
					} else if alEqual(hn, ">") {
						return "gt"
					} else if alEqual(hn, "<=") {
						return "le"
					} else {
						return "ge"
					}
				}())), es), nil)
			} else {
				return alValues(alCons(alHead(e), es), nil)
			}
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
			pairp(alTail(e)) &&
			alTruthy(xarProperListP(alHead(alTail(e))))) {
			bs, env2 := xarNpBindings(alHead(alTail(e)), env, env, ftbl, lang, alEqual(hn, "let*"), nil)
			body, ks := xarNpList(alTail(alTail(e)), env2, ftbl, lang, nil, nil)
			return alValues(alCons(alHead(e), alCons(bs, body)), func() any { if (ks == nil) { return nil }; return xarListLast(ks) }())
		} else if (alEqual(hn, "lambda") && pairp(alTail(e))) {
			body, _ := xarNpList(alTail(alTail(e)), xarNpBindParams(alHead(alTail(e)), env), ftbl, lang, nil, nil)
			return alValues(alCons(alHead(e), alCons(alHead(alTail(e)), body)), nil)
		} else if alTruthy(xarNpDefP(e)) {
			return alValues(xarNpDef(e, env, ftbl, lang), nil)
		} else if (alEqual(hn, "if") && pairp(alTail(e))) {
			es, ks := xarNpList(alTail(e), env, ftbl, lang, nil, nil)
			return alValues(alCons(alHead(e), es), func() any {
				if pairp(alTail(ks)) {
					return alOr(
						alHead(alTail(ks)),
						func() any {
							return func() any { if pairp(alTail(alTail(ks))) { return alHead(alTail(alTail(ks))) }; return nil }()
						},
					)
				} else {
					return nil
				}
			}())
		} else if alEqual(hn, "progn") {
			es, ks := xarNpList(alTail(e), env, ftbl, lang, nil, nil)
			return alValues(alCons(alHead(e), es), func() any { if (ks == nil) { return nil }; return xarListLast(ks) }())
		} else if alHas(ftbl, hn) {
			es, ks := xarNpList(alTail(e), env, ftbl, lang, nil, nil)
			sig := alGet(ftbl, hn)
			return alValues(alCons(alHead(e), xarNpCallArgs(es, ks, alAt(sig, 1), lang, nil)), alAt(sig, 0))
		} else if alTruthy(xarProperListP(e)) {
			es, _ := xarNpList(alTail(e), env, ftbl, lang, nil, nil)
			return alValues(alCons(alHead(e), es), nil)
		} else {
			return alValues(e, nil)
		}
	}
}

// Rewrite one definition's body under its typed parameters, converting a Rust `num` function's
// non-`num` tail value with `al-num-from`.
func xarNpDef(f any, env any, ftbl any, lang string) any {
	params := alHead(alTail(alTail(f)))
	rest := alTail(alTail(alTail(f)))
	hasRet := alAnd(
		pairp(rest),
		func() any {
			return alAnd(
				symbolp(alHead(rest)),
				func() any {
					return alAnd(xarStrEq2(alStr(alHead(rest)), "->", "|->|"), func() any { return pairp(alTail(rest)) })
				},
			)
		},
	)
	rk := func() any { if alTruthy(hasRet) { return xarNumKindOfType(alHead(alTail(rest))) }; return nil }()
	pre := func() any { if alTruthy(hasRet) { return []any{alHead(rest), alHead(alTail(rest))} }; return nil }()
	tail := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
	env2 := xarNpBindParams(params, env)
	es, ks := xarNpList(tail, env2, ftbl, lang, nil, nil)
	es2 := func() any {
		if (alEq(rk, alSym("num")) &&
			alEqual(lang, "rust") &&
			pairp(es) &&
			(!(alEq(xarListLast(ks), alSym("num"))))) {
			return xarAppendFast(xarNpButlast(es, nil), []any{[]any{alSym("al-num-from"), xarListLast(es)}})
		} else {
			return es
		}
	}()
	return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(params, xarAppendFast(pre, es2))))
}

// All elements of a proper list except its last.
// local
func xarNpButlast(xs any, acc any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return reverse(acc)
	} else {
		return xarNpButlast(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Rewrite the definitions of one scope: top-level and module definitions, impl members and trait
// default bodies.
// local
func xarNpForms(forms any, ftbl any, lang string) any {
	return xarMapList(
		forms,
		func(f any) any {
			if alTruthy(xarNpDefP(f)) {
				return xarNpDef(f, map[any]any{}, ftbl, lang)
			} else if (pairp(f) &&
				symbolp(alHead(f)) &&
				alTruthy(xarStrEq2(alStr(alHead(f)), "impl", "trait")) &&
				pairp(alTail(f)) &&
				alTruthy(xarProperListP(alTail(alTail(f))))) {
				return alCons(alHead(f), alCons(alHead(alTail(f)), xarMapList(
					alTail(alTail(f)),
					func(d any) any {
						if alTruthy(xarNpDefP(d)) {
							return xarNpDef(d, map[any]any{}, ftbl, lang)
						} else {
							return d
						}
					},
				)))
			} else if (pairp(f) &&
				symbolp(alHead(f)) &&
				alEqual(alStr(alHead(f)), "module") &&
				pairp(alTail(f)) &&
				alTruthy(xarProperListP(alTail(alTail(f))))) {
				return alCons(alHead(f), alCons(alHead(alTail(f)), xarNpForms(alTail(alTail(f)), ftbl, lang)))
			} else {
				return f
			}
		},
	)
}

// Wave-T11 numeric pass: route arithmetic on `int` / `num` values through checked helpers so no
// target silently wraps or mixes an exact integer with an f64 (only when the program uses them).
func xarT11NumPass(forms any, lang string) any {
	if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return forms
	} else {
		ui, un := xarNumTypeUses(forms)
		if (!(alTruthy(ui) || alTruthy(un))) {
			return forms
		} else {
			return xarNpForms(forms, xarNpFtbl(forms, map[any]any{}), lang)
		}
	}
}

// Stable reorder moving dispatch entries whose head label (read by `label-of`) is `num`/`number`
// after all others, so the any-number impl never shadows an `int`, `i64` or `f64` impl.
func xarNumImplsLast(xs any, labelOf any) any {
	return xarAppendFast(
		xarFilter(
			xs,
			func(x any) any {
				return (!(alTruthy(xarStrEq2(labelOf(x), "num", "number"))))
			},
		),
		xarFilter(
			xs,
			func(x any) any {
				return xarStrEq2(labelOf(x), "num", "number")
			},
		),
	)
}

// Prepare a program for one target: desugar default methods, route `int`/`num` arithmetic through
// checked helpers, and return `(values forms info)`, where `info` maps `norms` (user names), `ui` /
// `un` (whether `int` / `num` types appear) and `helpers` (checked helpers called) read off the AST.
func xarT11Prepare(forms any, lang string) (any, any) {
	norms := xarUserNorms(forms)
	pre := xarT18bPreparePre(forms, lang)
	ui, un := xarNumTypeUses(pre)
	out := xarT21PrepareVecops(
		xarT15Prepare(xarT18bPrepareDyn(xarT11NumPass(xarT11Desugar(pre, lang), lang), lang), lang),
		lang,
	)
	return out, alPut(alPut(alPut(alPut(map[any]any{}, "norms", norms), "ui", ui), "un", un), "helpers", xarT11HelperUses(out, map[any]any{}))
}

// Set of checked-helper stems (`int_add`, `num_from`, ...) called anywhere in the prepared forms,
// read from call heads only, so a string or comment naming a helper never emits it.
// local
func xarT11HelperUses(todo any, acc any) any {
	if (!pairp(todo)) {
		return acc
	} else if (!pairp(alHead(todo))) {
		return xarT11HelperUses(alTail(todo), acc)
	} else {
		x := alHead(todo)
		hd := alHead(x)
		acc2 := func() any { if (symbolp(hd) && (!(xarT11HelperOp(alStr(hd)) == nil))) { return alPut(acc, xarT11HelperStem(alStr(hd)), true) }; return acc }()
		if (symbolp(hd) && alTruthy(xarStrEq2(alStr(hd), "quote", "quasiquote"))) {
			return xarT11HelperUses(alTail(todo), acc2)
		} else {
			return xarT11HelperUses(xarAppendFast(xarStripNonlist0(x), alTail(todo)), acc2)
		}
	}
}

// Helper stem of a checked helper symbol (`al-int-add` -> `int_add`).
// local
func xarT11HelperStem(nm string) string {
	rest := alSub(nm, 3, alLen(nm))
	d := stringFind(rest, "-", 0)
	return alCat(alSub(rest, 0, d), "_", alSub(rest, alWrap((d + 1)), alLen(rest)))
}

// Record the user-name set, the AST facts and the collision-free numeric type names of one target.
func xarT11Stbl(stbl any, info any, lang string) any {
	norms := alGet(info, "norms")
	s0 := alPut(alPut(alPut(alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__user_norms", norms), "__t11_uses_int", alGet(info, "ui")), "__t11_uses_num", alGet(info, "un")), "__t11_helpers", alGet(info, "helpers"))
	intBase := func() any { if alEqual(lang, "rust") { return "AlienInt" }; return "AlInt" }()
	return alPut(alPut(s0, "__t11_int_name", xarFreshName(intBase, norms)), "__t11_num_name", xarFreshName("AlienNum", norms))
}

// Collision-free spelling of a synthesized top-level name in the target (`OrdDefaults`, `Ord_i64`).
func xarT11Fresh(base string, stbl any) string {
	return xarFreshName(
		base,
		func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__user_norms") }(),
	)
}

// Rendered name of the exact-integer type alias in Rust, Go and C++20.
func xarT11IntName(stbl any, lang string) string {
	return alNarrow[string](alMapGetOr(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__t11_int_name", func() any { if alEqual(lang, "rust") { return "AlienInt" }; return "AlInt" }()))
}

// Rendered name of the Rust any-number type.
func xarT11NumName(stbl any) string {
	return alNarrow[string](alMapGetOr(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__t11_num_name", "AlienNum"))
}

// Exact-numeric preamble of one target: the `int`/`num` type aliases the program's types use and the
// checked helpers the prepared AST calls, each stating the target's limit so no answer is silently wrong.
func xarT11NumPrelude(lang string, stbl any) string {
	used := alMapGetOr(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__t11_helpers", map[any]any{})
	anyNum := (alHas(used, "num_add") ||
		alHas(used, "num_sub") ||
		alHas(used, "num_mul") ||
		alHas(used, "num_from") ||
		alHas(used, "num_lt") ||
		alHas(used, "num_gt") ||
		alHas(used, "num_le") ||
		alHas(used, "num_ge"))
	anyInt := (alHas(used, "int_add") || alHas(used, "int_sub") || alHas(used, "int_mul"))
	ui := alOr(
		anyInt,
		func() any {
			return alOr(
				anyNum,
				func() any {
					return alAnd((!(stbl == nil)), func() any { return alGet(stbl, "__t11_uses_int") })
				},
			)
		},
	)
	un := alOr(
		anyNum,
		func() any {
			return alAnd((!(stbl == nil)), func() any { return alGet(stbl, "__t11_uses_num") })
		},
	)
	if alEqual(lang, "rust") {
		return xarT11RustPrelude(stbl, ui, un, anyInt, anyNum)
	} else if alEqual(lang, "cpp") {
		return xarT11CppPrelude(stbl, ui, anyInt, anyNum)
	} else if alEqual(lang, "go") {
		return xarT11GoPrelude(stbl, ui, anyInt, anyNum, used)
	} else if alEqual(lang, "py") {
		if alTruthy(anyNum) {
			return xarT11PyNumHelpers()
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Rust `int`/`num` aliases and checked helpers: `int` is `i128`, `num` an enum of exact integer or f64.
// local
func xarT11RustPrelude(stbl any, ui any, un any, anyInt any, anyNum any) string {
	iname := xarT11IntName(stbl, "rust")
	nname := xarT11NumName(stbl)
	return alCat(func() any { if (alTruthy(ui) || alTruthy(un)) { return alCat("// Alien `int` is an exact integer; this Rust view spells it i128 (", iname, "): int arithmetic is checked and\n", "// panics past the i128 range, and an integer literal outside it is a compile error.\n", "pub type ", iname, " = i128;\n") }; return "" }(), func() any { if (alTruthy(anyInt) || alTruthy(anyNum) || alTruthy(un)) { return alCat(xarT11RustIntFn("add", "checked_add", iname), xarT11RustIntFn("sub", "checked_sub", iname), xarT11RustIntFn("mul", "checked_mul", iname)) }; return "" }(), func() any { if alTruthy(un) { return alCat("// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,\n", "// as Alien raises a type error.\n", "#[derive(Debug, Clone, Copy, PartialEq)]\n", "pub enum ", nname, " {\n    Int(", iname, "),\n    F64(f64),\n}\n", xarT11RustFrom(nname, "i32", alCat("Int(x as ", iname, ")")), xarT11RustFrom(nname, "i64", alCat("Int(x as ", iname, ")")), xarT11RustFrom(nname, "i128", "Int(x)"), xarT11RustFrom(nname, "f64", "F64(x)"), "impl PartialOrd for ", nname, " {\n", "    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {\n", "        match (self, o) {\n", "            (", nname, "::Int(a), ", nname, "::Int(b)) => a.partial_cmp(b),\n", "            (", nname, "::F64(a), ", nname, "::F64(b)) => a.partial_cmp(b),\n", "            _ => panic!(\"Alien num comparison: cannot mix int and f64\"),\n", "        }\n    }\n}\n", "impl std::fmt::Display for ", nname, " {\n", "    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {\n", "        match self {\n            ", nname, "::Int(v) => write!(f, \"{}\", v),\n            ", nname, "::F64(v) => write!(f, \"{:?}\", v),\n        }\n    }\n}\n", "pub fn al_num_from<T: Into<", nname, ">>(x: T) -> ", nname, " {\n    x.into()\n}\n", "pub fn al_num_arith(a: ", nname, ", b: ", nname, ", op: char) -> ", nname, " {\n", "    match (a, b) {\n", "        (", nname, "::Int(x), ", nname, "::Int(y)) => ", nname, "::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),\n", "        (", nname, "::F64(x), ", nname, "::F64(y)) => ", nname, "::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),\n", "        _ => panic!(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\"),\n", "    }\n}\n", xarT11RustNumFn("add", "+", "Add", nname), xarT11RustNumFn("sub", "-", "Sub", nname), xarT11RustNumFn("mul", "*", "Mul", nname)) }; return "" }(), func() any { if (alTruthy(ui) || alTruthy(un)) { return "\n" }; return "" }())
}

// One checked Rust `int` helper.
// local
func xarT11RustIntFn(op string, chk string, iname string) string {
	return alCat("pub fn al_int_", op, "(a: impl Into<", iname, ">, b: impl Into<", iname, ">) -> ", iname, " {\n", "    a.into().", chk, "(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")\n}\n")
}

// One `From` conversion into the Rust `num` enum.
// local
func xarT11RustFrom(nname string, src string, a string) string {
	return alCat("impl From<", src, "> for ", nname, " {\n    fn from(x: ", src, ") -> Self {\n        ", nname, "::", a, "\n    }\n}\n")
}

// One Rust `num` helper plus its operator impl.
// local
func xarT11RustNumFn(op string, symOp string, tr string, nname string) string {
	return alCat("pub fn al_num_", op, "(a: impl Into<", nname, ">, b: impl Into<", nname, ">) -> ", nname, " {\n", "    al_num_arith(a.into(), b.into(), '", symOp, "')\n}\n", "impl std::ops::", tr, " for ", nname, " {\n    type Output = ", nname, ";\n", "    fn ", op, "(self, o: ", nname, ") -> ", nname, " {\n        al_num_arith(self, o, '", symOp, "')\n    }\n}\n")
}

// C++20 `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `AlVal`.
// local
func xarT11CppPrelude(stbl any, ui any, anyInt any, anyNum any) string {
	iname := xarT11IntName(stbl, "cpp")
	return alCat(func() any { if alTruthy(ui) { return alCat("// Alien `int` is an exact integer; this C++20 view spells it as 64-bit ", iname, ": int arithmetic is checked and\n", "// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.\n", "using ", iname, " = int64_t;\n") }; return "" }(), func() any { if (alTruthy(anyInt) || alTruthy(anyNum)) { return alCat(xarT11CppIntFn("add", iname), xarT11CppIntFn("sub", iname), xarT11CppIntFn("mul", iname)) }; return "" }(), func() any { if alTruthy(anyNum) { return alCat("// Alien `num` (any number) is an AlVal holding an int64_t or a double; mixing the two in arithmetic\n", "// throws std::domain_error, as Alien raises a type error.\n", "[[nodiscard]] inline AlVal al_num_arith(const AlVal& a, const AlVal& b, char op) {\n", "  if (a.is_int() && b.is_int()) return AlVal(op == '+' ? al_int_add(a.iv, b.iv) : op == '-' ? al_int_sub(a.iv, b.iv) : al_int_mul(a.iv, b.iv));\n", "  if (a.is_f64() && b.is_f64()) return AlVal(op == '+' ? a.fv + b.fv : op == '-' ? a.fv - b.fv : a.fv * b.fv);\n", "  throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "}\n", "[[nodiscard]] inline AlVal al_num_add(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '+'); }\n", "[[nodiscard]] inline AlVal al_num_sub(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '-'); }\n", "[[nodiscard]] inline AlVal al_num_mul(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '*'); }\n") }; return "" }(), func() any { if alTruthy(ui) { return "\n" }; return "" }())
}

// One checked C++20 `int` helper.
// local
func xarT11CppIntFn(op string, iname string) string {
	return alCat("[[nodiscard]] inline ", iname, " al_int_", op, "(", iname, " a, ", iname, " b) {\n", "  ", iname, " r;\n", "  if (__builtin_", op, "_overflow(a, b, &r)) throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");\n", "  return r;\n}\n")
}

// Go `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `any`.
// local
func xarT11GoPrelude(stbl any, ui any, anyInt any, anyNum any, used any) string {
	iname := xarT11IntName(stbl, "go")
	return alCat(func() any { if alTruthy(ui) { return alCat("// Alien `int` is an exact integer; this Go view spells it as 64-bit ", iname, ": int arithmetic is checked and\n", "// panics past the int64 range, and an integer literal beyond it is a compile error.\n", "type ", iname, " = int64\n\n") }; return "" }(), func() any { if (alTruthy(anyInt) || alTruthy(anyNum)) { return alCat("func alIntAdd(a, b ", iname, ") ", iname, " {\n\tr := a + b\n\tif (b > 0 && r < a) || (b < 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n", "func alIntSub(a, b ", iname, ") ", iname, " {\n\tr := a - b\n\tif (b < 0 && r < a) || (b > 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n", "func alIntMul(a, b ", iname, ") ", iname, " {\n\tif a == 0 || b == 0 {\n\t\treturn 0\n\t}\n\tr := a * b\n", "\tif r/b != a || (a == -1 && b == -1<<63) || (b == -1 && a == -1<<63) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n") }; return "" }(), func() any { if alTruthy(anyNum) { return alCat("// Alien `num` (any number) is an any holding an int64 or a float64; mixing the two panics, as Alien raises a type error.\n", "func alNumInt(x any) (", iname, ", bool) {\n\tswitch v := x.(type) {\n\tcase int64:\n\t\treturn v, true\n\tcase int:\n\t\treturn ", iname, "(v), true\n\t}\n\treturn 0, false\n}\n\n", "func alNumArith(a, b any, op byte) any {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn alIntAdd(ai, bi)\n\t\tcase '-':\n\t\t\treturn alIntSub(ai, bi)\n\t\t}\n\t\treturn alIntMul(ai, bi)\n\t}\n", "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn af + bf\n\t\tcase '-':\n\t\t\treturn af - bf\n\t\t}\n\t\treturn af * bf\n\t}\n", "\tpanic(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\")\n}\n\n", "func alNumAdd(a, b any) any { return alNumArith(a, b, '+') }\n\n", "func alNumSub(a, b any) any { return alNumArith(a, b, '-') }\n\n", "func alNumMul(a, b any) any { return alNumArith(a, b, '*') }\n\n") }; return "" }(), func() any {
		if (alHas(used, "num_lt") ||
			alHas(used, "num_gt") ||
			alHas(used, "num_le") ||
			alHas(used, "num_ge")) {
			return alCat("func alNumCmp(a, b any) int {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tif ai < bi {\n\t\t\treturn -1\n\t\t} else if ai > bi {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n", "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tif af < bf {\n\t\t\treturn -1\n\t\t} else if af > bf {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n", "\tpanic(\"Alien num comparison: cannot mix int and f64\")\n}\n\n", "func alNumLt(a, b any) bool { return alNumCmp(a, b) < 0 }\n\n", "func alNumGt(a, b any) bool { return alNumCmp(a, b) > 0 }\n\n", "func alNumLe(a, b any) bool { return alNumCmp(a, b) <= 0 }\n\n", "func alNumGe(a, b any) bool { return alNumCmp(a, b) >= 0 }\n\n")
		} else {
			return ""
		}
	}())
}

// Python checked `num` helpers: mixing an int with a float raises TypeError, as Alien does.
// local
func xarT11PyNumHelpers() string {
	return alCat("def _al_num_chk(a, b):  # Alien `num`: an exact int or a float; mixing the two is a type error as in Alien\n", "    if isinstance(a, bool) or isinstance(b, bool) or (type(a) is float) != (type(b) is float):\n", "        raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")\n", "def al_num_add(a, b): _al_num_chk(a, b); return a + b\n", "def al_num_sub(a, b): _al_num_chk(a, b); return a - b\n", "def al_num_mul(a, b): _al_num_chk(a, b); return a * b\n")
}

// Erlang checked `num` helpers appended after the module's functions when the prepared AST calls them.
func xarT11ErlNumHelpers(info any) string {
	if (!(alTruthy(func() any {
		h := alGet(info, "helpers")
		return (alHas(h, "num_add") || alHas(h, "num_sub") || alHas(h, "num_mul"))
	}()))) {
		return ""
	} else {
		return alCat("%% Alien `num`: an exact integer or a float; mixing the two is a type error as in Alien\n", "al_num_add(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A + B;\n", "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n", "al_num_sub(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A - B;\n", "al_num_sub(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n", "al_num_mul(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A * B;\n", "al_num_mul(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n")
	}
}

// Parameter list, return marker and return type of a definition, the pieces a generated forwarder or
// interface method reuses verbatim.
func xarDefSigParts(d any) (any, any, any) {
	params := xarStripRestMarker(alHead(alTail(alTail(d))), nil)
	rest := alTail(alTail(alTail(d)))
	hasRet, rawRet, _, _, _, _, _, _ := xarSplitDefunPartsEv(rest, nil)
	return params, hasRet, rawRet
}

// Recognize a `!`-prefixed symbol in a type-argument position (a static capability `!io`, a declared
// `!e` effect variable, or a `!Type` uniqueness sigil), which is the only shape an effect argument takes.
func xarBangSymP(x any) bool {
	return (symbolp(x) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 1) && (alAt(s, 0) == 33))
		}()))
}

// Lowercased name of a `!`-prefixed symbol with the sigil removed (`!fs-ro` -> `fs-ro`).
func xarBangSymName(x any) string {
	s := alStr(x)
	return stringDowncase(alSub(s, 1, alLen(s)))
}

// Recognize a static capability argument (`!io`, `!fs-ro`, ...) applied to an effect-parameterized type.
func xarCapTypeArgP(x any) bool {
	return (alTruthy(xarBangSymP(x)) && alTruthy(xarCapNameValidP(xarBangSymName(x))))
}

// Recognize an effect argument filling a slot the applied header does not resolve: when the type constructor is
// imported or otherwise unknown, a `!`-symbol naming one of the enclosing function's declared effect variables is
// an effect argument, never a value type (a `!Node` uniqueness sigil names no effect variable and stays a value).
func xarEvsetEffArgP(a any, tp any, evset any) bool {
	return (alEqual(tp, "") &&
		(!(evset == nil)) &&
		alTruthy(xarBangSymP(a)) &&
		alHas(evset, stringDowncase(alStr(a))))
}

// Recognize built-in Alien type constructors whose arguments must never be stripped as user effect arguments.
func xarBuiltinTypeCtorP(hn string) bool {
	return (alEqual(hn, "?") ||
		alEqual(hn, "or") ||
		alEqual(hn, "tuple") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "pid") ||
		alEqual(hn, "list") ||
		alEqual(hn, "vec") ||
		alEqual(hn, "pvec") ||
		alEqual(hn, "map") ||
		alEqual(hn, "pair") ||
		alEqual(hn, "fn") ||
		alEqual(hn, "function") ||
		alEqual(hn, "struct") ||
		alTruthy(xarPrimVecHeadP(hn)))
}

// Recognize one erased effect argument of a type application: a capability (`!io`), a capability set
// (`(!io !fs)`), the pure spec `()` (on declared effect slots or unresolved constructors), any `!`-symbol
// filling a declared `!e` slot of the applied header, or a declared effect variable applied to an unresolved constructor.
func xarEffTypeArgP(a any, tp any, evset any) bool {
	tpEff := alAnd(stringp(tp), func() any { return xarEffVarStrP(tp) })
	if alTruthy(xarBangSymP(a)) {
		return (alTruthy(xarCapTypeArgP(a)) || alTruthy(tpEff) || alTruthy(xarEvsetEffArgP(a, tp, evset)))
	} else if (a == nil) {
		return (alTruthy(tpEff) || alEqual(tp, ""))
	} else if (pairp(a) && alTruthy(xarProperListP(a)) && alTruthy(xarAllP(a, xarEffSymValidP))) {
		return true
	} else {
		return nil
	}
}

// Walk a type application's arguments against the applied declaration's header parameters in
// lockstep, dropping every argument that fills an `!e` effect slot (or names a capability directly).
func xarStripEffArgsLoop(args any, tps any, evset any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		tp := func() any { if pairp(tps) { return alHead(tps) }; return "" }()
		remTps := func() any { if pairp(tps) { return alTail(tps) }; return nil }()
		if alTruthy(xarEffTypeArgP(a, tp, evset)) {
			return xarStripEffArgsLoop(alTail(args), remTps, evset, acc)
		} else {
			return xarStripEffArgsLoop(alTail(args), remTps, evset, alCons(a, acc))
		}
	}
}

// Cheap guard: could any argument be an effect spec at all (so the applied header is resolved only
// for the rare effect-parameterized application)?
func xarAnyEffShapedArgP(args any) bool {
	if (!pairp(args)) {
		return nil
	} else if ((alHead(args) == nil) ||
		alTruthy(xarBangSymP(alHead(args))) ||
		(pairp(alHead(args)) &&
			alTruthy(xarProperListP(alHead(args))) &&
			alTruthy(xarAllP(alHead(args), xarEffSymValidP)))) {
		return true
	} else {
		return xarAnyEffShapedArgP(alTail(args))
	}
}

// Erase effect arguments from `(Router !io)` / `(Route str i64 !io)` / `(Router ())` so every target's
// type parameter list carries value types only; built-in constructors, uniqueness sigils (`!vec`, `!Node`),
// and the `compact` view are untouched.
func xarStripEffTypeArgs(args any, hn any, stbl any, modCtx any) any {
	if (alTruthy(xarBuiltinTypeCtorP(hn)) || (!alTruthy(xarAnyEffShapedArgP(args)))) {
		return args
	} else {
		return xarStripEffArgsLoop(args, xarResolveTypeTparams(hn, stbl, modCtx), xarCurEvset(stbl), nil)
	}
}

// Literal natural-number length of a length-indexed vector annotation, or -1 when the argument is
// missing, is not an integer literal, is negative, or exceeds i64 (`(vec T n)` with a symbolic `n`
// stays unindexed).
func xarVecLenLit(x any) int64 {
	if (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 9223372036854775807)) {
		return x
	} else {
		return -1
	}
}

// Declared length of `(vec T N)` / `(pvec T N)`, or -1 for a plain one-argument vector annotation.
func xarVecTailLen(args any) int64 {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		return xarVecLenLit(alHead(alTail(args)))
	} else {
		return -1
	}
}

// Declared length of a primitive `(f64-vec N)`-style annotation, or -1 when it carries no literal length.
func xarPrimVecLen(args any) int64 {
	if (pairp(args) && (alTail(args) == nil)) {
		return xarVecLenLit(alHead(args))
	} else {
		return -1
	}
}

// Recognize the five length-indexable primitive vector heads (`f64-vec`, `i64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
func xarPrimVecHeadP(nm string) bool {
	return (alEqual(nm, "f64-vec") ||
		alEqual(nm, "i64-vec") ||
		alEqual(nm, "f32-vec") ||
		alEqual(nm, "i32-vec") ||
		alEqual(nm, "u8-vec"))
}

// `/* len=N */` provenance comment appended to targets whose type system cannot carry the length itself.
func xarLenCmt(n int64) string {
	return alCat(" /* len=", alStr(n), " */")
}

// Element type of a primitive length-indexed vector in Python, JS/TS, or Rust (Rust uses it to build `[T; N]`).
func xarPrimVecElem(nm string, lang string) string {
	if alEqual(nm, "f64-vec") {
		return xarLangCase(lang, "float", "number", "f64")
	} else if alEqual(nm, "f32-vec") {
		return xarLangCase(lang, "float", "number", "f32")
	} else if alEqual(nm, "i64-vec") {
		return xarLangCase(lang, "int", "bigint", "i64")
	} else if alEqual(nm, "i32-vec") {
		return xarLangCase(lang, "int", "number", "i32")
	} else {
		return xarLangCase(lang, "int", "number", "u8")
	}
}

// Go element type of a primitive length-indexed vector, used to build `[]T /* len=N */`.
func xarGoPrimVecElem(nm string) string {
	if alEqual(nm, "f64-vec") {
		return "float64"
	} else if alEqual(nm, "f32-vec") {
		return "float32"
	} else if alEqual(nm, "i64-vec") {
		return "int64"
	} else if alEqual(nm, "i32-vec") {
		return "int32"
	} else {
		return "uint8"
	}
}

// C++20 element type of a primitive length-indexed vector, used to build `std::vector<T> /* len=N */`.
func xarCppPrimVecElem(nm string) string {
	if alEqual(nm, "f64-vec") {
		return "double"
	} else if alEqual(nm, "f32-vec") {
		return "float"
	} else if alEqual(nm, "i64-vec") {
		return "int64_t"
	} else if alEqual(nm, "i32-vec") {
		return "int32_t"
	} else {
		return "uint8_t"
	}
}

// Erlang element type of a primitive length-indexed vector: Erlang lists carry no length, so
// `(f64-vec N)` is the same `list(float())` its unindexed spelling renders as.
func xarErlPrimVecElem(nm string) string {
	if (alEqual(nm, "f64-vec") || alEqual(nm, "f32-vec")) {
		return "float()"
	} else {
		return "integer()"
	}
}

// Convert a declaration's generic type parameters (excluding `!`-prefixed effect variables) into collision-free target identifiers and a scoped lookup map.
func xarDisambigTparams(tps any, kw any, isGo any) (any, any) {
	vtps, _ := xarPartitionTparams(tps)
	if (vtps == nil) {
		return nil, nil
	} else {
		return xarDisambigTparamsLoop(vtps, kw, isGo, map[any]any{}, nil, map[any]any{})
	}
}

// Recognize Alien's built-in primitive and container type names (ignoring any leading `!` uniqueness
// sigil).
func xarKnownPrimTypeP(nm0 any) any {
	_, nm := xarStripBang(nm0)
	return (alEqual(nm, "i64") ||
		alEqual(nm, "int") ||
		alEqual(nm, "fixnum") ||
		alEqual(nm, "num") ||
		alEqual(nm, "number") ||
		alEqual(nm, "f64") ||
		alEqual(nm, "float") ||
		alEqual(nm, "bool") ||
		alEqual(nm, "boolean") ||
		alEqual(nm, "str") ||
		alEqual(nm, "string") ||
		alEqual(nm, "sym") ||
		alEqual(nm, "symbol") ||
		alEqual(nm, "slice") ||
		alEqual(nm, "f64-vec") ||
		alEqual(nm, "i64-vec") ||
		alEqual(nm, "f32-vec") ||
		alEqual(nm, "i32-vec") ||
		alEqual(nm, "u8-vec") ||
		alEqual(nm, "vec") ||
		alEqual(nm, "vector") ||
		alEqual(nm, "pvec") ||
		alEqual(nm, "map") ||
		alEqual(nm, "pid") ||
		alEqual(nm, "any") ||
		alEqual(nm, "val") ||
		alEqual(nm, "list") ||
		alEqual(nm, "pair") ||
		alEqual(nm, "tuple") ||
		alEqual(nm, "future") ||
		alEqual(nm, "fn") ||
		alEqual(nm, "function") ||
		alEqual(nm, "values") ||
		alEqual(nm, "struct"))
}

// Check whether a lowercased symbol was declared as a generic type parameter anywhere in the file.
func xarAllTparamsHasP(nm any, stbl any) any {
	return alAnd(
		(!(stbl == nil)),
		func() any {
			return func() any {
				atp := alGet(stbl, "__all_tparams")
				return ((!(atp == nil)) && alHas(atp, nm))
			}()
		},
	)
}

// Look up the declared type-parameter list for a generic type across qualified, module-local,
// imported, and top-level scopes.
func xarResolveTypeTparams(hn any, stbl any, modCtx any) any {
	if (stbl == nil) {
		return nil
	} else {
		sl := xarLastSlashLoop(hn, 0, alLen(hn), -1)
		if ((sl > 0) && (alWrap((sl + 1)) < alLen(hn))) {
			pfx := alSub(hn, 0, sl)
			mem := alSub(hn, alWrap((sl + 1)), alLen(hn))
			al := func() any { if (modCtx == nil) { return nil }; return alGet(modCtx, alCat("__al_", pfx)) }()
			tm := func() any { if (al == nil) { return pfx }; return al }()
			return alGet(stbl, alCat("__type_tparams_", tm, "/", mem))
		} else {
			hitCm := func() any {
				if (modCtx == nil) {
					return nil
				} else {
					cm := alGet(modCtx, "__curmod")
					if (cm == nil) {
						return nil
					} else {
						return alGet(stbl, alCat("__type_tparams_", cm, "/", hn))
					}
				}
			}()
			if (!(hitCm == nil)) {
				return hitCm
			} else {
				uq := func() any { if (modCtx == nil) { return nil }; return alGet(modCtx, alCat("__uq_", hn)) }()
				hitUq := func() any { if (uq == nil) { return nil }; return alGet(stbl, alCat("__type_tparams_", uq, "/", hn)) }()
				if (!(hitUq == nil)) {
					return hitUq
				} else {
					return alGet(stbl, alCat("__type_tparams_", hn))
				}
			}
		}
	}
}

// Check whether a type name resolves to a known non-generic (0-arity) struct or ADT in the current
// module context.
func xarHasZeroTypeInCtxP(nm any, stbl any, modCtx any) any {
	if (stbl == nil) {
		return nil
	} else {
		sl := xarLastSlashLoop(nm, 0, alLen(nm), -1)
		if ((sl > 0) && (alWrap((sl + 1)) < alLen(nm))) {
			pfx := alSub(nm, 0, sl)
			mem := alSub(nm, alWrap((sl + 1)), alLen(nm))
			al := func() any { if (modCtx == nil) { return nil }; return alGet(modCtx, alCat("__al_", pfx)) }()
			tm := func() any { if (al == nil) { return pfx }; return al }()
			return (alHas(stbl, alCat("__type_", tm, "/", mem)) &&
				(alGet(stbl, alCat("__type_tparams_", tm, "/", mem)) == nil))
		} else {
			hitCm := func() any {
				if (modCtx == nil) {
					return nil
				} else {
					cm := alGet(modCtx, "__curmod")
					return ((!(cm == nil)) &&
						alHas(stbl, alCat("__type_", cm, "/", nm)) &&
						(alGet(stbl, alCat("__type_tparams_", cm, "/", nm)) == nil))
				}
			}()
			if alTruthy(hitCm) {
				return true
			} else {
				uq := func() any { if (modCtx == nil) { return nil }; return alGet(modCtx, alCat("__uq_", nm)) }()
				if ((!(uq == nil)) &&
					alHas(stbl, alCat("__type_", uq, "/", nm)) &&
					(alGet(stbl, alCat("__type_tparams_", uq, "/", nm)) == nil)) {
					return true
				} else {
					return ((alHas(stbl, nm) || alHas(stbl, alCat("__type_", nm))) &&
						(alGet(stbl, alCat("__type_tparams_", nm)) == nil))
				}
			}
		}
	}
}

// Return true when every element of a list is a valid Alien type expression in the current module
// context.
func xarIsTypeExprListCtxP(xs any, stbl any, tpset any, modCtx any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xarIsTypeExprCtxP(alHead(xs), stbl, tpset, modCtx))) {
		return xarIsTypeExprListCtxP(alTail(xs), stbl, tpset, modCtx)
	} else {
		return nil
	}
}

// Validate whether an S-expression is a well-formed Alien type annotation (primitive, generic param,
// compound, or user type).
func xarIsTypeExprCtxP(ty any, stbl any, tpset any, modCtx any) any {
	if (alTruthy(xarT15RecordP(ty)) ||
		alTruthy(xarT15ProjectionTrait(ty, stbl)) ||
		alTruthy(xarT18bDynTypeP(ty))) {
		return true
	} else if alTruthy(xarT12SymLitP(ty)) {
		return true
	} else if alTruthy(xarT12RefineP(ty, stbl, modCtx)) {
		return true
	} else if symbolp(ty) {
		isb, nm := xarStripBang(stringDowncase(alStr(ty)))
		if alTruthy(isb) {
			return alOr(
				xarKnownPrimTypeP(nm),
				func() any {
					return alOr(((!(tpset == nil)) && alHas(tpset, nm)), func() any { return xarAllTparamsHasP(nm, stbl) })
				},
			)
		} else {
			return alOr(
				xarKnownPrimTypeP(nm),
				func() any {
					return alOr(
						((!(tpset == nil)) && alHas(tpset, nm)),
						func() any {
							return alOr(xarAllTparamsHasP(nm, stbl), func() any { return xarHasZeroTypeInCtxP(nm, stbl, modCtx) })
						},
					)
				},
			)
		}
	} else if (pairp(ty) &&
		alTruthy(xarProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!(alEq(alHead(ty), true)))) {
		isb, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := alTail(ty)
		n := xarProperListLen(args)
		if (alTruthy(isb) && alEqual(hn, "vec")) {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd(
							(n == 2),
							func() any {
								return alOr(
									(xarVecTailLen(args) >= 0),
									func() any {
										return alOr(
											xarT12LenVarP(alHead(alTail(args)), stbl, tpset),
											func() any {
												return xarT21CompoundLenP(alHead(alTail(args)), stbl, tpset)
											},
										)
									},
								)
							},
						)
					},
				),
				func() any {
					return xarIsTypeExprCtxP(alHead(args), stbl, tpset, modCtx)
				},
			)
		} else if (alTruthy(isb) && alEqual(hn, "map")) {
			return alAnd((n == 2), func() any { return xarIsTypeExprListCtxP(args, stbl, tpset, modCtx) })
		} else if alTruthy(xarPrimVecHeadP(hn)) {
			return alAnd(
				(n == 1),
				func() any {
					return alOr(
						(xarPrimVecLen(args) >= 0),
						func() any {
							return alOr(
								xarT12LenVarP(alHead(args), stbl, tpset),
								func() any {
									return xarT21CompoundLenP(alHead(args), stbl, tpset)
								},
							)
						},
					)
				},
			)
		} else if alTruthy(isb) {
			return nil
		} else if (alEqual(hn, "vec") || alEqual(hn, "pvec")) {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd(
							(n == 2),
							func() any {
								return alOr(
									(xarVecTailLen(args) >= 0),
									func() any {
										return alOr(
											xarT12LenVarP(alHead(alTail(args)), stbl, tpset),
											func() any {
												return xarT21CompoundLenP(alHead(alTail(args)), stbl, tpset)
											},
										)
									},
								)
							},
						)
					},
				),
				func() any {
					return xarIsTypeExprCtxP(alHead(args), stbl, tpset, modCtx)
				},
			)
		} else if (alEqual(hn, "list") || alEqual(hn, "?") || alEqual(hn, "future")) {
			return alAnd((n == 1), func() any { return xarIsTypeExprCtxP(alHead(args), stbl, tpset, modCtx) })
		} else if alTruthy(xarStrEq2(hn, "map", "pair")) {
			return alAnd((n == 2), func() any { return xarIsTypeExprListCtxP(args, stbl, tpset, modCtx) })
		} else if alTruthy(xarStrEq2(hn, "values", "tuple")) {
			return xarIsTypeExprListCtxP(args, stbl, tpset, modCtx)
		} else if alEqual(hn, "struct") {
			return alAnd((n == 1), func() any { return xarIsTypeExprCtxP(alHead(args), stbl, tpset, modCtx) })
		} else if alEqual(hn, "or") {
			return alAnd((n >= 2), func() any { return xarIsTypeExprListCtxP(args, stbl, tpset, modCtx) })
		} else if alEqual(hn, "pid") {
			return alAnd((n == 1), func() any { return xarIsTypeExprCtxP(alHead(args), stbl, tpset, modCtx) })
		} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
			return alAnd(
				alOr(
					(n == 2),
					func() any {
						return alAnd((n == 3), func() any { return xarEffSpecValidP(alHead(alTail(alTail(args)))) })
					},
				),
				func() any {
					return alAnd(
						xarProperListP(alHead(args)),
						func() any {
							return alAnd(
								xarIsTypeExprListCtxP(alHead(args), stbl, tpset, modCtx),
								func() any {
									return xarIsTypeExprCtxP(alHead(alTail(args)), stbl, tpset, modCtx)
								},
							)
						},
					)
				},
			)
		} else {
			lowhd := stringDowncase(alStr(alHead(ty)))
			tps := xarResolveTypeTparams(lowhd, stbl, modCtx)
			vargs := xarStripEffTypeArgs(args, lowhd, stbl, modCtx)
			return alAnd(
				(!(tps == nil)),
				func() any {
					return alAnd(
						(xarProperListLen(vargs) == xarProperListLen(xarValueTparams(tps))),
						func() any {
							return xarIsTypeExprListCtxP(vargs, stbl, tpset, modCtx)
						},
					)
				},
			)
		}
	} else {
		return nil
	}
}

// Convenience wrapper validating a type expression with local type parameters and no module context.
func xarIsTypeExprInP(ty any, stbl any, tpset any) any {
	return xarIsTypeExprCtxP(ty, stbl, tpset, nil)
}

// Convenience wrapper validating a type expression against the top-level symbol table.
func xarIsTypeExprP(ty any, stbl any) any {
	return xarIsTypeExprCtxP(ty, stbl, nil, nil)
}

// Destructure a parameter or field item into `(values sym has-ty ty has-pred pred)` supporting `(x
// T)` and `(x T pred)` refinements.
func xarSplitTypedParam(item any) any {
	if (pairp(item) && symbolp(alHead(item)) && pairp(alTail(item))) {
		if (alTail(alTail(item)) == nil) {
			return alValues(alHead(item), true, alHead(alTail(item)), nil, nil)
		} else if (pairp(alTail(alTail(item))) && (alTail(alTail(alTail(item))) == nil)) {
			return alValues(alHead(item), true, alHead(alTail(item)), true, alHead(alTail(alTail(item))))
		} else {
			return alValues(alSym("_"), nil, nil, nil, nil)
		}
	} else if symbolp(item) {
		return alValues(item, nil, nil, nil, nil)
	} else {
		return alValues(alSym("_"), nil, nil, nil, nil)
	}
}

// Destructure a possibly typed field/parameter `(name Type)` into `(values sym has-ty ty)`.
func xarSplitTypedItem(item any) (any, any, any) {
	sym, hasTy, ty, _, _ := xarSplitTypedParam(item)
	return sym, hasTy, ty
}

// Split a `let` binder into `(values lhs has-ty ty)` when written with a gradual type annotation `(x
// Type)`.
func xarSplitLetLhs(lhs any) (any, any, any) {
	if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs)) && (alTail(alTail(lhs)) == nil)) {
		return alHead(lhs), true, alHead(alTail(lhs))
	} else {
		return lhs, nil, nil
	}
}

// Find the index closing the parenthesis opened at index 0, or -1 when it is never closed.
func xarParenCloseIdx(s any, i any, n any, depth any) any {
	if (i >= n) {
		return -1
	} else if (alAt(s, i) == 40) {
		return xarParenCloseIdx(s, alWrap((i + 1)), n, alWrap((depth + 1)))
	} else if (alAt(s, i) == 41) {
		if (depth <= 1) {
			return i
		} else {
			return xarParenCloseIdx(s, alWrap((i + 1)), n, alWrap((depth - 1)))
		}
	} else {
		return xarParenCloseIdx(s, alWrap((i + 1)), n, depth)
	}
}

// True only when a rendered type string is wrapped in ONE outer parenthesis pair, so a union of two
// parenthesized function types is still parenthesized before `[]` or `| null` is appended.
func xarParenWrappedP(s any) any {
	n := alLen(s)
	return ((n >= 2) && (alAt(s, 0) == 40) && (xarParenCloseIdx(s, 0, n, 0) == alWrap((n - 1))))
}

// Splice a nested closed union's members into its parent so `(or i64 (or str bool))` renders as one
// flat set of alternatives on every target (unions are associative, and Go block comments cannot
// nest).
func xarFlattenOrArgsLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		alTruthy(xarProperListP(alHead(xs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(xs)))), "or")) {
		return xarFlattenOrArgsLoop(alTail(xs), xarRevAppend(xarFlattenOrArgs(alTail(alHead(xs))), acc))
	} else {
		return xarFlattenOrArgsLoop(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Flatten the member list of a closed union, recursively splicing nested `(or ...)` members.
func xarFlattenOrArgs(xs any) any {
	if alTruthy(xarProperListP(xs)) {
		return xarFlattenOrArgsLoop(xs, nil)
	} else {
		return xs
	}
}

// Recognize the `nil` member of a closed union, written either as the empty list or as the bare
// symbol `nil`, so `(or T nil)` can be hoisted into the nullable wrapper every target spells itself.
func xarTyNilMemberP(x any) any {
	return ((x == nil) || (symbolp(x) && alEqual(stringDowncase(alStr(x)), "nil")))
}

// Partition a flattened union member list into "saw a nil member" plus the surviving members.
func xarOrSplitNilLoop(xs any, has any, acc any) any {
	if (!pairp(xs)) {
		return alValues(has, reverse(acc))
	} else if alTruthy(xarTyNilMemberP(alHead(xs))) {
		return xarOrSplitNilLoop(alTail(xs), true, acc)
	} else {
		return xarOrSplitNilLoop(alTail(xs), has, alCons(alHead(xs), acc))
	}
}

// Recognize the nullable wrapper `(? T)` so a canonicalized union never nests two of them.
func xarTyOptP(ty any) any {
	return (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alEqual(alStr(alHead(ty)), "?") &&
		pairp(alTail(ty)))
}

// Canonicalize a closed union that lists `nil` among its members into the nullable wrapper `(? T)`,
// so every target emits its own idiomatic nullable spelling instead of falling back to the dynamic
// `Any`/`unknown`/`AlienVal`/`any` type that a literal `nil` alternative would otherwise force.
func xarCanonOrNilTy(ty any) any {
	if (!(pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)) && alTruthy(xarProperListP(ty)))) {
		return ty
	} else {
		hn := stringDowncase(alStr(alHead(ty)))
		if alEqual(hn, "or") {
			hasNil, mems := xarOrSplitNilLoop(xarFlattenOrArgs(alTail(ty)), nil, nil)
			if (!alTruthy(hasNil)) {
				return ty
			} else {
				base := func() any {
					if (mems == nil) {
						return nil
					} else if (alTail(mems) == nil) {
						return alHead(mems)
					} else {
						return alCons(alSym("or"), mems)
					}
				}()
				if (base == nil) {
					return nil
				} else {
					return []any{alSym("?"), xarCanonOrNilTy(base)}
				}
			}
		} else if (alEqual(hn, "?") && pairp(alTail(ty))) {
			inner := xarCanonOrNilTy(alHead(alTail(ty)))
			if alTruthy(xarTyOptP(inner)) {
				return inner
			} else if alEq(inner, alHead(alTail(ty))) {
				return ty
			} else {
				return []any{alSym("?"), inner}
			}
		} else {
			return ty
		}
	}
}

// Resolve a bare, non-generic type-alias name to the type expression it was declared with, honoring
// module-qualified names, the enclosing module, and unqualified imports; nil when it names no alias.
func xarTypeAliasTarget(ty any, env any, stbl any) any {
	if ((stbl == nil) || (ty == nil) || (!symbolp(ty))) {
		return nil
	} else {
		raw := alStr(ty)
		n := alLen(raw)
		sl := xarLastSlashLoop(raw, 0, n, -1)
		if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(raw, 0, sl))
			meml := stringDowncase(alSub(raw, alWrap((sl + 1)), n))
			al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			return alGet(stbl, alCat("__type_target_", tm, "/", meml))
		} else {
			low := stringDowncase(raw)
			cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
			hitCm := func() any { if (cm == nil) { return nil }; return alGet(stbl, alCat("__type_target_", cm, "/", low)) }()
			if (!(hitCm == nil)) {
				return hitCm
			} else {
				uq := func() any { if (env == nil) { return nil }; return xarEnvUnqual(env) }()
				tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
				hitUq := func() any { if (tm == nil) { return nil }; return alGet(stbl, alCat("__type_target_", tm, "/", low)) }()
				if (!(hitUq == nil)) {
					return hitUq
				} else {
					return alGet(stbl, alCat("__type_target_", low))
				}
			}
		}
	}
}

// Follow a chain of bare type aliases to the underlying type expression, bounded so a cyclic
// declaration can never spin, and returning the original expression when nothing resolves.
func xarExpandTyAlias(ty any, env any, stbl any, depth any) any {
	if (depth <= 0) {
		return ty
	} else {
		tgt := xarTypeAliasTarget(ty, env, stbl)
		if (tgt == nil) {
			return ty
		} else {
			return xarExpandTyAlias(tgt, env, stbl, alWrap((depth - 1)))
		}
	}
}

// Drop duplicate rendered union alternatives, preserving first-occurrence order, so targets that
// collapse several Alien types onto one spelling (`sym` and `str` both become `str` in Python) do
// not print that spelling twice.
func xarDedupStrsLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alHas(seen, alHead(xs)) {
		return xarDedupStrsLoop(alTail(xs), seen, acc)
	} else {
		return xarDedupStrsLoop(alTail(xs), alPut(seen, alHead(xs), true), alCons(alHead(xs), acc))
	}
}

// Deduplicate a list of rendered type strings in declaration order.
func xarDedupStrs(xs any) any {
	return xarDedupStrsLoop(xs, map[any]any{}, nil)
}

// Skip ASCII spaces and tabs forward from `i` inside `s[0..end)` for O(N) block-comment stripping.
// local
func xarStripWsFwd(s string, i int64, end int64) int64 {
	if ((i < end) &&
		alTruthy(func() any {
			c := alAt(s, i)
			return ((c == 32) || (c == 9) || (c == 10) || (c == 13))
		}())) {
		return xarStripWsFwd(s, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Skip ASCII spaces and tabs backward from `end` inside `s[lo..end)` for O(N) block-comment stripping.
// local
func xarStripWsBwd(s string, lo int64, end int64) int64 {
	if ((end > lo) &&
		alTruthy(func() any {
			c := alAt(s, alWrap((end - 1)))
			return ((c == 32) || (c == 9) || (c == 10) || (c == 13))
		}())) {
		return xarStripWsBwd(s, lo, alWrap((end - 1)))
	} else {
		return end
	}
}

// Single-pass O(N) scanner stripping every closed `/* ... */` span while matching iterative prefix trimming.
// local
func xarStripBlkCmtsLoop(s string, pos int64, n int64, haveText bool, acc any) string {
	i := stringFind(s, "/*", pos)
	if (i < 0) {
		if ((acc == nil) && (pos == 0)) {
			return s
		} else {
			return bytesConcat(reverse(func() any { if (pos < n) { return alCons(alSub(s, pos, n), acc) }; return acc }()))
		}
	} else {
		e := stringFind(s, "*/", alWrap((i + 2)))
		if (e < 0) {
			if ((acc == nil) && (pos == 0)) {
				return s
			} else {
				return bytesConcat(reverse(func() any { if (pos < n) { return alCons(alSub(s, pos, n), acc) }; return acc }()))
			}
		} else {
			lo := func() any { if alTruthy(haveText) { return pos }; return xarStripWsFwd(s, pos, i) }()
			hi := xarStripWsBwd(s, lo, i)
			acc1 := func() any { if (lo < hi) { return alCons(alSub(s, lo, hi), acc) }; return acc }()
			return xarStripBlkCmtsLoop(
				s,
				alWrap((e + 2)),
				n,
				alOr(haveText, func() any { return (lo < hi) }),
				acc1,
			)
		}
	}
}

// Remove `/* ... */` spans from a rendered type string so a nested union comment never lands inside
// an enclosing union comment (block comments nest in neither Go nor C++).
func xarStripBlkCmts(s any) any {
	return xarStripBlkCmtsLoop(s, 0, alLen(s), nil, nil)
}

// Strip embedded block comments from every rendered union alternative in order.
func xarStripBlkCmtsList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarStripBlkCmtsList(alTail(xs), alCons(xarStripBlkCmts(alHead(xs)), acc))
	}
}

// Render a list of Alien type expressions into target-language type strings in order.
func xarRenderTypeListIn(tys any, lang any, kw any, env any, stbl any, acc any) any {
	if (!pairp(tys)) {
		return reverse(acc)
	} else {
		return xarRenderTypeListIn(
			alTail(tys),
			lang,
			kw,
			env,
			stbl,
			alCons(xarRenderTypeIn(alHead(tys), lang, kw, env, stbl), acc),
		)
	}
}

// Render a list of Alien type expressions without a lexical/module scope environment.
func xarRenderTypeList(tys any, lang any, kw any, stbl any, acc any) any {
	return xarRenderTypeListIn(tys, lang, kw, nil, stbl, acc)
}

// Synthesize positional TypeScript function-type parameter lists (`a0: T0, a1: T1`).
func xarTsFnArgsLoop(tys any, idx any, acc any) any {
	if (tys == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarTsFnArgsLoop(
			alTail(tys),
			alWrap((idx + 1)),
			alCons(alCat("a", alStr(idx), ": ", alHead(tys)), acc),
		)
	}
}

// Render atomic types, resolving type parameters before primitive and scoped names.
// local
func xarRenderTypeSymbol(ty any, lang string, kw any, env any, stbl any) string {
	isJs := xarStrEq2(lang, "js", "ts")
	isb, nm0 := xarStripBang(stringDowncase(alStr(ty)))
	nm := nm0
	rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
	effTp := xarEffTpset(nil, stbl)
	if ((!(effTp == nil)) && alHas(effTp, nm)) {
		hit := alGet(effTp, nm)
		if stringp(hit) {
			return hit
		} else {
			return xarPascalIdent(nm, kw)
		}
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return xarLangCase(lang, "int", "bigint", "i64")
	} else if alEqual(nm, "int") {
		return xarLangCase(lang, "int", "bigint", xarT11IntName(stbl, "rust"))
	} else if alTruthy(xarStrEq2(nm, "num", "number")) {
		return xarLangCase(lang, "int | float", "(bigint | number)", xarT11NumName(stbl))
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return xarLangCase(lang, "float", "number", "f64")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		if alTruthy(isJs) {
			return "boolean"
		} else {
			return "bool"
		}
	} else if alTruthy(xarStrEq2(nm, "str", "string")) {
		return xarLangCase(lang, "str", "string", "String")
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return xarLangCase(lang, "str", "string", "Symbol")
	} else if alEqual(nm, "slice") {
		return xarLangCase(lang, "str", "string", "&str")
	} else if alEqual(nm, "f64-vec") {
		return xarLangCase(lang, "list[float]", "Float64Array", "Vec<f64>")
	} else if alEqual(nm, "i64-vec") {
		return xarLangCase(lang, "list[int]", "bigint[]", "Vec<i64>")
	} else if alEqual(nm, "f32-vec") {
		return xarLangCase(lang, "list[float]", "Float32Array", "Vec<f32>")
	} else if alEqual(nm, "i32-vec") {
		return xarLangCase(lang, "list[int]", "Int32Array", "Vec<i32>")
	} else if alEqual(nm, "u8-vec") {
		return xarLangCase(lang, "list[int]", "Uint8Array", "Vec<u8>")
	} else if alEqual(nm, "pid") {
		return "Pid"
	} else if (alEqual(nm, "any") || alEqual(nm, "val") || alEqual(nm, "t")) {
		return xarLangCase(lang, "Any", "unknown", "Val")
	} else if (alEqual(nm, "list") || alEqual(nm, "vec") || alEqual(nm, "vector") || alEqual(nm, "pvec")) {
		return xarLangCase(lang, "list[Any]", "readonly unknown[]", "Vec<Val>")
	} else if alEqual(nm, "map") {
		return xarLangCase(lang, "dict[Any, Any]", "ReadonlyMap<unknown, unknown>", "HashMap<Val, Val>")
	} else if alEqual(nm, "pair") {
		return xarLangCase(lang, "tuple[Any, Any]", "[unknown, unknown]", "(Val, Val)")
	} else if alEqual(nm, "future") {
		return xarLangCase(lang, "Future[Any]", "Promise<any>", "Future<Value>")
	} else if alEqual(nm, "tuple") {
		return xarLangCase(lang, "tuple[Any, ...]", "readonly unknown[]", "Vec<Val>")
	} else if (env == nil) {
		return xarLookupPascal(rawSym, stbl, kw)
	} else {
		return xarLookupPascalIn(rawSym, env, stbl, kw, lang)
	}
}

// Render a normalized type application with effect arguments erased.
// local
func xarRenderTypeApplication(ty any, lang string, kw any, env any, stbl any) string {
	_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
	args := xarStripEffTypeArgs(alTail(ty), hn, stbl, xarEnvToModCtx(env))
	stblSub := xarStblRustDyn(stbl, lang)
	if alEqual(hn, "?") {
		inner := func() any { if pairp(args) { return xarRenderTypeIn(alHead(args), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		if alEqual(lang, "py") {
			return alCat(inner, " | None")
		} else if alEqual(lang, "js") {
			return alCat("(", inner, " | null)")
		} else if alEqual(lang, "ts") {
			if (alTruthy(xarStrContainsP(inner, "=>")) && (!alTruthy(xarParenWrappedP(inner)))) {
				return alCat("(", inner, ") | null")
			} else {
				return alCat(inner, " | null")
			}
		} else {
			return alCat("Option<", inner, ">")
		}
	} else if alEqual(hn, "tuple") {
		ts := xarRenderTypeListIn(args, lang, kw, env, stblSub, nil)
		return xarLangCase(
			lang,
			func() any { if (ts == nil) { return "tuple[()]" }; return alCat("tuple[", stringJoin(ts, ", "), "]") }(),
			alCat("[", stringJoin(ts, ", "), "]"),
			func() any {
				if (ts == nil) {
					return "()"
				} else if (alTail(ts) == nil) {
					return alCat("(", alHead(ts), ",)")
				} else {
					return alCat("(", stringJoin(ts, ", "), ")")
				}
			}(),
		)
	} else if alEqual(hn, "future") {
		elem := func() any { if pairp(args) { return xarRenderTypeIn(alHead(args), lang, kw, env, stblSub) }; return xarLangCase(lang, "Any", "any", "Value") }()
		return xarLangCase(
			lang,
			alCat("Future[", elem, "]"),
			alCat("Promise<", elem, ">"),
			alCat("Future<", elem, ">"),
		)
	} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec")) {
		elem := func() any { if pairp(args) { return xarRenderTypeIn(alHead(args), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		vlen := func() any { if alEqual(hn, "list") { return -1 }; return xarVecTailLen(args) }()
		slen := xarT12LenIdent(
			func() any { if alEqual(hn, "list") { return "" }; return xarT12VecTailLenSym(args, stbl, xarEffTpset(nil, stbl)) }(),
			kw,
		)
		tsArr := func() any {
			if ((alTruthy(xarStrContainsP(elem, "=>")) ||
					alTruthy(xarStrContainsP(elem, " | ")) ||
					alTruthy(xarStrContainsP(elem, "/*")) ||
					((alLen(elem) >= 9) && alEqual(alSub(elem, 0, 9), "readonly "))) &&
				(!alTruthy(xarParenWrappedP(elem)))) {
				return alCat("readonly (", elem, ")[]")
			} else {
				return alCat("readonly ", elem, "[]")
			}
		}()
		if (alLen(slen) > 0) {
			return xarT12SymLenStr("", elem, tsArr, slen, lang, nil)
		} else if (vlen < 0) {
			return xarLangCase(lang, alCat("list[", elem, "]"), tsArr, alCat("Vec<", elem, ">"))
		} else if alEqual(lang, "py") {
			return alCat("Annotated[list[", elem, "], ", alStr(vlen), "]")
		} else if alEqual(lang, "js") {
			return alCat("Array<", elem, ">")
		} else if alEqual(lang, "ts") {
			return alCat(tsArr, xarLenCmt(vlen))
		} else {
			return alCat("[", elem, "; ", alStr(vlen), "]")
		}
	} else if alTruthy(xarPrimVecHeadP(hn)) {
		vlen := xarPrimVecLen(args)
		slen := xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, xarEffTpset(nil, stbl)), kw)
		base := xarRenderTypeIn(alHead(ty), lang, kw, env, stbl)
		if (alLen(slen) > 0) {
			return xarT12SymLenStr(base, "", "", slen, lang, true)
		} else if (vlen < 0) {
			return base
		} else if alEqual(lang, "py") {
			return alCat("Annotated[", base, ", ", alStr(vlen), "]")
		} else if alEqual(lang, "js") {
			return base
		} else if alEqual(lang, "ts") {
			return alCat(base, xarLenCmt(vlen))
		} else {
			return alCat("[", xarPrimVecElem(hn, lang), "; ", alStr(vlen), "]")
		}
	} else if alEqual(hn, "map") {
		kt := func() any { if pairp(args) { return xarRenderTypeIn(alHead(args), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		vt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarRenderTypeIn(alHead(alTail(args)), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		return xarLangCase(
			lang,
			alCat("dict[", kt, ", ", vt, "]"),
			alCat("ReadonlyMap<", kt, ", ", vt, ">"),
			alCat("HashMap<", kt, ", ", vt, ">"),
		)
	} else if alEqual(hn, "pair") {
		at := func() any { if pairp(args) { return xarRenderTypeIn(alHead(args), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		bt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarRenderTypeIn(alHead(alTail(args)), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		return xarLangCase(
			lang,
			alCat("tuple[", at, ", ", bt, "]"),
			alCat("[", at, ", ", bt, "]"),
			alCat("(", at, ", ", bt, ")"),
		)
	} else if alEqual(hn, "values") {
		ts := xarRenderTypeListIn(args, lang, kw, env, stblSub, nil)
		return xarLangCase(
			lang,
			func() any {
				if (ts == nil) {
					return "tuple[()]"
				} else if (alTail(ts) == nil) {
					return alHead(ts)
				} else {
					return alCat("tuple[", stringJoin(ts, ", "), "]")
				}
			}(),
			func() any { if (pairp(ts) && (alTail(ts) == nil)) { return alHead(ts) }; return alCat("[", stringJoin(ts, ", "), "]") }(),
			func() any {
				if (ts == nil) {
					return "()"
				} else if (alTail(ts) == nil) {
					return alHead(ts)
				} else {
					return alCat("(", stringJoin(ts, ", "), ")")
				}
			}(),
		)
	} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
		ps := func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarRenderTypeListIn(alHead(args), lang, kw, env, stblSub, nil) }; return nil }()
		rt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarRenderTypeIn(alHead(alTail(args)), lang, kw, env, stblSub) }; return xarRenderTypeIn(alSym("any"), lang, kw, env, stblSub) }()
		rsDyn := (alEqual(lang, "rust") && (!(stbl == nil)) && alHas(stbl, "__rust_dyn_fn"))
		return xarLangCase(
			lang,
			alCat("Callable[[", stringJoin(ps, ", "), "], ", rt, "]"),
			alCat("((", xarTsFnArgsLoop(ps, 0, nil), ") => ", rt, ")"),
			func() any { if alTruthy(rsDyn) { return alCat("Box<dyn Fn(", stringJoin(ps, ", "), ") -> ", rt, ">") }; return alCat("impl Fn(", stringJoin(ps, ", "), ") -> ", rt) }(),
		)
	} else if alEqual(hn, "struct") {
		if (pairp(args) && (alTail(args) == nil)) {
			return xarRenderTypeIn(alHead(args), lang, kw, env, stbl)
		} else {
			return xarRenderTypeIn(alSym("any"), lang, kw, env, stbl)
		}
	} else if alEqual(hn, "or") {
		return xarT12OrStr(args, lang, kw, env, stblSub)
	} else if alEqual(hn, "pid") {
		if pairp(args) {
			m := xarRenderTypeIn(alHead(args), lang, kw, env, stblSub)
			if alEqual(lang, "py") {
				return alCat("Pid[", m, "]")
			} else {
				return alCat("Pid<", m, ">")
			}
		} else {
			return "Pid"
		}
	} else {
		cname := func() any { if (env == nil) { return xarLookupPascal(alStr(alHead(ty)), stbl, kw) }; return xarLookupPascalIn(alStr(alHead(ty)), env, stbl, kw, lang) }()
		ts := xarRenderTypeListIn(args, lang, kw, env, stblSub, nil)
		if (ts == nil) {
			return cname
		} else if alEqual(lang, "py") {
			return alCat(cname, "[", stringJoin(ts, ", "), "]")
		} else {
			return alCat(cname, "<", stringJoin(ts, ", "), ">")
		}
	}
}

// Normalize Alien type syntax and select the shared target's atomic or applied type renderer.
func xarRenderTypeIn(ty0 any, lang any, kw any, env any, stbl any) any {
	ty := xarCanonOrNilTy(ty0)
	if alTruthy(xarT15RecordP(ty)) {
		return xarT15RenderRecord(ty, lang, kw, env, stbl, nil)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return xarT18bRenderDynType(ty, lang, kw, env, stbl, nil)
	} else if alTruthy(xarT15ProjectionTrait(ty, stbl)) {
		return xarT15RenderProjection(ty, lang, kw, env, stbl)
	} else if alTruthy(xarT12SymLitP(ty)) {
		return xarT12SymUnionStr([]any{xarT12SymLitName(ty)}, lang)
	} else if alTruthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env))) {
		return xarT12RefineDecorate(
			xarRenderTypeIn(xarT12RefineBase(ty), lang, kw, env, stbl),
			xarT12RefineNote(ty),
			lang,
		)
	} else if symbolp(ty) {
		return xarRenderTypeSymbol(ty, lang, kw, env, stbl)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		return xarRenderTypeApplication(ty, lang, kw, env, stbl)
	} else {
		return xarRenderTypeIn(alSym("any"), lang, kw, env, stbl)
	}
}

// Translate an Alien type expression into target syntax without an active module scope.
func xarRenderType(ty any, lang any, kw any, stbl any) any {
	return xarRenderTypeIn(ty, lang, kw, nil, stbl)
}

// Insert a list of generic type-parameter names into a lookup set.
func xarTparamStrsToSet(tps XarStrlist, m XarStrset) XarStrset {
	if (tps == nil) {
		return m
	} else {
		return xarTparamStrsToSet(alTail(tps), alPut(m, alHead(tps), true))
	}
}

// Check whether a compound type application carries a module-qualified constructor or an effect-shaped argument
// (e.g. `(ExtRouter !e)`, `(ExtRouter !io)`, `(ExtRouter ())`, `(m/ExtBox i64)`) so single-field structs using
// imported/external parameterized types are never split into two untyped fields.
func xarExtTypeAppP(ty any, evset any) bool {
	return (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!(alEq(alHead(ty), true))) &&
		alTruthy(xarProperListP(ty)) &&
		pairp(alTail(ty)) &&
		alTruthy(func() any {
			hs := alStr(alHead(ty))
			return alOr(
				(stringFind(hs, "/", 0) >= 0),
				func() any {
					return xarAnyEffArgForEvsetP(alTail(ty), evset)
				},
			)
		}()))
}

// True when any argument of a type application is a concrete capability, `()`, capability list, or active `!e`.
func xarAnyEffArgForEvsetP(args any, evset any) bool {
	if (!pairp(args)) {
		return nil
	} else if alTruthy(func() any {
		a := alHead(args)
		return alOr(
			(a == nil),
			func() any {
				return alOr(
					xarCapTypeArgP(a),
					func() any {
						return alOr(
							xarEvsetEffArgP(a, "", evset),
							func() any {
								return alAnd(
									pairp(a),
									func() any {
										return alAnd(xarProperListP(a), func() any { return xarAllP(a, xarEffSymValidP) })
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xarAnyEffArgForEvsetP(alTail(args), evset)
	}
}

// Stats vec: (vec defuns structs eff-fns sys-exec jit spawn pmap stbl io)
// Normalize both `(struct S f1 f2)` and `(struct S (f1 f2))` field syntax, distinguishing a single
// typed field `(x i64)` (including imported effect-parameterized types) from a field list.
func xarStructFieldsCtx(form any, stbl any, tpset any, modCtx any) any {
	r2 := alTail(alTail(form))
	if (r2 == nil) {
		return nil
	} else if pairp(alTail(r2)) {
		return r2
	} else {
		f0 := alHead(r2)
		if (f0 == nil) {
			return nil
		} else if symbolp(f0) {
			return r2
		} else if pairp(f0) {
			if (symbolp(alHead(f0)) &&
				pairp(alTail(f0)) &&
				(alTail(alTail(f0)) == nil) &&
				(alTruthy(xarIsTypeExprCtxP(alHead(alTail(f0)), stbl, tpset, modCtx)) ||
					alTruthy(xarExtTypeAppP(alHead(alTail(f0)), xarCurEvset(stbl))))) {
				return r2
			} else {
				return f0
			}
		} else {
			return r2
		}
	}
}

// Extract normalized struct field specs using a local type-parameter set and no module context.
func xarStructFieldsWith(form any, stbl any, tpset any) any {
	return xarStructFieldsCtx(form, stbl, tpset, nil)
}

// Extract normalized struct field specs by deriving the type- and effect-parameter sets from the struct header.
func xarStructFields(form any, stbl any) any {
	_, _, tps := xarSplitTypeHdr(alHead(alTail(form)))
	tpset := xarTparamStrsToSet(xarValueTparams(tps), map[any]any{})
	stblTp := xarStblWithHdrParams(stbl, tpset, tps)
	return xarStructFieldsWith(form, stblTp, tpset)
}

// Strip optional type annotations from struct/variant field specs, returning bare field name symbols.
func xarFieldNamesLoop(fields any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		fnm, _, _ := xarSplitTypedItem(alHead(fields))
		return xarFieldNamesLoop(alTail(fields), alCons(fnm, acc))
	}
}

// Extract raw field type expressions (`nil` for untyped or type-parameterized fields) from struct/variant specs.
func xarFieldTysLoop(fields any, tpset any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		keep := alAnd(
			hasTy,
			func() any {
				return alOr(
					(!symbolp(ty)),
					func() any {
						return alOr(
							(tpset == nil),
							func() any {
								return func() any {
									_, nm := xarStripBang(stringDowncase(alStr(ty)))
									return (!(alHas(tpset, nm)))
								}()
							},
						)
					},
				)
			},
		)
		return xarFieldTysLoop(
			alTail(fields),
			tpset,
			alCons(func() any { if alTruthy(keep) { return ty }; return nil }(), acc),
		)
	}
}

// Peel leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` contract clauses off a
// function body.
func xarSplitContractsLoop(forms any, reqsRev any, ensRev any, decsRev any) (any, any, any, any) {
	if (pairp(forms) &&
		pairp(alTail(forms)) &&
		pairp(alHead(forms)) &&
		alTruthy(xarProperListP(alHead(forms))) &&
		symbolp(alHead(alHead(forms)))) {
		hn := stringDowncase(alStr(alHead(alHead(forms))))
		if alEqual(hn, "requires") {
			return xarSplitContractsLoop(
				alTail(forms),
				xarRevAppend(alTail(alHead(forms)), reqsRev),
				ensRev,
				decsRev,
			)
		} else if alEqual(hn, "ensures") {
			return xarSplitContractsLoop(
				alTail(forms),
				reqsRev,
				xarRevAppend(alTail(alHead(forms)), ensRev),
				decsRev,
			)
		} else if alEqual(hn, "decreases") {
			return xarSplitContractsLoop(
				alTail(forms),
				reqsRev,
				ensRev,
				xarRevAppend(alTail(alHead(forms)), decsRev),
			)
		} else {
			return reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms
		}
	} else {
		return reverse(reqsRev), reverse(ensRev), reverse(decsRev), func() any { if (forms == nil) { return []any{nil} }; return forms }()
	}
}

// Recognize the twelve static capability/effect names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`,
// `actors`, `jit`, `try`, `dyn`, `ffi`, `pure`).
func xarCapNameValidP(low any) any {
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
		alEqual(low, "ffi") ||
		alEqual(low, "pure"))
}

// Validate a single static `!cap` capability annotation symbol.
func xarCapSymValidP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return func() any {
				s := alStr(x)
				return alAnd(
					(alLen(s) > 1),
					func() any {
						return alAnd(
							(alAt(s, 0) == 33),
							func() any {
								return xarCapNameValidP(stringDowncase(alSub(s, 1, alLen(s))))
							},
						)
					},
				)
			}()
		},
	)
}

// Validate a single `!`-prefixed capability or declared effect-variable symbol in a `def` header.
func xarCapSymValidEvP(x any, evset any) any {
	return alOr(
		xarCapSymValidP(x),
		func() any {
			return ((!(evset == nil)) && symbolp(x) && alHas(evset, stringDowncase(alStr(x))))
		},
	)
}

// Validate that every element of a capability list `(!io !fs ...)` is a valid static capability symbol.
func xarCapListValidP(xs any) bool {
	return (alTruthy(xarProperListP(xs)) && alTruthy(xarAllP(xs, xarCapSymValidP)))
}

// Validate that every element of a capability/effect list is a static capability or declared effect variable.
func xarCapListValidEvP(xs any, evset any) bool {
	return (alTruthy(xarProperListP(xs)) &&
		alTruthy(xarAllP(
			xs,
			func(x any) any {
				return xarCapSymValidEvP(x, evset)
			},
		)))
}

// Check whether a form is a valid static capability spec (`!cap` or non-empty proper list `(!cap ...)`).
func xarCapSpecValidP(c0 any) any {
	return alOr(
		xarCapSymValidP(c0),
		func() any {
			return alAnd(
				pairp(c0),
				func() any {
					return alAnd(xarProperListP(c0), func() any { return xarCapListValidP(c0) })
				},
			)
		},
	)
}

// Check whether a form is a valid `def` capability/effect spec under the function's declared effect-variable set.
func xarCapSpecValidEvP(c0 any, evset any) any {
	return alOr(
		xarCapSymValidEvP(c0, evset),
		func() any {
			return alAnd(
				pairp(c0),
				func() any {
					return alAnd(xarProperListP(c0), func() any { return xarCapListValidEvP(c0, evset) })
				},
			)
		},
	)
}

// Validate a single `!`-prefixed effect/capability symbol in `(fn (A ...) R eff)` type position.
func xarEffSymValidP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return func() any {
				s := alStr(x)
				return ((alLen(s) > 1) && (alAt(s, 0) == 33))
			}()
		},
	)
}

// Check whether a form is a valid 3rd-argument `(fn ...)` effect spec (`()`, `!pure`, `!cap`, `!e`, or `(!cap !e ...)`).
func xarEffSpecValidP(c0 any) any {
	return alOr(
		(c0 == nil),
		func() any {
			return alOr(
				xarEffSymValidP(c0),
				func() any {
					return alAnd(
						pairp(c0),
						func() any {
							return alAnd(xarProperListP(c0), func() any { return xarAllP(c0, xarEffSymValidP) })
						},
					)
				},
			)
		},
	)
}

// Return true if a capability spec denotes pure-only (`!pure` or `(!pure ...)`).
func xarCapSpecPureP(c0 any) any {
	if symbolp(c0) {
		return alEqual(stringDowncase(alStr(c0)), "!pure")
	} else if (pairp(c0) && alTruthy(xarProperListP(c0))) {
		return xarAllP(
			c0,
			func(x any) any {
				return (symbolp(x) && alEqual(stringDowncase(alStr(x)), "!pure"))
			},
		)
	} else {
		return nil
	}
}

// Peel an optional static capability or declared effect-variable spec from a function header when followed by a body.
func xarSplitDefunCapEv(rest any, evset any) (any, any, any) {
	if (pairp(rest) && pairp(alTail(rest))) {
		c0 := alHead(rest)
		if alTruthy(xarCapSpecValidEvP(c0, evset)) {
			return true, c0, alTail(rest)
		} else {
			return nil, nil, rest
		}
	} else {
		return nil, nil, rest
	}
}

// Peel an optional static capability annotation (`!io` or `(!io !fs)`) from a function's header when
// followed by a body.
func xarSplitDefunCap(rest any) any {
	return xarSplitDefunCapEv(rest, nil)
}

// Format a multi-capability spec list back into `(!a !b)` text for rendered doc comments.
func xarFmtCapSpecList(xs any, acc any) any {
	if (xs == nil) {
		return alCat("(", stringJoin(reverse(acc), " "), ")")
	} else {
		return xarFmtCapSpecList(alTail(xs), alCons(alStr(alHead(xs)), acc))
	}
}

// Render a single or list capability spec as readable Alien text for header comments.
func xarFmtCapSpec(c0 any) any {
	if symbolp(c0) {
		return alStr(c0)
	} else if pairp(c0) {
		return xarFmtCapSpecList(c0, nil)
	} else {
		return ""
	}
}

// Split a refined return type `(T pred)` from a compound type expression while honoring local type parameters.
func xarSplitRetRefinementTp(rawret any, stbl any, tpset any, modCtx any) (any, any, any) {
	if (pairp(rawret) &&
		alTruthy(xarProperListP(rawret)) &&
		pairp(alTail(rawret)) &&
		(alTail(alTail(rawret)) == nil)) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		if alEq(p0, alSym("result")) {
			return t0, true, p0
		} else if ((!pairp(p0)) || alTruthy(xarIsTypeExprCtxP(rawret, stbl, tpset, modCtx))) {
			return rawret, nil, nil
		} else {
			return t0, true, p0
		}
	} else {
		return rawret, nil, nil
	}
}

// Split a refined return type `(T pred)` from a compound type expression (such as `(list i64)`) in
// function signatures.
func xarSplitRetRefinementCtx(rawret any, stbl any, modCtx any) any {
	return xarSplitRetRefinementTp(rawret, stbl, nil, modCtx)
}

// Top-level wrapper splitting a refined return type `(T pred)` without a module context.
func xarSplitRetRefinement(rawret any, stbl any) any {
	return xarSplitRetRefinementCtx(rawret, stbl, nil)
}

// Peel an optional `-> RetType` annotation off the start of a function's body forms.
func xarSplitDefunBody(rest any) (any, any, any) {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEq(alHead(rest), alSym("->")) &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		return true, alHead(alTail(rest)), alTail(alTail(rest))
	} else {
		return nil, nil, func() any { if (rest == nil) { return []any{nil} }; return rest }()
	}
}

// Parse a function header's optional return type, capability/effect spec (honoring declared `evset`), contract clauses, and body.
func xarSplitDefunPartsEv(rest any, evset any) (any, any, any, any, any, any, any, any) {
	hasRet, retTy, afterRet := xarSplitDefunBody(rest)
	hasCap, capSpec, rem := xarSplitDefunCapEv(afterRet, evset)
	reqs, ens, decs, body := xarSplitContractsLoop(rem, nil, nil, nil)
	return hasRet, retTy, hasCap, capSpec, reqs, ens, decs, body
}

// Parse a function header's optional return type, static capability spec, contract clauses
// (`requires`/`ensures`/`decreases`), and body.
func xarSplitDefunPartsEx(rest any) any {
	return xarSplitDefunPartsEv(rest, nil)
}

// Parse a function's return type, contracts, and body while ignoring its capability annotation.
func xarSplitDefunParts(rest any) (any, any, any, any, any, any) {
	hasRet, retTy, _, _, reqs, ens, decs, body := xarSplitDefunPartsEx(rest)
	return hasRet, retTy, reqs, ens, decs, body
}

// Push elements of a (possibly dotted) S-expression onto an explicit worklist stack for
// tail-recursive traversal.
func xarPushListRev(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xarPushListRev(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Test whether a callee name is an mmap, Unix-socket, or streaming subprocess pipe I/O primitive
// counted in the render summary banner.
func xarIsIoBuiltinP(hn any) any {
	return (alEqual(hn, "mmap-file") ||
		alEqual(hn, "unix-listen") ||
		alEqual(hn, "unix-accept") ||
		alEqual(hn, "unix-connect") ||
		alEqual(hn, "unix-read-line") ||
		alEqual(hn, "unix-write") ||
		alEqual(hn, "unix-close") ||
		alEqual(hn, "proc-spawn") ||
		alEqual(hn, "proc-write") ||
		alEqual(hn, "proc-read-line") ||
		alEqual(hn, "proc-wait"))
}

// Tail-recursive AST walk counting effectful primitives (`sys-exec`, JIT, `spawn`, `pmap`,
// mmap/socket I/O) outside quotes.
func xarPrescanExprLoop(stk any, sx any, jt any, sp any, pm any, io any) (any, any, any, any, any) {
	if (stk == nil) {
		return sx, jt, sp, pm, io
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xarPrescanExprLoop(rem, sx, jt, sp, pm, io)
		} else {
			hd := alHead(e)
			if (!symbolp(hd)) {
				return xarPrescanExprLoop(xarPushListRev(e, rem), sx, jt, sp, pm, io)
			} else {
				hn := alStr(hd)
				if alTruthy(xarStrEq2(hn, "quote", "__xa_vec_lit")) {
					return xarPrescanExprLoop(rem, sx, jt, sp, pm, io)
				} else {
					nsx := func() any { if alEqual(hn, "sys-exec") { return alWrap((sx + 1)) }; return sx }()
					njt := func() any {
						if (alEqual(hn, "xa-jit-call") ||
							alEqual(hn, "xa-jit-sandbox") ||
							alEqual(hn, "xa-jit-sandbox-stats") ||
							alEqual(hn, "xa-jit-sandbox-isolated")) {
							return alWrap((jt + 1))
						} else {
							return jt
						}
					}()
					nsp := func() any { if alEqual(hn, "spawn") { return alWrap((sp + 1)) }; return sp }()
					npm := func() any { if alEqual(hn, "pmap") { return alWrap((pm + 1)) }; return pm }()
					nio := func() any { if alTruthy(xarIsIoBuiltinP(hn)) { return alWrap((io + 1)) }; return io }()
					return xarPrescanExprLoop(xarPushListRev(alTail(e), rem), nsx, njt, nsp, npm, nio)
				}
			}
		}
	}
}

// Check whether any field of a `data` variant sanitizes to a candidate JS/TS discriminant property
// name.
func xarDataFieldsHaveNameP(fields any, target any, kw any) any {
	if (!pairp(fields)) {
		return nil
	} else {
		fsym, _, _ := xarSplitTypedItem(alHead(fields))
		fnm := xarSanitizeIdent(alStr(fsym), "js", kw)
		if alEqual(fnm, target) {
			return true
		} else {
			return xarDataFieldsHaveNameP(alTail(fields), target, kw)
		}
	}
}

// Check whether any variant of an ADT already uses a candidate discriminant property name.
func xarDataVariantsHaveFieldP(variants any, target any, kw any) any {
	if (!pairp(variants)) {
		return nil
	} else {
		v := alHead(variants)
		if (pairp(v) && alTruthy(xarDataFieldsHaveNameP(alTail(v), target, kw))) {
			return true
		} else {
			return xarDataVariantsHaveFieldP(alTail(variants), target, kw)
		}
	}
}

// Prepend `_` to the JS/TS ADT discriminant tag (`tag`, `_tag`, ...) until it avoids every variant
// field name.
func xarDataPickDtagLoop(variants any, cand any, kw any) any {
	if alTruthy(xarDataVariantsHaveFieldP(variants, cand, kw)) {
		return xarDataPickDtagLoop(variants, alCat("_", cand), kw)
	} else {
		return cand
	}
}

// Choose a collision-free discriminant property name (`tag` by default) for a JS/TS tagged-union ADT.
func xarDataPickDtag(variants any) any {
	return xarDataPickDtagLoop(variants, "tag", xarKwJs())
}

// Mark which variant fields recursively reference the enclosing ADT so Rust rendering wraps them in
// `Box<T>`.
func xarDataSelfFlags(fields any, tlow any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		isSelf := alAnd(
			hasTy,
			func() any {
				return ((symbolp(ty) && alEqual(stringDowncase(alStr(ty)), tlow)) ||
					(pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), tlow)))
			},
		)
		return xarDataSelfFlags(alTail(fields), tlow, alCons(isSelf, acc))
	}
}

// Record the original spelling only for tokens that contribute to the casing map.
// local
func xarDeclCasePut(src string, start int64, end int64, cases map[any]any) map[any]any {
	tok := alSub(src, start, end)
	return alNarrow[map[any]any](alPut(cases, stringDowncase(tok), tok))
}

// Single-pass raw-source scanner capturing original declaration casing of `data`, `struct`, and
// variant names before reader case-folding.
// local
func xarScanDeclCasesLoop(src string, idx int64, n int64, depth int64, kind int64, inmod bool, quoted bool, cases map[any]any) map[any]any {
	p := xarSkipWs(src, idx, n)
	if (p >= n) {
		return cases
	} else {
		cc := alAt(src, p)
		dTop := func() any { if alTruthy(inmod) { return 2 }; return 1 }()
		dHdr := func() any { if alTruthy(inmod) { return 3 }; return 2 }()
		if (cc == 39) {
			return xarScanDeclCasesLoop(
				src,
				alWrap((p + 1)),
				n,
				depth,
				kind,
				inmod,
				func() any { if (depth == 0) { return true }; return quoted }(),
				cases,
			)
		} else if (cc == 34) {
			end := xarCsSkipStr(src, alWrap((p + 1)), n)
			nkind := func() any { if ((depth == dTop) && ((kind == 1) || (kind == 2) || (kind == 3))) { return 0 }; return kind }()
			return xarScanDeclCasesLoop(src, end, n, depth, nkind, inmod, nil, cases)
		} else if ((cc == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
			if (depth == 0) {
				return xarScanDeclCasesLoop(
					src,
					xarFastSkipSexpr(src, alWrap((p + 2)), n, 1),
					n,
					0,
					0,
					nil,
					nil,
					cases,
				)
			} else {
				nkind := func() any {
					if ((depth == dTop) && (kind == 4)) {
						return 6
					} else if ((depth == dTop) && ((kind == 1) || (kind == 2) || (kind == 3))) {
						return 0
					} else {
						return kind
					}
				}()
				return xarScanDeclCasesLoop(src, alWrap((p + 2)), n, alWrap((depth + 1)), nkind, inmod, nil, cases)
			}
		} else if (cc == 40) {
			if ((depth == 0) && alTruthy(quoted)) {
				return xarScanDeclCasesLoop(
					src,
					xarFastSkipSexpr(src, alWrap((p + 1)), n, 1),
					n,
					0,
					0,
					nil,
					nil,
					cases,
				)
			} else {
				nkind := func() any {
					if (depth == 0) {
						return 1
					} else if ((depth == 1) && (kind == 11)) {
						return 1
					} else if ((depth == dTop) && (kind == 2)) {
						return 7
					} else if ((depth == dTop) && (kind == 3)) {
						return 8
					} else if ((depth == dTop) && (kind == 4)) {
						return 5
					} else if ((depth == dTop) && ((kind == 1) || (kind == 2) || (kind == 3))) {
						return 0
					} else if ((depth == dHdr) && (kind == 5)) {
						return 6
					} else {
						return kind
					}
				}()
				return xarScanDeclCasesLoop(src, alWrap((p + 1)), n, alWrap((depth + 1)), nkind, inmod, nil, cases)
			}
		} else if (cc == 41) {
			if (depth <= 0) {
				return xarScanDeclCasesLoop(src, alWrap((p + 1)), n, 0, 0, nil, nil, cases)
			} else {
				nd := alWrap((depth - 1))
				ninmod := func() any { if (nd == 0) { return nil }; return inmod }()
				ndTop := func() any { if alTruthy(ninmod) { return 2 }; return 1 }()
				nkind := func() any {
					if (nd == 0) {
						return 0
					} else if (alTruthy(ninmod) && (nd == 1)) {
						return 11
					} else if ((nd == ndTop) && ((kind == 5) || (kind == 6) || (kind == 7) || (kind == 9))) {
						return 4
					} else {
						return kind
					}
				}()
				return xarScanDeclCasesLoop(src, alWrap((p + 1)), n, nd, nkind, ninmod, nil, cases)
			}
		} else {
			end0 := xarAtomEnd(src, p, n, p)
			end := func() any { if (end0 <= p) { return alWrap((p + 1)) }; return end0 }()
			if ((depth == dTop) && (kind == 1)) {
				low := stringDowncase(alSub(src, p, end))
				nk := func() any {
					if alEqual(low, "data") {
						return 2
					} else if (alEqual(low, "struct") ||
						alEqual(low, "defstruct") ||
						alEqual(low, "type") ||
						alEqual(low, "newtype") ||
						alEqual(low, "trait")) {
						return 3
					} else if ((depth == 1) && alEqual(low, "module")) {
						return 10
					} else {
						return 0
					}
				}()
				if (nk == 0) {
					return xarScanDeclCasesLoop(
						src,
						xarFastSkipSexpr(src, end, n, 1),
						n,
						func() any { if alTruthy(inmod) { return 1 }; return 0 }(),
						func() any { if alTruthy(inmod) { return 11 }; return 0 }(),
						inmod,
						nil,
						cases,
					)
				} else {
					return xarScanDeclCasesLoop(src, end, n, depth, nk, inmod, nil, cases)
				}
			} else if ((depth == 1) && (kind == 10)) {
				return xarScanDeclCasesLoop(src, end, n, depth, 11, true, nil, cases)
			} else if ((depth == dTop) && (kind == 2)) {
				return xarScanDeclCasesLoop(src, end, n, depth, 4, inmod, nil, xarDeclCasePut(src, p, end, cases))
			} else if ((depth == dTop) && (kind == 3)) {
				return xarScanDeclCasesLoop(
					src,
					xarFastSkipSexpr(src, end, n, 1),
					n,
					func() any { if alTruthy(inmod) { return 1 }; return 0 }(),
					func() any { if alTruthy(inmod) { return 11 }; return 0 }(),
					inmod,
					nil,
					xarDeclCasePut(src, p, end, cases),
				)
			} else if ((depth == dHdr) && (kind == 7)) {
				return xarScanDeclCasesLoop(src, end, n, depth, 9, inmod, nil, xarDeclCasePut(src, p, end, cases))
			} else if ((depth == dHdr) && (kind == 8)) {
				return xarScanDeclCasesLoop(
					src,
					xarFastSkipSexpr(src, end, n, 2),
					n,
					func() any { if alTruthy(inmod) { return 1 }; return 0 }(),
					func() any { if alTruthy(inmod) { return 11 }; return 0 }(),
					inmod,
					nil,
					xarDeclCasePut(src, p, end, cases),
				)
			} else if ((depth == dTop) && (kind == 4)) {
				return xarScanDeclCasesLoop(src, end, n, depth, 4, inmod, nil, xarDeclCasePut(src, p, end, cases))
			} else if ((depth == dHdr) && (kind == 5)) {
				return xarScanDeclCasesLoop(src, end, n, depth, 6, inmod, nil, xarDeclCasePut(src, p, end, cases))
			} else {
				return xarScanDeclCasesLoop(src, end, n, depth, kind, inmod, nil, cases)
			}
		}
	}
}

// Build a lowercased-to-original-case map for type and variant declarations from raw Alien source
// text.
func xarScanDeclCases(src any) any {
	if ((src == nil) || (!stringp(src))) {
		return map[any]any{}
	} else {
		n := alLen(src)
		return xarScanDeclCasesLoop(src, xarSkipShebang(src, n), n, 0, 0, nil, nil, map[any]any{})
	}
}

// Advance past leading `;` comment delimiters so extracted docblock text begins at the comment body.
func xarDocStripSemi(s any, i any, end any) any {
	if ((i < end) && (alAt(s, i) == 59)) {
		return xarDocStripSemi(s, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Trim trailing CR bytes from CRLF comment lines so scanned docblocks stay LF-normalized.
func xarDocStripCr(s any, i any, end any) any {
	if ((end > i) && (alAt(s, alWrap((end - 1))) == 13)) {
		return xarDocStripCr(s, i, alWrap((end - 1)))
	} else {
		return end
	}
}

// Detect decorative divider lines (`===`, `---`, `***`, etc.) so section rules never attach as docblocks.
func xarDocDividerLoop(s any, i any, n any, cnt any) any {
	if (i >= n) {
		return (cnt >= 3)
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 9)) {
			return xarDocDividerLoop(s, alWrap((i + 1)), n, cnt)
		} else if ((c == 61) || (c == 45) || (c == 95) || (c == 42) || (c == 126) || (c == 35)) {
			return xarDocDividerLoop(s, alWrap((i + 1)), n, alWrap((cnt + 1)))
		} else {
			return nil
		}
	}
}

// Strip comment delimiters and one optional space from a comment line, resetting pending lines on divider banners.
func xarDocAddCommentLine(src any, i any, end any, pending any) any {
	e := xarDocStripCr(src, i, end)
	s0 := xarDocStripSemi(src, i, e)
	s1 := func() any { if ((s0 < e) && (alAt(src, s0) == 32)) { return alWrap((s0 + 1)) }; return s0 }()
	line := alSub(src, s1, e)
	if alTruthy(xarDocDividerLoop(line, 0, alLen(line), 0)) {
		return nil
	} else {
		return alCons(line, pending)
	}
}

// Tail-recursively check whether a slice contains only spaces, tabs, or CR bytes for docblock trimming.
func xarDocBlankLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 9) || (c == 13)) {
			return xarDocBlankLoop(s, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Check whether a scanned docblock line is whitespace-only so outer blank lines can be stripped.
func xarDocBlankLineP(s any) any {
	return xarDocBlankLoop(s, 0, alLen(s))
}

// Drop leading blank lines from an accumulated docblock line list before finalizing it.
func xarDocTrimHead(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xarDocBlankLineP(alHead(xs))) {
		return xarDocTrimHead(alTail(xs))
	} else {
		return xs
	}
}

// Trim outer blank lines and restore top-to-bottom order for a collected docblock, returning nil if empty.
func xarDocFinalize(pending any) any {
	t1 := xarDocTrimHead(pending)
	if (t1 == nil) {
		return nil
	} else {
		return xarDocTrimHead(reverse(t1))
	}
}

// Finalize pending docblock lines and store them under a form's positional key when non-empty.
func xarDocPut(docmap any, key any, pending any) any {
	lines := xarDocFinalize(pending)
	if (lines == nil) {
		return docmap
	} else {
		return alPut(docmap, key, lines)
	}
}

// Advance past whitespace and comments at docblock-eligible depths, collecting contiguous comment lines and resetting on blank lines.
func xarDocSkipWs(src any, i any, n any, atBol any, pending any) (any, any) {
	if (i >= n) {
		return n, pending
	} else {
		cc := alAt(src, i)
		if ((cc == 32) || (cc == 9) || (cc == 13) || (cc == 11) || (cc == 12)) {
			return xarDocSkipWs(src, alWrap((i + 1)), n, atBol, pending)
		} else if (cc == 10) {
			return xarDocSkipWs(
				src,
				alWrap((i + 1)),
				n,
				true,
				func() any { if alTruthy(atBol) { return nil }; return pending }(),
			)
		} else if (cc == 59) {
			nl := bytesFindByte(src, alWrap((i + 1)), 10)
			end := func() any { if (nl < 0) { return n }; return nl }()
			nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
			npend := func() any { if alTruthy(atBol) { return xarDocAddCommentLine(src, i, end, pending) }; return pending }()
			return xarDocSkipWs(src, nxt, n, true, npend)
		} else {
			return i, pending
		}
	}
}

// Walk raw Alien source tracking paren depth and top-level `(module ...)` state to index contiguous docblocks
// under `t:<idx>` (top-level) and `m:<mod>:<subidx>` (module-level) positional keys.
func xarScanDocblocksLoop(src any, idx any, n any, depth any, modSt any, topIdx any, subIdx any, quoted any, atBol any, pending any, docmap any) any {
	collectP := ((!alTruthy(quoted)) && ((depth == 0) || ((depth == 1) && (modSt == 3))))
	p, pend := func() any { if alTruthy(collectP) { return xarDocSkipWs(src, idx, n, atBol, pending) }; return alValues(xarSkipWs(src, idx, n), nil) }()
	if (p >= n) {
		return docmap
	} else {
		cc := alAt(src, p)
		if ((cc == 39) || (cc == 96) || (cc == 44)) {
			step := func() any { if ((cc == 44) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
			nmod := func() any { if ((depth == 1) && ((modSt == 1) || (modSt == 2))) { return 0 }; return modSt }()
			nq := func() any { if ((depth == 0) || ((depth == 1) && (modSt == 3))) { return true }; return quoted }()
			return xarScanDocblocksLoop(
				src,
				alWrap((p + step)),
				n,
				depth,
				nmod,
				topIdx,
				subIdx,
				nq,
				nil,
				nil,
				docmap,
			)
		} else if (cc == 34) {
			nxt := xarCsSkipStr(src, alWrap((p + 1)), n)
			nmod := func() any { if ((depth == 1) && ((modSt == 1) || (modSt == 2))) { return 0 }; return modSt }()
			ntop := func() any { if (depth == 0) { return alWrap((topIdx + 1)) }; return topIdx }()
			nsub := func() any { if ((depth == 1) && (modSt == 3)) { return alWrap((subIdx + 1)) }; return subIdx }()
			return xarScanDocblocksLoop(src, nxt, n, depth, nmod, ntop, nsub, nil, nil, nil, docmap)
		} else if ((cc == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
			if (depth == 0) {
				return xarScanDocblocksLoop(
					src,
					xarFastSkipSexpr(src, alWrap((p + 2)), n, 1),
					n,
					0,
					0,
					alWrap((topIdx + 1)),
					0,
					nil,
					nil,
					nil,
					docmap,
				)
			} else if ((depth == 1) && (modSt == 3)) {
				return xarScanDocblocksLoop(
					src,
					xarFastSkipSexpr(src, alWrap((p + 2)), n, 1),
					n,
					1,
					3,
					topIdx,
					alWrap((subIdx + 1)),
					nil,
					nil,
					nil,
					docmap,
				)
			} else {
				nmod := func() any { if ((depth == 1) && ((modSt == 1) || (modSt == 2))) { return 0 }; return modSt }()
				return xarScanDocblocksLoop(
					src,
					alWrap((p + 2)),
					n,
					alWrap((depth + 1)),
					nmod,
					topIdx,
					subIdx,
					nil,
					nil,
					nil,
					docmap,
				)
			}
		} else if (cc == 40) {
			if (depth == 0) {
				if alTruthy(quoted) {
					return xarScanDocblocksLoop(
						src,
						xarFastSkipSexpr(src, alWrap((p + 1)), n, 1),
						n,
						0,
						0,
						alWrap((topIdx + 1)),
						0,
						nil,
						nil,
						nil,
						docmap,
					)
				} else {
					dm2 := xarDocPut(docmap, alCat("t:", alStr(topIdx)), pend)
					return xarScanDocblocksLoop(src, alWrap((p + 1)), n, 1, 1, topIdx, 0, nil, nil, nil, dm2)
				}
			} else if ((depth == 1) && (modSt == 3)) {
				dm2 := func() any { if alTruthy(quoted) { return docmap }; return xarDocPut(docmap, alCat("m:", alStr(topIdx), ":", alStr(subIdx)), pend) }()
				return xarScanDocblocksLoop(
					src,
					xarFastSkipSexpr(src, alWrap((p + 1)), n, 1),
					n,
					1,
					3,
					topIdx,
					alWrap((subIdx + 1)),
					nil,
					nil,
					nil,
					dm2,
				)
			} else {
				nmod := func() any { if ((depth == 1) && ((modSt == 1) || (modSt == 2))) { return 0 }; return modSt }()
				return xarScanDocblocksLoop(
					src,
					alWrap((p + 1)),
					n,
					alWrap((depth + 1)),
					nmod,
					topIdx,
					subIdx,
					nil,
					nil,
					nil,
					docmap,
				)
			}
		} else if (cc == 41) {
			if (depth <= 0) {
				return xarScanDocblocksLoop(src, alWrap((p + 1)), n, 0, 0, topIdx, 0, nil, nil, nil, docmap)
			} else if (depth == 1) {
				return xarScanDocblocksLoop(
					src,
					alWrap((p + 1)),
					n,
					0,
					0,
					alWrap((topIdx + 1)),
					0,
					nil,
					nil,
					nil,
					docmap,
				)
			} else if ((depth == 2) && (modSt == 3)) {
				return xarScanDocblocksLoop(
					src,
					alWrap((p + 1)),
					n,
					1,
					3,
					topIdx,
					alWrap((subIdx + 1)),
					nil,
					nil,
					nil,
					docmap,
				)
			} else {
				return xarScanDocblocksLoop(
					src,
					alWrap((p + 1)),
					n,
					alWrap((depth - 1)),
					modSt,
					topIdx,
					subIdx,
					nil,
					nil,
					nil,
					docmap,
				)
			}
		} else {
			end0 := xarAtomEnd(src, p, n, p)
			end := func() any { if (end0 <= p) { return alWrap((p + 1)) }; return end0 }()
			if (depth == 0) {
				return xarScanDocblocksLoop(src, end, n, 0, 0, alWrap((topIdx + 1)), 0, nil, nil, nil, docmap)
			} else if ((depth == 1) && (modSt == 1)) {
				tok := alSub(src, p, end)
				low := stringDowncase(tok)
				if (alEqual(low, "module") || alEqual(tok, "|module|")) {
					return xarScanDocblocksLoop(src, end, n, 1, 2, topIdx, 0, nil, nil, nil, docmap)
				} else {
					return xarScanDocblocksLoop(
						src,
						xarFastSkipSexpr(src, end, n, 1),
						n,
						0,
						0,
						alWrap((topIdx + 1)),
						0,
						nil,
						nil,
						nil,
						docmap,
					)
				}
			} else if ((depth == 1) && (modSt == 2)) {
				return xarScanDocblocksLoop(src, end, n, 1, 3, topIdx, 0, nil, nil, nil, docmap)
			} else if ((depth == 1) && (modSt == 3)) {
				return xarScanDocblocksLoop(src, end, n, 1, 3, topIdx, alWrap((subIdx + 1)), nil, nil, nil, docmap)
			} else {
				return xarScanDocblocksLoop(src, end, n, depth, modSt, topIdx, subIdx, nil, nil, nil, docmap)
			}
		}
	}
}

// Build a positional docblock map from raw Alien source text, returning an empty map for non-string or nil input.
func xarScanDocblocks(src any) any {
	if ((src == nil) || (!stringp(src))) {
		return map[any]any{}
	} else {
		n := alLen(src)
		return xarScanDocblocksLoop(src, xarSkipShebang(src, n), n, 0, 0, 0, 0, nil, true, nil, map[any]any{})
	}
}

// Compute the base PascalCase identifier for a type or variant, honoring original source casing when
// scanned.
func xarPascalBaseFor(raw any, cases any) any {
	low := stringDowncase(raw)
	orig := func() any {
		c := func() any { if (cases == nil) { return nil }; return alGet(cases, low) }()
		if (c == nil) {
			return raw
		} else {
			return c
		}
	}()
	return xarPascalLoop(orig, 0, alLen(orig), true, nil)
}

// Record declared generic value type parameters (excluding `!e` effect vars) and their Python TypeVar names in the symbol table.
func xarAddTparamsMap(tps any, stbl any) any {
	vtps, _ := xarPartitionTparams(tps)
	if (vtps == nil) {
		return stbl
	} else {
		tvars, _ := xarDisambigTparams(vtps, xarKwPy(), nil)
		old := alGet(stbl, "__all_tparams")
		m0 := func() any { if (old == nil) { return map[any]any{} }; return old }()
		m1 := xarTparamStrsToSet(vtps, m0)
		oldv := alGet(stbl, "__all_tvar_names")
		v0 := func() any { if (oldv == nil) { return map[any]any{} }; return oldv }()
		v1 := xarTparamStrsToSet(tvars, v0)
		return alPut(alPut(alPut(stbl, "__all_tparams", m1), "__all_tvar_names", v1), "__has_generics", true)
	}
}

// Register generated `<struct>-<field>` getters and `<struct>-with-<field>` updaters in an inline
// module's definition set.
func xarModAddStructDefNames(mdefs any, slow any, fnames any) any {
	if (fnames == nil) {
		return mdefs
	} else {
		fn := stringDowncase(alStr(alHead(fnames)))
		d1 := alPut(alPut(mdefs, alCat(slow, "-", fn), true), alCat(slow, "-with-", fn), true)
		return xarModAddStructDefNames(d1, slow, alTail(fnames))
	}
}

// Register ADT variant constructors, `-p` predicates, and `<variant>-<field>` accessors in an inline
// module's definition set.
func xarModAddDataVarDefs(mdefs any, variants any) any {
	if (!pairp(variants)) {
		return mdefs
	} else {
		v := alHead(variants)
		if symbolp(v) {
			vlow := stringDowncase(alStr(v))
			return xarModAddDataVarDefs(alPut(alPut(mdefs, vlow, true), alCat(vlow, "-p"), true), alTail(variants))
		} else if (pairp(v) && symbolp(alHead(v))) {
			vlow := stringDowncase(alStr(alHead(v)))
			fnames := xarFieldNamesLoop(alTail(v), nil)
			d0 := alPut(alPut(mdefs, vlow, true), alCat(vlow, "-p"), true)
			d1 := xarModAddVariantFieldDefs(d0, vlow, fnames)
			return xarModAddDataVarDefs(d1, alTail(variants))
		} else {
			return xarModAddDataVarDefs(mdefs, alTail(variants))
		}
	}
}

// Register `<variant>-<field>` accessor names for one ADT variant in an inline module's definition
// set.
func xarModAddVariantFieldDefs(mdefs any, vlow any, fnames any) any {
	if (fnames == nil) {
		return mdefs
	} else {
		fn := stringDowncase(alStr(alHead(fnames)))
		return xarModAddVariantFieldDefs(alPut(mdefs, alCat(vlow, "-", fn), true), vlow, alTail(fnames))
	}
}

// Record an inline module's `(export ...)` symbols (or `*`/`:all` wildcard export) in the symbol
// table.
func xarPrescanModExps(args any, stbl any, mlow any) any {
	if (args == nil) {
		return stbl
	} else {
		a := alHead(args)
		if symbolp(a) {
			low := stringDowncase(alStr(a))
			if alTruthy(xarStrEq2(low, "*", ":all")) {
				return xarPrescanModExps(alTail(args), alPut(stbl, alCat("__mod_exp_all_", mlow), true), mlow)
			} else {
				cur := alGet(stbl, alCat("__mod_exps_", mlow))
				m1 := alPut(func() any { if (cur == nil) { return map[any]any{} }; return cur }(), low, true)
				return xarPrescanModExps(alTail(args), alPut(stbl, alCat("__mod_exps_", mlow), m1), mlow)
			}
		} else {
			return xarPrescanModExps(alTail(args), stbl, mlow)
		}
	}
}

// Add a lowercased value/function name to an inline module's `__mod_defs_<mod>` registry when inside
// a module.
func xarModPutDef(stbl any, modPfx any, symLow any) any {
	if (modPfx == nil) {
		return stbl
	} else {
		cur := alGet(stbl, alCat("__mod_defs_", modPfx))
		return alPut(stbl, alCat("__mod_defs_", modPfx), alPut(func() any { if (cur == nil) { return map[any]any{} }; return cur }(), symLow, true))
	}
}

// Collect raw variant names of a `(data ...)` declaration in source order so renderers can emit
// tag/class runtime dispatch checks across multi-impl trait forwarders.
func xarDataVarRaws(vs any, acc any) any {
	if (!pairp(vs)) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		return xarDataVarRaws(
			alTail(vs),
			func() any {
				if symbolp(v) {
					return alCons(alStr(v), acc)
				} else if (pairp(v) && symbolp(alHead(v))) {
					return alCons(alStr(alHead(v)), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Register every variant of a `data` ADT in the symbol table with its fields, owning ADT, recursion
// flags, and PascalCase base.
func xarPrescanDataVariants(tlow any, variants any, stbl any, cases any, modPfx any) any {
	if (!pairp(variants)) {
		return stbl
	} else {
		v := alHead(variants)
		if symbolp(v) {
			vraw := alStr(v)
			vlow := stringDowncase(vraw)
			pbase := xarPascalBaseFor(vraw, cases)
			key := func() any { if (modPfx == nil) { return vlow }; return alCat(modPfx, "/", vlow) }()
			st00 := alPut(alPut(alPut(alPut(stbl, key, nil), alCat("__adt_", key), tlow), alCat("__adt_self_", key), nil), alCat("__pascal_", key), pbase)
			st0 := alPut(st00, alCat(func() any { if (modPfx == nil) { return "__top_type_" }; return "__mod_type_" }(), key), true)
			return xarPrescanDataVariants(tlow, alTail(variants), st0, cases, modPfx)
		} else if (pairp(v) && symbolp(alHead(v))) {
			vraw := alStr(alHead(v))
			vlow := stringDowncase(vraw)
			pbase := xarPascalBaseFor(vraw, cases)
			fnames := xarFieldNamesLoop(alTail(v), nil)
			tkey := func() any { if (modPfx == nil) { return tlow }; return alCat(modPfx, "/", tlow) }()
			ttps := alGet(stbl, alCat("__type_tparams_", tkey))
			ttpset := func() any { if (ttps == nil) { return nil }; return xarTparamStrsToSet(ttps, map[any]any{}) }()
			ftys := xarFieldTysLoop(alTail(v), ttpset, nil)
			sflags := xarDataSelfFlags(alTail(v), tlow, nil)
			key := func() any { if (modPfx == nil) { return vlow }; return alCat(modPfx, "/", vlow) }()
			st00 := alPut(alPut(alPut(alPut(alPut(stbl, key, fnames), alCat("__ftys_", key), ftys), alCat("__adt_", key), tlow), alCat("__adt_self_", key), sflags), alCat("__pascal_", key), pbase)
			st0 := alPut(st00, alCat(func() any { if (modPfx == nil) { return "__top_type_" }; return "__mod_type_" }(), key), true)
			return xarPrescanDataVariants(tlow, alTail(variants), st0, cases, modPfx)
		} else {
			return xarPrescanDataVariants(tlow, alTail(variants), stbl, cases, modPfx)
		}
	}
}

// Extract the `(impl ...)` form from a prescanned impl record vector `#(form impl-mod aliases unqual)`.
func xarImplRecForm(r any) any {
	if vecp(r) {
		return alAt(r, 0)
	} else {
		return r
	}
}

// Extract the enclosing inline module name (or `nil`) from a prescanned impl record.
func xarImplRecMod(r any) any {
	if vecp(r) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Extract the import-alias map from a prescanned impl record.
func xarImplRecAl(r any) any {
	if vecp(r) {
		return alAt(r, 2)
	} else {
		return map[any]any{}
	}
}

// Extract the unqualified-import map from a prescanned impl record.
func xarImplRecUq(r any) any {
	if vecp(r) {
		return alAt(r, 3)
	} else {
		return map[any]any{}
	}
}

// Rebuild a scope env matching the module and import scope where impl record `r` was written.
func xarImplRecEnv(r any, env any) any {
	return []any{
		map[any]any{},
		map[any]any{},
		xarEnvKw(env),
		xarImplRecMod(r),
		xarImplRecAl(r),
		xarImplRecUq(r),
	}
}

// Extract alias (`__al_*`) or unqualified-import (`__uq_*`) submaps from a prescan `mod-ctx` map.
func xarCtxExtractPfxLoop(ks any, modCtx any, pfx string, plen int64, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xarCtxExtractPfxLoop(
			alTail(ks),
			modCtx,
			pfx,
			plen,
			func() any { if ((alLen(k) > plen) && alEqual(alSub(k, 0, plen), pfx)) { return alPut(acc, alSub(k, plen, alLen(k)), alGet(modCtx, k)) }; return acc }(),
		)
	}
}

// Extract the alias map (`alias -> mod`) from a prescan `mod-ctx`.
func xarCtxAliases(modCtx any) any {
	if (modCtx == nil) {
		return map[any]any{}
	} else {
		return xarCtxExtractPfxLoop(mapKeys(modCtx), modCtx, "__al_", 5, map[any]any{})
	}
}

// Extract the unqualified-import map (`sym -> mod`) from a prescan `mod-ctx`.
func xarCtxUnqual(modCtx any) any {
	if (modCtx == nil) {
		return map[any]any{}
	} else {
		return xarCtxExtractPfxLoop(mapKeys(modCtx), modCtx, "__uq_", 5, map[any]any{})
	}
}

// Resolve a surface trait name (`Ord`, `m/Ord`, `o/Ord`, or a bare slash-containing trait `|S/a|`) to its canonical key.
func xarResolveTraitKeyRaw(traw string, curmod any, aliases any, unqual any, stbl any) string {
	low := stringDowncase(traw)
	uqM := func() any { if (unqual == nil) { return nil }; return alGet(unqual, low) }()
	if ((!(curmod == nil)) && (!(stbl == nil)) && alHas(stbl, alCat("__trait_", curmod, "/", low))) {
		return alCat(curmod, "/", low)
	} else if ((!(uqM == nil)) && (!(stbl == nil)) && alHas(stbl, alCat("__trait_", uqM, "/", low))) {
		return alCat(uqM, "/", low)
	} else if ((!(stbl == nil)) && alHas(stbl, alCat("__trait_", low))) {
		return low
	} else {
		n := alLen(traw)
		fsl := bytesFindByte(traw, 0, 47)
		sl := xarLastSlashLoop(traw, 0, n, -1)
		if ((fsl > 0) &&
			(alWrap((fsl + 1)) < n) &&
			(!(stbl == nil)) &&
			alTruthy(func() any {
				pfx0 := stringDowncase(alSub(traw, 0, fsl))
				mem0 := stringDowncase(alSub(traw, alWrap((fsl + 1)), n))
				tm0 := func() any { if (aliases == nil) { return pfx0 }; return alMapGetOr(aliases, pfx0, pfx0) }()
				return alHas(stbl, alCat("__trait_", tm0, "/", mem0))
			}())) {
			pfx0 := stringDowncase(alSub(traw, 0, fsl))
			mem0 := stringDowncase(alSub(traw, alWrap((fsl + 1)), n))
			tm0 := func() any { if (aliases == nil) { return pfx0 }; return alMapGetOr(aliases, pfx0, pfx0) }()
			return alCat(tm0, "/", mem0)
		} else if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(traw, 0, sl))
			mem := stringDowncase(alSub(traw, alWrap((sl + 1)), n))
			tm := func() any { if (aliases == nil) { return pfx }; return alMapGetOr(aliases, pfx, pfx) }()
			return alCat(tm, "/", mem)
		} else if ((!(uqM == nil)) && (!(stbl == nil)) && alTruthy(xarInlineModP(uqM, stbl))) {
			return alCat(uqM, "/", low)
		} else {
			return low
		}
	}
}

// Resolve a surface trait name in a rendering scope `env` to its canonical trait key.
func xarResolveTraitKeyEnv(traw string, env any, stbl any) string {
	if (env == nil) {
		return xarResolveTraitKeyRaw(traw, nil, nil, nil, stbl)
	} else {
		return xarResolveTraitKeyRaw(traw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env), stbl)
	}
}

// Resolve a surface trait name in a prescan `mod-ctx` to its canonical trait key.
func xarResolveTraitKeyCtx(traw string, modCtx any, stbl any) string {
	if (modCtx == nil) {
		return xarResolveTraitKeyRaw(traw, nil, nil, nil, stbl)
	} else {
		low := stringDowncase(traw)
		cm := alGet(modCtx, "__curmod")
		uqM := alGet(modCtx, alCat("__uq_", low))
		if ((!(cm == nil)) && (!(stbl == nil)) && alHas(stbl, alCat("__trait_", cm, "/", low))) {
			return alCat(cm, "/", low)
		} else if ((!(uqM == nil)) && (!(stbl == nil)) && alHas(stbl, alCat("__trait_", uqM, "/", low))) {
			return alCat(uqM, "/", low)
		} else if ((!(stbl == nil)) && alHas(stbl, alCat("__trait_", low))) {
			return low
		} else {
			n := alLen(traw)
			fsl := bytesFindByte(traw, 0, 47)
			sl := xarLastSlashLoop(traw, 0, n, -1)
			if ((fsl > 0) &&
				(alWrap((fsl + 1)) < n) &&
				(!(stbl == nil)) &&
				alTruthy(func() any {
					pfx0 := stringDowncase(alSub(traw, 0, fsl))
					mem0 := stringDowncase(alSub(traw, alWrap((fsl + 1)), n))
					tm0 := alMapGetOr(modCtx, alCat("__al_", pfx0), pfx0)
					return alHas(stbl, alCat("__trait_", tm0, "/", mem0))
				}())) {
				pfx0 := stringDowncase(alSub(traw, 0, fsl))
				mem0 := stringDowncase(alSub(traw, alWrap((fsl + 1)), n))
				tm0 := alMapGetOr(modCtx, alCat("__al_", pfx0), pfx0)
				return alCat(tm0, "/", mem0)
			} else if ((sl > 0) && (alWrap((sl + 1)) < n)) {
				pfx := stringDowncase(alSub(traw, 0, sl))
				mem := stringDowncase(alSub(traw, alWrap((sl + 1)), n))
				tm := alMapGetOr(modCtx, alCat("__al_", pfx), pfx)
				return alCat(tm, "/", mem)
			} else if ((!(uqM == nil)) && (!(stbl == nil)) && alTruthy(xarInlineModP(uqM, stbl))) {
				return alCat(uqM, "/", low)
			} else {
				return low
			}
		}
	}
}

// Resolve a surface method call head (`cmp`, `m/cmp`, `o/cmp`, or a bare slash method) to `(values canonical-trait-key bare-method-low)`.
func xarMethodTraitIn(raw string, env any, stbl any) (any, any) {
	if (stbl == nil) {
		return nil, stringDowncase(raw)
	} else {
		low := stringDowncase(raw)
		cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
		uq := func() any { if (env == nil) { return nil }; return xarEnvUnqual(env) }()
		tmUq := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
		hitCm := func() any { if (cm == nil) { return nil }; return alGet(stbl, alCat("__trait_of_", cm, "/", low)) }()
		hitUq := func() any { if (tmUq == nil) { return nil }; return alGet(stbl, alCat("__trait_of_", tmUq, "/", low)) }()
		hitTop := alGet(stbl, alCat("__trait_of_", low))
		if (!(hitCm == nil)) {
			return hitCm, low
		} else if (!(hitUq == nil)) {
			return hitUq, low
		} else if (!(hitTop == nil)) {
			return hitTop, low
		} else {
			n := alLen(raw)
			fsl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return bytesFindByte(raw, 0, 47) }()
			sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
			al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
			if ((fsl > 0) &&
				(alWrap((fsl + 1)) < n) &&
				alTruthy(func() any {
					pfx0 := stringDowncase(alSub(raw, 0, fsl))
					mem0 := stringDowncase(alSub(raw, alWrap((fsl + 1)), n))
					tm0 := func() any { if (al == nil) { return pfx0 }; return alMapGetOr(al, pfx0, pfx0) }()
					return (!(alGet(stbl, alCat("__trait_of_", tm0, "/", mem0)) == nil))
				}())) {
				pfx0 := stringDowncase(alSub(raw, 0, fsl))
				mem0 := stringDowncase(alSub(raw, alWrap((fsl + 1)), n))
				tm0 := func() any { if (al == nil) { return pfx0 }; return alMapGetOr(al, pfx0, pfx0) }()
				return alGet(stbl, alCat("__trait_of_", tm0, "/", mem0)), mem0
			} else if ((sl > 0) && (alWrap((sl + 1)) < n)) {
				pfx := stringDowncase(alSub(raw, 0, sl))
				mem := stringDowncase(alSub(raw, alWrap((sl + 1)), n))
				tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
				return alGet(stbl, alCat("__trait_of_", tm, "/", mem)), mem
			} else {
				return nil, low
			}
		}
	}
}

// Record each trait method's owning canonical trait key, module def entry, and lowercased name list.
func xarPrescanTraitMethods(tkey string, modPfx any, ms any, stbl any, macc any) any {
	if (ms == nil) {
		return alPut(stbl, alCat("__trait_methods_", tkey), reverse(macc))
	} else {
		mlow := stringDowncase(alStr(alHead(alHead(ms))))
		mkey := func() any { if (modPfx == nil) { return mlow }; return alCat(modPfx, "/", mlow) }()
		k := alCat("__trait_of_", mkey)
		s1 := func() any { if alHas(stbl, k) { return stbl }; return alPut(stbl, k, tkey) }()
		s2 := xarModPutDef(s1, modPfx, mlow)
		return xarPrescanTraitMethods(tkey, modPfx, alTail(ms), s2, alCons(mlow, macc))
	}
}

// Register a Wave-T9C `trait` declaration under its canonical key (`ord` or `m/ord`), its PascalCase
// base, its method index, and its enclosing module's definition table.
func xarPrescanTrait(f any, stbl any, cases any, modPfx any) any {
	traw, _ := xarTraitHdr(f)
	tlow := stringDowncase(traw)
	tkey := func() any { if (modPfx == nil) { return tlow }; return alCat(modPfx, "/", tlow) }()
	s0 := alPut(alPut(alPut(alPut(alPut(alPut(xarModPutDef(stbl, modPfx, tlow), alCat("__trait_", tkey), f), alCat("__trait_pascal_", tkey), xarPascalBaseFor(traw, cases)), alCat("__trait_mod_", tkey), func() any { if (modPfx == nil) { return "" }; return modPfx }()), alCat("__trait_base_", tkey), tlow), "__has_traits", true), "__has_trait_decl", true)
	syn := xarTraitSynthNames(f)
	s1 := func() any { if (syn == nil) { return s0 }; return alPut(s0, "__synth_defs", xarRevSetAdd(syn, alMapGetOr(s0, "__synth_defs", map[any]any{}))) }()
	return xarPrescanTraitMethods(
		tkey,
		modPfx,
		xarTraitMethods(f),
		xarT15RegisterProjections(f, tkey, s1),
		nil,
	)
}

// Add every string of a list to a set map, the shape `__synth_defs` keeps its names in.
// local
func xarRevSetAdd(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xarRevSetAdd(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Add a list of lowercased method names into an inline module's export map `exps`.
func xarPutExpList(ms any, exps any) any {
	if (ms == nil) {
		return exps
	} else {
		return xarPutExpList(alTail(ms), alPut(exps, alHead(ms), true))
	}
}

// Extend `__mod_exps_<mpfx>` with the methods of every exported trait declared in `mpfx`, matching
// the compiler rule that `(export Ord)` exports `Ord`'s methods with it.
func xarPrescanExpandTraitExpsLoop(ks any, mpfx string, stbl any, exps any) any {
	if (ks == nil) {
		return exps
	} else {
		ms := alGet(stbl, alCat("__trait_methods_", mpfx, "/", alHead(ks)))
		return xarPrescanExpandTraitExpsLoop(
			alTail(ks),
			mpfx,
			stbl,
			func() any { if (ms == nil) { return exps }; return xarPutExpList(ms, exps) }(),
		)
	}
}

// Apply trait-method export expansion to `__mod_exps_<mpfx>` after a module body finishes Pass 1.
func xarPrescanExpandTraitExps(stbl any, mpfx string) any {
	exps := alGet(stbl, alCat("__mod_exps_", mpfx))
	if (exps == nil) {
		return stbl
	} else {
		return alPut(stbl, alCat("__mod_exps_", mpfx), xarPrescanExpandTraitExpsLoop(mapKeys(exps), mpfx, stbl, exps))
	}
}

// Register the per-impl function names an impl expands into, so module-scope resolution and name
// mangling treat them exactly like hand-written top-level definitions.
func xarPrescanImplNames(ds any, stbl any, modPfx any) any {
	if (ds == nil) {
		return stbl
	} else {
		_, fraw, _ := xarSplitFnHdr(alHead(alTail(alHead(ds))))
		return xarPrescanImplNames(alTail(ds), xarModPutDef(stbl, modPfx, stringDowncase(fraw)), modPfx)
	}
}

// Append one `impl` record (carrying its source module and import context) to its canonical trait's
// implementation list, mark the synthesized default stubs it inherits, and register its expanded
// member names in `mod-pfx`.
func xarPrescanImplCtx(f any, stbl any, modCtx any, modPfx any) any {
	traw, ty := xarImplHdr(f)
	tkey := xarResolveTraitKeyCtx(traw, modCtx, stbl)
	k := alCat("__impls_", tkey)
	prev := alMapGetOr(stbl, k, nil)
	rec := []any{f, modPfx, xarCtxAliases(modCtx), xarCtxUnqual(modCtx)}
	s0 := alPut(alPut(stbl, k, xarAppendFast(prev, []any{rec})), "__has_traits", true)
	s1 := xarMarkStubDefs(xarImplDefaultStubLows(f), xarImplBaseRawIn(tkey, modPfx, ty), s0)
	return xarPrescanImplNames(xarImplRenamedMembersIn(f, tkey, modPfx), s1, modPfx)
}

// Record the expanded names of an impl's synthesized default stubs (`ord-i64-le`) under
// `__stub_def_<name>`, so annotations can leave them out.
// local
func xarMarkStubDefs(lows any, base string, stbl any) any {
	if (lows == nil) {
		return stbl
	} else {
		return xarMarkStubDefs(
			alTail(lows),
			base,
			alPut(stbl, alCat("__stub_def_", base, "-", alHead(lows)), true),
		)
	}
}

// Trait declaration form registered under a canonical trait key (`"ord"` or `"m/ord"`), or `nil`.
func xarTraitFormOf(tkey any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		return alGet(stbl, alCat("__trait_", tkey))
	}
}

// Impl records `#(form impl-mod aliases unqual)` registered for a canonical trait key, in source order.
func xarTraitImplRecs(tkey any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		return alMapGetOr(stbl, alCat("__impls_", tkey), nil)
	}
}

// Impl AST forms registered for a canonical trait key, in source order.
func xarTraitImpls(tkey any, stbl any) any {
	return xarMapList(
		xarTraitImplRecs(tkey, stbl),
		func(r any) any {
			return xarImplRecForm(r)
		},
	)
}

// True when `(f, impl-mod)` is the last registered impl record in `recs`.
func xarImplIsLastRecP(f any, implMod any, recs any) bool {
	if (recs == nil) {
		return true
	} else if (alTail(recs) == nil) {
		return (alEqual(f, xarImplRecForm(alHead(recs))) && alEqual(implMod, xarImplRecMod(alHead(recs))))
	} else {
		return xarImplIsLastRecP(f, implMod, alTail(recs))
	}
}

// Accept a `struct`/`type`/`data` header that is a bare name symbol or a `(Name tparam ...)` list.
// local
func xarCoreMTypeHdrP(hdr any) bool {
	return (symbolp(hdr) || (pairp(hdr) && symbolp(alHead(hdr))))
}

// True when `(f, impl-mod)` is the last impl record in `recs` that belongs to module `want-mod`.
func xarImplIsLastInModP(f any, implMod any, wantMod any, recs any) bool {
	inMod := xarFilter(
		recs,
		func(r any) any {
			return alEqual(xarImplRecMod(r), wantMod)
		},
	)
	return ((!(inMod == nil)) && alTruthy(xarImplIsLastRecP(f, implMod, inMod)))
}

// True when `recs` contains at least one impl record written inside `want-mod`.
func xarTraitHasImplInModP(wantMod any, recs any) bool {
	return (!(xarFilter(
		recs,
		func(r any) any {
			return alEqual(xarImplRecMod(r), wantMod)
		},
	) == nil))
}

// Lowercased canonical trait key declaring a method key (`"cmp"` or `"m/cmp"`), or `nil`.
func xarMethodTrait(mkey any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		return alGet(stbl, alCat("__trait_of_", mkey))
	}
}

// Enclosing inline module of canonical trait key `tkey` (nil for top-level traits, even when the trait name contains `/`).
func xarTraitKeyMod(tkey string, stbl any) any {
	if ((!(stbl == nil)) && alHas(stbl, alCat("__trait_mod_", tkey))) {
		m := alGet(stbl, alCat("__trait_mod_", tkey))
		if alEqual(m, "") {
			return nil
		} else {
			return m
		}
	} else {
		return xarKeyMod(tkey)
	}
}

// Unqualified base name of canonical trait key `tkey`, preserving literal `/` inside a declared trait name.
func xarTraitKeyBase(tkey string, stbl any) string {
	if ((!(stbl == nil)) && alHas(stbl, alCat("__trait_base_", tkey))) {
		return alNarrow[string](alGet(stbl, alCat("__trait_base_", tkey)))
	} else {
		return xarKeyBase(tkey)
	}
}

// True when a trait `tkey` may own the monomorphic forwarder of method `mlow` in its declaring module:
// that module must not define `mlow` as an ordinary function, and no earlier trait in that module
// may declare the same method.
func xarTraitOwnsMethodP(tkey string, mlow string, stbl any) bool {
	tmod := xarTraitKeyMod(tkey, stbl)
	mkey := func() any { if (tmod == nil) { return mlow }; return alCat(tmod, "/", mlow) }()
	return ((!(alHas(stbl, alCat("__def_name_", mkey)))) &&
		alTruthy(func() any {
			owner := xarMethodTrait(mkey, stbl)
			return ((owner == nil) || alEqual(owner, tkey))
		}()))
}

// Rendered trait name for a target identifier namespace, honoring module qualification in Py/JS
// (`M__Ord`), TS (`Ord` / `m.Ord`), and Rust (`Ord` / `crate::m::Ord` / `crate::Ord`).
func xarTraitPascalIn(traw string, env any, stbl any, kw any, lang string) string {
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tmod := xarTraitKeyMod(tkey, stbl)
	tbase := xarTraitKeyBase(tkey, stbl)
	hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__trait_pascal_", tkey)) }()
	pbase := xarFixIdentHead(
		func() any { if (hit == nil) { return xarPascalLoop(tbase, 0, alLen(tbase), true, nil) }; return hit }(),
		kw,
	)
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	if ((tmod == nil) && alEqual(lang, "rust") && (!(cm == nil))) {
		return alCat("crate::", pbase)
	} else if (tmod == nil) {
		return pbase
	} else if alTruthy(xarStrEq2(lang, "py", "js")) {
		return xarFixIdentHead(alCat(xarModPascalPfx(tmod, kw), "__", pbase), kw)
	} else if alEqual(lang, "ts") {
		if alEqual(cm, tmod) {
			return pbase
		} else {
			return alCat(xarFmtModPath(tmod, "ts", kw), ".", pbase)
		}
	} else if alEqual(lang, "rust") {
		if alEqual(cm, tmod) {
			return pbase
		} else {
			return alCat("crate::", xarFmtModPath(tmod, "rust", kw), "::", pbase)
		}
	} else {
		return pbase
	}
}

// Rendered trait name without module scope (falls back to raw spelling for external traits).
func xarTraitPascal(traw any, stbl any, kw any) string {
	tlow := stringDowncase(traw)
	hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__trait_pascal_", tlow)) }()
	return xarFixIdentHead(
		func() any { if (hit == nil) { return xarPascalLoop(traw, 0, alLen(traw), true, nil) }; return hit }(),
		kw,
	)
}

// First pre-scan pass registering inline modules, exports, defs, `struct`/`data` headers, type
// parameters, and ADT variants.
func xarPrescanTypeHdrsLoop(forms any, stbl any, cases any, modPfx any) any {
	if (!pairp(forms)) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarPrescanTypeHdrsLoop(rem, stbl, cases, modPfx)
		} else {
			hn := alStr(alHead(f))
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				mpfx := stringDowncase(alStr(alHead(alTail(f))))
				mroot := alHead(xarSplitDotLoop(mpfx, 0, alLen(mpfx), 0, nil))
				s0 := alPut(alPut(stbl, alCat("__inline_mod_", mpfx), true), alCat("__inline_mod_root_", mroot), true)
				s1 := xarPrescanTypeHdrsLoop(alTail(alTail(f)), s0, cases, mpfx)
				s2 := xarPrescanExpandTraitExps(s1, mpfx)
				return xarPrescanTypeHdrsLoop(rem, s2, cases, modPfx)
			} else if (alEqual(hn, "export") && (!(modPfx == nil))) {
				return xarPrescanTypeHdrsLoop(rem, xarPrescanModExps(alTail(f), stbl, modPfx), cases, modPfx)
			} else if alTruthy(xarTraitFormP(f)) {
				return xarPrescanTypeHdrsLoop(rem, xarPrescanTrait(f, stbl, cases, modPfx), cases, modPfx)
			} else if alTruthy(xarImplFormP(f)) {
				return xarPrescanTypeHdrsLoop(rem, alPut(stbl, "__has_traits", true), cases, modPfx)
			} else if ((alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "def") ||
					alEqual(hn, "def-")) &&
				pairp(alTail(f)) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				low := stringDowncase(fraw)
				dkey := func() any { if (modPfx == nil) { return low }; return alCat(modPfx, "/", low) }()
				return xarPrescanTypeHdrsLoop(
					rem,
					alPut(xarModPutDef(stbl, modPfx, low), alCat("__def_name_", dkey), true),
					cases,
					modPfx,
				)
			} else if (alEqual(hn, "type") &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xarCoreMTypeHdrP(alHead(alTail(f))))) {
				_, traw, tps := xarSplitTypeHdr(alHead(alTail(f)))
				tlow := stringDowncase(traw)
				tpbase := xarPascalBaseFor(traw, cases)
				key := func() any { if (modPfx == nil) { return tlow }; return alCat(modPfx, "/", tlow) }()
				st00 := alPut(alPut(alPut(stbl, alCat("__type_", key), true), alCat("__pascal_", key), tpbase), "__has_type_alias", true)
				st0a := alPut(st00, alCat(func() any { if (modPfx == nil) { return "__top_type_" }; return "__mod_type_" }(), key), true)
				st0 := func() any { if (tps == nil) { return alPut(st0a, alCat("__type_target_", key), alHead(alTail(alTail(f)))) }; return st0a }()
				st1 := func() any { if (tps == nil) { return st0 }; return alPut(st0, alCat("__type_tparams_", key), tps) }()
				st2 := xarModPutDef(st1, modPfx, tlow)
				return xarPrescanTypeHdrsLoop(rem, st2, cases, modPfx)
			} else if alTruthy(xarT21aNewtypeFormP(f)) {
				return xarPrescanTypeHdrsLoop(rem, xarT21aPrescanNewtype(f, stbl, cases, modPfx), cases, modPfx)
			} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
				pairp(alTail(f)) &&
				alTruthy(xarCoreMTypeHdrP(alHead(alTail(f))))) {
				_, sname, tps := xarSplitTypeHdr(alHead(alTail(f)))
				slow := stringDowncase(sname)
				pbase := xarPascalBaseFor(sname, cases)
				key := func() any { if (modPfx == nil) { return slow }; return alCat(modPfx, "/", slow) }()
				st00 := alPut(alPut(alPut(stbl, alCat("__type_", key), true), alCat("__is_struct_", key), true), alCat("__pascal_", key), pbase)
				st0 := alPut(st00, alCat(func() any { if (modPfx == nil) { return "__top_type_" }; return "__mod_type_" }(), key), true)
				st1 := func() any { if (tps == nil) { return st0 }; return xarAddTparamsMap(tps, alPut(st0, alCat("__type_tparams_", key), tps)) }()
				st2 := xarModPutDef(
					xarModPutDef(xarModPutDef(st1, modPfx, slow), modPfx, alCat("make-", slow)),
					modPfx,
					alCat(slow, "-p"),
				)
				return xarPrescanTypeHdrsLoop(rem, st2, cases, modPfx)
			} else if (alEqual(hn, "data") && pairp(alTail(f)) && alTruthy(xarCoreMTypeHdrP(alHead(alTail(f))))) {
				_, traw, tps := xarSplitTypeHdr(alHead(alTail(f)))
				tlow := stringDowncase(traw)
				tpbase := xarPascalBaseFor(traw, cases)
				dtag := xarDataPickDtag(alTail(alTail(f)))
				vraws := xarDataVarRaws(alTail(alTail(f)), nil)
				key := func() any { if (modPfx == nil) { return tlow }; return alCat(modPfx, "/", tlow) }()
				st00 := alPut(alPut(alPut(alPut(stbl, alCat("__type_", key), true), alCat("__adt_dtag_", key), dtag), alCat("__adt_vraws_", key), vraws), alCat("__pascal_", key), tpbase)
				st0 := alPut(st00, alCat(func() any { if (modPfx == nil) { return "__top_type_" }; return "__mod_type_" }(), key), true)
				st1 := func() any { if (tps == nil) { return st0 }; return xarAddTparamsMap(tps, alPut(st0, alCat("__type_tparams_", key), tps)) }()
				st2 := xarModPutDef(xarModPutDef(st1, modPfx, tlow), modPfx, alCat(tlow, "-p"))
				md0 := func() any { if (modPfx == nil) { return map[any]any{} }; return alMapGetOr(st2, alCat("__mod_defs_", modPfx), map[any]any{}) }()
				md1 := xarModAddDataVarDefs(md0, alTail(alTail(f)))
				st3 := func() any { if (modPfx == nil) { return st2 }; return alPut(st2, alCat("__mod_defs_", modPfx), md1) }()
				st4 := xarPrescanDataVariants(tlow, alTail(alTail(f)), st3, cases, modPfx)
				return xarPrescanTypeHdrsLoop(rem, alPut(st4, "__has_adt", true), cases, modPfx)
			} else {
				return xarPrescanTypeHdrsLoop(rem, stbl, cases, modPfx)
			}
		}
	}
}

// Create a module-resolution context map seeded with the current inline module name (if any).
func xarModCtxEmpty(curmod any) any {
	if (curmod == nil) {
		return map[any]any{}
	} else {
		return alPut(map[any]any{}, "__curmod", curmod)
	}
}

// Bind explicitly listed `:only` imported symbols to their source module in a pre-scan module
// context.
func xarModCtxAddOnly(ctx any, tm any, xs any) any {
	if (xs == nil) {
		return ctx
	} else if pairp(xs) {
		return xarModCtxAddOnly(
			alPut(ctx, alCat("__uq_", stringDowncase(alStr(alHead(xs)))), tm),
			tm,
			alTail(xs),
		)
	} else {
		return ctx
	}
}

// Bind all exported or defined symbols of an imported inline module into a pre-scan module context.
func xarModCtxAddAllMod(ctx any, tm any, mdefs any) any {
	if (mdefs == nil) {
		return ctx
	} else {
		return xarModCtxAddOnlyKeys(ctx, tm, mapKeys(mdefs))
	}
}

// Tail-recursively register a list of lowercased member keys as unqualified imports from a target
// module.
func xarModCtxAddOnlyKeys(ctx any, tm any, ks any) any {
	if (ks == nil) {
		return ctx
	} else {
		return xarModCtxAddOnlyKeys(alPut(ctx, alCat("__uq_", alHead(ks)), tm), tm, alTail(ks))
	}
}

// Update a pre-scan module context with an `(import ...)` form's alias (`:as`), `:only` filter, or
// whole-module exports.
func xarModCtxApplyImport(ctx any, f any, stbl any) any {
	if (!(pairp(alTail(f)) && symbolp(alHead(alTail(f))))) {
		return ctx
	} else {
		tm := stringDowncase(alStr(alHead(alTail(f))))
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
		apfx := func() any { if alTruthy(hasAl) { return stringDowncase(alStr(alias)) }; return tm }()
		c1 := alPut(ctx, alCat("__al_", apfx), tm)
		if alTruthy(hasAl) {
			return c1
		} else if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
			return xarModCtxAddOnly(c1, tm, onlys)
		} else {
			exps := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exps_", tm)) }()
			if (!(exps == nil)) {
				return xarModCtxAddAllMod(c1, tm, exps)
			} else {
				return xarModCtxAddAllMod(
					c1,
					tm,
					func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_defs_", tm)) }(),
				)
			}
		}
	}
}

// Second pre-scan pass resolving `struct` field lists (now that all type headers are known) and
// registering struct accessors.
func xarPrescanTypeFieldsLoop(forms any, stbl any, modCtx any, modPfx any) any {
	if (!pairp(forms)) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarPrescanTypeFieldsLoop(rem, stbl, modCtx, modPfx)
		} else {
			hn := alStr(alHead(f))
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				mpfx := stringDowncase(alStr(alHead(alTail(f))))
				s1 := xarPrescanTypeFieldsLoop(alTail(alTail(f)), stbl, xarModCtxEmpty(mpfx), mpfx)
				return xarPrescanTypeFieldsLoop(rem, s1, modCtx, modPfx)
			} else if alEqual(hn, "import") {
				return xarPrescanTypeFieldsLoop(rem, stbl, xarModCtxApplyImport(modCtx, f, stbl), modPfx)
			} else if alTruthy(xarImplFormP(f)) {
				return xarPrescanTypeFieldsLoop(rem, xarPrescanImplCtx(f, stbl, modCtx, modPfx), modCtx, modPfx)
			} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
				pairp(alTail(f)) &&
				alTruthy(xarCoreMTypeHdrP(alHead(alTail(f))))) {
				_, sname, tps := xarSplitTypeHdr(alHead(alTail(f)))
				slow := stringDowncase(sname)
				tpset := xarTparamStrsToSet(xarValueTparams(tps), map[any]any{})
				stblTp := xarStblWithHdrParams(stbl, tpset, tps)
				fields := xarStructFieldsCtx(f, stblTp, tpset, modCtx)
				fnames := xarFieldNamesLoop(fields, nil)
				ftys := xarFieldTysLoop(fields, tpset, nil)
				st0 := func() any {
					if (modPfx == nil) {
						return alPut(alPut(alPut(stbl, sname, fnames), slow, fnames), alCat("__ftys_", slow), ftys)
					} else {
						qlow := alCat(modPfx, "/", slow)
						md0 := alMapGetOr(stbl, alCat("__mod_defs_", modPfx), map[any]any{})
						return alPut(alPut(alPut(alPut(stbl, alCat(modPfx, "/", sname), fnames), qlow, fnames), alCat("__ftys_", qlow), ftys), alCat("__mod_defs_", modPfx), xarModAddStructDefNames(md0, slow, fnames))
					}
				}()
				return xarPrescanTypeFieldsLoop(rem, st0, modCtx, modPfx)
			} else {
				return xarPrescanTypeFieldsLoop(rem, stbl, modCtx, modPfx)
			}
		}
	}
}

// Extract refinement predicate expressions from typed function parameters so effect pre-scanning
// inspects them too.
func xarPrescanParamPreds(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if pairp(ps) {
		_, _, _, hp, pred := xarSplitTypedParam(alHead(ps))
		return xarPrescanParamPreds(
			alTail(ps),
			func() any { if alTruthy(hp) { return alCons(pred, acc) }; return acc }(),
		)
	} else {
		return reverse(acc)
	}
}

// Third pre-scan pass counting functions, types, effectful definitions, and effectful primitives
// across top-level and module bodies.
func xarPrescanTopLoopMod(forms any, df any, st any, ef any, sx any, jt any, sp any, pm any, io any, stbl any, cases any, modCtx any, modPfx any) any {
	if (!pairp(forms)) {
		return []any{df, st, ef, sx, jt, sp, pm, stbl, io}
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!pairp(f)) {
			return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx)
		} else {
			hd := alHead(f)
			if (!symbolp(hd)) {
				nsx, njt, nsp, npm, nio := xarPrescanExprLoop([]any{f}, sx, jt, sp, pm, io)
				return xarPrescanTopLoopMod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, modCtx, modPfx)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
					mpfx := stringDowncase(alStr(alHead(alTail(f))))
					mres := xarPrescanTopLoopMod(
						alTail(alTail(f)),
						df,
						st,
						ef,
						sx,
						jt,
						sp,
						pm,
						io,
						stbl,
						cases,
						xarModCtxEmpty(mpfx),
						mpfx,
					)
					return xarCoreMPrescanResume(rem, mres, cases, modCtx, modPfx)
				} else if alEqual(hn, "import") {
					return xarPrescanTopLoopMod(
						rem,
						df,
						st,
						ef,
						sx,
						jt,
						sp,
						pm,
						io,
						stbl,
						cases,
						xarModCtxApplyImport(modCtx, f, stbl),
						modPfx,
					)
				} else if alEqual(hn, "export") {
					return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx)
				} else if alTruthy(xarTraitFormP(f)) {
					return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx)
				} else if alTruthy(xarImplFormP(f)) {
					traw, _ := xarImplHdr(f)
					tkey := xarResolveTraitKeyCtx(traw, modCtx, stbl)
					mres := xarPrescanTopLoopMod(
						xarImplRenamedMembersIn(f, tkey, modPfx),
						df,
						st,
						ef,
						sx,
						jt,
						sp,
						pm,
						io,
						stbl,
						cases,
						modCtx,
						modPfx,
					)
					return xarCoreMPrescanResume(rem, mres, cases, modCtx, modPfx)
				} else if (alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "def") ||
					alEqual(hn, "def-")) {
					tps0 := func() any {
						if (pairp(alTail(f)) && alTruthy(xarFnHdrP(alHead(alTail(f))))) {
							_, _, ts := xarSplitFnHdr(alHead(alTail(f)))
							return ts
						} else {
							return nil
						}
					}()
					tps, evars := xarPartitionTparams(tps0)
					tpset := func() any { if (tps == nil) { return nil }; return xarTparamStrsToSet(tps, map[any]any{}) }()
					evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
					rest := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) { return alTail(alTail(alTail(f))) }; return nil }()
					ppreds := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) { return xarPrescanParamPreds(alHead(alTail(alTail(f))), nil) }; return nil }()
					hr, rty, hc, cs, reqs, ens, decs, body := xarSplitDefunPartsEv(rest, evset)
					_, hrp, rpred := func() any { if alTruthy(hr) { return xarSplitRetRefinementTp(rty, stbl, tpset, modCtx) }; return alValues(nil, nil, nil) }()
					e0 := xarPushListRev(
						ppreds,
						xarPushListRev(reqs, xarPushListRev(ens, xarPushListRev(decs, xarPushListRev(body, nil)))),
					)
					allE := func() any { if alTruthy(hrp) { return alCons(rpred, e0) }; return e0 }()
					isEff := alAnd(hc, func() any { return (!alTruthy(xarCapSpecPureP(cs))) })
					nsx, njt, nsp, npm, nio := xarPrescanExprLoop(allE, sx, jt, sp, pm, io)
					return xarPrescanTopLoopMod(
						rem,
						alWrap((df + 1)),
						st,
						func() any { if alTruthy(isEff) { return alWrap((ef + 1)) }; return ef }(),
						nsx,
						njt,
						nsp,
						npm,
						nio,
						xarT15RegisterRecordReturn(f, rty, stbl),
						cases,
						modCtx,
						modPfx,
					)
				} else if (alEqual(hn, "type") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
					return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx)
				} else if (alEqual(hn, "defstruct") || alEqual(hn, "struct") || alEqual(hn, "data")) {
					if (pairp(alTail(f)) && alTruthy(xarCoreMTypeHdrP(alHead(alTail(f))))) {
						return xarPrescanTopLoopMod(
							rem,
							df,
							alWrap((st + 1)),
							ef,
							sx,
							jt,
							sp,
							pm,
							io,
							stbl,
							cases,
							modCtx,
							modPfx,
						)
					} else {
						return xarPrescanTopLoopMod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, modCtx, modPfx)
					}
				} else {
					nsx, njt, nsp, npm, nio := xarPrescanExprLoop([]any{f}, sx, jt, sp, pm, io)
					return xarPrescanTopLoopMod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, modCtx, modPfx)
				}
			}
		}
	}
}

// Continue the top-level pre-scan over REM from the counters and symbol table a nested module or
// impl-body pre-scan returned as #(df st ef sx jt sp pm stbl io).
// local
func xarCoreMPrescanResume(rem any, mres any, cases any, modCtx any, modPfx any) any {
	return xarPrescanTopLoopMod(
		rem,
		alAt(mres, 0),
		alAt(mres, 1),
		alAt(mres, 2),
		alAt(mres, 3),
		alAt(mres, 4),
		alAt(mres, 5),
		alAt(mres, 6),
		alAt(mres, 8),
		alAt(mres, 7),
		cases,
		modCtx,
		modPfx,
	)
}

// Record every variadic `&rest` function as `__varfn_<key>` -> fixed leading parameter count, so a
// target without variadics (Rust) can pack a call's trailing arguments into the single tail argument
// its rendered parameter list declares.
func xarPrescanVarfnsLoop(forms any, stbl any, modPfx any) any {
	if (!pairp(forms)) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarPrescanVarfnsLoop(rem, stbl, modPfx)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				return xarPrescanVarfnsLoop(
					rem,
					xarPrescanVarfnsLoop(alTail(alTail(f)), stbl, stringDowncase(alStr(alHead(alTail(f))))),
					modPfx,
				)
			} else if ((flen >= 3) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				k := xarFnFixedArity(alHead(alTail(alTail(f))), nil, 0)
				low := stringDowncase(fraw)
				key := func() any { if (modPfx == nil) { return low }; return alCat(modPfx, "/", low) }()
				return xarPrescanVarfnsLoop(
					rem,
					func() any { if (k >= 0) { return alPut(stbl, alCat("__varfn_", key), k) }; return stbl }(),
					modPfx,
				)
			} else {
				return xarPrescanVarfnsLoop(rem, stbl, modPfx)
			}
		}
	}
}

// Fixed leading parameter count of a `(lambda (... &rest tail) ...)` form, or -1 when the
// expression is not a variadic lambda, so a target without variadic closures can pack its tail.
func xarLambdaRestK(e any) any {
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "lambda") &&
		pairp(alTail(e)) &&
		pairp(alHead(alTail(e)))) {
		return xarFnFixedArity(alHead(alTail(e)), nil, 0)
	} else {
		return -1
	}
}

// Record one local binder in the `__lamvar_` table, poisoning the entry to -1 as soon as the same
// name is bound twice with different shapes so no call site is ever packed on a guess.
func xarPrescanLamvarsPut(stbl any, nm any, k any) any {
	key := alCat("__lamvar_", stringDowncase(nm))
	prev := alGet(stbl, key)
	if (prev == nil) {
		return alPut(stbl, key, k)
	} else if (prev == k) {
		return stbl
	} else {
		return alPut(stbl, key, -1)
	}
}

// Record every `let`/`let*`/`bind` binder, mapping a name bound to a variadic `&rest` lambda to its
// fixed arity and poisoning every other binder of that name.
func xarPrescanLamvarsBinds(bs any, stbl any) any {
	if (!pairp(bs)) {
		return stbl
	} else {
		b := alHead(bs)
		s1 := func() any {
			if (pairp(b) && symbolp(alHead(b)) && (!(alHead(b) == nil)) && pairp(alTail(b))) {
				return xarPrescanLamvarsPut(stbl, alStr(alHead(b)), xarLambdaRestK(alHead(alTail(b))))
			} else if (symbolp(b) && (!(b == nil))) {
				return xarPrescanLamvarsPut(stbl, alStr(b), -1)
			} else {
				return stbl
			}
		}()
		return xarPrescanLamvarsBinds(alTail(bs), s1)
	}
}

// Poison every function or lambda parameter name, since a parameter holding a closure carries no
// statically known rest arity.
func xarPrescanLamvarsParams(ps any, stbl any) any {
	if (!pairp(ps)) {
		if (symbolp(ps) && (!(ps == nil))) {
			return xarPrescanLamvarsPut(stbl, alStr(ps), -1)
		} else {
			return stbl
		}
	} else {
		p := alHead(ps)
		nm := func() any {
			if (symbolp(p) && (!(p == nil))) {
				return alStr(p)
			} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
				return alStr(alHead(p))
			} else {
				return nil
			}
		}()
		s1 := func() any { if (nm == nil) { return stbl }; return xarPrescanLamvarsPut(stbl, nm, -1) }()
		return xarPrescanLamvarsParams(alTail(ps), s1)
	}
}

// Push a form's children onto the pre-scan work list, skipping the improper lists the typed
// append rejects (quoted dotted pairs reach this walk as ordinary data).
func xarPrescanLamvarsPush(xs any, rem any) any {
	if alTruthy(xarProperListP(xs)) {
		return xarAppendFast(xs, rem)
	} else {
		return rem
	}
}

// Walk every form recording which local names always hold a variadic `&rest` lambda, so Rust, C++20
// and Erlang can pack the trailing arguments of a `funcall` on such a name into the single list or
// vector parameter their rendered closure signature declares.
func xarPrescanLamvarsLoop(stk any, stbl any) any {
	if (!pairp(stk)) {
		return stbl
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		if (!pairp(f)) {
			return xarPrescanLamvarsLoop(rem, stbl)
		} else if (!(symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
			return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(f, rem), stbl)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (pairp(alTail(f)) &&
				(alEqual(hn, "let") ||
					alEqual(hn, "let*") ||
					alEqual(hn, "par-let") ||
					alEqual(hn, "bind") ||
					alEqual(hn, "mv-let"))) {
				return xarPrescanLamvarsLoop(
					xarPrescanLamvarsPush(alTail(alTail(f)), rem),
					xarPrescanLamvarsBinds(alHead(alTail(f)), stbl),
				)
			} else if (alEqual(hn, "lambda") && pairp(alTail(f))) {
				return xarPrescanLamvarsLoop(
					xarPrescanLamvarsPush(alTail(alTail(f)), rem),
					xarPrescanLamvarsParams(alHead(alTail(f)), stbl),
				)
			} else if (pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "defmacro"))) {
				return xarPrescanLamvarsLoop(
					xarPrescanLamvarsPush(alTail(alTail(alTail(f))), rem),
					xarPrescanLamvarsParams(alHead(alTail(alTail(f))), stbl),
				)
			} else if alTruthy(xarStrEq2(hn, "quote", "quasiquote")) {
				return xarPrescanLamvarsLoop(rem, stbl)
			} else {
				return xarPrescanLamvarsLoop(xarPrescanLamvarsPush(alTail(f), rem), stbl)
			}
		}
	}
}

// Fixed leading parameter count of the variadic `&rest` lambda a `funcall` targets, whether written
// inline or named by a local binding the pre-scan proved always holds one; -1 when neither applies.
func xarLamvarCallK(callee any, stbl any) any {
	k := xarLambdaRestK(callee)
	if (k >= 0) {
		return k
	} else if ((stbl == nil) || (callee == nil) || (!symbolp(callee))) {
		return -1
	} else {
		hit := alGet(stbl, alCat("__lamvar_", stringDowncase(alStr(callee))))
		if (hit == nil) {
			return -1
		} else {
			return hit
		}
	}
}

// Push every element of a form onto the length-indexed-vector scan worklist paired with its active type-param set.
func xarSizedVecPush(f any, tpset any, stk any) any {
	if (!pairp(f)) {
		return stk
	} else {
		return xarSizedVecPush(alTail(f), tpset, alCons(alCons(alHead(f), tpset), stk))
	}
}

// Extract the enclosing declaration's value type-parameter set when a form introduces a generic header,
// so `(vec a 4)` inside `(def (f a) ...)` / `(struct (S a) ...)` / `(data (D a) ...)` / `(type (T a) ...)`
// is recognized as a length-indexed vector and emits Python's `from typing import Annotated`.
func xarSizedVecChildTpset(f any, curTpset any) any {
	if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
		hn := stringDowncase(alStr(alHead(f)))
		if (alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local")) {
			if alTruthy(xarFnHdrP(alHead(alTail(f)))) {
				_, _, tps := xarSplitFnHdr(alHead(alTail(f)))
				vtps := xarValueTparams(tps)
				if (vtps == nil) {
					return curTpset
				} else {
					return xarTparamStrsToSet(
						vtps,
						func() any { if (curTpset == nil) { return map[any]any{} }; return curTpset }(),
					)
				}
			} else {
				return curTpset
			}
		} else if (alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type")) {
			if pairp(alHead(alTail(f))) {
				_, _, tps := xarSplitTypeHdr(alHead(alTail(f)))
				vtps := xarValueTparams(tps)
				if (vtps == nil) {
					return curTpset
				} else {
					return xarTparamStrsToSet(
						vtps,
						func() any { if (curTpset == nil) { return map[any]any{} }; return curTpset }(),
					)
				}
			} else {
				return curTpset
			}
		} else {
			return curTpset
		}
	} else {
		return curTpset
	}
}

// Recognize a length-indexed vector annotation (`(vec T N)`, `(pvec T N)`, `(f64-vec N)`, ...), using
// the element type (under the active generic `tpset`) to reject value forms such as `(vec 1 2)`.
func xarSizedVecFormP(f any, stbl any, tpset any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				symbolp(alHead(f)),
				func() any {
					return alAnd(
						(!(alHead(f) == nil)),
						func() any {
							return alAnd(
								(!(alEq(alHead(f), true))),
								func() any {
									return alAnd(
										xarProperListP(f),
										func() any {
											return func() any {
												_, hn := xarStripBang(stringDowncase(alStr(alHead(f))))
												args := alTail(f)
												if alTruthy(xarPrimVecHeadP(hn)) {
													return ((xarPrimVecLen(args) >= 0) || (alLen(xarT12PrimVecLenSym(args, stbl, tpset)) > 0))
												} else if (alEqual(hn, "vec") || alEqual(hn, "pvec")) {
													return alAnd(
														((xarVecTailLen(args) >= 0) || (alLen(xarT12VecTailLenSym(args, stbl, tpset)) > 0)),
														func() any {
															return xarIsTypeExprCtxP(
																alHead(args),
																stbl,
																func() any { if (tpset == nil) { return map[any]any{} }; return tpset }(),
																nil,
															)
														},
													)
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
				},
			)
		},
	)
}

// Flag programs that annotate a length-indexed vector anywhere, so the Python view imports
// `Annotated` exactly when its `Annotated[list[T], N]` annotations need the name.
func xarPrescanSizedVecLoop(stk any, stbl any) any {
	if (!pairp(stk)) {
		return stbl
	} else {
		it := alHead(stk)
		f := alHead(it)
		tpset := alTail(it)
		rem := alTail(stk)
		if (!pairp(f)) {
			return xarPrescanSizedVecLoop(rem, stbl)
		} else if alTruthy(xarSizedVecFormP(f, stbl, tpset)) {
			return alPut(stbl, "__has_sized_vec", true)
		} else {
			return xarPrescanSizedVecLoop(xarSizedVecPush(f, xarSizedVecChildTpset(f, tpset), rem), stbl)
		}
	}
}

// Run the four-phase pre-scan (type headers, struct fields, variadic functions, effect/def counts)
// and return the summary stats vector.
func xarPrescanTopLoop(forms any, df any, st any, ef any, sx any, jt any, sp any, pm any, io any, stbl any, cases any) any {
	s1 := xarPrescanTypeHdrsLoop(forms, stbl, cases, nil)
	s1b := func() any { if alHas(s1, "__has_adt") { return s1 }; return alPut(s1, "__no_adt", true) }()
	s2 := xarPrescanTypeFieldsLoop(forms, s1b, map[any]any{}, nil)
	s3 := xarPrescanVarfnsLoop(forms, s2, nil)
	s4 := xarPrescanLamvarsLoop(forms, s3)
	s5 := xarPrescanSizedVecLoop([]any{alCons(forms, nil)}, s4)
	s6 := xarT12PrescanFlags(forms, s5)
	return xarPrescanTopLoopMod(forms, df, st, ef, sx, jt, sp, pm, io, s6, cases, map[any]any{}, nil)
}

// Pre-scan parsed forms using a pre-extracted raw-source declaration casing table.
func xarPrescanWithCases(forms any, cases any) any {
	return xarPrescanTopLoop(forms, 0, 0, 0, 0, 0, 0, 0, 0, map[any]any{}, cases)
}

// Pre-scan parsed forms with an empty casing table when original source text is unavailable.
func xarPrescan(forms any) any {
	return xarPrescanWithCases(forms, map[any]any{})
}

// Format non-zero effect counts (`sys-exec`, `xa-jit-call`, `spawn`, `pmap`, `io`) into a
// comma-separated banner summary.
func xarFormatEffects(stats []any) any {
	sx := alAt(stats, 3)
	jt := alAt(stats, 4)
	sp := alAt(stats, 5)
	pm := alAt(stats, 6)
	io := alVecGetOr(stats, 8, 0)
	p5 := func() any { if (io > 0) { return []any{alCat("io=", alStr(io))} }; return nil }()
	p4 := func() any { if (pm > 0) { return alCons(alCat("pmap=", alStr(pm)), p5) }; return p5 }()
	p3 := func() any { if (sp > 0) { return alCons(alCat("spawn=", alStr(sp)), p4) }; return p4 }()
	p2 := func() any { if (jt > 0) { return alCons(alCat("xa-jit-call=", alStr(jt)), p3) }; return p3 }()
	p1 := func() any { if (sx > 0) { return alCons(alCat("sys-exec=", alStr(sx)), p2) }; return p2 }()
	if (p1 == nil) {
		return nil
	} else {
		return stringJoin(p1, ", ")
	}
}

// Emit deduplicated `T = TypeVar("T")` declarations for all generic TypeVar names used in a Python rendering.
func xarRenderPyTvarNames(vs XarStrlist, acc XarStrlist) string {
	if (vs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		tv := alHead(vs)
		return xarRenderPyTvarNames(alTail(vs), alCons(alCat(tv, " = TypeVar(\"", tv, "\")\n"), acc))
	}
}

// Emit the target-language file header banner (summary stats, effects, JS BigInt note, and Python
// dataclass/typing imports).
func xarRenderBanner(stats any, lang any) any {
	df := alAt(stats, 0)
	st := alAt(stats, 1)
	ef := alAt(stats, 2)
	stbl := alAt(stats, 7)
	hasGen := ((!(stbl == nil)) && alHas(stbl, "__has_generics"))
	cmt := func() any { if alEqual(lang, "py") { return "# " }; return "// " }()
	lname := func() any { if alEqual(lang, "py") { return "python" }; return lang }()
	head := alCat(cmt, "[Alien pure view (", lname, ") | ", alStr(df), " fns, ", alStr(st), " structs | ", alStr(ef), " effectful]\n")
	eff := xarFormatEffects(stats)
	effLine := func() any { if (eff == nil) { return "" }; return alCat(cmt, "effects: ", eff, "\n") }()
	intLine := func() any { if (alEqual(lang, "js") || alEqual(lang, "ts")) { return alCat(cmt, "integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;\n", cmt, "mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.\n") }; return "" }()
	pyDc := func() any { if (alEqual(lang, "py") && (st > 0)) { return "from __future__ import annotations\nfrom dataclasses import dataclass\n" }; return "" }()
	pyGen := func() any {
		if (alEqual(lang, "py") && alTruthy(hasGen)) {
			atv := alGet(stbl, "__all_tvar_names")
			vs := func() any { if (atv == nil) { return nil }; return mapKeys(atv) }()
			return alCat(func() any { if (st > 0) { return "" }; return "from __future__ import annotations\n" }(), "from typing import Generic, TypeVar\n", xarRenderPyTvarNames(vs, nil))
		} else {
			return ""
		}
	}()
	pyAnn := func() any {
		if (alEqual(lang, "py") &&
			(!(stbl == nil)) &&
			(alHas(stbl, "__has_sized_vec") || alHas(stbl, "__has_refine"))) {
			return alCat(func() any { if ((st > 0) || alTruthy(hasGen)) { return "" }; return "from __future__ import annotations\n" }(), "from typing import Annotated\n")
		} else {
			return ""
		}
	}()
	pyLit := func() any { if (alEqual(lang, "py") && (!(stbl == nil)) && alHas(stbl, "__has_sym_lit")) { return alCat(func() any { if ((st > 0) || alTruthy(hasGen) || (alLen(pyAnn) > 0)) { return "" }; return "from __future__ import annotations\n" }(), "from typing import Literal\n") }; return "" }()
	pyTr := func() any { if (alEqual(lang, "py") && (!(stbl == nil)) && alHas(stbl, "__has_trait_decl")) { return alCat(func() any { if ((st > 0) || alTruthy(hasGen) || (alLen(pyAnn) > 0) || (alLen(pyLit) > 0)) { return "" }; return "from __future__ import annotations\n" }(), "from typing import Protocol\n") }; return "" }()
	pyNt := func() any { if (alEqual(lang, "py") && (!(stbl == nil)) && alHas(stbl, "__has_newtype")) { return alCat(func() any { if ((st > 0) || alTruthy(hasGen) || (alLen(pyAnn) > 0) || (alLen(pyLit) > 0) || (alLen(pyTr) > 0)) { return "" }; return "from __future__ import annotations\n" }(), "from typing import Any, NewType\n") }; return "" }()
	return alCat(head, effLine, intLine, pyDc, pyGen, pyAnn, pyLit, pyTr, pyNt)
}

