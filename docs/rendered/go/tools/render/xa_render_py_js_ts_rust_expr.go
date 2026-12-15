// [Alien pure view (go) | 178 fns, 0 structs | 0 effectful]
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
func alList(xs ...any) []any { return xs }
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Return true when `x` equals any of the given string literals (evaluating `x` once).
// macro
func xarPjtrMStrIn(x any, strs ...any) any {
	go_ := func(self any, v any, xs any, acc any) any {
		if (xs == nil) {
			return reverse(acc)
		} else {
			return self(self, v, alTail(xs), alCons(alQuasiquote(alList(alSym("equal"), alUnquote(v), alUnquote(alHead(xs)))), acc))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("x#"), alUnquote(x))), alList(alSym("or"), alUnquoteSplice(go_(go_, alQuasiquote(alSym("x#")), strs, nil)))))
}

// Dispatch string `x` against `((s1 s2 ...) body...)`, `(s body...)`, or `(else body...)` clauses.
// macro
func xarPjtrMStrCase(x any, clauses ...any) any {
	mkTest := func(self any, v any, ks any, acc any) any {
		if (ks == nil) {
			rs := reverse(acc)
			if (alTail(rs) == nil) {
				return alHead(rs)
			} else {
				return alQuasiquote(alList(alSym("or"), alUnquoteSplice(rs)))
			}
		} else {
			return self(self, v, alTail(ks), alCons(alQuasiquote(alList(alSym("equal"), alUnquote(v), alUnquote(alHead(ks)))), acc))
		}
	}
	go_ := func(self any, v any, cls any, acc any) any {
		if (cls == nil) {
			return reverse(acc)
		} else {
			cl := alHead(cls)
			k := alHead(cl)
			body := alTail(cl)
			tst := func() any {
				if alEq(k, alSym("else")) {
					return true
				} else if pairp(k) {
					return mkTest(mkTest, v, k, nil)
				} else {
					return alQuasiquote(alList(alSym("equal"), alUnquote(v), alUnquote(k)))
				}
			}()
			return self(self, v, alTail(cls), alCons(alQuasiquote(alList(alUnquote(tst), alUnquoteSplice(body))), acc))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("x#"), alUnquote(x))), alList(alSym("cond"), alUnquoteSplice(go_(go_, alQuasiquote(alSym("x#")), clauses, nil)))))
}

// Concatenate prelude snippets for each `(key code-expr)` whose `key` is present in `used`.
// macro
func xarPjtrMPrelude(used any, pairs ...any) any {
	go_ := func(self any, u any, ps any, acc any) any {
		if (ps == nil) {
			return reverse(acc)
		} else {
			p := alHead(ps)
			return self(self, u, alTail(ps), alCons(alQuasiquote(alList(alSym("if"), alList(alSym("has"), alUnquote(u), alUnquote(alHead(p))), alUnquote(alHead(alTail(p))), "")), acc))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("u#"), alUnquote(used))), alList(alSym("cat"), alUnquoteSplice(go_(go_, alQuasiquote(alSym("u#")), pairs, nil)))))
}

// Render Alien `nil` as `null` in JS/TS and `None` in Python/Rust.
func xarLitNil(lang any) any {
	if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return "null"
	} else {
		return "None"
	}
}

// Render Alien `t` as `True` in Python and `true` in JS/TS/Rust.
func xarLitTrue(lang any) any {
	if alEqual(lang, "py") {
		return "True"
	} else {
		return "true"
	}
}

// Render boolean false as `False` in Python and `false` in JS/TS/Rust.
func xarLitFalse(lang any) any {
	if alEqual(lang, "py") {
		return "False"
	} else {
		return "false"
	}
}

// Integer literal: exact in every target.  In JS/TS every Alien integer is a BigInt (`123n`) so arithmetic
// never silently loses precision; in Rust a literal beyond i64 is an `i128` literal and one beyond i128 is a
// `compile_error!`, so a too-wide literal never compiles to a wrong value.
func xarRenderIntLit(q any, lang any) any {
	if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return alCat(alStr(q), "n")
	} else if alEqual(lang, "rust") {
		if ((q > alBigInt("170141183460469231731687303715884105727")) ||
			(q < alBigInt("-170141183460469231731687303715884105728"))) {
			return alCat("compile_error!(\"Alien integer literal ", alStr(q), " exceeds the Rust view's i128 range\")")
		} else if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
			return alCat(alStr(q), "i128")
		} else {
			return alStr(q)
		}
	} else {
		return alStr(q)
	}
}

// Identify Alien primitive heads guaranteed to yield booleans (`t`/`nil`) so `and`/`or` rendering can emit native boolean operators safely.
func xarBoolHeadP(hn any) any {
	return xarPjtrMStrIn(
		hn,
		"<",
		"<=",
		">",
		">=",
		"=",
		"fx<",
		"fx<=",
		"fx>",
		"fx>=",
		"fx=",
		"f64<",
		"f64>",
		"f64<=",
		"f64>=",
		"f64=",
		"f64p",
		"f64-vecp",
		"f32-vecp",
		"eq",
		"equal",
		"null",
		"not",
		"numberp",
		"pairp",
		"symbolp",
		"stringp",
		"vecp",
		"mapp",
		"map-has",
		"has",
		"i64-vecp",
		"i32-vecp",
		"u8-vecp",
	)
}

// True when EXPR statically yields t/nil only (so host truthiness is faithful).
func xarStaticBoolP(expr any, env any) any {
	if alEq(expr, true) {
		return (alGet(xarEnvRmap(env), "t") == nil)
	} else if (!pairp(expr)) {
		return nil
	} else if (!symbolp(alHead(expr))) {
		return nil
	} else {
		hn := alStr(alHead(expr))
		if (!(alGet(xarEnvRmap(env), hn) == nil)) {
			return nil
		} else if alTruthy(xarStrEq2(hn, "and", "or")) {
			return alAnd(xarProperListP(alTail(expr)), func() any { return xarAllStaticBoolP(alTail(expr), env) })
		} else {
			return xarBoolHeadP(hn)
		}
	}
}

// Wrap a rendered expression in `al_truthy(...)` to enforce Alien truthiness (only `nil` is false;
// `0`, `""`, `[]` are truthy). Rust takes it by reference so the operand stays usable afterwards.
func xarTruthyCall(s any, lang any) any {
	if alEqual(lang, "rust") {
		return alCat("al_truthy(&(", s, "))")
	} else {
		return alCat("al_truthy(", s, ")")
	}
}

// Negate a rendered boolean condition using Python `not` or JS/TS/Rust `!`.
func xarNotStr(s any, lang any) any {
	if alEqual(lang, "py") {
		return alCat("(not ", s, ")")
	} else {
		return alCat("(!", xarWrapRecv(s), ")")
	}
}

// Map logical `and`/`or` to `and`/`or` in Python and `&&`/`||` in JS/TS/Rust.
func xarCondOp(hn any, lang any) any {
	if alEqual(hn, "and") {
		if alEqual(lang, "py") {
			return "and"
		} else {
			return "&&"
		}
	} else if alEqual(lang, "py") {
		return "or"
	} else {
		return "||"
	}
}

// Render a list of operand expressions as host boolean conditions for short-circuit `and`/`or`.
func xarRenderCondList(xs any, env any, stbl any, lang any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarRenderCondList(
			alTail(xs),
			env,
			stbl,
			lang,
			alCons(xarRenderCond(alHead(xs), env, stbl, lang), acc),
		)
	}
}

// Return true when `hn` is a numeric/fixnum/f64 comparison operator.
func xarCmpHeadP(hn any) any {
	return xarPjtrMStrIn(
		hn,
		"=",
		"fx=",
		"f64=",
		"<",
		"fx<",
		"f64<",
		"<=",
		"fx<=",
		"f64<=",
		">",
		"fx>",
		"f64>",
		">=",
		"fx>=",
		"f64>=",
	)
}

// Wrap a native boolean expression in `al_bool(...)` for Python/JS/TS so Alien predicates yield `True`/`None` or `true`/`null`.
func xarWrapAlBool(s any, lang any) any {
	if (alEqual(lang, "py") || alTruthy(xarStrEq2(lang, "js", "ts"))) {
		return alCat("al_bool(", s, ")")
	} else {
		return s
	}
}

// Return true when `(hn ...)` with arity `n` renders directly as a host boolean expression.
func xarRawBoolCallP(hn any, n any) any {
	return alOr(
		alAnd(xarStrEq2(hn, "not", "null"), func() any { return (n == 1) }),
		func() any {
			return alOr(
				alAnd(xarStrEq2(hn, "map-has", "has"), func() any { return (n == 2) }),
				func() any {
					return alOr(
						alAnd(
							xarPjtrMStrIn(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
							func() any {
								return (n == 1)
							},
						),
						func() any {
							return alAnd(xarCmpHeadP(hn), func() any { return (n >= 2) })
						},
					)
				},
			)
		},
	)
}

func xarPyNumEqChain(vals any, acc any) any {
	if ((vals == nil) || (alTail(vals) == nil)) {
		if (acc == nil) {
			return "True"
		} else if (alTail(acc) == nil) {
			return alHead(acc)
		} else {
			return alCat("(", stringJoin(reverse(acc), " and "), ")")
		}
	} else {
		return xarPyNumEqChain(
			alTail(vals),
			alCons(alCat("al_num_eq(", alHead(vals), ", ", alHead(alTail(vals)), ")"), acc),
		)
	}
}

// Render host-boolean primitive calls without al_bool(...) wrapper (returns nil if not such a call).
// Used directly in condition position (xar-render-cond) and wrapped with al_bool(...) in value position
// for py/js/ts so predicates return True/None (py) or true/null (js/ts) instead of False/false.
func xarRenderRawBoolCall(hn any, args any, n any, env any, stbl any, lang any) any {
	if (alEqual(hn, "not") && (n == 1)) {
		return xarNotStr(xarRenderCond(alHead(args), env, stbl, lang), lang)
	} else if (alEqual(hn, "null") && (n == 1)) {
		a0 := xarRenderExpr(alHead(args), env, stbl, lang)
		if alEqual(lang, "py") {
			return alCat("(", a0, " is None)")
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat("(", a0, " === null)")
		} else {
			return alCat(xarWrapRecv(a0), ".is_none()")
		}
	} else if (alTruthy(xarStrEq2(hn, "map-has", "has")) && (n == 2)) {
		m := xarRenderExpr(alHead(args), env, stbl, lang)
		k := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
		if alEqual(lang, "py") {
			return alCat("(", k, " in ", m, ")")
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat(xarWrapRecv(m), ".has(", k, ")")
		} else {
			return alCat(xarWrapRecv(m), ".contains_key(", k, ")")
		}
	} else if ((alEqual(hn, "i64-vecp") ||
			alEqual(hn, "f64-vecp") ||
			alEqual(hn, "f32-vecp") ||
			alEqual(hn, "i32-vecp") ||
			alEqual(hn, "u8-vecp")) &&
		(n == 1)) {
		v := xarRenderExpr(alHead(args), env, stbl, lang)
		jsCtor := func() any {
			if alEqual(hn, "f64-vecp") {
				return "Float64Array"
			} else if alEqual(hn, "f32-vecp") {
				return "Float32Array"
			} else if alEqual(hn, "i32-vecp") {
				return "Int32Array"
			} else if alEqual(hn, "u8-vecp") {
				return "Uint8Array"
			} else {
				return nil
			}
		}()
		if alEqual(lang, "py") {
			return alCat("isinstance(", v, ", list)")
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			if (jsCtor == nil) {
				return alCat("Array.isArray(", v, ")")
			} else {
				return alCat("(", v, " instanceof ", jsCtor, ")")
			}
		} else {
			return alCat(xarSanitizeIdent(hn, "rust", xarEnvKw(env)), "(", v, ")")
		}
	} else if ((alEqual(hn, "=") || alEqual(hn, "fx=") || alEqual(hn, "f64=")) &&
		(n >= 2) &&
		alEqual(lang, "py")) {
		return xarPyNumEqChain(xarRenderExprList(args, env, stbl, lang, nil), nil)
	} else if (alTruthy(xarCmpHeadP(hn)) && (n >= 2)) {
		return xarRenderInfixRaw(hn, args, env, stbl, lang)
	} else {
		return nil
	}
}

// Render EXPR as a host-language boolean condition with Alien truthiness.
func xarRenderCond(expr any, env any, stbl any, lang any) any {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if alTruthy(xarT18PredicateP(expr)) {
		return xarT18Expr(expr, env, stbl, lang)
	} else if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		return xarNotStr(xarRenderCond(alHead(args), env, stbl, lang), lang)
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		return xarFmtBinChain(
			xarRenderCondList(args, env, stbl, lang, nil),
			xarCondOp(hn, lang),
			xarLangUnit(lang),
			96,
		)
	} else {
		rb := func() any { if ((!alTruthy(local)) && pairp(expr) && symbolp(alHead(expr))) { return xarRenderRawBoolCall(hn, args, n, env, stbl, lang) }; return nil }()
		if (!(rb == nil)) {
			return rb
		} else {
			s := xarRenderExpr(expr, env, stbl, lang)
			if alTruthy(xarStaticBoolP(expr, env)) {
				return s
			} else {
				return xarTruthyCall(s, lang)
			}
		}
	}
}

// Return true for side-effect-free atomic expressions safe to duplicate in a conditional `or`
// expression.
func xarAtomExprP(e any) any {
	return (symbolp(e) || numberp(e) || f64p(e) || stringp(e) || (e == nil) || alEq(e, true))
}

// Check whether every operand of an `and`/`or` chain statically produces only `t`/`nil`.
func xarAllStaticBoolP(xs any, env any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xarStaticBoolP(alHead(xs), env)) {
		return xarAllStaticBoolP(alTail(xs), env)
	} else {
		return nil
	}
}

// Format a single-branch conditional expression inline when short, or across indented lines when long or multi-line.
func xarFmtCondExpr(fc string, thn string, els string, lang string) string {
	u := xarLangUnit(lang)
	inline := xarLangCase(
		lang,
		alCat("(", thn, " if ", fc, " else ", els, ")"),
		alCat("(", fc, " ? ", thn, " : ", els, ")"),
		alCat("(if ", fc, " { ", thn, " } else { ", els, " })"),
	)
	if ((alLen(inline) <= 96) && (stringFind(inline, "\n", 0) < 0)) {
		return inline
	} else {
		return xarLangCase(
			lang,
			alCat("(\n", u, xarIndentCont(thn, u), "\n", u, "if ", xarIndentCont(fc, u), "\n", u, "else ", xarIndentCont(els, u), "\n)"),
			alCat("(\n", u, xarIndentCont(fc, u), "\n", u, u, "? ", xarIndentCont(thn, alCat(u, u)), "\n", u, u, ": ", xarIndentCont(els, alCat(u, u)), "\n)"),
			alCat("if ", xarIndentCont(fc, u), " {\n", u, xarIndentCont(thn, u), "\n} else {\n", u, xarIndentCont(els, u), "\n}"),
		)
	}
}

// Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
// local
func xarAndorBoolTailStart(xs any, env any, idx int64, lastNb int64) int64 {
	if (!pairp(xs)) {
		return alWrap((lastNb + 1))
	} else {
		nxt := func() any { if alTruthy(xarStaticBoolP(alHead(xs), env)) { return lastNb }; return idx }()
		return xarAndorBoolTailStart(alTail(xs), env, alWrap((idx + 1)), nxt)
	}
}

// Tail-recursively collect `and`/`or` wrapper frames left-to-right and assemble them in O(N).
// local
func xarRenderAndorCollect(hn any, args any, env any, stbl any, lang any, idx int64, btStart int64, frames any) string {
	first := alHead(args)
	rest := alTail(args)
	if (!pairp(rest)) {
		return xarAndorChain(frames, xarRenderExpr(first, env, stbl, lang), lang)
	} else {
		firstBool := xarStaticBoolP(first, env)
		fr := func() any {
			if (idx >= btStart) {
				return []any{alSym("bool"), xarRenderExpr(first, env, stbl, lang), xarCondOp(hn, lang)}
			} else if (alTruthy(firstBool) && alEqual(hn, "and")) {
				return []any{alSym("and"), xarRenderCond(first, env, stbl, lang), xarLitNil(lang)}
			} else if (alTruthy(firstBool) && alEqual(hn, "or")) {
				return []any{alSym("or-cond"), xarRenderCond(first, env, stbl, lang), xarLitTrue(lang)}
			} else if alEqual(hn, "and") {
				return []any{alSym("and"), xarTruthyCall(xarRenderExpr(first, env, stbl, lang), lang), xarLitNil(lang)}
			} else if alTruthy(xarAtomExprP(first)) {
				fs := xarRenderExpr(first, env, stbl, lang)
				return []any{alSym("or-cond"), xarTruthyCall(fs, lang), fs}
			} else {
				return []any{
					alSym("or-fn"),
					xarRenderExpr(first, env, stbl, lang),
					xarLangCase(lang, "lambda: ", "() => ", "|| "),
				}
			}
		}()
		return xarRenderAndorCollect(hn, rest, env, stbl, lang, alWrap((idx + 1)), btStart, alCons(fr, frames))
	}
}

// Render Alien `and`/`or` forms preserving short-circuiting and value-returning semantics for 0, 1, and multi-argument calls.
func xarRenderAndor(hn any, args any, env any, stbl any, lang any) any {
	fargs := xarFlattenAndorArgs(hn, args, env)
	if (!pairp(fargs)) {
		if alEqual(hn, "and") {
			return xarLitTrue(lang)
		} else {
			return xarLitNil(lang)
		}
	} else if (!pairp(alTail(fargs))) {
		return xarRenderExpr(alHead(fargs), env, stbl, lang)
	} else {
		return xarRenderAndorCollect(
			hn,
			fargs,
			env,
			stbl,
			lang,
			0,
			xarAndorBoolTailStart(fargs, env, 0, -1),
			nil,
		)
	}
}

// Wrap a rendered integer expression to the 61-bit fixnum range.
func xarFxWrap(s any) any {
	return alCat("al_wrap(", s, ")")
}

// Identify fixnum arithmetic/shift ops (`fx+`, `fx-`, `fx*`, `fx/`, `fxshl`) whose result must wrap
// to signed 61-bit range.
func xarFxWrapOpP(hn any) any {
	return xarPjtrMStrIn(hn, "fx+", "fx-", "fx*", "fx/", "fxshl")
}

// Master list of `al_*` semantics helpers and `sym` whose calls trigger conditional prelude emission
// and identifier reservation.
func xarHelperNames() any {
	return []any{
		"al_truthy",
		"al_bool",
		"al_num_eq",
		"al_or",
		"al_eq",
		"al_equal",
		"al_at",
		"al_vec_ref",
		"al_map_get_or",
		"al_map_fold",
		"al_vec_get_or",
		"al_list_head_or",
		"al_f64_fma",
		"al_f32_fma",
		"al_f64_floor",
		"al_f64_ceil",
		"al_f64_trunc",
		"al_f16_widen",
		"al_f16_narrow",
		"al_soft_fma",
		"al_round_f32",
		"al_div",
		"al_mod",
		"al_wrap",
		"al_len",
		"al_sub",
		"al_bytes",
		"al_int",
		"al_idx",
		"al_str",
		"sym",
		"raise_err",
	}
}

// Scan rendered output for `<helper>(` occurrences to emit only the prelude helpers actually
// referenced.
func xarHelpersUsedLoop(hs any, body any, acc any) any {
	if (hs == nil) {
		return reverse(acc)
	} else {
		return xarHelpersUsedLoop(
			alTail(hs),
			body,
			func() any { if alTruthy(xarStrContainsP(body, alCat(alHead(hs), "("))) { return alCons(alHead(hs), acc) }; return acc }(),
		)
	}
}

// Emit Python implementations of the referenced `al_*` and `sym` helpers preserving Alien truthiness,
// byte strings, and 61-bit wrap.
func xarPreludePy(used any) any {
	return xarPjtrMPrelude(
		used,
		"sym"(alCat("class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)\n", "    __slots__ = (\"name\",)\n", "    def __init__(self, name): self.name = name\n", "    def __repr__(self): return self.name\n", "_al_syms = {}\n", "def sym(s): return _al_syms.setdefault(s, _AlSym(s))\n")),
		"raise_err"("class AlienError(RuntimeError): pass\ndef raise_err(message): raise AlienError(message)\n"),
		"al_truthy"("def al_truthy(x): return x is not None and x is not False  # only nil is false (0, \"\", [] are true)\n"),
		"al_bool"("def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)\n"),
		"al_num_eq"("def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)\n"),
		"al_or"("def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand\n"),
		"al_eq"(alCat("def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None\n", "    if a is b: return True\n", "    if (a is None or a is False) and (b is None or b is False): return True\n", "    return True if (type(a) is int and type(b) is int and a == b) else None\n")),
		"al_equal"(alCat("def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None\n", "    if (a is None or a is False) and (b is None or b is False): return True\n", "    if type(a) is not type(b): return None\n", "    if type(a) is float: return True if a == b else None\n", "    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None\n", "    if isinstance(a, dict):\n", "        if len(a) != len(b): return None\n", "        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}\n", "        for k, v in a.items():\n", "            hit = bm.get((type(k), k))\n", "            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None\n", "        return True\n", "    if hasattr(a, \"__dataclass_fields__\"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None\n", "    return True if (a is b or a == b) else None\n")),
		"al_div"(alCat("def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error\n", "    if type(a) is int and type(b) is int: return a // b\n", "    if type(a) is float and type(b) is float:\n", "        if b == 0.0:\n", "            if a == 0.0 or a != a: return float(\"nan\")\n", "            return float(\"-inf\") if ((a < 0.0) != (str(b) == \"-0.0\")) else float(\"inf\")\n", "        return a / b\n", "    raise TypeError(\"Cannot mix integer and float operands\")\n")),
		"al_int"(alCat("def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n", "    if type(x) is int: return x\n", "    if type(x) is float:\n", "        if x != x or x == float(\"inf\") or x == float(\"-inf\"): raise ValueError(\"int of a non-finite float\")\n", "        return int(x)\n", "    if type(x) is str:\n", "        i, n = 0, len(x)\n", "        while i < n and x[i] in \" \\t\\n\\r\": i += 1\n", "        j = i + 1 if i < n and x[i] in \"+-\" else i\n", "        k = j\n", "        while k < n and \"0\" <= x[k] <= \"9\": k += 1\n", "        return int(x[i:k]) if k > j else 0\n", "    raise TypeError(\"int: unsupported operand\")\n")),
		"al_at"(alCat("def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n", "    if v is None: return None\n", "    return v.encode(\"utf-8\", \"surrogateescape\")[i] if isinstance(v, str) else v[i]\n")),
		"al_len"(alCat("def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count\n", "    return 0 if v is None else (len(v.encode(\"utf-8\", \"surrogateescape\")) if isinstance(v, str) else len(v))\n")),
		"al_sub"(alCat("def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes\n", "    if not isinstance(s, str): return s[i:j]\n", "    return s.encode(\"utf-8\", \"surrogateescape\")[i:j].decode(\"utf-8\", \"surrogateescape\")\n")),
		"al_vec_ref"("def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error\n"),
		"al_map_get_or"(alCat("def al_map_get_or(m, k, d):  # preserves nil values when key is present\n", "    if not isinstance(m, dict): raise TypeError(\"map-get-or: expected map\")\n", "    return m[k] if k in m else d\n")),
		"al_map_fold"(alCat("def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry\n", "    if not callable(fn): raise TypeError(\"map-fold: expected function\")\n", "    if not isinstance(m, dict): raise TypeError(\"map-fold: expected map\")\n", "    acc = init\n", "    for k, v in m.items(): acc = fn(acc, k, v)\n", "    return acc\n")),
		"al_vec_get_or"(alCat("def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default\n", "    if not isinstance(v, list): raise TypeError(\"vec-get-or: expected vec\")\n", "    if type(i) is not int: raise TypeError(\"index must be an integer\")\n", "    k = i + len(v) if i < 0 else i\n", "    return v[k] if 0 <= k < len(v) else d\n")),
		"al_list_head_or"(alCat("def al_list_head_or(xs, d):  # head of list or default when empty\n", "    if xs is None: return d\n", "    if not isinstance(xs, (list, tuple)): raise TypeError(\"list-head-or: expected list\")\n", "    return d if len(xs) == 0 else xs[0]\n")),
		"al_wrap"("def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits\n"),
	)
}

// Emit JS or TypeScript implementations of the referenced `al_*` and `sym` helpers (BigInt
// arithmetic, UTF-8 byte strings, structural `equal`).
func xarPreludeJs(used any, ts any) any {
	a := func() any { if alTruthy(ts) { return ": any" }; return "" }()
	r := func() any { if alTruthy(ts) { return ": any" }; return "" }()
	return alCat(func() any { if alHas(used, "sym") { return alCat("const sym = (s", func() any { if alTruthy(ts) { return ": string" }; return "" }(), ")", func() any { if alTruthy(ts) { return ": symbol" }; return "" }(), " => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name\n") }; return "" }(), func() any { if alHas(used, "al_str") { return alCat("const al_str = (x", a, ")", func() any { if alTruthy(ts) { return ": string" }; return "" }(), " => (typeof x === \"symbol\" ? (Symbol.keyFor(x) ?? x.description ?? \"\") : (x === null ? \"nil\" : (x === true ? \"t\" : (x === false ? \"nil\" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n\n") }; return "" }(), func() any { if alHas(used, "al_truthy") { return alCat("const al_truthy = (x", a, ") => x !== null && x !== undefined && x !== false; // only nil is false (0, \"\", [] are true)\n") }; return "" }(), func() any { if alHas(used, "al_bool") { return alCat("const al_bool = (x", a, ")", r, " => (x ? true : null); // Alien predicates return true or null (nil)\n") }; return "" }(), func() any { if alHas(used, "al_or") { return alCat("const al_or = (a", a, ", b", a, ") => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand\n") }; return "" }(), func() any { if alHas(used, "al_eq") { return alCat("const al_eq = (a", a, ", b", a, ")", r, " => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)\n") }; return "" }(), func() any { if alHas(used, "al_equal") { return alCat("function al_equal(a", a, ", b", a, ")", r, " { // equal: structural (NaN != NaN even in shared containers); returns true or null\n", "  if (a === null || typeof a !== \"object\") return a === b ? true : null;\n", "  if (b === null || typeof b !== \"object\") return null;\n", "  if (Array.isArray(a) !== Array.isArray(b)) return null;\n", "  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;\n", "  if (a.constructor !== b.constructor) return null;\n", "  const ka = Object.keys(a), kb = Object.keys(b);\n", "  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;\n", "}\n") }; return "" }(), func() any { if (alHas(used, "al_at") || alHas(used, "al_len") || alHas(used, "al_sub")) { return alCat("function al_bytes(s", a, ")", r, " { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF\n", "  const out", func() any { if alTruthy(ts) { return ": number[]" }; return "" }(), " = [];\n", "  for (const ch of s) {\n", "    const c = ch.codePointAt(0)", func() any { if alTruthy(ts) { return "!" }; return "" }(), ";\n", "    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);\n", "    else for (const b of new TextEncoder().encode(ch)) out.push(b);\n", "  }\n", "  return Uint8Array.from(out);\n", "}\n") }; return "" }(), func() any {
		if (alHas(used, "al_idx") ||
			alHas(used, "al_at") ||
			alHas(used, "al_sub") ||
			alHas(used, "al_vec_ref") ||
			alHas(used, "al_vec_get_or")) {
			return alCat("function al_idx(i", a, ")", func() any { if alTruthy(ts) { return ": number" }; return "" }(), " { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien\n", "  if (typeof i !== \"bigint\") throw new TypeError(\"index must be an integer\");\n", "  return Number(i);\n", "}\n")
		} else {
			return ""
		}
	}(), func() any { if alHas(used, "al_at") { return alCat("function al_at(v", a, ", i", a, ")", r, " { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n", "  if (v === null) return null;\n", "  const b = typeof v === \"string\" ? al_bytes(v) : v; // strings are byte strings (UTF-8)\n", "  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);\n", "  if (k < 0 || k >= b.length) throw new Error(\"Index out of bounds\");\n", "  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_len") { return alCat("function al_len(v", a, ")", r, " { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)\n", "  if (v === null) return 0n;\n", "  return BigInt(typeof v === \"string\" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_sub") { return alCat("function al_sub(s", a, ", i", a, ", j", a, ")", r, " { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)\n", "  if (typeof s !== \"string\") return s.slice(al_idx(i), al_idx(j));\n", "  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_vec_ref") { return alCat("function al_vec_ref(v", a, ", i", a, ")", r, " { // negative i counts from the end; out of range is an error\n", "  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);\n", "  if (k < 0 || k >= v.length) throw new Error(\"Index out of bounds\");\n", "  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_map_get_or") { return alCat("function al_map_get_or(m", a, ", k", a, ", d", a, ")", r, " { // preserves nil values when key is present\n", "  if (!(m instanceof Map)) throw new TypeError(\"map-get-or: expected map\");\n", "  return m.has(k) ? m.get(k) : d;\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_map_fold") { return alCat("function al_map_fold(fn", a, ", init", a, ", m", a, ")", r, " { // unordered fold calling fn(acc, k, v) for each entry\n", "  if (typeof fn !== \"function\") throw new TypeError(\"map-fold: expected function\");\n", "  if (!(m instanceof Map)) throw new TypeError(\"map-fold: expected map\");\n", "  let acc = init;\n", "  for (const [k, v] of m.entries()) acc = fn(acc, k, v);\n", "  return acc;\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_vec_get_or") { return alCat("function al_vec_get_or(v", a, ", i", a, ", d", a, ")", r, " { // negative i counts from the end; out of range returns default\n", "  if (!Array.isArray(v)) throw new TypeError(\"vec-get-or: expected vec\");\n", "  const idx = al_idx(i);\n", "  const k = idx < 0 ? v.length + idx : idx;\n", "  return (k >= 0 && k < v.length) ? v[k] : d;\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_list_head_or") { return alCat("function al_list_head_or(xs", a, ", d", a, ")", r, " { // head of list or default\n", "  if (xs === null || xs === undefined) return d;\n", "  if (!Array.isArray(xs)) throw new TypeError(\"list-head-or: expected list\");\n", "  return xs.length === 0 ? d : xs[0];\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_int") { return alCat("function al_int(x", a, ")", r, " { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n", "  if (typeof x === \"bigint\") return x;\n", "  if (typeof x === \"number\") { if (!Number.isFinite(x)) throw new RangeError(\"int of a non-finite float\"); return BigInt(Math.trunc(x)); }\n", "  if (typeof x === \"string\") { const m = /^[ \\t\\n\\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }\n", "  throw new TypeError(\"int: unsupported operand\");\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_div") { return alCat("function al_div(a", a, ", b", a, ")", r, " { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error\n", "  if (typeof a === \"bigint\" && typeof b === \"bigint\") {\n", "    if (b === 0n) throw new Error(\"division by zero\");\n", "    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;\n", "  }\n", "  if (typeof a === \"number\" && typeof b === \"number\") return a / b;\n", "  throw new TypeError(\"Cannot mix integer and float operands\");\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_mod") { return alCat("function al_mod(a", a, ", b", a, ")", r, " { // integer floored modulo: result has the sign of b\n", "  if (typeof a !== \"bigint\" || typeof b !== \"bigint\") throw new TypeError(\"mod expects integer operands\");\n", "  if (b === 0n) throw new Error(\"division by zero\");\n", "  const m = a % b;\n", "  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;\n", "}\n") }; return "" }(), func() any { if alHas(used, "al_wrap") { return alCat("const al_wrap = (x", a, ")", r, " => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)\n") }; return "" }())
}

// Emit Rust semantics comments, the `AlienTruthy` truthiness rule behind `al_truthy`/`al_or`, and the
// `al_div`/`al_mod`/`al_wrap` helpers for any `al_*` calls present in the view.
func xarPreludeRust(used any) any {
	return alCat(func() any {
		if (alHas(used, "al_truthy") ||
			alHas(used, "al_or") ||
			alHas(used, "al_eq") ||
			alHas(used, "al_equal") ||
			alHas(used, "al_at") ||
			alHas(used, "al_vec_ref") ||
			alHas(used, "al_map_get_or") ||
			alHas(used, "al_map_fold") ||
			alHas(used, "al_vec_get_or") ||
			alHas(used, "al_list_head_or")) {
			return alCat("// al_truthy(v): false only for nil (0, \"\", empty vec are true); al_or(a, f): first non-nil\n", "// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end\n", "// al_vec_ref(v, i): negative i counts from the end, out of range is an error\n", "// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default\n")
		} else {
			return ""
		}
	}(), func() any { if alHas(used, "al_truthy") { return alCat("pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value\n", "impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }\n", "impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None\n", "impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien\n", "impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }\n", "impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }\n", "macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }\n", "alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);\n", "fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }\n") }; return "" }(), func() any { if alHas(used, "al_or") { return "fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand\n" }; return "" }(), func() any { if alHas(used, "al_vec_ref") { return "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }\n" }; return "" }(), func() any { if alHas(used, "al_div") { return "fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored\n" }; return "" }(), func() any { if alHas(used, "al_mod") { return "fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored\n" }; return "" }(), func() any { if alHas(used, "al_wrap") { return "fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits\n" }; return "" }())
}

// Definitions for exactly the al_* helpers that BODY calls (empty when none).
// Remove a specific helper name from a used-helper list (used to omit `sym` from Rust preludes).
func xarDropName(xs any, n any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), n) {
		return xarDropName(alTail(xs), n)
	} else {
		return alCons(alHead(xs), xarDropName(alTail(xs), n))
	}
}

// Emit the minimal prelude block defining every `al_*`/`sym` helper called in the rendered body,
// including transitive dependencies.
func xarRenderPrelude(body any, lang any) any {
	names0 := xarHelpersUsedLoop(xarHelperNames(), body, nil)
	names1 := func() any { if (alEqual(lang, "py") && alTruthy(xarStrContainsP(body, "_AlSym"))) { return alCons("sym", names0) }; return names0 }()
	names := func() any { if alEqual(lang, "rust") { return xarDropName(names1, "sym") }; return names1 }()
	t15Pre := xarT15PjtrPrelude(body, lang)
	t21Pre := xarT21PjtrPrelude(body, lang)
	if (names == nil) {
		return alCat(t15Pre, t21Pre)
	} else {
		nset := xarListToSet(names)
		used0 := func() any { if alHas(nset, "al_or") { return alPut(nset, "al_truthy", true) }; return nset }()
		used := func() any {
			if (alHas(used0, "al_at") ||
				alHas(used0, "al_sub") ||
				alHas(used0, "al_vec_ref") ||
				alHas(used0, "al_vec_get_or")) {
				return alPut(used0, "al_idx", true)
			} else {
				return used0
			}
		}()
		cmt := func() any { if alEqual(lang, "py") { return "# " }; return "// " }()
		code := func() any {
			if alEqual(lang, "py") {
				return xarPreludePy(used)
			} else if alEqual(lang, "js") {
				return xarPreludeJs(used, nil)
			} else if alEqual(lang, "ts") {
				return xarPreludeJs(used, true)
			} else {
				return xarPreludeRust(used)
			}
		}()
		return alCat(t15Pre, t21Pre, cmt, "Alien semantics helpers used below\n", code, xarPjtrFpxPrelude(used, lang))
	}
}

// Parenthesize negative literals or unbracketed compound expressions before attaching method/indexing
// suffixes.
func xarWrapRecv(s any) any {
	n := alLen(s)
	if (n == 0) {
		return "()"
	} else {
		c0 := alAt(s, 0)
		if ((c0 == 45) ||
			(alTruthy(xarStrContainsP(s, " ")) &&
				(!(alTruthy(xarBalancedWrapP(s, 40, 41)))) &&
				(!(alTruthy(xarBalancedWrapP(s, 91, 93)))))) {
			return alCat("(", s, ")")
		} else {
			return s
		}
	}
}

// Host literal for an f64: finite values print as their shortest round-trip text; +-inf (an overflowing literal such
// as 1e999) and NaN have no bare-text form in any target language.
func xarF64Lit(x any, lang any) any {
	t0 := alStr(x)
	if (!(x == x)) {
		return xarLangCase(lang, "float('nan')", "NaN", "f64::NAN")
	} else if alEqual(t0, "inf") {
		return xarLangCase(lang, "float('inf')", "Infinity", "f64::INFINITY")
	} else if alEqual(t0, "-inf") {
		return xarLangCase(lang, "(-float('inf'))", "(-Infinity)", "f64::NEG_INFINITY")
	} else {
		return t0
	}
}

// Render an integer or f64 literal using BigInt `n` suffixes in JS/TS and finite/NaN/Inf host syntax
// for floats.
func xarNumLit(x any, lang any) any {
	if f64p(x) {
		return xarF64Lit(x, lang)
	} else if (alEqual(lang, "js") || alEqual(lang, "ts")) {
		return xarRenderIntLit(x, lang)
	} else {
		return alStr(x)
	}
}

// Return true only for finite `f64` values (excluding NaN, `inf`, and `-inf`) that are valid in
// native match/case patterns.
func xarFiniteF64P(x any) any {
	return alAnd(
		f64p(x),
		func() any {
			return alAnd(
				(x == x),
				func() any {
					return func() any {
						s := alStr(x)
						return ((!(alEqual(s, "inf"))) && (!(alEqual(s, "-inf"))))
					}()
				},
			)
		},
	)
}

// Render a quoted proper list as a host list/vec literal, or fold an improper dotted tail into nested
// `cons(...)` calls.
func xarRenderQuoteList(xs any, lang any, acc any) any {
	if (xs == nil) {
		items := reverse(acc)
		return xarFmtDelim(
			func() any { if alEqual(lang, "rust") { return "vec![" }; return "[" }(),
			"]",
			items,
			xarLangUnit(lang),
			nil,
			100,
		)
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarRenderQuoteList(alTail(xs), lang, alCons(xarRenderQuote(alHead(xs), lang), acc))
	} else {
		rhead := xarRenderQuote(xs, lang)
		rrev := acc
		return xarFoldConsPair(rrev, rhead)
	}
}

// Fold reversed leading elements of a dotted pair onto a rendered tail string via nested `cons(head,
// tail)`.
func xarFoldConsPair(ritems any, tailStr any) any {
	if (ritems == nil) {
		return tailStr
	} else {
		return xarFoldConsPair(alTail(ritems), alCat("cons(", alHead(ritems), ", ", tailStr, ")"))
	}
}

// Render a scalar quoted Alien datum into Py/JS/TS/Rust syntax.
// local
func xarRenderQuoteAtom(q any, lang any) string {
	if (q == nil) {
		return xarLitNil(lang)
	} else if alEq(q, true) {
		return xarLitTrue(lang)
	} else if numberp(q) {
		return xarRenderIntLit(q, lang)
	} else if f64p(q) {
		return xarF64Lit(q, lang)
	} else if stringp(q) {
		return xarEscapeStr(q)
	} else if symbolp(q) {
		return alCat("sym(", xarEscapeStr(alStr(q)), ")")
	} else {
		return xarEscapeStr(formatSexp(q))
	}
}

// Render any quoted Alien datum (nil, bool, int, float, string, interned `sym(...)`, vector, list, or
// dotted pair) into host syntax iteratively without stack overflow or O(D^3) indentation blowup.
func xarRenderQuote(q any, lang any) any {
	opn := func() any { if alEqual(lang, "rust") { return "vec![" }; return "[" }()
	u := xarLangUnit(lang)
	cfg := []any{opn, "]", opn, "]", alCat(opn, "]"), alSym("cons"), "cons(", ", ", ")"}
	return xarRenderQuoteIter(
		q,
		func(a any) any {
			return xarRenderQuoteAtom(a, lang)
		},
		func(items any, _isVec any) any {
			return xarFmtDelim(opn, "]", items, u, nil, 100)
		},
		cfg,
	)
}

// Render a quasiquoted list into host list/vec syntax, expanding top-level splices as `*expr`/`...expr`
// in Py/JS/TS or `unquote_splicing(expr)` in Rust and improper tails via `cons(...)`.
func xarRenderQqList(xs any, env any, stbl any, lang any, depth any, proper any, acc any) any {
	if (xs == nil) {
		inner := stringJoin(reverse(acc), ", ")
		if alEqual(lang, "rust") {
			return alCat("vec![", inner, "]")
		} else {
			return alCat("[", inner, "]")
		}
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		it := alHead(xs)
		el := func() any {
			if ((depth == 1) &&
				alTruthy(proper) &&
				pairp(it) &&
				symbolp(alHead(it)) &&
				alEq(alHead(it), alSym("unquote-splicing")) &&
				pairp(alTail(it))) {
				es := xarRenderExpr(alHead(alTail(it)), env, stbl, lang)
				if alEqual(lang, "py") {
					return alCat("*", xarWrapRecv(es))
				} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
					return alCat("...", xarWrapRecv(es))
				} else {
					return alCat("unquote_splicing(", es, ")")
				}
			} else {
				return xarRenderQq(it, env, stbl, lang, depth)
			}
		}()
		return xarRenderQqList(alTail(xs), env, stbl, lang, depth, proper, alCons(el, acc))
	} else {
		return xarFoldConsPair(acc, xarRenderQq(xs, env, stbl, lang, depth))
	}
}

// Render a quasiquoted template while tracking nesting depth so `unquote`/`unquote-splicing` evaluate
// only at depth 1 and quoted data never gets misparsed as host code.
func xarRenderQq(q any, env any, stbl any, lang any, depth any) any {
	if ((q == nil) || alEq(q, true) || numberp(q) || f64p(q) || stringp(q) || symbolp(q)) {
		return xarRenderQuote(q, lang)
	} else if vecp(q) {
		return xarRenderQqList(xarVecToList(q), env, stbl, lang, depth, true, nil)
	} else if pairp(q) {
		if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote")) && pairp(alTail(q))) {
			if (depth == 1) {
				return xarRenderExpr(alHead(alTail(q)), env, stbl, lang)
			} else {
				inner := xarRenderQq(alHead(alTail(q)), env, stbl, lang, alWrap((depth - 1)))
				if alEqual(lang, "rust") {
					return alCat("vec![sym(\"unquote\"), ", inner, "]")
				} else {
					return alCat("[sym(\"unquote\"), ", inner, "]")
				}
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote-splicing")) && pairp(alTail(q))) {
			if (depth == 1) {
				return alCat("unquote_splicing(", xarRenderExpr(alHead(alTail(q)), env, stbl, lang), ")")
			} else {
				inner := xarRenderQq(alHead(alTail(q)), env, stbl, lang, alWrap((depth - 1)))
				if alEqual(lang, "rust") {
					return alCat("vec![sym(\"unquote-splicing\"), ", inner, "]")
				} else {
					return alCat("[sym(\"unquote-splicing\"), ", inner, "]")
				}
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("quasiquote")) && pairp(alTail(q))) {
			inner := xarRenderQq(alHead(alTail(q)), env, stbl, lang, alWrap((depth + 1)))
			if alEqual(lang, "rust") {
				return alCat("vec![sym(\"quasiquote\"), ", inner, "]")
			} else {
				return alCat("[sym(\"quasiquote\"), ", inner, "]")
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
			return xarRenderQqList(alTail(q), env, stbl, lang, depth, xarProperListP(alTail(q)), nil)
		} else {
			return xarRenderQqList(q, env, stbl, lang, depth, xarProperListP(q), nil)
		}
	} else {
		return xarEscapeStr(formatSexp(q))
	}
}

// Render a list of argument expressions into host syntax strings in evaluation order.
func xarRenderExprList(xs any, env any, stbl any, lang any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarRenderExprList(
			alTail(xs),
			env,
			stbl,
			lang,
			alCons(xarRenderExpr(alHead(xs), env, stbl, lang), acc),
		)
	} else {
		return reverse(alCons(xarRenderExpr(xs, env, stbl, lang), acc))
	}
}

// Map arithmetic, bitwise, comparison, and boolean builtins to their target-language infix operator
// token.
func xarInfixOp(hn any, lang any) any {
	return xarPjtrMStrCase(
		hn,
		("+"("fx+", "f64+"))("+"),
		("-"("fx-", "f64-"))("-"),
		("*"("fx*", "f64*"))("*"),
		"/"("fx/")(func() any { if alEqual(lang, "py") { return "//" }; return "/" }()),
		"f64/"("/"),
		"mod"("fxmod")("%"),
		"fxand"("&"),
		"fxor"("|"),
		"fxxor"("^"),
		"fxshl"("<<"),
		"fxshr"(">>"),
		("<"("fx<", "f64<"))("<"),
		("<="("fx<=", "f64<="))("<="),
		(">"("fx>", "f64>"))(">"),
		(">="("fx>=", "f64>="))(">="),
		("="("fx=", "f64=", "eq", "equal"))(func() any { if alTruthy(xarStrEq2(lang, "js", "ts")) { return "===" }; return "==" }()),
		"and"(func() any { if alEqual(lang, "py") { return "and" }; return "&&" }()),
		"or"(func() any { if alEqual(lang, "py") { return "or" }; return "||" }()),
		else_(nil),
	)
}

// Render an infix operator expression and apply 61-bit `al_wrap` when the head is a wrapping fixnum
// op.
func xarRenderInfix(hn any, args any, env any, stbl any, lang any) any {
	s := xarRenderInfixRaw(hn, args, env, stbl, lang)
	if (alTruthy(xarFxWrapOpP(hn)) && (xarProperListLen(args) >= 1)) {
		return xarFxWrap(s)
	} else {
		return s
	}
}

// Left-fold a floored helper call: (/ a b c) -> al_div(al_div(a, b), c)
func xarRenderHelperFold(fn any, vals any, acc any) any {
	if (vals == nil) {
		return acc
	} else {
		return xarRenderHelperFold(fn, alTail(vals), alCat(fn, "(", acc, ", ", alHead(vals), ")"))
	}
}

// Expand a 3+ operand comparison into pairwise `&&` conjunctions for JS/TS/Rust (Rust forbids chained `<`; JS/TS mis-evaluate them).
// local
func xarRenderCmpChain(op string, vals any, acc any) string {
	if ((vals == nil) || (alTail(vals) == nil)) {
		return alCat("(", stringJoin(reverse(acc), " && "), ")")
	} else {
		return xarRenderCmpChain(
			op,
			alTail(vals),
			alCons(alCat("(", alHead(vals), " ", op, " ", alHead(alTail(vals)), ")"), acc),
		)
	}
}

// Render 0-ary identity, unary negation/pass-through, or n-ary parenthesized infix chains for
// operator builtins.
func xarRenderInfixRaw(hn any, args any, env any, stbl any, lang any) any {
	op := xarInfixOp(hn, lang)
	n := xarProperListLen(args)
	if (n == 0) {
		return xarPjtrMStrCase(
			hn,
			"+"("fx+")(xarRenderIntLit(0, lang)),
			"f64+"("0.0"),
			"*"("fx*")(xarRenderIntLit(1, lang)),
			"f64*"("1.0"),
			"and"(xarLitTrue(lang)),
			"or"(xarLitNil(lang)),
			else_(alCat(xarSanitizeIdent(hn, lang, xarEnvKw(env)), "()")),
		)
	} else if (n == 1) {
		a0 := xarRenderExpr(alHead(args), env, stbl, lang)
		if alTruthy(xarPjtrMStrIn(hn, "-", "fx-", "f64-")) {
			return alCat("(-", xarWrapRecv(a0), ")")
		} else if alTruthy(xarPjtrMStrIn(hn, "+", "fx+", "f64+", "*", "fx*", "f64*", "and", "or")) {
			return a0
		} else {
			return alCat(xarSanitizeIdent(hn, lang, xarEnvKw(env)), "(", a0, ")")
		}
	} else if (alTruthy(xarStrEq2(hn, "fxshl", "fxshr")) && (n == 2)) {
		a0 := xarRenderExpr(alHead(args), env, stbl, lang)
		a1Ast := alHead(alTail(args))
		a1 := xarRenderExpr(a1Ast, env, stbl, lang)
		rhs := func() any { if (numberp(a1Ast) && (a1Ast >= 0) && (a1Ast <= 63)) { return a1 }; return alCat("(", a1, " & ", xarRenderIntLit(63, lang), ")") }()
		return alCat("(", a0, " ", op, " ", rhs, ")")
	} else if (alTruthy(xarCmpHeadP(hn)) && (n >= 3) && (!(alEqual(lang, "py")))) {
		return xarRenderCmpChain(op, xarRenderExprList(args, env, stbl, lang, nil), nil)
	} else {
		return alCat("(", stringJoin(xarRenderExprList(args, env, stbl, lang, nil), alCat(" ", op, " ")), ")")
	}
}

// Tail-recursively lower a value-position `(cond ...)` into O(N)-assembled host ternary/if-expressions.
// local
func xarRenderCondExprTail(clauses any, env any, stbl any, lang any, revPfxs XarStrlist, sfxs XarStrlist) string {
	if (!pairp(clauses)) {
		return bytesConcat(xarChainRevAppend(revPfxs, alCons(xarLitNil(lang), sfxs)))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderCondExprTail(rem, env, stbl, lang, revPfxs, sfxs)
		} else {
			test := alHead(cl)
			body := alTail(cl)
			bexpr := func() any {
				if (body == nil) {
					return xarRenderExpr(test, env, stbl, lang)
				} else if (alTail(body) == nil) {
					return xarRenderExpr(alHead(body), env, stbl, lang)
				} else {
					return xarRenderPrognExpr(body, env, stbl, lang)
				}
			}()
			if ((alEq(test, true) && (alGet(xarEnvRmap(env), "t") == nil)) ||
				(pairp(test) && alEq(alHead(test), alSym("quote")) && alEq(alHead(alTail(test)), true))) {
				return bytesConcat(xarChainRevAppend(revPfxs, alCons(bexpr, sfxs)))
			} else {
				tc := xarRenderCond(test, env, stbl, lang)
				pfx := xarLangCase(
					lang,
					alCat("(", bexpr, " if ", tc, " else "),
					alCat("(", tc, " ? ", bexpr, " : "),
					alCat("(if ", tc, " { ", bexpr, " } else { "),
				)
				sfx := xarLangCase(lang, ")", ")", " })")
				return xarRenderCondExprTail(rem, env, stbl, lang, alCons(pfx, revPfxs), alCons(sfx, sfxs))
			}
		}
	}
}

// Lower a value-position `(cond ...)` into nested host ternary/if-expressions with Alien truthiness.
func xarRenderCondExprLoop(clauses any, env any, stbl any, lang any) any {
	return xarRenderCondExprTail(clauses, env, stbl, lang, nil, nil)
}

// Lower a value-position `(progn ...)` into a Python tuple-slice `(...)[-1]`, JS IIFE, or Rust block
// expression.
func xarRenderPrognExpr(exprs any, env any, stbl any, lang any) any {
	if (exprs == nil) {
		return xarLitNil(lang)
	} else if (alTail(exprs) == nil) {
		return xarRenderExpr(alHead(exprs), env, stbl, lang)
	} else {
		return xarLangCase(
			lang,
			func() any {
				vals := xarRenderExprList(exprs, env, stbl, lang, nil)
				return alCat("(", stringJoin(vals, ", "), ")[-1]")
			}(),
			func() any {
				bstr := xarRenderStmts(exprs, "ret", 1, env, stbl, lang, nil)
				return alCat("(() => {\n", bstr, "})()")
			}(),
			func() any {
				bstr := xarRenderStmts(exprs, "ret", 1, env, stbl, lang, nil)
				return alCat("{\n", bstr, "}")
			}(),
		)
	}
}

// Allocate unique Python lambda parameter names for `mv-let`/`bind` targets so duplicate binders stay
// valid Python.
func xarPyBindUnique(syms any, env any, lang any, acc any) (any, any) {
	if (syms == nil) {
		return reverse(acc), env
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(syms))
		nm, env2 := xarEnvAllocWild(sym, env, lang, true)
		return xarPyBindUnique(alTail(syms), env2, lang, alCons(nm, acc))
	}
}

// Evaluate `let` RHS expressions against the outer scope while allocating fresh Python lambda
// parameters for parallel binding.
func xarPyLetExprPrep(bnds any, outerEnv any, env any, stbl any, accPs any, accAs any) (any, any, any) {
	if (bnds == nil) {
		return reverse(accPs), reverse(accAs), env
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarRenderExpr(rhs, outerEnv, stbl, "py")
		sym, _, _ := xarSplitLetLhs(lhs)
		nm, env2 := xarEnvAllocWild(sym, env, "py", true)
		return xarPyLetExprPrep(alTail(bnds), outerEnv, env2, stbl, alCons(nm, accPs), alCons(rstr, accAs))
	}
}

// Format an immediately invoked Python lambda inline when short, or across indented lines when long.
func xarPyFmtIifeLambda(psS string, bodyS string, argS string) string {
	inline := alCat("(lambda ", psS, ": ", bodyS, ")(", argS, ")")
	if ((alLen(inline) <= 96) && (stringFind(inline, "\n", 0) < 0)) {
		return inline
	} else {
		return alCat("(\n    lambda ", psS, ":\n        ", xarIndentCont(bodyS, "        "), "\n)(", xarIndentCont(argS, "    "), ")")
	}
}

// Tail-recursively peel nested single-form Python expression `(let ...)`/`(let* ...)` chains into O(N) IIFE frames.
// local
func xarPyLetChainBody(body any, env any, stbl any, frames any) string {
	if (pairp(body) &&
		(alTail(body) == nil) &&
		pairp(alHead(body)) &&
		symbolp(caar(body)) &&
		pairp(cdar(body)) &&
		(alGet(xarEnvRmap(env), alStr(caar(body))) == nil)) {
		e := alHead(body)
		hn := alStr(alHead(e))
		args := alTail(e)
		bnds := alHead(args)
		ebody := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
		if alEqual(hn, "let") {
			return xarPyLetExprTail(bnds, ebody, env, stbl, frames)
		} else if alEqual(hn, "let*") {
			return xarPyLetstarExprTail(bnds, ebody, env, stbl, frames)
		} else {
			return xarPyIifeChain(frames, xarRenderPrognExpr(body, env, stbl, "py"))
		}
	} else {
		return xarPyIifeChain(frames, xarRenderPrognExpr(body, env, stbl, "py"))
	}
}

// Tail-recursively lower Python expression `(let ...)` onto accumulated IIFE frames.
// local
func xarPyLetExprTail(bnds any, body any, env any, stbl any, frames any) string {
	if ((!alTruthy(xarProperListP(bnds))) || (bnds == nil)) {
		return xarPyLetChainBody(body, env, stbl, frames)
	} else {
		ps, as, env2 := xarPyLetExprPrep(bnds, env, env, stbl, nil, nil)
		return xarPyLetChainBody(
			body,
			env2,
			stbl,
			alCons([]any{stringJoin(ps, ", "), stringJoin(as, ", ")}, frames),
		)
	}
}

// Lower expression-position `(let ...)` in Python to an immediately invoked lambda preserving
// parallel binding semantics.
func xarPyLetExpr(bnds any, body any, env any, stbl any) any {
	return xarPyLetExprTail(bnds, body, env, stbl, nil)
}

// Tail-recursively lower Python expression `(let* ...)` bindings onto accumulated IIFE frames.
// local
func xarPyLetstarExprTail(bnds any, body any, env any, stbl any, frames any) string {
	if ((bnds == nil) || (!pairp(bnds))) {
		return xarPyLetChainBody(body, env, stbl, frames)
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarRenderExpr(rhs, env, stbl, "py")
		sym, _, _ := xarSplitLetLhs(lhs)
		nm, env2 := xarEnvAllocWild(sym, env, "py", true)
		return xarPyLetstarExprTail(alTail(bnds), body, env2, stbl, alCons([]any{nm, rstr}, frames))
	}
}

// Lower expression-position `(let* ...)` in Python to nested immediately invoked lambdas preserving
// sequential scoping.
func xarPyLetstarExpr(bnds any, body any, env any, stbl any) any {
	return xarPyLetstarExprTail(bnds, body, env, stbl, nil)
}

// Lower expression-position `(mv-let ...)`/`(bind ...)` in Python via direct call for 1-var or starred tuple unpacking for multi-var.
func xarPyMvletExpr(vars any, prod any, body any, env any, stbl any) any {
	pstr := xarRenderExpr(prod, env, stbl, "py")
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		return alCat("(", pstr, ", ", xarRenderPrognExpr(body, env, stbl, "py"), ")[-1]")
	} else {
		ps, env2 := xarPyBindUnique(vars, env, "py", nil)
		bstr := xarRenderPrognExpr(body, env2, stbl, "py")
		if (alTail(ps) == nil) {
			return xarPyFmtIifeLambda(alHead(ps), bstr, pstr)
		} else {
			return xarPyFmtIifeLambda(stringJoin(ps, ", "), bstr, alCat("*(", pstr, ")"))
		}
	}
}

// The default clause of `case` is keyed `else` or `t` (`otherwise` is an ordinary key in Alien).
func xarCaseDefaultP(kpat any) any {
	return (alEq(kpat, alSym("else")) || alEq(kpat, true))
}

// A clause key of nil is an empty key list: it never matches (Alien `case`). Reject improper key
// lists cleanly instead of crashing downstream iterators.
func xarCaseKeys(kpat any) any {
	if (kpat == nil) {
		return nil
	} else if pairp(kpat) {
		if alTruthy(xarProperListP(kpat)) {
			return kpat
		} else {
			panic("case clause key list must be a proper list")
		}
	} else {
		return []any{kpat}
	}
}

// Build a Python `or`-chain comparing a `case` key temporary against all keys in a clause (or `False`
// for an empty key list).
func xarPyCaseKeyCond(kvar any, keys any, env any) any {
	if (!pairp(keys)) {
		return "False"
	} else {
		checks := xarPyCaseKeyChecks(kvar, keys, env, nil)
		return stringJoin(checks, " or ")
	}
}

// Build individual `kvar == <quoted-key>` equality checks for a Python expression-mode `case` clause.
func xarPyCaseKeyChecks(kvar any, keys any, env any, acc any) any {
	if (!pairp(keys)) {
		return reverse(acc)
	} else {
		kstr := xarRenderQuote(alHead(keys), "py")
		return xarPyCaseKeyChecks(
			kvar,
			alTail(keys),
			env,
			alCons(alCat("al_equal(", kvar, ", ", kstr, ")"), acc),
		)
	}
}

// Tail-recursively lower expression-position `(case ...)` in Python into O(N)-assembled ternary chains.
// local
func xarPyCaseExprTail(kvar any, clauses any, env any, stbl any, revPfxs XarStrlist, sfxs XarStrlist) string {
	if (!pairp(clauses)) {
		return bytesConcat(xarChainRevAppend(revPfxs, alCons("None", sfxs)))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarPyCaseExprTail(kvar, rem, env, stbl, revPfxs, sfxs)
		} else {
			kpat := alHead(cl)
			body := alTail(cl)
			bstr := xarRenderPrognExpr(body, env, stbl, "py")
			if alTruthy(xarCaseDefaultP(kpat)) {
				return bytesConcat(xarChainRevAppend(revPfxs, alCons(bstr, sfxs)))
			} else {
				keys := xarCaseKeys(kpat)
				condS := xarPyCaseKeyCond(kvar, keys, env)
				return xarPyCaseExprTail(
					kvar,
					rem,
					env,
					stbl,
					alCons(alCat("(", bstr, " if ", condS, " else "), revPfxs),
					alCons(")", sfxs),
				)
			}
		}
	}
}

// Lower expression-position `(case ...)` in Python to nested ternary expressions respecting
// `else`/`t` defaults.
func xarPyCaseExprLoop(kvar any, clauses any, env any, stbl any) any {
	return xarPyCaseExprTail(kvar, clauses, env, stbl, nil, nil)
}

// Format untyped lambda parameters with target-native variadic prefixes (`*xs` in Py, `...xs` in JS/TS).
func xarFmtUntypedParams(ps any, hasRest any, lang any, acc any) any {
	if (ps == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(ps)
		isLast := (alTail(ps) == nil)
		entry := func() any {
			if (alTruthy(hasRest) && alTruthy(isLast) && alEqual(lang, "py")) {
				return alCat("*", nm)
			} else if (alTruthy(hasRest) && alTruthy(isLast) && alTruthy(xarStrEq2(lang, "js", "ts"))) {
				return alCat("...", nm)
			} else {
				return nm
			}
		}()
		return xarFmtUntypedParams(alTail(ps), hasRest, lang, alCons(entry, acc))
	}
}

// Format TypeScript typed lambda parameters, defaulting untyped parameters to `any` and handling trailing `&rest`.
func xarFmtTsLambdaParams(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		et := func() any { if (ty == nil) { return "any" }; return ty }()
		isRest := alAnd(hasRest, func() any { return (alTail(pnames) == nil) })
		entry := func() any {
			if alTruthy(isRest) {
				arr := func() any {
					if (alTruthy(xarStrContainsP(et, "=>")) ||
						alTruthy(xarStrContainsP(et, " | ")) ||
						((alLen(et) >= 9) && alEqual(alSub(et, 0, 9), "readonly "))) {
						return alCat("readonly (", et, ")[]")
					} else {
						return alCat("readonly ", et, "[]")
					}
				}()
				return alCat("...", nm, ": ", arr)
			} else {
				return alCat(nm, ": ", et)
			}
		}()
		return xarFmtTsLambdaParams(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Format Rust closure parameters with optional `: Type` annotations, leaving untyped parameters inferred.
func xarFmtRustLambdaParams(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		isRest := alAnd(hasRest, func() any { return (alTail(pnames) == nil) })
		entry := func() any {
			if (ty == nil) {
				return nm
			} else if alTruthy(isRest) {
				return alCat(nm, ": Vec<", ty, ">")
			} else {
				return alCat(nm, ": ", ty)
			}
		}()
		return xarFmtRustLambdaParams(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Render an anonymous `(lambda ((x T) y) [-> RetType] body...)` as a Python lambda, JS/TS arrow function, or Rust closure.
func xarRenderLambdaExpr(params any, rest any, env any, stbl any, lang any) any {
	hasRet, rawRet, body := xarSplitDefunBody(rest)
	stblP := xarStblRustDyn(stbl, lang)
	ps, ptys, hasRest, env2 := xarBindTypedParamsLoop(params, env, stblP, lang, nil, nil)
	retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblP, xarEffTpset(nil, stblP), xarEnvToModCtx(env)) }; return alValues(nil, nil, nil) }()
	if alEqual(lang, "py") {
		pstr := xarFmtUntypedParams(ps, hasRest, lang, nil)
		bstr := xarRenderPrognExpr(body, env2, stbl, lang)
		return alCat("(lambda ", pstr, ": ", bstr, ")")
	} else if alEqual(lang, "js") {
		pstr := xarFmtUntypedParams(ps, hasRest, lang, nil)
		b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
		bstr := xarRenderStmts(b1, "ret", 1, env2, stbl, lang, nil)
		return alCat("((", pstr, ") => {\n", bstr, "})")
	} else if alEqual(lang, "ts") {
		typed := alOr(hasRet, func() any { return xarAnyBoundsP(ptys) })
		pstr := func() any { if alTruthy(typed) { return xarFmtTsLambdaParams(ps, ptys, hasRest, nil) }; return xarFmtUntypedParams(ps, hasRest, lang, nil) }()
		rstr := func() any { if alTruthy(hasRet) { return alCat(": ", xarRenderTypeIn(retTyExpr, "ts", xarEnvKw(env), env2, stbl)) }; return "" }()
		b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
		bstr := xarRenderStmts(b1, "ret", 1, env2, xarT15PjtrLambdaTys(stbl, params, "ts"), lang, nil)
		return alCat("((", pstr, ")", rstr, " => {\n", bstr, "})")
	} else {
		typed := alOr(hasRet, func() any { return xarAnyBoundsP(ptys) })
		pstr := func() any { if alTruthy(typed) { return xarFmtRustLambdaParams(ps, ptys, hasRest, nil) }; return xarFmtUntypedParams(ps, hasRest, lang, nil) }()
		rstr := func() any { if alTruthy(hasRet) { return alCat(" -> ", xarRenderTypeIn(retTyExpr, "rust", xarEnvKw(env), env2, stblP)) }; return "" }()
		stblB := xarStblLambdaTys(stbl, params, "rust")
		b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
		bstr := xarRenderStmts(b1, "ret", 1, env2, stblB, lang, nil)
		return alCat("(|", pstr, "|", rstr, " {\n", bstr, "})")
	}
}

// Lower compound special forms (`let`, `let*`, `mv-let`, `case`, `match`, `recv-match`, `progn`,
// `cond`, `lambda`, `error`, `catch-return`) in expression position.
func xarRenderCompoundExpr(expr any, env any, stbl any, lang any) any {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	if (alTruthy(xarPjtrMStrIn(hn, "let", "par-let", "let*", "mv-let", "bind", "case", "match", "recv-match")) ||
		alTruthy(xarMonadicFormP(expr))) {
		badArity := alAnd(
			(!alTruthy(xarMonadicFormP(expr))),
			func() any {
				return func() any { if alTruthy(xarStrEq2(hn, "mv-let", "bind")) { return (!(pairp(args) && pairp(alTail(args)))) }; return (!pairp(args)) }()
			},
		)
		if alTruthy(badArity) {
			return xarLitNil(lang)
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			bstr := xarRenderStmts([]any{expr}, "ret", 1, env, stbl, lang, nil)
			return alCat("(() => {\n", bstr, "})()")
		} else if alEqual(lang, "rust") {
			bstr := xarRenderStmts([]any{expr}, "ret", 1, env, stbl, lang, nil)
			return alCat("{\n", bstr, "}")
		} else if alTruthy(xarMonadicFormP(expr)) {
			return xarPyMonadicExpr(expr, env, stbl)
		} else if alTruthy(xarStrEq2(hn, "let", "par-let")) {
			return xarPyLetExpr(alHead(args), alTail(args), env, stbl)
		} else if alEqual(hn, "let*") {
			return xarPyLetstarExpr(alHead(args), alTail(args), env, stbl)
		} else if alTruthy(xarStrEq2(hn, "mv-let", "bind")) {
			return xarPyMvletExpr(alHead(args), alHead(alTail(args)), alTail(alTail(args)), env, stbl)
		} else if alEqual(hn, "case") {
			kv, env2 := xarEnvAlloc(alSym("__xar_k"), env, "py", true)
			kstr := xarRenderExpr(alHead(args), env, stbl, "py")
			bodyS := xarPyCaseExprLoop(kv, alTail(args), env2, stbl)
			return alCat("(lambda ", kv, ": ", bodyS, ")(", kstr, ")")
		} else if alEqual(hn, "match") {
			isAdt := xarMatchAdtInP(alTail(args), env, stbl)
			mv, env2 := xarEnvAlloc(alSym("__xar_m"), env, "py", true)
			mstr := xarRenderExpr(alHead(args), env, stbl, "py")
			bodyS := xarPyMatchExprLoop(mv, alTail(args), env2, stbl, isAdt)
			return alCat("(lambda ", mv, ": ", bodyS, ")(", mstr, ")")
		} else {
			return xarPyRecvMatchExpr(args, env, stbl)
		}
	} else if alTruthy(xarStrEq2(hn, "progn", "with-arena")) {
		return xarRenderPrognExpr(args, env, stbl, lang)
	} else if alEqual(hn, "cond") {
		return xarRenderCondExprLoop(args, env, stbl, lang)
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			return xarRenderLambdaExpr(alHead(args), alTail(args), env, stbl, lang)
		} else {
			return xarRenderLambdaExpr(nil, nil, env, stbl, lang)
		}
	} else if alEqual(hn, "error") {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		argS := func() any { if (vals == nil) { return "\"error\"" }; return stringJoin(vals, ", ") }()
		if alEqual(lang, "py") {
			return alCat("raise_err(", argS, ")")
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat("(() => { throw new Error(", argS, "); })()")
		} else {
			return alCat("panic!(\"{}\", ", alListHeadOr(vals, "\"error\""), ")")
		}
	} else if alEqual(hn, "catch-return") {
		if alTruthy(xarStrEq2(lang, "js", "ts")) {
			bstr := xarRenderStmts([]any{expr}, "ret", 1, env, stbl, lang, nil)
			return alCat("(() => {\n", bstr, "})()")
		} else {
			bstr := xarRenderPrognExpr(args, env, stbl, lang)
			if alEqual(lang, "py") {
				return alCat("catch_return(lambda: ", bstr, ")")
			} else {
				return alCat("catch_return(|| ", bstr, ")")
			}
		}
	} else if alEqual(hn, "return-val") {
		vstr := func() any { if (args == nil) { return xarLitNil(lang) }; return xarRenderExpr(alHead(args), env, stbl, lang) }()
		return alCat("return_val(", vstr, ")")
	} else {
		return xarLitNil(lang)
	}
}

// Group flat `(map k1 v1 k2 v2 ...)` arguments into Python `k: v`, JS `[k, v]`, or Rust `(k, v)` map
// literal entries.
func xarRenderMapPairs(vals XarStrlist, lang string, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		k := alHead(vals)
		v := alListHeadOr(alTail(vals), xarLitNil(lang))
		rem := func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }()
		pairS := xarLangCase(lang, alCat(k, ": ", v), alCat("[", k, ", ", v, "]"), alCat("(", k, ", ", v, ")"))
		return xarRenderMapPairs(rem, lang, alCons(pairS, acc))
	}
}

// Render a `(map ...)` constructor as a Python dict, JS/TS `new Map(...)`, or Rust
// `HashMap::from(...)`.
func xarRenderMapExpr(args any, env any, stbl any, lang any) any {
	if (args == nil) {
		return xarLangCase(lang, "{}", "new Map()", "HashMap::new()")
	} else {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		pairs := xarRenderMapPairs(vals, lang, nil)
		u := xarLangUnit(lang)
		return xarLangCase(
			lang,
			xarFmtDelim("{", "}", pairs, u, nil, 96),
			xarFmtDelim(
				func() any { if alEqual(lang, "ts") { return "new Map<any, any>([" }; return "new Map([" }(),
				"])",
				pairs,
				u,
				nil,
				96,
			),
			xarFmtDelim("HashMap::from([", "])", pairs, u, nil, 96),
		)
	}
}

// Wrap recursive ADT constructor arguments in `Box::new(...)` for Rust enum variants that
// self-reference.
func xarWrapRustBoxArgs(vals any, selfFlags any, acc any) any {
	if (vals == nil) {
		return reverse(acc)
	} else {
		v := alHead(vals)
		isSelf := alAnd(pairp(selfFlags), func() any { return alHead(selfFlags) })
		nv := func() any { if alTruthy(isSelf) { return alCat("Box::new(", v, ")") }; return v }()
		remFlags := func() any { if pairp(selfFlags) { return alTail(selfFlags) }; return nil }()
		return xarWrapRustBoxArgs(alTail(vals), remFlags, alCons(nv, acc))
	}
}

// Identify core special forms whose heads must never be intercepted as shadowed local calls.
func xarSpecialHeadP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "if") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "let") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "future") ||
		alEqual(hn, "->>"))
}

// Reject special forms and declarations as `->>` pipeline steps, matching the compiler's thread-last
// expansion rules.
func xarThreadBadHeadP(hn any) any {
	return alOr(
		alEqual(hn, "quote"),
		func() any {
			return alOr(
				alEqual(hn, "__xa_vec_lit"),
				func() any {
					return alOr(
						alEqual(hn, "if"),
						func() any {
							return alOr(
								alEqual(hn, "cond"),
								func() any {
									return alOr(
										alEqual(hn, "case"),
										func() any {
											return alOr(
												alEqual(hn, "match"),
												func() any {
													return alOr(
														alEqual(hn, "recv-match"),
														func() any {
															return alOr(
																alEqual(hn, "let"),
																func() any {
																	return alOr(
																		alEqual(hn, "let*"),
																		func() any {
																			return alOr(
																				alEqual(hn, "par-let"),
																				func() any {
																					return alOr(
																						alEqual(hn, "mv-let"),
																						func() any {
																							return alOr(
																								alEqual(hn, "bind"),
																								func() any {
																									return alOr(
																										alEqual(hn, "lambda"),
																										func() any {
																											return alOr(
																												alEqual(hn, "progn"),
																												func() any {
																													return alOr(
																														alEqual(hn, "and"),
																														func() any {
																															return alOr(
																																alEqual(hn, "or"),
																																func() any {
																																	return alOr(
																																		alEqual(hn, "def"),
																																		func() any {
																																			return alOr(
																																				alEqual(hn, "defun"),
																																				func() any {
																																					return alOr(
																																						alEqual(hn, "def-"),
																																						func() any {
																																							return alOr(
																																								alEqual(hn, "defun-local"),
																																								func() any {
																																									return alOr(
																																										alEqual(hn, "struct"),
																																										func() any {
																																											return alOr(
																																												alEqual(hn, "defstruct"),
																																												func() any {
																																													return alOr(
																																														alEqual(hn, "data"),
																																														func() any {
																																															return alOr(
																																																alEqual(hn, "newtype"),
																																																func() any {
																																																	return alOr(
																																																		alEqual(hn, "module"),
																																																		func() any {
																																																			return alOr(
																																																				alEqual(hn, "import"),
																																																				func() any {
																																																					return alOr(
																																																						alEqual(hn, "export"),
																																																						func() any {
																																																							return alOr(
																																																								alEqual(hn, "setq"),
																																																								func() any {
																																																									return alOr(
																																																										alEqual(hn, "defvar"),
																																																										func() any {
																																																											return alOr(
																																																												alEqual(hn, "while"),
																																																												func() any {
																																																													return alOr(
																																																														alEqual(hn, "with-arena"),
																																																														func() any {
																																																															return alOr(
																																																																alEqual(hn, "catch-return"),
																																																																func() any {
																																																																	return alOr(
																																																																		alEqual(hn, "return-val"),
																																																																		func() any {
																																																																			return alOr(
																																																																				alEqual(hn, "values"),
																																																																				func() any {
																																																																					return alOr(
																																																																						alEqual(hn, "future"),
																																																																						func() any {
																																																																							return alOr(
																																																																								alEqual(hn, "map"),
																																																																								func() any {
																																																																									return alOr(
																																																																										alEqual(hn, "->>"),
																																																																										func() any {
																																																																											return alOr(
																																																																												alEqual(hn, "quasiquote"),
																																																																												func() any {
																																																																													return alOr(
																																																																														alEqual(hn, "unquote"),
																																																																														func() any {
																																																																															return alOr(
																																																																																alEqual(hn, "unquote-splicing"),
																																																																																func() any {
																																																																																	return alOr(
																																																																																		alEqual(hn, "defmacro"),
																																																																																		func() any {
																																																																																			return alOr(alEqual(hn, "pack-dyn"), func() any { return xarT18BindingP(alSym(hn)) })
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

// Validate that a `->>` step is a callable symbol or proper call list whose head is not a disallowed
// special form.
func xarThreadStepOkP(st any) any {
	if symbolp(st) {
		return ((!(st == nil)) &&
			(!(alEq(st, true))) &&
			(!alTruthy(xarThreadBadHeadP(stringDowncase(alStr(st))))))
	} else if (pairp(st) && alTruthy(xarProperListP(st))) {
		shd := alHead(st)
		return (pairp(shd) ||
			(symbolp(shd) &&
				(!(shd == nil)) &&
				(!(alEq(shd, true))) &&
				(!alTruthy(xarThreadBadHeadP(stringDowncase(alStr(shd)))))))
	} else {
		return nil
	}
}

// Collect all symbols occurring in a `->>` form so synthetic `__th_N` temporaries never capture user
// variables.
func xarThreadUsedLoop(stk any, used any) any {
	if (stk == nil) {
		return used
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			return xarThreadUsedLoop(rem, alPut(used, stringDowncase(alStr(e)), true))
		} else if pairp(e) {
			return xarThreadUsedLoop(alCons(alHead(e), alCons(alTail(e), rem)), used)
		} else {
			return xarThreadUsedLoop(rem, used)
		}
	}
}

// Generate a hygienic `__th_N` temporary symbol unused by both the `->>` AST and the current scope
// rename map.
func xarThreadFresh(n any, used any, env any) (any, any, any) {
	nm := alCat("__th_", alStr(n))
	if (alHas(used, nm) || ((!(env == nil)) && (!(alGet(xarEnvRmap(env), nm) == nil)))) {
		return xarThreadFresh(alWrap((n + 1)), used, env)
	} else {
		return alSym(nm), alWrap((n + 1)), alPut(used, nm, true)
	}
}

// Append the threaded temporary as the last argument of one `->>` step, raising on invalid step
// syntax.
func xarThreadApplyStep(st any, tsym any) any {
	if (!alTruthy(xarThreadStepOkP(st))) {
		panic(alCat("Invalid ->> step: ", formatSexp(st)))
	} else if symbolp(st) {
		return []any{st, tsym}
	} else {
		return append(st, []any{tsym})
	}
}

// Desugar `->>` steps into a sequential `let*` chain of hygienic `__th_N` bindings matching the
// compiler.
func xarDesugarThreadSteps(steps any, prev any, n any, used any, env any, acc any) any {
	applied := xarThreadApplyStep(alHead(steps), prev)
	if (alTail(steps) == nil) {
		return []any{alSym("let*"), reverse(acc), applied}
	} else {
		nsym, n1, u1 := xarThreadFresh(n, used, env)
		return xarDesugarThreadSteps(alTail(steps), nsym, n1, u1, env, alCons([]any{nsym, applied}, acc))
	}
}

// Expand a thread-last `(->> init step ...)` pipeline into an equivalent `let*` form before
// rendering.
func xarDesugarThread(args any, env any) any {
	if ((args == nil) || (!alTruthy(xarProperListP(args)))) {
		panic("Syntax error: ->> requires at least 1 argument")
	} else if (alTail(args) == nil) {
		return alHead(args)
	} else {
		used := xarThreadUsedLoop([]any{args}, map[any]any{})
		tsym, n1, u1 := xarThreadFresh(1, used, env)
		return xarDesugarThreadSteps(alTail(args), tsym, n1, u1, env, []any{[]any{tsym, alHead(args)}})
	}
}

// Wrap non-float-literal rendered operands in `float(...)` so Python `f64/` always takes the
// IEEE-754 float division path inside `al_div` even on integer operands.
func xarPyFloatVals(args any, vals any, acc any) any {
	if ((args == nil) || (vals == nil)) {
		return reverse(acc)
	} else {
		a := alHead(args)
		v := alHead(vals)
		return xarPyFloatVals(
			alTail(args),
			alTail(vals),
			alCons(func() any { if f64p(a) { return v }; return alCat("float(", v, ")") }(), acc),
		)
	}
}

// Render `fn(arg1, arg2, ...)` from an Alien argument list.
// local
func xarPjtrMCallList(fn string, args any, env any, stbl any, lang any) string {
	return alCat(fn, "(", stringJoin(xarRenderExprList(args, env, stbl, lang, nil), ", "), ")")
}

// Render typed arrays, indexing, maps and scalar conversions for the shared targets.
// local
func xarRenderPrimitiveCall(expr any, hd any, hn string, args any, n int64, env any, stbl any, lang string) string {
	if (alTruthy(xarPjtrMStrIn(
			hn,
			"vec-ref",
			"at",
			"i64-vec-ref",
			"f64-vec-ref",
			"f32-vec-ref",
			"i32-vec-ref",
			"u8-vec-ref",
		)) &&
		(n == 2)) {
		v0 := xarRenderExpr(alHead(args), env, stbl, lang)
		i := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
		litOk := alAnd(
			numberp(alHead(alTail(args))),
			func() any {
				return alAnd((alHead(alTail(args)) >= 0), func() any { return xarStrEq2(lang, "py", "rust") })
			},
		)
		if alEqual(hn, "at") {
			return alCat("al_at(", v0, ", ", i, ")")
		} else if alTruthy(litOk) {
			return alCat(xarWrapRecv(v0), "[", i, "]")
		} else {
			return alCat("al_vec_ref(", v0, ", ", i, ")")
		}
	} else if (alTruthy(xarPjtrMStrIn(
			hn,
			"vec-make",
			"i64-vec-make",
			"f64-vec-make",
			"f32-vec-make",
			"i32-vec-make",
			"u8-vec-make",
		)) &&
		(n == 2)) {
		cnt := xarRenderExpr(alHead(args), env, stbl, lang)
		fill := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
		jsCtor := xarPjtrMStrCase(
			hn,
			"f64-vec-make"("Float64Array"),
			"f32-vec-make"("Float32Array"),
			"i32-vec-make"("Int32Array"),
			"u8-vec-make"("Uint8Array"),
			else_(nil),
		)
		return xarLangCase(
			lang,
			alCat("([", func() any { if alEqual(hn, "f64-vec-make") { return alCat("float(", fill, ")") }; return fill }(), "] * ", xarWrapRecv(cnt), ")"),
			func() any { if (jsCtor == nil) { return alCat("new Array(al_idx(", cnt, ")).fill(", fill, ")") }; return alCat("new ", jsCtor, "(al_idx(", cnt, ")).fill(", func() any { if alTruthy(xarPjtrMStrIn(hn, "u8-vec-make", "i32-vec-make", "f64-vec-make")) { return alCat("Number(", fill, ")") }; return fill }(), ")") }(),
			alCat("vec![", func() any { if alEqual(hn, "f64-vec-make") { return alCat("(", fill, ") as f64") }; return fill }(), "; (", cnt, ") as usize]"),
		)
	} else if (alTruthy(xarPjtrMStrIn(
			hn,
			"i64-vec-from-list",
			"f64-vec-from-list",
			"f32-vec-from-list",
			"i32-vec-from-list",
			"u8-vec-from-list",
		)) &&
		(n == 1)) {
		xs := xarRenderExpr(alHead(args), env, stbl, lang)
		jsCtor := xarPjtrMStrCase(
			hn,
			"f64-vec-from-list"("Float64Array"),
			"f32-vec-from-list"("Float32Array"),
			"i32-vec-from-list"("Int32Array"),
			"u8-vec-from-list"("Uint8Array"),
			else_(nil),
		)
		return xarLangCase(
			lang,
			func() any { if alEqual(hn, "f64-vec-from-list") { return alCat("[float(_x) for _x in ", xs, "]") }; return alCat("list(", xs, ")") }(),
			func() any {
				if (jsCtor == nil) {
					return alCat("[...", xs, "]")
				} else if alTruthy(xarPjtrMStrIn(hn, "f64-vec-from-list", "u8-vec-from-list", "i32-vec-from-list")) {
					return alCat(jsCtor, ".from(", xs, ", Number)")
				} else {
					return alCat("new ", jsCtor, "(", xs, ")")
				}
			}(),
			alCat(xarWrapRecv(xs), ".clone()"),
		)
	} else if (alTruthy(xarPjtrMStrIn(hn, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum")) &&
		(n == 1)) {
		v := xarRenderExpr(alHead(args), env, stbl, lang)
		return xarLangCase(
			lang,
			alCat("sum(", v, ")"),
			func() any {
				if alEqual(hn, "i64-vec-sum") {
					return alCat(xarWrapRecv(v), ".reduce((a, b) => a + b, 0n)")
				} else if alTruthy(xarStrEq2(hn, "i32-vec-sum", "u8-vec-sum")) {
					return alCat(xarWrapRecv(v), ".reduce((a, b) => a + BigInt(b), 0n)")
				} else {
					return alCat(xarWrapRecv(v), ".reduce((a, b) => a + b, 0)")
				}
			}(),
			func() any {
				if alEqual(hn, "i64-vec-sum") {
					return alCat(xarWrapRecv(v), ".iter().copied().sum::<i64>()")
				} else if alEqual(hn, "f64-vec-sum") {
					return alCat(xarWrapRecv(v), ".iter().copied().sum::<f64>()")
				} else if alEqual(hn, "f32-vec-sum") {
					return alCat(xarWrapRecv(v), ".iter().copied().sum::<f32>()")
				} else {
					return alCat(xarWrapRecv(v), ".iter().map(|&x| x as i64).sum::<i64>()")
				}
			}(),
		)
	} else if (alTruthy(xarStrEq2(hn, "map-get", "get")) && (n == 2)) {
		return xarT15PjtrRenderGet(args, env, stbl, lang)
	} else if (alTruthy(xarStrEq2(hn, "map-get-or", "get-or")) && (n == 3)) {
		return xarPjtrMCallList("al_map_get_or", args, env, stbl, lang)
	} else if (alEqual(hn, "map-fold") && (n == 3)) {
		return xarPjtrMCallList("al_map_fold", args, env, stbl, lang)
	} else if (alTruthy(xarStrEq2(hn, "vec-get-or", "pvec-get-or")) && (n == 3)) {
		return xarPjtrMCallList("al_vec_get_or", args, env, stbl, lang)
	} else if (alEqual(hn, "list-head-or") && (n == 2)) {
		return xarPjtrMCallList("al_list_head_or", args, env, stbl, lang)
	} else if (alTruthy(xarStrEq2(hn, "map-put", "put")) && (n == 3)) {
		return xarPjtrMCallList(xarEnvLookupStr("map-put", env, lang), args, env, stbl, lang)
	} else if (alTruthy(xarStrEq2(hn, "map-del", "del")) && (n == 2)) {
		return xarPjtrMCallList(xarEnvLookupStr("map-del", env, lang), args, env, stbl, lang)
	} else if (alTruthy(xarPjtrMStrIn(hn, "slice", "substring", "sub")) && (n == 3)) {
		s := xarWrapRecv(xarRenderExpr(alHead(args), env, stbl, lang))
		i := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
		j := xarRenderExpr(alHead(alTail(alTail(args))), env, stbl, lang)
		if alEqual(lang, "rust") {
			return alCat("(&", s, "[", i, "..", j, "] /* approximate: byte-string sub, panics off a UTF-8 boundary */)")
		} else {
			return alCat("al_sub(", s, ", ", i, ", ", j, ")")
		}
	} else if (alTruthy(xarStrEq2(hn, "char-code-at", "byte")) && (n == 2)) {
		return alCat("al_at(", xarRenderExpr(alHead(args), env, stbl, lang), ", ", xarRenderExpr(alHead(alTail(args)), env, stbl, lang), ")")
	} else if (alTruthy(xarPjtrMStrIn(
			hn,
			"string-length",
			"vec-len",
			"map-len",
			"length",
			"slice-len",
			"i64-vec-len",
			"f64-vec-len",
			"f32-vec-len",
			"i32-vec-len",
			"u8-vec-len",
			"len",
		)) &&
		(n == 1)) {
		x := xarRenderExpr(alHead(args), env, stbl, lang)
		if alEqual(lang, "rust") {
			return alCat(xarWrapRecv(x), ".len()")
		} else {
			return alCat("al_len(", x, ")")
		}
	} else if alTruthy(xarStrEq2(hn, "string-append", "cat")) {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		if alEqual(lang, "rust") {
			return alCat("concat(", stringJoin(vals, ", "), ")")
		} else if (vals == nil) {
			return "\"\""
		} else if (alTail(vals) == nil) {
			return alHead(vals)
		} else {
			return alCat("(", stringJoin(vals, " + "), ")")
		}
	} else if (alEqual(hn, "str") && (n == 1)) {
		x := xarRenderExpr(alHead(args), env, stbl, lang)
		return xarLangCase(
			lang,
			alCat("str(", x, ")"),
			alCat("al_str(", x, ")"),
			alCat(xarWrapRecv(x), ".to_string()"),
		)
	} else if (alTruthy(xarStrEq2(hn, "string-to-symbol", "sym")) && (n == 1)) {
		return alCat(xarEnvLookupStr("string-to-symbol", env, lang), "(", xarRenderExpr(alHead(args), env, stbl, lang), ")")
	} else if (alEqual(hn, "int") && (n == 1)) {
		x := xarRenderExpr(alHead(args), env, stbl, lang)
		if alEqual(lang, "rust") {
			return alCat("(", xarWrapRecv(x), " as i64)")
		} else {
			return alCat("al_int(", x, ")")
		}
	} else {
		return xarRenderCompoundCall(expr, hd, hn, args, n, env, stbl, lang)
	}
}

// Render compound and constructor calls before falling back to the scoped function.
// local
func xarRenderCompoundCall(expr any, hd any, hn string, args any, n int64, env any, stbl any, lang string) string {
	if (alTruthy(xarStrEq2(hn, "car", "cdr")) && (n == 1)) {
		return xarT15PjtrRenderCarcdr(hn, alHead(args), env, stbl, lang)
	} else if (alEqual(hn, "cadr") && (n == 1)) {
		return alCat("head(tail(", xarRenderExpr(alHead(args), env, stbl, lang), "))")
	} else if (alEqual(hn, "cddr") && (n == 1)) {
		return alCat("tail(tail(", xarRenderExpr(alHead(args), env, stbl, lang), "))")
	} else if (alEqual(hn, "list") && (n == 0)) {
		return xarLitNil(lang)
	} else if alTruthy(xarStrEq2(hn, "list", "vec")) {
		return xarFmtDelim(
			func() any { if alEqual(lang, "rust") { return "vec![" }; return "[" }(),
			"]",
			xarRenderExprList(args, env, stbl, lang, nil),
			xarLangUnit(lang),
			nil,
			100,
		)
	} else if (alEqual(hn, "make-map") && (n == 0)) {
		return xarLangCase(lang, "{}", "new Map()", "Map::new()")
	} else if alEqual(hn, "map") {
		return xarRenderMapExpr(args, env, stbl, lang)
	} else if (alEqual(hn, "funcall") && (n >= 1)) {
		f := xarWrapRecv(xarRenderExpr(alHead(args), env, stbl, lang))
		vals0 := xarRenderExprList(alTail(args), env, stbl, lang, nil)
		restVals := func() any { if alEqual(lang, "rust") { return xarRustPackArgs(vals0, xarLamvarCallK(alHead(args), stbl)) }; return vals0 }()
		return alCat(f, "(", stringJoin(restVals, ", "), ")")
	} else if (alEqual(hn, "apply") && (n == 2)) {
		f := xarWrapRecv(xarRenderExpr(alHead(args), env, stbl, lang))
		a := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
		return xarLangCase(
			lang,
			alCat(f, "(*", xarWrapRecv(a), ")"),
			alCat(f, "(...", xarWrapRecv(a), ")"),
			alCat("apply(", f, ", ", a, ")"),
		)
	} else if alEqual(hn, "values") {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		if (xarProperListLen(vals) == 1) {
			return alHead(vals)
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat("[", stringJoin(vals, ", "), "]")
		} else {
			return alCat("(", stringJoin(vals, ", "), ")")
		}
	} else if (alTruthy(xarPjtrMStrIn(
			hn,
			"let",
			"par-let",
			"let*",
			"mv-let",
			"bind",
			"progn",
			"with-arena",
			"cond",
			"case",
			"match",
			"recv-match",
			"lambda",
			"error",
			"catch-return",
			"return-val",
		)) ||
		alTruthy(xarMonadicFormP(expr))) {
		return xarRenderCompoundExpr(expr, env, stbl, lang)
	} else if alTruthy(xarPjtrMStrIn(
		hn,
		"mmap-file",
		"f64-vec-axpy",
		"f64-vec-set",
		"f32-vec-set",
		"f32-vec-dot",
		"f32-vec-add",
		"f32-vec-scale",
		"i32-vec-set",
		"i32-vec-add",
		"i32-vec-dot",
		"u8-vec-set",
		"u8-vec-find",
		"xa-jit-sandbox-stats",
		"xa-jit-sandbox-isolated",
		"unix-listen",
		"unix-accept",
		"unix-connect",
		"unix-read-line",
		"unix-write",
		"unix-close",
	)) {
		return xarPjtrMCallList(xarEnvLookupStr(hn, env, lang), args, env, stbl, lang)
	} else if alTruthy(xarT21aCallP(hn, env, stbl)) {
		return xarT21aPjtrCall(hn, args, env, stbl, lang)
	} else if alTruthy(xarAdtCtorHeadP(hn, env, stbl)) {
		adtKey, baseKey, _, tmod := xarResolveAdtVar(hn, env, stbl)
		kw := xarEnvKw(env)
		vname := xarLookupPascalIn(hn, env, stbl, kw, lang)
		enumRaw := alGet(stbl, adtKey)
		enumKey := func() any { if (tmod == nil) { return enumRaw }; return alCat(tmod, "/", enumRaw) }()
		ctor := func() any { if alEqual(lang, "rust") { return alCat(xarLookupPascalIn(enumKey, env, stbl, kw, lang), "::", vname) }; return vname }()
		vals0 := xarRenderExprList(args, env, stbl, lang, nil)
		vals := func() any { if alEqual(lang, "rust") { return xarWrapRustBoxArgs(vals0, alGet(stbl, alCat("__adt_self_", baseKey)), nil) }; return vals0 }()
		if (alEqual(lang, "rust") && (vals == nil)) {
			return ctor
		} else {
			return xarFmtDelim(alCat(ctor, "("), ")", vals, xarLangUnit(lang), nil, 100)
		}
	} else {
		rawHd := alStr(hd)
		btv := func() any { if alEqual(lang, "rust") { return xarRustCallBoundTvIn(rawHd, args, env, stbl) }; return nil }()
		fn := func() any { if (!(btv == nil)) { return alCat(btv, "::", xarSanitizeIdent(xarKeyBase(rawHd), "rust", xarEnvKw(env))) }; return xarEnvLookupInOpt(rawHd, env, stbl, lang, nil) }()
		vals0 := xarRenderExprList(args, env, stbl, lang, nil)
		vals1 := func() any {
			if alEqual(lang, "rust") {
				vp := xarRustPackArgs(vals0, xarVarfnCallK(rawHd, env, stbl, lang))
				bslots := xarT21RustBorSlots(rawHd, env, stbl)
				if (bslots == nil) {
					return vp
				} else {
					return xarT21RustBorCallArgs(args, vp, bslots, stbl, nil)
				}
			} else {
				return vals0
			}
		}()
		vals := func() any {
			if (!(btv == nil)) {
				return xarT18bRustBoundArgs(rawHd, xarRustCloneBoundArgsTyped(args, vals1, stbl, nil), env, stbl)
			} else if (alEqual(lang, "rust") &&
				(!(stbl == nil)) &&
				(alGet(xarEnvRmap(env), rawHd) == nil) &&
				((alHas(stbl, "__has_traits") &&
						alTruthy(func() any {
							tl, mlow := xarMethodTraitIn(rawHd, env, stbl)
							return alAnd((!(tl == nil)), func() any { return xarTraitOwnsMethodP(tl, mlow, stbl) })
						}())) ||
					alTruthy(xarT15PjtrRustWhereFnP(rawHd, env, stbl)))) {
				return xarRustCoerceTraitStrArgs(args, vals1, stbl, nil)
			} else {
				return vals1
			}
		}()
		return xarFmtDelim(alCat(fn, "("), ")", vals, xarLangUnit(lang), nil, 100)
	}
}

// Resolve local call shadowing, syntax and operators before dispatching other shared-backend calls.
func xarRenderBuiltinExpr(expr any, env any, stbl any, lang any) any {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	n := xarProperListLen(args)
	if alEqual(hn, "__xar_t15_call") {
		return xarT15PjtrCall(args, env, stbl, lang)
	} else if (alEqual(lang, "rust") && alEqual(hn, "__xar_t15_clone")) {
		return alCat(xarRenderExpr(alHead(args), env, stbl, lang), ".clone()")
	} else if alEqual(hn, "__xar_t15_generic") {
		return xarT15PjtrGeneric(args, env, stbl, lang)
	} else if alEqual(hn, "__xar_t18b_dyn_pack") {
		return xarT18bPjtrDynPack(args, env, stbl, lang)
	} else if alEqual(hn, "__xar_t18b_dyn_call") {
		return xarT18bPjtrDynCall(args, env, stbl, lang)
	} else if alEqual(hn, "__xar_t21_vecop") {
		return xarT21RenderPjtr(args, env, stbl, lang)
	} else if ((!alTruthy(xarSpecialHeadP(hn))) && (!(alGet(xarEnvRmap(env), hn) == nil))) {
		vals0 := xarRenderExprList(args, env, stbl, lang, nil)
		vals1 := func() any {
			if alEqual(lang, "rust") {
				vp := xarRustPackArgs(vals0, xarVarfnCallK(hn, env, stbl, lang))
				bslots := xarT21RustBorSlots(hn, env, stbl)
				if (bslots == nil) {
					return vp
				} else {
					return xarT21RustBorCallArgs(args, vp, bslots, stbl, nil)
				}
			} else {
				return vals0
			}
		}()
		vals := func() any { if (alEqual(lang, "rust") && alTruthy(xarT15PjtrRustWhereFnP(hn, env, stbl))) { return xarRustCoerceTraitStrArgs(args, vals1, stbl, nil) }; return vals1 }()
		fn := xarEnvLookupInOpt(hn, env, stbl, lang, nil)
		return alCat(fn, "(", stringJoin(vals, ", "), ")")
	} else if alTruthy(xarFpxBuiltinP(hn)) {
		return xarPjtrMCallList(xarFpxHelper(hn, n, lang), args, env, stbl, lang)
	} else if alEqual(hn, "quote") {
		if pairp(args) {
			return xarRenderQuote(alHead(args), lang)
		} else {
			return xarLitNil(lang)
		}
	} else if alEqual(hn, "quasiquote") {
		if pairp(args) {
			return xarRenderQq(alHead(args), env, stbl, lang, 1)
		} else {
			return xarLitNil(lang)
		}
	} else if (alEqual(hn, "unquote") && (n == 1)) {
		return alCat("unquote(", xarRenderExpr(alHead(args), env, stbl, lang), ")")
	} else if (alEqual(hn, "unquote-splicing") && (n == 1)) {
		return alCat("unquote_splicing(", xarRenderExpr(alHead(args), env, stbl, lang), ")")
	} else if alEqual(hn, "->>") {
		return xarRenderExpr(xarDesugarThread(args, env), env, stbl, lang)
	} else if alEqual(hn, "__xa_vec_lit") {
		cnt, inner := xarPeelSingletonVec(expr, 0)
		if (cnt >= 2) {
			return xarRepeatWrap(
				func() any { if alEqual(lang, "rust") { return "vec![" }; return "[" }(),
				"]",
				cnt,
				xarRenderExpr(inner, env, stbl, lang),
			)
		} else {
			innerS := stringJoin(xarRenderExprList(args, env, stbl, lang, nil), ", ")
			if alEqual(lang, "rust") {
				return alCat("vec![", innerS, "]")
			} else {
				return alCat("[", innerS, "]")
			}
		}
	} else if (alEqual(hn, "cons") && (n == 2) && (alGet(xarEnvRmap(env), "cons") == nil)) {
		cnt, hs, tail := xarPeelConsChain(expr, env, nil, 0)
		if (cnt >= 16) {
			return xarWrapConsChain(
				"cons(",
				", ",
				")",
				xarRenderExprList(hs, env, stbl, lang, nil),
				xarRenderExpr(tail, env, stbl, lang),
			)
		} else {
			return xarRenderPrimitiveCall(expr, hd, hn, args, n, env, stbl, lang)
		}
	} else if alTruthy(xarStrEq2(hn, "and", "or")) {
		return xarRenderAndor(hn, args, env, stbl, lang)
	} else if (alEqual(hn, "eq") && (n == 2)) {
		return xarPjtrMCallList("al_eq", args, env, stbl, lang)
	} else if (alEqual(hn, "equal") &&
		(n == 2) &&
		(alEqual(lang, "py") || alTruthy(xarStrEq2(lang, "js", "ts")))) {
		return xarPjtrMCallList("al_equal", args, env, stbl, lang)
	} else if (alEqual(hn, "f64/") && alEqual(lang, "py") && (n >= 2)) {
		vals := xarPyFloatVals(args, xarRenderExprList(args, env, stbl, lang, nil), nil)
		return xarRenderHelperFold("al_div", alTail(vals), alHead(vals))
	} else if (alEqual(hn, "/") && (n >= 2)) {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		return xarRenderHelperFold("al_div", alTail(vals), alHead(vals))
	} else if (alEqual(hn, "fx/") && (n >= 2) && (!(alEqual(lang, "py")))) {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		return xarFxWrap(xarRenderHelperFold("al_div", alTail(vals), alHead(vals)))
	} else if (alTruthy(xarStrEq2(hn, "mod", "fxmod")) && (n >= 2) && (!(alEqual(lang, "py")))) {
		vals := xarRenderExprList(args, env, stbl, lang, nil)
		return xarRenderHelperFold("al_mod", alTail(vals), alHead(vals))
	} else if alTruthy(xarRawBoolCallP(hn, n)) {
		return xarWrapAlBool(xarRenderRawBoolCall(hn, args, n, env, stbl, lang), lang)
	} else if alTruthy(xarInfixOp(hn, lang)) {
		return xarRenderInfix(hn, args, env, stbl, lang)
	} else if (alEqual(hn, "if") && (n >= 2)) {
		return xarRenderIfExprChain(args, env, stbl, lang, nil)
	} else {
		return xarRenderPrimitiveCall(expr, hd, hn, args, n, env, stbl, lang)
	}
}

// Tail-recursively peel an expression-position `if`-`else` chain into O(N)-assembled conditional frames.
// local
func xarRenderIfExprChain(args any, env any, stbl any, lang any, frames any) string {
	fc := xarRenderCond(alHead(args), env, stbl, lang)
	thn := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
	hasEls := pairp(alTail(alTail(args)))
	elsE := func() any { if alTruthy(hasEls) { return alHead(alTail(alTail(args))) }; return nil }()
	frames1 := alCons([]any{alSym("or-cond"), fc, thn}, frames)
	if (alTruthy(hasEls) &&
		pairp(elsE) &&
		symbolp(alHead(elsE)) &&
		alEqual(alStr(alHead(elsE)), "if") &&
		(alGet(xarEnvRmap(env), "if") == nil) &&
		(xarProperListLen(alTail(elsE)) >= 2)) {
		return xarRenderIfExprChain(alTail(elsE), env, stbl, lang, frames1)
	} else {
		return xarAndorChain(
			frames1,
			func() any { if alTruthy(hasEls) { return xarRenderExpr(elsE, env, stbl, lang) }; return xarLitNil(lang) }(),
			lang,
		)
	}
}

// Resolve a call head to the fixed leading parameter count of a variadic `&rest` function in scope
// (qualified, module-local, unqualified import, or top level), or -1 when the callee is not variadic.
func xarVarfnFixedK(hn any, env any, stbl any) any {
	if ((stbl == nil) || (!stringp(hn))) {
		return -1
	} else {
		n := alLen(hn)
		sl := func() any { if (alEqual(hn, "/") || alEqual(hn, "fx/") || alEqual(hn, "f64/")) { return -1 }; return xarLastSlashLoop(hn, 0, n, -1) }()
		if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(hn, 0, sl))
			meml := stringDowncase(alSub(hn, alWrap((sl + 1)), n))
			al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			hit := alGet(stbl, alCat("__varfn_", tm, "/", meml))
			if (hit == nil) {
				return -1
			} else {
				return hit
			}
		} else {
			low := stringDowncase(hn)
			cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
			hitCm := func() any { if (cm == nil) { return nil }; return alGet(stbl, alCat("__varfn_", cm, "/", low)) }()
			if (!(hitCm == nil)) {
				return hitCm
			} else {
				uq := func() any { if (env == nil) { return nil }; return xarEnvUnqual(env) }()
				tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
				hitUq := func() any { if (tm == nil) { return nil }; return alGet(stbl, alCat("__varfn_", tm, "/", low)) }()
				hit := func() any { if (hitUq == nil) { return alGet(stbl, alCat("__varfn_", low)) }; return hitUq }()
				if (hit == nil) {
					return -1
				} else {
					return hit
				}
			}
		}
	}
}

// Split rendered Rust call arguments into `k` fixed leading arguments plus one `vec![...]` tail, so a
// call to a variadic `&rest` function matches the `xs: Vec<T>` parameter Rust renders for it.
func xarRustPackArgsLoop(vals any, k any, acc any) any {
	if (k <= 0) {
		return reverse(alCons(alCat("vec![", stringJoin(vals, ", "), "]"), acc))
	} else {
		return xarRustPackArgsLoop(alTail(vals), alWrap((k - 1)), alCons(alHead(vals), acc))
	}
}

// Pack a Rust call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
// calls that supply fewer arguments than the callee's fixed parameters.
func xarRustPackArgs(vals any, k any) any {
	if ((k < 0) || (xarProperListLen(vals) < k)) {
		return vals
	} else {
		return xarRustPackArgsLoop(vals, k, nil)
	}
}

// Fixed parameter count of a variadic callee for a Rust call site, or -1 when the target is not a
// variadic function or when a lexical binding shadows it (a shadowing binder renders under a
// deduplicated name, so an unchanged spelling proves the call still reaches the global function).
func xarVarfnCallK(hn any, env any, stbl any, lang any) any {
	k := xarVarfnFixedK(hn, env, stbl)
	if ((k < 0) ||
		((!(env == nil)) &&
			alTruthy(func() any {
				u := xarEnvUsed(env)
				return ((!(u == nil)) && alHas(u, alCat("__xar_loc_", hn)))
			}()))) {
		return -1
	} else {
		return k
	}
}

// Resolve a bare variant symbol against the enclosing module, unqualified imports, and top-level ADT
// entries, returning nil keys when the symbol names no variant.
func xarResolveAdtVarBare(raw any, env any, stbl any) (any, any, any, any) {
	low := stringDowncase(raw)
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	if ((!(cm == nil)) && alHas(stbl, alCat("__adt_", cm, "/", low))) {
		bk := alCat(cm, "/", low)
		return alCat("__adt_", bk), bk, raw, cm
	} else {
		uq := func() any { if (env == nil) { return nil }; return xarEnvUnqual(env) }()
		tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
		if ((!(tm == nil)) && alHas(stbl, alCat("__adt_", tm, "/", low))) {
			bk := alCat(tm, "/", low)
			return alCat("__adt_", bk), bk, raw, tm
		} else {
			ak := alCat("__adt_", low)
			if alHas(stbl, ak) {
				return ak, low, raw, nil
			} else {
				return nil, nil, raw, nil
			}
		}
	}
}

// Decide whether a slash-bearing variant symbol is a real `module/variant` reference, so a top-level
// variant whose own name contains a slash (`|V/a|`) is never split at that slash.
func xarAdtVarQualP(raw any, tm any, meml any, stbl any) any {
	if alTruthy(xarModHasTypeP(tm, meml, stbl)) {
		return true
	} else {
		return (!(alTruthy(xarTopTypeP(raw, stbl))))
	}
}

// Resolve a variant constructor symbol across qualified, module-local, imported, and top-level ADT
// entries in the symbol table.
func xarResolveAdtVar(raw any, env any, stbl any) (any, any, any, any) {
	if ((stbl == nil) || alHas(stbl, "__no_adt") || (!stringp(raw))) {
		return nil, nil, raw, nil
	} else {
		n := alLen(raw)
		sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
		if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(raw, 0, sl))
			mem := alSub(raw, alWrap((sl + 1)), n)
			meml := stringDowncase(mem)
			al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			bk := alCat(tm, "/", meml)
			ak := alCat("__adt_", bk)
			if (alHas(stbl, ak) && alTruthy(xarAdtVarQualP(raw, tm, meml, stbl))) {
				return ak, bk, mem, tm
			} else {
				return xarResolveAdtVarBare(raw, env, stbl)
			}
		} else {
			return xarResolveAdtVarBare(raw, env, stbl)
		}
	}
}

// Test whether a call head resolves to a declared ADT variant constructor.
func xarAdtCtorHeadP(hn any, env any, stbl any) any {
	ak, _, _, _ := xarResolveAdtVar(hn, env, stbl)
	return (!(ak == nil))
}

// Test whether a bare symbol resolves to a 0-field (unit) ADT variant in the active module scope.
func xarAdtZeroFieldInP(pat any, env any, stbl any) any {
	if (symbolp(pat) && (!(stbl == nil))) {
		ak, bk, _, _ := xarResolveAdtVar(alStr(pat), env, stbl)
		return ((!(ak == nil)) && (alGet(stbl, bk) == nil))
	} else {
		return nil
	}
}

// Resolve a struct or ADT variant name to its canonical symbol-table key across module aliases,
// current module, and imports.
func xarStblResolveKey(hn any, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		n := alLen(hn)
		sl := func() any { if (alEqual(hn, "/") || alEqual(hn, "fx/") || alEqual(hn, "f64/")) { return -1 }; return xarLastSlashLoop(hn, 0, n, -1) }()
		if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(hn, 0, sl))
			meml := stringDowncase(alSub(hn, alWrap((sl + 1)), n))
			al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			qk := alCat(tm, "/", meml)
			if alHas(stbl, qk) {
				return qk
			} else {
				return nil
			}
		} else {
			low := stringDowncase(hn)
			cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
			if ((!(cm == nil)) && alHas(stbl, alCat(cm, "/", low))) {
				return alCat(cm, "/", low)
			} else {
				uq := func() any { if (env == nil) { return nil }; return xarEnvUnqual(env) }()
				tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
				if ((!(tm == nil)) && alHas(stbl, alCat(tm, "/", low))) {
					return alCat(tm, "/", low)
				} else if alHas(stbl, hn) {
					return hn
				} else if alHas(stbl, low) {
					return low
				} else {
					return nil
				}
			}
		}
	}
}

// Return true if a struct or variant name is registered in the symbol table within the current scope.
func xarStblHasInP(hn any, env any, stbl any) any {
	return (!(xarStblResolveKey(hn, env, stbl) == nil))
}

// Fetch the ordered field-name list for a resolved struct or ADT variant from the symbol table.
func xarStblGetFieldsIn(hn any, env any, stbl any) any {
	k := xarStblResolveKey(hn, env, stbl)
	if (k == nil) {
		return nil
	} else {
		return alGet(stbl, k)
	}
}

// Fetch the ordered raw field-type list (`nil` entries for untyped fields) for a resolved struct or ADT variant.
func xarStblGetFieldTysIn(hn any, env any, stbl any) any {
	k := xarStblResolveKey(hn, env, stbl)
	if (k == nil) {
		return nil
	} else {
		return alGet(stbl, alCat("__ftys_", stringDowncase(k)))
	}
}

// Top-level expression renderer handling literals, symbols, zero-field ADT constructors, vectors,
// builtin forms, and indirect calls.
func xarRenderExpr(expr any, env any, stbl any, lang any) any {
	if alTruthy(xarT18MarkerP(expr)) {
		return xarT18Expr(expr, env, stbl, lang)
	} else if (expr == nil) {
		return xarLitNil(lang)
	} else if (alEq(expr, true) && (alGet(xarEnvRmap(env), "t") == nil)) {
		return xarLitTrue(lang)
	} else if numberp(expr) {
		return xarRenderIntLit(expr, lang)
	} else if f64p(expr) {
		return xarF64Lit(expr, lang)
	} else if stringp(expr) {
		return xarEscapeStr(expr)
	} else if symbolp(expr) {
		if ((alGet(xarEnvRmap(env), alStr(expr)) == nil) && alTruthy(xarAdtZeroFieldInP(expr, env, stbl))) {
			ak, _, _, tmod := xarResolveAdtVar(alStr(expr), env, stbl)
			kw := xarEnvKw(env)
			vname := xarLookupPascalIn(alStr(expr), env, stbl, kw, lang)
			if alEqual(lang, "rust") {
				enumRaw := alGet(stbl, ak)
				enumKey := func() any { if (tmod == nil) { return enumRaw }; return alCat(tmod, "/", enumRaw) }()
				return alCat(xarLookupPascalIn(enumKey, env, stbl, kw, lang), "::", vname)
			} else {
				return alCat(vname, "()")
			}
		} else {
			return xarEnvLookupIn(alStr(expr), env, stbl, lang)
		}
	} else if vecp(expr) {
		cnt, inner := xarPeelSingletonVec(expr, 0)
		if (cnt >= 2) {
			return xarRepeatWrap(
				func() any { if alEqual(lang, "rust") { return "vec![" }; return "[" }(),
				"]",
				cnt,
				xarRenderExpr(inner, env, stbl, lang),
			)
		} else {
			vals := xarRenderExprList(xarVecToList(expr), env, stbl, lang, nil)
			return xarFmtDelim(
				func() any { if alEqual(lang, "rust") { return "vec![" }; return "[" }(),
				"]",
				vals,
				xarLangUnit(lang),
				nil,
				100,
			)
		}
	} else if pairp(expr) {
		hd := alHead(expr)
		if symbolp(hd) {
			return xarRenderBuiltinExpr(expr, env, stbl, lang)
		} else {
			fn := xarWrapRecv(xarRenderExpr(hd, env, stbl, lang))
			vals := xarRenderExprList(alTail(expr), env, stbl, lang, nil)
			return xarFmtDelim(alCat(fn, "("), ")", vals, xarLangUnit(lang), nil, 100)
		}
	} else {
		return xarLitNil(lang)
	}
}

// Expression-mode helper for (match ...) in Python
// Compile an Alien match pattern into an inline Python boolean test expression for expression-mode
// `(match ...)`.
// Compile an Alien match pattern into a host boolean condition expression for Py, JS/TS, or Rust.
// local
func xarPjtrMPatCondIn(pat any, scrut any, env any, stbl any, lang any) any {
	isPy := alEqual(lang, "py")
	isRs := alEqual(lang, "rust")
	tLit := func() any { if alTruthy(isPy) { return "True" }; return "true" }()
	fLit := func() any { if alTruthy(isPy) { return "False" }; return "false" }()
	eqOp := func() any { if (alTruthy(isPy) || alTruthy(isRs)) { return " == " }; return " === " }()
	nilChk := func() any {
		if alTruthy(isPy) {
			return alCat("(", scrut, " is None)")
		} else if alTruthy(isRs) {
			return alCat(xarWrapRecv(scrut), ".is_none()")
		} else {
			return alCat("(", scrut, " === null)")
		}
	}()
	trueChk := func() any {
		if alTruthy(isPy) {
			return alCat("(", scrut, " is True)")
		} else if alTruthy(isRs) {
			return alCat("(", scrut, " == true)")
		} else {
			return alCat("(", scrut, " === true)")
		}
	}()
	if (pat == nil) {
		return nilChk
	} else if alEq(pat, true) {
		return trueChk
	} else if (numberp(pat) || f64p(pat)) {
		if alTruthy(isPy) {
			return alCat("al_equal(", scrut, ", ", xarNumLit(pat, "py"), ")")
		} else {
			return alCat("(", scrut, eqOp, xarNumLit(pat, lang), ")")
		}
	} else if stringp(pat) {
		return alCat("(", scrut, eqOp, xarEscapeStr(pat), ")")
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "nil") {
			return nilChk
		} else if alEqual(nm, "t") {
			return trueChk
		} else if alTruthy(xarAdtZeroFieldInP(pat, env, stbl)) {
			return xarPjtrMPatStructIn(nm, nil, nil, scrut, env, stbl, lang)
		} else {
			return tLit
		}
	} else if (!pairp(pat)) {
		return tLit
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		qv := alHead(alTail(pat))
		if alTruthy(isPy) {
			return alCat("al_equal(", scrut, ", ", xarRenderQuote(qv, "py"), ")")
		} else if ((!alTruthy(isRs)) && (pairp(qv) || vecp(qv))) {
			return alCat("(al_equal(", scrut, ", ", xarRenderQuote(qv, lang), ") === true)")
		} else {
			return alCat("(", scrut, eqOp, xarRenderQuote(qv, lang), ")")
		}
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		if alTruthy(isPy) {
			return alCat("al_equal(", scrut, ", ", xarRenderQuote(pat, "py"), ")")
		} else if alTruthy(isRs) {
			return alCat("(", scrut, " == ", xarRenderQuote(pat, "rust"), ")")
		} else {
			return alCat("(al_equal(", scrut, ", ", xarRenderQuote(pat, lang), ") === true)")
		}
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			return xarPjtrMPatOrIn(args, scrut, env, stbl, lang, nil)
		} else if alEqual(hn, "cons") {
			if (xarProperListLen(args) == 2) {
				return xarPjtrMPatPairIn(
					scrut,
					xarPjtrMPatCondIn(alHead(args), alCat("head(", scrut, ")"), env, stbl, lang),
					xarPjtrMPatCondIn(alHead(alTail(args)), alCat("tail(", scrut, ")"), env, stbl, lang),
					lang,
				)
			} else {
				return fLit
			}
		} else if alEqual(hn, "list") {
			return xarPjtrMPatListIn(args, scrut, env, stbl, lang)
		} else if alEqual(hn, "vec") {
			return xarPjtrMPatVecIn(args, 0, xarProperListLen(args), scrut, env, stbl, lang, nil)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			return xarPjtrMPatStructIn(hn, xarStblGetFieldsIn(hn, env, stbl), args, scrut, env, stbl, lang)
		} else {
			return fLit
		}
	} else {
		return fLit
	}
}

// Combine `is_pair`/`isPair` with head and tail sub-conditions for Py, JS/TS, or Rust.
// local
func xarPjtrMPatPairIn(scrut any, c0 any, c1 any, lang any) any {
	return xarLangCase(
		lang,
		alCat("(is_pair(", scrut, ") and ", c0, " and ", c1, ")"),
		alCat("(isPair(", scrut, ") && ", c0, " && ", c1, ")"),
		xarRustAndParts(xarRustKeepNontrivial([]any{alCat("is_pair(", scrut, ")"), c0, c1}, nil)),
	)
}

// Combine sub-pattern tests of an `(or ...)` pattern into a host disjunction.
// local
func xarPjtrMPatOrIn(pats any, scrut any, env any, stbl any, lang any, acc any) any {
	if (!pairp(pats)) {
		if (acc == nil) {
			if alEqual(lang, "py") {
				return "False"
			} else {
				return "false"
			}
		} else {
			return alCat("(", stringJoin(
				reverse(acc),
				func() any { if alEqual(lang, "py") { return " or " }; return " || " }(),
			), ")")
		}
	} else {
		return xarPjtrMPatOrIn(
			alTail(pats),
			scrut,
			env,
			stbl,
			lang,
			alCons(xarPjtrMPatCondIn(alHead(pats), scrut, env, stbl, lang), acc),
		)
	}
}

// Compile a `(list ...)` pattern into nested pair checks terminated by nil check.
// local
func xarPjtrMPatListIn(pats any, scrut any, env any, stbl any, lang any) any {
	if (!pairp(pats)) {
		return xarLangCase(
			lang,
			alCat("(", scrut, " is None)"),
			alCat("(", scrut, " === null)"),
			alCat(xarWrapRecv(scrut), ".is_none()"),
		)
	} else {
		return xarPjtrMPatPairIn(
			scrut,
			xarPjtrMPatCondIn(alHead(pats), alCat("head(", scrut, ")"), env, stbl, lang),
			xarPjtrMPatListIn(alTail(pats), alCat("tail(", scrut, ")"), env, stbl, lang),
			lang,
		)
	}
}

// Compile a `(vec ...)` pattern into a host vector/array type + length + per-index conjunction.
// local
func xarPjtrMPatVecIn(pats any, idx any, n any, scrut any, env any, stbl any, lang any, acc any) any {
	if (!pairp(pats)) {
		hdr := xarLangCase(
			lang,
			alCat("isinstance(", scrut, ", list) and len(", scrut, ") == ", alStr(n)),
			alCat("Array.isArray(", scrut, ") && ", scrut, ".length === ", alStr(n)),
			alCat("is_vec(", scrut, ") && ", xarWrapRecv(scrut), ".len() == ", alStr(n)),
		)
		rev := reverse(acc)
		subs := func() any { if alEqual(lang, "rust") { return xarRustKeepNontrivial(rev, nil) }; return rev }()
		sep := func() any { if alEqual(lang, "py") { return " and " }; return " && " }()
		return alCat("(", stringJoin(alCons(hdr, subs), sep), ")")
	} else {
		return xarPjtrMPatVecIn(
			alTail(pats),
			alWrap((idx + 1)),
			n,
			scrut,
			env,
			stbl,
			lang,
			alCons(xarPjtrMPatCondIn(alHead(pats), alCat(scrut, "[", alStr(idx), "]"), env, stbl, lang), acc),
		)
	}
}

// Build field-access sub-conditions for every non-trivial field pattern of a struct or ADT match.
// local
func xarPjtrMPatStructFieldsIn(fields any, args any, scrut any, env any, stbl any, lang any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return reverse(acc)
	} else {
		f := xarSanitizeIdent(alStr(alHead(fields)), lang, xarStblKw(stbl, lang))
		sub := xarPjtrMPatCondIn(alHead(args), alCat(scrut, ".", f), env, stbl, lang)
		tLit := func() any { if alEqual(lang, "py") { return "True" }; return "true" }()
		return xarPjtrMPatStructFieldsIn(
			alTail(fields),
			alTail(args),
			scrut,
			env,
			stbl,
			lang,
			func() any { if alEqual(sub, tLit) { return acc }; return alCons(sub, acc) }(),
		)
	}
}

// Compile a struct or ADT variant test with all non-trivial field sub-conditions.
func xarPjtrMPatStructIn(hn any, fields any, args any, scrut any, env any, stbl any, lang any) any {
	kw := xarStblKw(stbl, lang)
	hdr := xarLangCase(
		lang,
		alCat("isinstance(", scrut, ", ", xarLookupPascalIn(hn, env, stbl, kw, "py"), ")"),
		func() any {
			adtKey, _, vmem, tmod := xarResolveAdtVar(hn, env, stbl)
			if (!(adtKey == nil)) {
				tlow := alGet(stbl, adtKey)
				dkey := func() any { if (tmod == nil) { return tlow }; return alCat(tmod, "/", tlow) }()
				dt := alGet(stbl, alCat("__adt_dtag_", dkey))
				dtag := func() any { if (dt == nil) { return "tag" }; return dt }()
				tagS := func() any {
					if alEqual(lang, "ts") {
						qlow := func() any { if (tmod == nil) { return stringDowncase(vmem) }; return alCat(tmod, "/", stringDowncase(vmem)) }()
						hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qlow)) }()
						base := func() any { if (hit == nil) { return xarPascalLoop(vmem, 0, alLen(vmem), true, nil) }; return hit }()
						return xarFixIdentHead(base, kw)
					} else {
						return xarLookupPascalIn(hn, env, stbl, kw, lang)
					}
				}()
				return alCat("(", scrut, " !== null && typeof ", scrut, " === \"object\" && ", scrut, ".", dtag, " === ", xarEscapeStr(tagS), ")")
			} else {
				return alCat("isStruct(", scrut, ", ", xarEscapeStr(xarLookupPascalIn(hn, env, stbl, kw, lang)), ")")
			}
		}(),
		func() any {
			adtKey, _, _, tmod := xarResolveAdtVar(hn, env, stbl)
			if (!(adtKey == nil)) {
				enumRaw := alGet(stbl, adtKey)
				enumKey := func() any { if (tmod == nil) { return enumRaw }; return alCat(tmod, "/", enumRaw) }()
				vname := xarLookupPascalIn(hn, env, stbl, kw, "rust")
				ename := xarLookupPascalIn(enumKey, env, stbl, kw, "rust")
				if (fields == nil) {
					return alCat("matches!(", scrut, ", ", ename, "::", vname, ")")
				} else {
					return alCat("matches!(", scrut, ", ", ename, "::", vname, "(..))")
				}
			} else {
				return alCat("is_struct(", scrut, ", ", xarEscapeStr(xarLookupPascalIn(hn, env, stbl, kw, "rust")), ")")
			}
		}(),
	)
	subs := xarPjtrMPatStructFieldsIn(fields, args, scrut, env, stbl, lang, nil)
	sep := func() any { if alEqual(lang, "py") { return " and " }; return " && " }()
	if (subs == nil) {
		return hdr
	} else {
		return alCat("(", stringJoin(alCons(hdr, subs), sep), ")")
	}
}

// Compile an Alien match pattern into a Python boolean condition expression.
func xarPatExprCondIn(pat any, scrut any, env any, stbl any) any {
	return xarPjtrMPatCondIn(pat, scrut, env, stbl, "py")
}

// Extract `(var-sym . access-expr)` bindings from a pattern for expression-mode `match` or `if`-chain
// lowering.
func xarPatCollectBindsIn(pat any, access any, env any, stbl any, lang any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
			return acc
		} else {
			return alCons(alCons(pat, access), acc)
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
			hacc := alCat("head(", access, ")")
			tacc := alCat("tail(", access, ")")
			return xarPatCollectBindsIn(
				alHead(alTail(args)),
				tacc,
				env,
				stbl,
				lang,
				xarPatCollectBindsIn(alHead(args), hacc, env, stbl, lang, acc),
			)
		} else if alEqual(hn, "list") {
			return xarPatCollectListBindsIn(args, access, env, stbl, lang, acc)
		} else if alEqual(hn, "vec") {
			return xarPatCollectVecBindsIn(args, 0, access, env, stbl, lang, acc)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			return xarPatCollectStructBindsIn(
				xarStblGetFieldsIn(hn, env, stbl),
				args,
				access,
				env,
				stbl,
				lang,
				acc,
			)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Recursively collect variable bindings from each element of a `(list ...)` pattern via `head`/`tail`
// chains.
func xarPatCollectListBindsIn(pats any, access any, env any, stbl any, lang any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		return xarPatCollectListBindsIn(
			alTail(pats),
			alCat("tail(", access, ")"),
			env,
			stbl,
			lang,
			xarPatCollectBindsIn(alHead(pats), alCat("head(", access, ")"), env, stbl, lang, acc),
		)
	}
}

// Recursively collect variable bindings from each indexed slot of a `(vec ...)` pattern.
func xarPatCollectVecBindsIn(pats any, idx any, access any, env any, stbl any, lang any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		return xarPatCollectVecBindsIn(
			alTail(pats),
			alWrap((idx + 1)),
			access,
			env,
			stbl,
			lang,
			xarPatCollectBindsIn(alHead(pats), alCat(access, "[", alStr(idx), "]"), env, stbl, lang, acc),
		)
	}
}

// Recursively collect variable bindings from each named field of a struct/variant pattern.
func xarPatCollectStructBindsIn(fields any, args any, access any, env any, stbl any, lang any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return acc
	} else {
		f := xarSanitizeIdent(alStr(alHead(fields)), lang, xarStblKw(stbl, lang))
		facc := alCat(access, ".", f)
		return xarPatCollectStructBindsIn(
			alTail(fields),
			alTail(args),
			access,
			env,
			stbl,
			lang,
			xarPatCollectBindsIn(alHead(args), facc, env, stbl, lang, acc),
		)
	}
}

// Pattern variable set helpers (for `or`-pattern shared bindings & expansion)
func xarPatBindVarsIn(pat any, env any, stbl any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
			return acc
		} else {
			return alPut(acc, nm, true)
		}
	} else if (!pairp(pat)) {
		return acc
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit")))) {
		return acc
	} else if symbolp(alHead(pat)) {
		return xarPatsBindVarsIn(alTail(pat), env, stbl, acc)
	} else {
		return acc
	}
}

func xarPatsBindVarsIn(ps any, env any, stbl any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		return xarPatsBindVarsIn(alTail(ps), env, stbl, xarPatBindVarsIn(alHead(ps), env, stbl, acc))
	}
}

func xarMapSameKeysLoop(ks any, b any) any {
	if (ks == nil) {
		return true
	} else if (!(alHas(b, alHead(ks)))) {
		return nil
	} else {
		return xarMapSameKeysLoop(alTail(ks), b)
	}
}

func xarMapSameKeysP(a any, b any) any {
	return alAnd((alLen(a) == alLen(b)), func() any { return xarMapSameKeysLoop(mapKeys(a), b) })
}

func xarOrSameVarsLoop(ps any, v0 any, env any, stbl any) any {
	if (!pairp(ps)) {
		return (ps == nil)
	} else if (!(alTruthy(xarMapSameKeysP(v0, xarPatBindVarsIn(alHead(ps), env, stbl, map[any]any{}))))) {
		return nil
	} else {
		return xarOrSameVarsLoop(alTail(ps), v0, env, stbl)
	}
}

func xarOrSameVarsInP(ps any, env any, stbl any) any {
	if (!pairp(ps)) {
		return nil
	} else {
		v0 := xarPatBindVarsIn(alHead(ps), env, stbl, map[any]any{})
		return xarOrSameVarsLoop(alTail(ps), v0, env, stbl)
	}
}

func xarSharedAddVars(ks any, rmap any, shared any) any {
	if (ks == nil) {
		return shared
	} else {
		k := alHead(ks)
		v := alGet(rmap, k)
		return xarSharedAddVars(
			alTail(ks),
			rmap,
			func() any { if (v == nil) { return shared }; return alPut(shared, k, v) }(),
		)
	}
}

func xarPatHasOrBindsInP(pat any, env any, stbl any) any {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return nil
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return nil
	} else if alEqual(alStr(alHead(pat)), "or") {
		return (alLen(xarPatsBindVarsIn(alTail(pat), env, stbl, map[any]any{})) > 0)
	} else {
		return xarPatsHasOrBindsInP(alTail(pat), env, stbl)
	}
}

func xarPatsHasOrBindsInP(ps any, env any, stbl any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xarPatHasOrBindsInP(alHead(ps), env, stbl)) {
		return true
	} else {
		return xarPatsHasOrBindsInP(alTail(ps), env, stbl)
	}
}

func xarPatCartPrependOne(h any, tails any, acc any) any {
	if (tails == nil) {
		return reverse(acc)
	} else {
		return xarPatCartPrependOne(h, alTail(tails), alCons(alCons(h, alHead(tails)), acc))
	}
}

func xarPatCartPrepend(heads any, tails any, acc any) any {
	if (heads == nil) {
		return acc
	} else {
		return xarPatCartPrepend(
			alTail(heads),
			tails,
			xarAppendFast(acc, xarPatCartPrependOne(alHead(heads), tails, nil)),
		)
	}
}

func xarPatExpandArgs(args any, env any, stbl any) any {
	if (!pairp(args)) {
		return []any{nil}
	} else {
		hAlts := xarPatExpandOrsIn(alHead(args), env, stbl)
		tAlts := xarPatExpandArgs(alTail(args), env, stbl)
		return xarPatCartPrepend(hAlts, tAlts, nil)
	}
}

func xarPatWrapHead(hd any, combos any, acc any) any {
	if (combos == nil) {
		return reverse(acc)
	} else {
		return xarPatWrapHead(hd, alTail(combos), alCons(alCons(hd, alHead(combos)), acc))
	}
}

func xarPatExpandOrList(ps any, env any, stbl any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		return xarPatExpandOrList(
			alTail(ps),
			env,
			stbl,
			xarAppendFast(acc, xarPatExpandOrsIn(alHead(ps), env, stbl)),
		)
	}
}

func xarPatExpandOrsIn(pat any, env any, stbl any) any {
	if (!(alTruthy(xarPatHasOrBindsInP(pat, env, stbl)))) {
		return []any{pat}
	} else if alEqual(alStr(alHead(pat)), "or") {
		return xarPatExpandOrList(alTail(pat), env, stbl, nil)
	} else {
		return xarPatWrapHead(alHead(pat), xarPatExpandArgs(alTail(pat), env, stbl), nil)
	}
}

func xarOrPlainClauses(alts any, body any, rem any) any {
	if (alts == nil) {
		return rem
	} else {
		return alCons(alCons(alHead(alts), body), xarOrPlainClauses(alTail(alts), body, rem))
	}
}

func xarNegateCondList(conds any, lang any, acc any) any {
	if (conds == nil) {
		return reverse(acc)
	} else {
		c := alHead(conds)
		nc := func() any { if alEqual(lang, "py") { return alCat("(not ", c, ")") }; return alCat("(!", xarWrapRecv(c), ")") }()
		return xarNegateCondList(alTail(conds), lang, alCons(nc, acc))
	}
}

func xarPrependPrevNegs(prevConds any, condS any, lang any) any {
	if (prevConds == nil) {
		return condS
	} else {
		negs := xarNegateCondList(reverse(prevConds), lang, nil)
		sep := func() any { if alEqual(lang, "py") { return " and " }; return " && " }()
		return alCat("(", stringJoin(xarAppendFast(negs, []any{condS}), sep), ")")
	}
}

// Split a `match` clause into `(values pattern has-guard guard-expr body-forms)`, handling optional
// `:when` guards.
func xarSplitMatchClause(cl any) (any, any, any, any) {
	if (pairp(cl) &&
		pairp(alTail(cl)) &&
		pairp(alTail(alTail(cl))) &&
		symbolp(alHead(alTail(cl))) &&
		alEqual(stringDowncase(alStr(alHead(alTail(cl)))), ":when") &&
		pairp(alTail(alTail(alTail(cl))))) {
		return alHead(cl), true, alHead(alTail(alTail(cl))), alTail(alTail(alTail(cl)))
	} else {
		return func() any { if pairp(cl) { return alHead(cl) }; return alSym("_") }(), nil, nil, func() any { if pairp(cl) { return alTail(cl) }; return []any{nil} }()
	}
}

// Separate a `recv-match` clause list into pattern clauses plus an optional `(:after timeout ...)`
// fallback.
func xarSplitRecvClauses(clauses any, accP any) (any, any, any, any) {
	if (!pairp(clauses)) {
		return reverse(accP), nil, nil, nil
	} else {
		cl := alHead(clauses)
		if (pairp(cl) &&
			pairp(alHead(cl)) &&
			symbolp(alHead(alHead(cl))) &&
			alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after")) {
			a0 := alHead(cl)
			toE := func() any { if pairp(alTail(a0)) { return alHead(alTail(a0)) }; return 0 }()
			abody := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			return reverse(accP), true, toE, abody
		} else {
			return xarSplitRecvClauses(alTail(clauses), alCons(cl, accP))
		}
	}
}

func xarPatIsAdtInP(pat any, env any, stbl any) any {
	if (pairp(pat) && symbolp(alHead(pat)) && alEqual(alStr(alHead(pat)), "or")) {
		return xarPatsAnyAdtInP(alTail(pat), env, stbl)
	} else if (pairp(pat) && symbolp(alHead(pat)) && alTruthy(xarAdtCtorHeadP(alStr(alHead(pat)), env, stbl))) {
		return true
	} else if (symbolp(pat) &&
		alTruthy(func() any {
			sn := stringDowncase(alStr(pat))
			return alAnd(
				(!(alEqual(sn, "_"))),
				func() any {
					return alAnd(
						(!(alEqual(sn, "else"))),
						func() any {
							return alAnd(
								(!(alEqual(sn, "t"))),
								func() any {
									return alAnd((!(alEqual(sn, "nil"))), func() any { return xarAdtCtorHeadP(alStr(pat), env, stbl) })
								},
							)
						},
					)
				},
			)
		}())) {
		return true
	} else {
		return nil
	}
}

func xarPatsAnyAdtInP(ps any, env any, stbl any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xarPatIsAdtInP(alHead(ps), env, stbl)) {
		return true
	} else {
		return xarPatsAnyAdtInP(alTail(ps), env, stbl)
	}
}

// Detect whether any clause in a `match` discriminates on an ADT variant (so bare `t` acts as a
// wildcard fallback rather than boolean true).
func xarMatchAdtInP(clauses any, env any, stbl any) any {
	if ((!pairp(clauses)) || (stbl == nil)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarMatchAdtInP(alTail(clauses), env, stbl)
		} else if alTruthy(xarPatIsAdtInP(alHead(cl), env, stbl)) {
			return true
		} else {
			return xarMatchAdtInP(alTail(clauses), env, stbl)
		}
	}
}

func xarPyWrapPatGuard(bnds any, guard any, env any, stbl any) any {
	if (bnds == nil) {
		return xarRenderCond(guard, env, stbl, "py")
	} else {
		ps, as, env2 := xarPyPatBindsPrep(bnds, env, nil, nil)
		gstr := xarRenderCond(guard, env2, stbl, "py")
		return alCat("(lambda ", stringJoin(ps, ", "), ": ", gstr, ")(", stringJoin(as, ", "), ")")
	}
}

func xarPyMatchExprOrAlts(mv any, alts any, guard any, body any, rem any, env any, stbl any, isAdt any, prevConds any) any {
	if (alts == nil) {
		return xarPyMatchExprLoop(mv, rem, env, stbl, isAdt)
	} else {
		pat := alHead(alts)
		isWild := alOr(
			alEq(pat, alSym("_")),
			func() any {
				return alAnd(isAdt, func() any { return alEq(pat, true) })
			},
		)
		condS := func() any { if alTruthy(isWild) { return "True" }; return xarPatExprCondIn(pat, mv, env, stbl) }()
		bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarPatCollectBindsIn(pat, mv, env, stbl, "py", nil)) }()
		bExpr := xarPyWrapPatBinds(bnds, body, env, stbl)
		gExpr := xarPyWrapPatGuard(bnds, guard, env, stbl)
		c1 := func() any { if alEqual(condS, "True") { return gExpr }; return alCat("(", condS, " and ", gExpr, ")") }()
		fullCond := xarPrependPrevNegs(prevConds, c1, "py")
		return alCat("(", bExpr, " if ", fullCond, " else ", xarPyMatchExprOrAlts(
			mv,
			alTail(alts),
			guard,
			body,
			rem,
			env,
			stbl,
			isAdt,
			alCons(condS, prevConds),
		), ")")
	}
}

// Tail-recursively lower expression-position `(match ...)` in Python into O(N)-assembled conditional frames.
// local
func xarPyMatchExprTail(mv any, clauses any, env any, stbl any, isAdt any, frames any) string {
	if (!pairp(clauses)) {
		return xarAndorChain(frames, "None", "py")
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarPyMatchExprTail(mv, rem, env, stbl, isAdt, frames)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			if alTruthy(xarPatHasOrBindsInP(pat, env, stbl)) {
				alts := xarPatExpandOrsIn(pat, env, stbl)
				if alTruthy(hasG) {
					return xarAndorChain(
						frames,
						xarPyMatchExprOrAlts(mv, alts, guard, body, rem, env, stbl, isAdt, nil),
						"py",
					)
				} else {
					return xarPyMatchExprTail(mv, xarOrPlainClauses(alts, body, rem), env, stbl, isAdt, frames)
				}
			} else {
				isWild := alOr(
					alEq(pat, alSym("_")),
					func() any {
						return alAnd(isAdt, func() any { return alEq(pat, true) })
					},
				)
				condS := func() any { if alTruthy(isWild) { return "True" }; return xarPatExprCondIn(pat, mv, env, stbl) }()
				bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarPatCollectBindsIn(pat, mv, env, stbl, "py", nil)) }()
				bExpr := xarPyWrapPatBinds(bnds, body, env, stbl)
				gExpr := func() any { if alTruthy(hasG) { return xarPyWrapPatGuard(bnds, guard, env, stbl) }; return nil }()
				fullCond := func() any {
					if (!alTruthy(hasG)) {
						return condS
					} else if alEqual(condS, "True") {
						return gExpr
					} else {
						return alCat("(", condS, " and ", gExpr, ")")
					}
				}()
				if ((!alTruthy(hasG)) && alEqual(condS, "True")) {
					return xarAndorChain(frames, bExpr, "py")
				} else {
					return xarPyMatchExprTail(
						mv,
						rem,
						env,
						stbl,
						isAdt,
						alCons([]any{alSym("or-cond"), fullCond, bExpr}, frames),
					)
				}
			}
		}
	}
}

// Lower expression-position `(match ...)` in Python into nested ternary expressions with optional
// `:when` guards and pattern bindings.
func xarPyMatchExprLoop(mv any, clauses any, env any, stbl any, isAdt any) any {
	return xarPyMatchExprTail(mv, clauses, env, stbl, isAdt, nil)
}

// Lower expression-position `(recv-match ...)` in Python using `recv()` or `recv_timeout(...)` with
// an `:after` timeout branch.
func xarPyRecvMatchExpr(args any, env any, stbl any) any {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(args, nil)
	isAdt := xarMatchAdtInP(pcls, env, stbl)
	if (!alTruthy(hasAfter)) {
		mv, env2 := xarEnvAlloc(alSym("__xar_m"), env, "py", true)
		bodyS := xarPyMatchExprLoop(mv, pcls, env2, stbl, isAdt)
		return xarPyFmtIifeLambda(mv, bodyS, "recv()")
	} else {
		msgv, env1 := xarEnvAlloc(alSym("__xar_msg"), env, "py", true)
		mv, env2 := xarEnvAlloc(alSym("__xar_m"), env1, "py", true)
		tstr := xarRenderExpr(toE, env, stbl, "py")
		aExpr := xarRenderPrognExpr(abody, env1, stbl, "py")
		mExpr := func() any { if (pcls == nil) { return "None" }; return xarPyMatchExprLoop(mv, pcls, env2, stbl, isAdt) }()
		valExpr := func() any { if (pcls == nil) { return "None" }; return xarPyFmtIifeLambda(mv, mExpr, alCat(msgv, "[1]")) }()
		condBody := xarFmtCondExpr(alCat("(", msgv, " is None)"), aExpr, valExpr, "py")
		return xarPyFmtIifeLambda(msgv, condBody, alCat("recv_timeout(", tstr, ")"))
	}
}

// Wrap a Python expression-mode match body or guard in an immediately invoked lambda binding
// extracted pattern variables.
func xarPyWrapPatBinds(bnds any, body any, env any, stbl any) any {
	if (bnds == nil) {
		return xarRenderPrognExpr(body, env, stbl, "py")
	} else {
		ps, as, env2 := xarPyPatBindsPrep(bnds, env, nil, nil)
		bstr := xarRenderPrognExpr(body, env2, stbl, "py")
		return alCat("(lambda ", stringJoin(ps, ", "), ": ", bstr, ")(", stringJoin(as, ", "), ")")
	}
}

// Allocate fresh Python parameter names for extracted `(sym . access-expr)` pattern bindings.
func xarPyPatBindsPrep(bnds any, env any, accPs any, accAs any) (any, any, any) {
	if (bnds == nil) {
		return reverse(accPs), reverse(accAs), env
	} else {
		sym := alHead(alHead(bnds))
		aexpr := alTail(alHead(bnds))
		nm, env2 := xarEnvAlloc(sym, env, "py", true)
		return xarPyPatBindsPrep(alTail(bnds), env2, alCons(nm, accPs), alCons(aexpr, accAs))
	}
}

// Python 3.10+ native `match` statement pattern compiler
// Test whether a pattern symbol is a variable binder rather than `_`, `nil`, `t`, or a 0-field ADT variant (a
// top-level `else` head was already normalized to `_`).
func xarPyPatIsVarInP(pat any, env any, stbl any) any {
	return alAnd(
		symbolp(pat),
		func() any {
			return func() any {
				nm := alStr(pat)
				return ((!(alEqual(nm, "_"))) &&
					(!(alEqual(nm, "nil"))) &&
					(!(alEqual(nm, "t"))) &&
					(!(alTruthy(xarAdtZeroFieldInP(pat, env, stbl)))))
			}()
		},
	)
}

// Flatten nested (cons p1 (cons p2 ... tail)) for Python PEP 634 sequence patterns.
// Returns (values heads-list tail-pat ok-p). Valid PEP 634 tails: nil, 'nil, (list ...), _, else, or bare var.
func xarPyConsFlatten(pat any, env any, stbl any, acc any) any {
	if (pairp(pat) &&
		symbolp(alHead(pat)) &&
		alEqual(alStr(alHead(pat)), "cons") &&
		(xarProperListLen(alTail(pat)) == 2)) {
		return xarPyConsFlatten(alHead(alTail(alTail(pat))), env, stbl, alCons(alHead(alTail(pat)), acc))
	} else if ((pat == nil) ||
		(symbolp(pat) && alEqual(alStr(pat), "nil")) ||
		(pairp(pat) &&
			symbolp(alHead(pat)) &&
			alEq(alHead(pat), alSym("quote")) &&
			(alHead(alTail(pat)) == nil))) {
		return alValues(reverse(acc), nil, true)
	} else if (pairp(pat) &&
		symbolp(alHead(pat)) &&
		alEqual(alStr(alHead(pat)), "list") &&
		alTruthy(xarProperListP(alTail(pat)))) {
		return alValues(xarAppendFast(reverse(acc), alTail(pat)), nil, true)
	} else if (symbolp(pat) && alEqual(alStr(pat), "_")) {
		return alValues(reverse(acc), alSym("_"), true)
	} else if alTruthy(xarPyPatIsVarInP(pat, env, stbl)) {
		return alValues(reverse(acc), pat, true)
	} else {
		return alValues(nil, nil, nil)
	}
}

// Python PEP 634 `case 0:` / `case 1:` / `case 1.0:` uses `==`, conflating bool/int/float.
// Reject bare and quoted numeric literals here so Python falls back to the `al_equal` if-chain!
// Check whether a pattern can be compiled directly to a Python 3.10+ `match`/`case` pattern without
// losing semantics or PEP 634 irrefutability rules (`_` and `else` are only valid when `is-last`).
func xarPyPatCanMatchInP(pat any, env any, stbl any, isLast any) any {
	if ((pat == nil) || alEq(pat, true) || stringp(pat)) {
		return true
	} else if (numberp(pat) || f64p(pat)) {
		return nil
	} else if symbolp(pat) {
		nm := alStr(pat)
		return alOr(
			alEqual(nm, "nil"),
			func() any {
				return alOr(
					alEqual(nm, "t"),
					func() any {
						return alOr(xarAdtZeroFieldInP(pat, env, stbl), func() any { return isLast })
					},
				)
			},
		)
	} else if (!pairp(pat)) {
		return nil
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return (symbolp(alHead(alTail(pat))) ||
			(alHead(alTail(pat)) == nil) ||
			alEq(alHead(alTail(pat)), true) ||
			stringp(alHead(alTail(pat))))
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return nil
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			return alAnd(
				xarOrSameVarsInP(args, env, stbl),
				func() any {
					return alAnd(
						xarPyPatsNoQuoteP(args),
						func() any {
							return xarPyPatsCanMatchOrInP(args, env, stbl, isLast)
						},
					)
				},
			)
		} else if alEqual(hn, "cons") {
			if (xarProperListLen(args) == 2) {
				heads, _, okF := xarPyConsFlatten(pat, env, stbl, nil)
				return alAnd(okF, func() any { return xarPyPatsCanMatchInP(heads, env, stbl, true) })
			} else {
				return nil
			}
		} else if alTruthy(xarStrEq2(hn, "list", "vec")) {
			return xarPyPatsCanMatchInP(args, env, stbl, true)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			return alAnd(
				(xarProperListLen(args) == xarProperListLen(xarStblGetFieldsIn(hn, env, stbl))),
				func() any {
					return xarPyPatsCanMatchInP(args, env, stbl, true)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verify that every sub-pattern in a list is eligible for Python native `match`/`case` compilation.
func xarPyPatsCanMatchInP(ps any, env any, stbl any, isLast any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if alTruthy(xarPyPatCanMatchInP(alHead(ps), env, stbl, isLast)) {
		return xarPyPatsCanMatchInP(alTail(ps), env, stbl, isLast)
	} else {
		return nil
	}
}

// Verify `or` sub-patterns under PEP 634: irrefutable patterns are only allowed in the final alternative
// when the `or` itself is in final/guarded position.
func xarPyPatsCanMatchOrInP(ps any, env any, stbl any, isLast any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if (alTail(ps) == nil) {
		return xarPyPatCanMatchInP(alHead(ps), env, stbl, isLast)
	} else if alTruthy(xarPyPatCanMatchInP(alHead(ps), env, stbl, nil)) {
		return xarPyPatsCanMatchOrInP(alTail(ps), env, stbl, isLast)
	} else {
		return nil
	}
}

// Reject quoted symbols inside Python `or` patterns since they require guard temporaries unsupported
// across `|` alternatives.
func xarPyPatsNoQuoteP(ps any) any {
	if (!pairp(ps)) {
		return (ps == nil)
	} else {
		p := alHead(ps)
		if (pairp(p) &&
			symbolp(alHead(p)) &&
			alEq(alHead(p), alSym("quote")) &&
			pairp(alTail(p)) &&
			symbolp(alHead(alTail(p)))) {
			return nil
		} else if pairp(p) {
			return alAnd(xarPyPatsNoQuoteP(p), func() any { return xarPyPatsNoQuoteP(alTail(ps)) })
		} else {
			return xarPyPatsNoQuoteP(alTail(ps))
		}
	}
}

// Check every clause of a `(match ...)` for Python native `match`/`case` eligibility, rejecting
// non-final unguarded wildcards (including ADT `t` catch-alls).
func xarPyMatchAllOkLoop(clauses any, env any, stbl any, isAdt any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return nil
		} else {
			pat, hasG, _, _ := xarSplitMatchClause(cl)
			allowWild := alOr((rem == nil), func() any { return hasG })
			if (alTruthy(isAdt) && alEq(pat, true) && (!alTruthy(allowWild))) {
				return nil
			} else if alTruthy(xarPyPatCanMatchInP(pat, env, stbl, allowWild)) {
				return xarPyMatchAllOkLoop(rem, env, stbl, isAdt)
			} else {
				return nil
			}
		}
	}
}

// Determine whether an entire `(match ...)` can use Python 3.10+ native `match`/`case`, falling back
// to `if`/`elif` otherwise.
func xarPyMatchAllOkInP(clauses any, env any, stbl any) any {
	return xarPyMatchAllOkLoop(clauses, env, stbl, xarMatchAdtInP(clauses, env, stbl))
}

// Allocate an unused `_xa_mN` temporary identifier for guarding quoted-symbol patterns in Python
// `match`.
func xarPyFreshTemp(gid any, env any) (any, any, any) {
	used := xarEnvUsed(env)
	cand := alCat("_xa_m", alStr(gid))
	if alHas(used, cand) {
		return xarPyFreshTemp(alWrap((gid + 1)), env)
	} else {
		nenv := []any{
			xarEnvRmap(env),
			alPut(used, cand, true),
			xarEnvKw(env),
			xarEnvCurmod(env),
			xarEnvAliases(env),
			xarEnvUnqual(env),
		}
		return cand, nenv, alWrap((gid + 1))
	}
}

func xarStrListHasP(xs any, s any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xarStrListHasP(alTail(xs), s)
	}
}

func xarPyStarNormLines(svs any, lvl any, acc any) any {
	if (svs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(svs)
		return xarPyStarNormLines(
			alTail(svs),
			lvl,
			alCons(alCat(xarIndent(lvl), v, " = ", v, " or None\n"), acc),
		)
	}
}

func xarPyStarGuardArgs(svs any, acc any) any {
	if (svs == nil) {
		return reverse(acc)
	} else {
		return xarPyStarGuardArgs(alTail(svs), alCons(alCat("(", alHead(svs), " or None)"), acc))
	}
}

// Compile Python `match` pattern -> (values pat-str guards-rev star-vars-rev env gid)
// `shared` maps bound symbol names from earlier `or` alternatives to their already-allocated rendered names.
// `stars` collects capture variable names bound via `*rest` so empty `[]` is normalized to `None` (Alien `nil`).
func xarPyCompilePatIn(pat any, env any, stbl any, guards any, stars any, gid any, shared any) any {
	if (pat == nil) {
		return alValues("None", guards, stars, env, gid)
	} else if alEq(pat, true) {
		return alValues("True", guards, stars, env, gid)
	} else if (numberp(pat) || f64p(pat)) {
		return alValues(xarNumLit(pat, "py"), guards, stars, env, gid)
	} else if stringp(pat) {
		return alValues(xarEscapeStr(pat), guards, stars, env, gid)
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "_") {
			return alValues("_", guards, stars, env, gid)
		} else if alEqual(nm, "nil") {
			return alValues("None", guards, stars, env, gid)
		} else if alEqual(nm, "t") {
			return alValues("True", guards, stars, env, gid)
		} else if alTruthy(xarAdtZeroFieldInP(pat, env, stbl)) {
			return alValues(alCat(xarLookupPascalIn(nm, env, stbl, xarStblKw(stbl, "py"), "py"), "()"), guards, stars, env, gid)
		} else if ((!(shared == nil)) && alHas(shared, nm)) {
			return alValues(alGet(shared, nm), guards, stars, env, gid)
		} else {
			vn, env2 := xarEnvAlloc(pat, env, "py", true)
			return alValues(vn, guards, stars, env2, gid)
		}
	} else if (pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		qv := alHead(alTail(pat))
		if (qv == nil) {
			return alValues("None", guards, stars, env, gid)
		} else if alEq(qv, true) {
			return alValues("True", guards, stars, env, gid)
		} else if (numberp(qv) || f64p(qv)) {
			return alValues(xarNumLit(qv, "py"), guards, stars, env, gid)
		} else if stringp(qv) {
			return alValues(xarEscapeStr(qv), guards, stars, env, gid)
		} else {
			gv, env2, gid2 := xarPyFreshTemp(gid, env)
			gcond := alCat(gv, " == ", xarRenderQuote(qv, "py"))
			return alValues(gv, alCons(gcond, guards), stars, env2, gid2)
		}
	} else if (pairp(pat) && symbolp(alHead(pat))) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			if (args == nil) {
				return alValues("_", guards, stars, env, gid)
			} else {
				p0, g1, s1, env1, gid1 := xarPyCompilePatIn(alHead(args), env, stbl, guards, stars, gid, shared)
				v0 := xarPatBindVarsIn(alHead(args), env, stbl, map[any]any{})
				orSh := xarSharedAddVars(
					mapKeys(v0),
					xarEnvRmap(env1),
					func() any { if (shared == nil) { return map[any]any{} }; return shared }(),
				)
				ps, g2, s2, env2, gid2 := xarPyCompilePatListIn(alTail(args), env1, stbl, g1, s1, gid1, orSh, []any{p0})
				return alValues(stringJoin(ps, " | "), g2, s2, env2, gid2)
			}
		} else if alEqual(hn, "cons") {
			heads, tailPat, _ := xarPyConsFlatten(pat, env, stbl, nil)
			ps, g1, s1, env1, gid1 := xarPyCompilePatListIn(heads, env, stbl, guards, stars, gid, shared, nil)
			if (tailPat == nil) {
				return alValues(alCat("[", stringJoin(ps, ", "), "]"), g1, s1, env1, gid1)
			} else {
				tstr, g2, s2, env2, gid2 := xarPyCompilePatIn(tailPat, env1, stbl, g1, s1, gid1, shared)
				isW := alEqual(tstr, "_")
				restP := func() any { if alTruthy(isW) { return "*_" }; return alCat("*", tstr) }()
				s3 := func() any { if (alTruthy(isW) || alTruthy(xarStrListHasP(s2, tstr))) { return s2 }; return alCons(tstr, s2) }()
				return alValues(alCat("[", stringJoin(xarAppendFast(ps, []any{restP}), ", "), "]"), g2, s3, env2, gid2)
			}
		} else if alEqual(hn, "list") {
			if (args == nil) {
				return alValues("None", guards, stars, env, gid)
			} else {
				ps, g2, s2, env2, gid2 := xarPyCompilePatListIn(args, env, stbl, guards, stars, gid, shared, nil)
				return alValues(alCat("[", stringJoin(ps, ", "), "]"), g2, s2, env2, gid2)
			}
		} else if alEqual(hn, "vec") {
			ps, g2, s2, env2, gid2 := xarPyCompilePatListIn(args, env, stbl, guards, stars, gid, shared, nil)
			return alValues(alCat("[", stringJoin(ps, ", "), "]"), g2, s2, env2, gid2)
		} else {
			sname := xarLookupPascalIn(hn, env, stbl, xarStblKw(stbl, "py"), "py")
			ps, g2, s2, env2, gid2 := xarPyCompilePatListIn(args, env, stbl, guards, stars, gid, shared, nil)
			return alValues(alCat(sname, "(", stringJoin(ps, ", "), ")"), g2, s2, env2, gid2)
		}
	} else {
		return alValues("_", guards, stars, env, gid)
	}
}

// Compile a list of sub-patterns for Python native `match`, threading guard expressions, lexical env,
// and temp IDs.
func xarPyCompilePatListIn(pats any, env any, stbl any, guards any, stars any, gid any, shared any, acc any) (any, any, any, any, any) {
	if (!pairp(pats)) {
		return reverse(acc), guards, stars, env, gid
	} else {
		ps, g2, s2, env2, gid2 := xarPyCompilePatIn(alHead(pats), env, stbl, guards, stars, gid, shared)
		return xarPyCompilePatListIn(alTail(pats), env2, stbl, g2, s2, gid2, shared, alCons(ps, acc))
	}
}

func xarPyCompilePat(pat any, env any, stbl any, guards any, gid any) any {
	return xarPyCompilePatIn(pat, env, stbl, guards, nil, gid, nil)
}

// Emit Python 3.10+ `case <pat> [if <guards>]:` blocks for every clause of a native `match`
// statement.
func xarRenderPyMatchClauses(clauses any, mode any, lvl any, env any, stbl any, isAdt any, acc any) any {
	if (!pairp(clauses)) {
		return bytesConcat(reverse(acc))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderPyMatchClauses(rem, mode, lvl, env, stbl, isAdt, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			isWild := alOr(
				alEq(pat, alSym("_")),
				func() any {
					return alAnd(isAdt, func() any { return alEq(pat, true) })
				},
			)
			pstr, guards0, stars0, env2, _ := func() any { if alTruthy(isWild) { return alValues("_", nil, nil, env, 0) }; return xarPyCompilePat(pat, env, stbl, nil, 0) }()
			svs := reverse(stars0)
			g0 := func() any { if alTruthy(hasG) { return xarRenderCond(guard, env2, stbl, "py") }; return nil }()
			g1 := func() any { if (alTruthy(hasG) && (!(svs == nil))) { return alCat("(lambda ", stringJoin(svs, ", "), ": ", g0, ")(", stringJoin(xarPyStarGuardArgs(svs, nil), ", "), ")") }; return g0 }()
			guards := func() any { if alTruthy(hasG) { return alCons(g1, guards0) }; return guards0 }()
			pad := xarIndent(lvl)
			graw := func() any {
				if (guards == nil) {
					return ""
				} else {
					gs := reverse(guards)
					if (alTail(gs) == nil) {
						return alHead(gs)
					} else {
						return xarFmtBinChain(gs, "and", "    ", 96)
					}
				}
			}()
			gstr := func() any { if (guards == nil) { return "" }; return alCat(" if ", xarIndentCont(xarWrapPyCond(graw), pad)) }()
			hdr := alCat(pad, "case ", pstr, gstr, ":\n")
			normS := xarPyStarNormLines(svs, alWrap((lvl + 1)), nil)
			b1 := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			bstr := alCat(normS, xarRenderStmts(b1, mode, alWrap((lvl + 1)), env2, stbl, "py", nil))
			return xarRenderPyMatchClauses(rem, mode, lvl, env, stbl, isAdt, alCons(bstr, alCons(hdr, acc)))
		}
	}
}

// JS/TS/Py-fallback `match` via clean if/else if/else chain
// Join non-empty Rust boolean conjunction parts with ` && ` (or `"true"` when empty).
func xarRustAndParts(parts any) any {
	if (parts == nil) {
		return "true"
	} else if (alTail(parts) == nil) {
		return alHead(parts)
	} else {
		return alCat("(", stringJoin(parts, " && "), ")")
	}
}

// Filter out trivial `"true"` conditions from a Rust conjunction list.
func xarRustKeepNontrivial(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarRustKeepNontrivial(
			alTail(xs),
			func() any { if alEqual(alHead(xs), "true") { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// Emit local variable binding statements (`nm = expr` / `const nm = expr` / `let nm = expr`) for a
// matched branch's extracted fields.
func xarEmitPatBinds(bnds any, lvl any, env any, lang any, acc any) (any, any) {
	if (bnds == nil) {
		return env, bytesConcat(reverse(acc))
	} else {
		sym := alHead(alHead(bnds))
		aexpr := alTail(alHead(bnds))
		pad := xarLangIndent(lang, lvl)
		nm, env2 := xarEnvAlloc(sym, env, lang, true)
		line := func() any {
			if alEqual(lang, "py") {
				return alCat(pad, nm, " = ", aexpr, "\n")
			} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
				return alCat(pad, "const ", nm, " = ", aexpr, ";\n")
			} else {
				return alCat(pad, "let ", nm, " = ", aexpr, ";\n")
			}
		}()
		return xarEmitPatBinds(alTail(bnds), lvl, env2, lang, alCons(line, acc))
	}
}

// Pair bound guard parameter names with their scrutinee access expressions for inline guard
// evaluation.
func xarCollectGuardBindParts(bnds any, env2 any, lang any, accP any, accA any) (any, any) {
	if (bnds == nil) {
		return reverse(accP), reverse(accA)
	} else {
		b := alHead(bnds)
		nm := xarEnvLookup(alHead(b), env2, lang)
		ax := alTail(b)
		return xarCollectGuardBindParts(alTail(bnds), env2, lang, alCons(nm, accP), alCons(ax, accA))
	}
}

// Render a `:when` guard expression, wrapping it in an immediately invoked lambda/closure when the
// guard references pattern binders.
func xarRenderGuardWithBinds(guard any, bnds any, env2 any, stbl any, lang any) any {
	gstr := xarRenderCond(guard, env2, stbl, lang)
	if (bnds == nil) {
		return gstr
	} else {
		pnames, accs := xarCollectGuardBindParts(bnds, env2, lang, nil, nil)
		if alEqual(lang, "py") {
			return alCat("(lambda ", stringJoin(pnames, ", "), ": ", gstr, ")(", stringJoin(accs, ", "), ")")
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat("((", stringJoin(pnames, ", "), ") => ", gstr, ")(", stringJoin(accs, ", "), ")")
		} else {
			return alCat("(|", stringJoin(pnames, ", "), "| ", gstr, ")(", stringJoin(accs, ", "), ")")
		}
	}
}

// Compile an `if`-chain pattern condition for any target language (returning true literal on wildcards).
func xarIfPatCond(pat any, scrut any, env any, stbl any, lang any, isWild any) any {
	if alTruthy(isWild) {
		if alEqual(lang, "py") {
			return "True"
		} else {
			return "true"
		}
	} else {
		return xarPjtrMPatCondIn(pat, scrut, env, stbl, lang)
	}
}

func xarRenderIfMatchOrGuarded(scrut any, alts any, guard any, body any, rem any, mode any, lvl any, env any, stbl any, lang any, first any, isAdt any, prevConds any, acc any) any {
	if (alts == nil) {
		return xarRenderIfMatchClauses(scrut, rem, mode, lvl, env, stbl, lang, first, isAdt, acc)
	} else {
		pat := alHead(alts)
		isWild := alOr(
			alEq(pat, alSym("_")),
			func() any {
				return alAnd(isAdt, func() any { return alEq(pat, true) })
			},
		)
		condBase := xarIfPatCond(pat, scrut, env, stbl, lang, isWild)
		baseTrue := xarStrEq2(condBase, "True", "true")
		pad := xarLangIndent(lang, lvl)
		bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarPatCollectBindsIn(pat, scrut, env, stbl, lang, nil)) }()
		env2, bndS := xarEmitPatBinds(bnds, alWrap((lvl + 1)), env, lang, nil)
		stbl2 := func() any { if alTruthy(isWild) { return xarStblClearMatchScrut(stbl) }; return xarStblPatTys(stbl, pat, env, lang) }()
		gstr := xarRenderGuardWithBinds(guard, bnds, env2, stbl2, lang)
		c1 := func() any {
			if alTruthy(baseTrue) {
				return gstr
			} else if alEqual(lang, "py") {
				return alCat(condBase, " and ", gstr)
			} else {
				return alCat(condBase, " && ", gstr)
			}
		}()
		condS := xarPrependPrevNegs(prevConds, c1, lang)
		bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, lang, nil)
		hdr := xarFmtIfHdr(
			pad,
			func() any {
				if alTruthy(first) {
					return "if"
				} else if alEqual(lang, "py") {
					return "elif"
				} else {
					return "} else if"
				}
			}(),
			condS,
			lang,
		)
		return xarRenderIfMatchOrGuarded(
			scrut,
			alTail(alts),
			guard,
			body,
			rem,
			mode,
			lvl,
			env,
			stbl,
			lang,
			nil,
			isAdt,
			alCons(condBase, prevConds),
			alCons(bstr, alCons(bndS, alCons(hdr, acc))),
		)
	}
}

// Format a JS/TS/Python/Rust `if` or `else if` header line, indenting multi-line conditions cleanly.
func xarFmtIfHdr(pad string, kw string, cstr string, lang string) string {
	if alEqual(lang, "py") {
		wc := xarIndentCont(xarWrapPyCond(cstr), pad)
		return alCat(pad, kw, " ", wc, ":\n")
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return alCat(pad, kw, " (", xarIndentCont(cstr, pad), ") {\n")
	} else {
		return alCat(pad, kw, " ", xarIndentCont(cstr, pad), " {\n")
	}
}

// Emit sequential return-mode `if` blocks for JS/TS `match` clauses so `:when` guards use bound
// local `const` declarations instead of giant inline arrow-function IIFEs.
func xarRenderJsRetMatchClauses(scrut any, clauses any, lvl any, env any, stbl any, lang any, isAdt any, acc any) any {
	if (!pairp(clauses)) {
		return bytesConcat(reverse(alCons(alCat(xarLangIndent(lang, lvl), "return null;\n"), acc)))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			if alTruthy(xarPatHasOrBindsInP(pat, env, stbl)) {
				alts := xarPatExpandOrsIn(pat, env, stbl)
				if alTruthy(hasG) {
					return xarRenderIfMatchOrGuarded(
						scrut,
						alts,
						guard,
						body,
						rem,
						"ret",
						lvl,
						env,
						stbl,
						lang,
						true,
						isAdt,
						nil,
						acc,
					)
				} else {
					return xarRenderJsRetMatchClauses(
						scrut,
						xarOrPlainClauses(alts, body, rem),
						lvl,
						env,
						stbl,
						lang,
						isAdt,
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
				condBase := xarIfPatCond(pat, scrut, env, stbl, lang, isWild)
				baseTrue := alEqual(condBase, "true")
				isElse := alAnd((!alTruthy(hasG)), func() any { return baseTrue })
				pad := xarLangIndent(lang, lvl)
				pad1 := xarLangIndent(lang, alWrap((lvl + 1)))
				bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarPatCollectBindsIn(pat, scrut, env, stbl, lang, nil)) }()
				if alTruthy(isElse) {
					env2, bs0 := xarEmitPatBinds(bnds, lvl, env, lang, nil)
					b0 := xarRenderStmts(body, "ret", lvl, env2, stbl, lang, nil)
					return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
				} else if (alTruthy(baseTrue) && alTruthy(hasG)) {
					if (bnds == nil) {
						gstr := xarRenderCond(guard, env, stbl, lang)
						hdr := xarFmtIfHdr(pad, "if", gstr, lang)
						bstr := xarRenderStmts(body, "ret", alWrap((lvl + 1)), env, stbl, lang, nil)
						blk := alCat(hdr, bstr, pad, "}\n")
						return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, alCons(blk, acc))
					} else {
						env2, bndS := xarEmitPatBinds(bnds, alWrap((lvl + 1)), env, lang, nil)
						gstr := xarRenderCond(guard, env2, stbl, lang)
						ghdr := xarFmtIfHdr(pad1, "if", gstr, lang)
						bstr := xarRenderStmts(body, "ret", alWrap((lvl + 2)), env2, stbl, lang, nil)
						blk := alCat(pad, "{\n", bndS, ghdr, bstr, pad1, "}\n", pad, "}\n")
						return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, alCons(blk, acc))
					}
				} else {
					env2, bndS := xarEmitPatBinds(bnds, alWrap((lvl + 1)), env, lang, nil)
					hdr := xarFmtIfHdr(pad, "if", condBase, lang)
					inner := func() any {
						if alTruthy(hasG) {
							gstr := xarRenderCond(guard, env2, stbl, lang)
							ghdr := xarFmtIfHdr(pad1, "if", gstr, lang)
							bstr := xarRenderStmts(body, "ret", alWrap((lvl + 2)), env2, stbl, lang, nil)
							return alCat(bndS, ghdr, bstr, pad1, "}\n")
						} else {
							return alCat(bndS, xarRenderStmts(body, "ret", alWrap((lvl + 1)), env2, stbl, lang, nil))
						}
					}()
					blk := alCat(hdr, inner, pad, "}\n")
					return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, alCons(blk, acc))
				}
			}
		}
	}
}

// Lower a `match` into an `if`/`elif`/`else` (or `if`/`else if`/`else`) statement chain across Python
// fallback, JS/TS, and Rust fallback.
func xarRenderIfMatchClauses(scrut any, clauses any, mode any, lvl any, env any, stbl any, lang any, first any, isAdt any, acc any) any {
	if (alTruthy(first) &&
		(acc == nil) &&
		alTruthy(xarStrEq2(lang, "js", "ts")) &&
		alEqual(mode, "ret")) {
		return xarRenderJsRetMatchClauses(scrut, clauses, lvl, env, stbl, lang, isAdt, nil)
	} else if (!pairp(clauses)) {
		if (!(alEqual(mode, "void"))) {
			pad := xarLangIndent(lang, lvl)
			retNil := func() any {
				if alEqual(lang, "py") {
					if alTruthy(first) {
						return xarEmitRetStr("None", mode, lvl, lang)
					} else {
						return alCat(pad, "else:\n", xarEmitRetStr("None", mode, alWrap((lvl + 1)), lang))
					}
				} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
					if alTruthy(first) {
						return alCat(pad, "return null;\n")
					} else {
						return alCat(pad, "} else {\n", xarLangIndent(lang, alWrap((lvl + 1))), "return null;\n", pad, "}\n")
					}
				} else {
					if alTruthy(first) {
						return alCat(pad, "None\n")
					} else {
						return alCat(pad, "} else {\n", xarLangIndent(lang, alWrap((lvl + 1))), "None\n", pad, "}\n")
					}
				}
			}()
			return bytesConcat(reverse(alCons(retNil, acc)))
		} else {
			cls := func() any { if ((!alTruthy(first)) && (!(alEqual(lang, "py")))) { return alCons(alCat(xarLangIndent(lang, lvl), "}\n"), acc) }; return acc }()
			return bytesConcat(reverse(cls))
		}
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderIfMatchClauses(scrut, rem, mode, lvl, env, stbl, lang, first, isAdt, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			if alTruthy(xarPatHasOrBindsInP(pat, env, stbl)) {
				alts := xarPatExpandOrsIn(pat, env, stbl)
				if alTruthy(hasG) {
					return xarRenderIfMatchOrGuarded(
						scrut,
						alts,
						guard,
						body,
						rem,
						mode,
						lvl,
						env,
						stbl,
						lang,
						first,
						isAdt,
						nil,
						acc,
					)
				} else {
					return xarRenderIfMatchClauses(
						scrut,
						xarOrPlainClauses(alts, body, rem),
						mode,
						lvl,
						env,
						stbl,
						lang,
						first,
						isAdt,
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
				condBase := xarIfPatCond(pat, scrut, env, stbl, lang, isWild)
				baseTrue := xarStrEq2(condBase, "True", "true")
				isElse := alAnd((!alTruthy(hasG)), func() any { return baseTrue })
				pad := xarLangIndent(lang, lvl)
				bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarPatCollectBindsIn(pat, scrut, env, stbl, lang, nil)) }()
				env2, bndS := xarEmitPatBinds(bnds, alWrap((lvl + 1)), env, lang, nil)
				stbl2 := func() any { if alTruthy(isWild) { return xarStblClearMatchScrut(stbl) }; return xarStblPatTys(stbl, pat, env, lang) }()
				gstr := func() any { if alTruthy(hasG) { return xarRenderGuardWithBinds(guard, bnds, env2, stbl2, lang) }; return nil }()
				condS := func() any {
					if (!alTruthy(hasG)) {
						return condBase
					} else if alTruthy(baseTrue) {
						return gstr
					} else if alEqual(lang, "py") {
						return xarFmtBinChain([]any{condBase, gstr}, "and", "    ", 96)
					} else {
						return xarFmtBinChain([]any{condBase, gstr}, "&&", xarLangUnit(lang), 96)
					}
				}()
				bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, lang, nil)
				if alEqual(lang, "py") {
					hdr := func() any {
						if (alTruthy(first) && alTruthy(isElse)) {
							return nil
						} else if alTruthy(first) {
							return xarFmtIfHdr(pad, "if", condS, "py")
						} else if alTruthy(isElse) {
							return alCat(pad, "else:\n")
						} else {
							return xarFmtIfHdr(pad, "elif", condS, "py")
						}
					}()
					if (hdr == nil) {
						b0 := xarRenderStmts(body, mode, lvl, env2, stbl2, lang, nil)
						_, bs0 := xarEmitPatBinds(bnds, lvl, env, lang, nil)
						return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
					} else if alTruthy(isElse) {
						return bytesConcat(reverse(alCons(bstr, alCons(bndS, alCons(hdr, acc)))))
					} else {
						return xarRenderIfMatchClauses(
							scrut,
							rem,
							mode,
							lvl,
							env,
							stbl,
							lang,
							nil,
							isAdt,
							alCons(bstr, alCons(bndS, alCons(hdr, acc))),
						)
					}
				} else if (alTruthy(first) && alTruthy(isElse)) {
					_, bs0 := xarEmitPatBinds(bnds, lvl, env, lang, nil)
					b0 := xarRenderStmts(body, mode, lvl, env2, stbl2, lang, nil)
					return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
				} else {
					hdr := func() any {
						if alTruthy(first) {
							return xarFmtIfHdr(pad, "if", condS, lang)
						} else if alTruthy(isElse) {
							return alCat(pad, "} else {\n")
						} else {
							return xarFmtIfHdr(pad, "} else if", condS, lang)
						}
					}()
					if alTruthy(isElse) {
						endb := alCat(pad, "}\n")
						return bytesConcat(reverse(alCons(endb, alCons(bstr, alCons(bndS, alCons(hdr, acc))))))
					} else {
						return xarRenderIfMatchClauses(
							scrut,
							rem,
							mode,
							lvl,
							env,
							stbl,
							lang,
							nil,
							isAdt,
							alCons(bstr, alCons(bndS, alCons(hdr, acc))),
						)
					}
				}
			}
		}
	}
}

// Rust native `match` pattern check & compiler
// Check whether a pattern can be lowered to a native Rust `match` arm (literals, wildcards, `or`,
// structs/ADT variants).
func xarRustPatOkInP(pat any, env any, stbl any, isLast any) any {
	if ((pat == nil) ||
		alEq(pat, true) ||
		numberp(pat) ||
		alTruthy(xarFiniteF64P(pat)) ||
		stringp(pat)) {
		return true
	} else if symbolp(pat) {
		nm := alStr(pat)
		return alOr(
			alEqual(nm, "_"),
			func() any {
				return alOr(
					alEqual(nm, "nil"),
					func() any {
						return alOr(
							alEqual(nm, "t"),
							func() any {
								return alOr(xarAdtZeroFieldInP(pat, env, stbl), func() any { return isLast })
							},
						)
					},
				)
			},
		)
	} else if (!pairp(pat)) {
		return nil
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit")))) {
		return nil
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			return alAnd(
				xarOrSameVarsInP(args, env, stbl),
				func() any {
					return xarRustPatsOkInP(args, env, stbl, isLast)
				},
			)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			return alAnd(
				(xarProperListLen(args) == xarProperListLen(xarStblGetFieldsIn(hn, env, stbl))),
				func() any {
					return xarRustPatsOkInP(args, env, stbl, true)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verify that every sub-pattern in a list is eligible for native Rust `match` compilation.
func xarRustPatsOkInP(ps any, env any, stbl any, isLast any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if alTruthy(xarRustPatOkInP(alHead(ps), env, stbl, isLast)) {
		return xarRustPatsOkInP(alTail(ps), env, stbl, isLast)
	} else {
		return nil
	}
}

// Determine whether all clauses of a `match` can use native Rust `match` syntax rather than an
// `if`/`else if` fallback.
func xarRustMatchAllOkInP(clauses any, env any, stbl any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return nil
		} else {
			pat, hasG, _, _ := xarSplitMatchClause(cl)
			if alTruthy(xarRustPatOkInP(pat, env, stbl, alOr((rem == nil), func() any { return hasG }))) {
				return xarRustMatchAllOkInP(rem, env, stbl)
			} else {
				return nil
			}
		}
	}
}

// Compile a pattern into native Rust `match` pattern syntax, qualifying ADT variants with
// `Enum::Variant`.
func xarRustCompilePatIn(pat any, env any, stbl any, shared any) any {
	if (pat == nil) {
		return alValues("None", env)
	} else if alEq(pat, true) {
		return alValues("true", env)
	} else if (numberp(pat) || f64p(pat)) {
		return alValues(xarNumLit(pat, "rust"), env)
	} else if stringp(pat) {
		return alValues(xarEscapeStr(pat), env)
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "_") {
			return alValues("_", env)
		} else if alEqual(nm, "nil") {
			return alValues("None", env)
		} else if alEqual(nm, "t") {
			return alValues("true", env)
		} else if alTruthy(xarAdtZeroFieldInP(pat, env, stbl)) {
			ak, _, _, tmod := xarResolveAdtVar(nm, env, stbl)
			kw := xarStblKw(stbl, "rust")
			sname := xarLookupPascalIn(nm, env, stbl, kw, "rust")
			enumRaw := alGet(stbl, ak)
			enumKey := func() any { if (tmod == nil) { return enumRaw }; return alCat(tmod, "/", enumRaw) }()
			return alValues(alCat(xarLookupPascalIn(enumKey, env, stbl, kw, "rust"), "::", sname), env)
		} else if ((!(shared == nil)) && alHas(shared, nm)) {
			return alValues(alGet(shared, nm), env)
		} else {
			vn, env2 := xarEnvAlloc(pat, env, "rust", true)
			return alValues(vn, env2)
		}
	} else if (pairp(pat) && symbolp(alHead(pat))) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			if (args == nil) {
				return alValues("_", env)
			} else {
				p0, env1 := xarRustCompilePatIn(alHead(args), env, stbl, shared)
				v0 := xarPatBindVarsIn(alHead(args), env, stbl, map[any]any{})
				orSh := xarSharedAddVars(
					mapKeys(v0),
					xarEnvRmap(env1),
					func() any { if (shared == nil) { return map[any]any{} }; return shared }(),
				)
				ps, env2 := xarRustCompilePatListIn(alTail(args), env1, stbl, orSh, []any{p0})
				return alValues(stringJoin(ps, " | "), env2)
			}
		} else {
			ak, _, _, tmod := xarResolveAdtVar(hn, env, stbl)
			kw := xarStblKw(stbl, "rust")
			sname := xarLookupPascalIn(hn, env, stbl, kw, "rust")
			ctor := func() any {
				if (!(ak == nil)) {
					enumRaw := alGet(stbl, ak)
					enumKey := func() any { if (tmod == nil) { return enumRaw }; return alCat(tmod, "/", enumRaw) }()
					return alCat(xarLookupPascalIn(enumKey, env, stbl, kw, "rust"), "::", sname)
				} else {
					return sname
				}
			}()
			if ((ak == nil) && alTruthy(xarStblHasInP(hn, env, stbl))) {
				return xarRustCompileStructPat(sname, xarStblGetFieldsIn(hn, env, stbl), args, env, stbl, shared, kw)
			} else {
				ps, env2 := xarRustCompilePatListIn(args, env, stbl, shared, nil)
				if ((!(ak == nil)) && (ps == nil)) {
					return alValues(ctor, env2)
				} else {
					return alValues(alCat(ctor, "(", stringJoin(ps, ", "), ")"), env2)
				}
			}
		}
	} else {
		return alValues("_", env)
	}
}

// Compile the `field: subpattern` items of a Rust braced struct pattern, threading lexical variable
// allocations across sub-patterns.
func xarRustStructPatItems(fields any, args any, env any, stbl any, shared any, kw any, acc any) (any, any) {
	if ((!pairp(fields)) || (!pairp(args))) {
		return reverse(acc), env
	} else {
		ps, env2 := xarRustCompilePatIn(alHead(args), env, stbl, shared)
		fnm := xarSanitizeIdent(alStr(alHead(fields)), "rust", kw)
		item := func() any { if alEqual(fnm, ps) { return fnm }; return alCat(fnm, ": ", ps) }()
		return xarRustStructPatItems(alTail(fields), alTail(args), env2, stbl, shared, kw, alCons(item, acc))
	}
}

// Render a declared struct as a Rust braced `Name { field: pat, .. }` pattern, since rendered Alien
// structs are named-field structs and never tuple structs.
func xarRustCompileStructPat(sname any, fields any, args any, env any, stbl any, shared any, kw any) (any, any) {
	items, env2 := xarRustStructPatItems(fields, args, env, stbl, shared, kw, nil)
	partial := (xarProperListLen(args) < xarProperListLen(fields))
	all := func() any { if alTruthy(partial) { return append(items, []any{".."}) }; return items }()
	if (all == nil) {
		return alCat(sname, " {}"), env2
	} else {
		return alCat(sname, " { ", stringJoin(all, ", "), " }"), env2
	}
}

// Compile a list of sub-patterns for Rust `match`, threading lexical variable allocations.
func xarRustCompilePatListIn(pats any, env any, stbl any, shared any, acc any) (any, any) {
	if (!pairp(pats)) {
		return reverse(acc), env
	} else {
		ps, env2 := xarRustCompilePatIn(alHead(pats), env, stbl, shared)
		return xarRustCompilePatListIn(alTail(pats), env2, stbl, shared, alCons(ps, acc))
	}
}

func xarRustCompilePat(pat any, env any, stbl any) any {
	return xarRustCompilePatIn(pat, env, stbl, nil)
}

// Emit Rust `match` arms with optional `if` guards and an exhaustive `_ => ...` fallback when the
// last arm is guarded.
func xarRenderRustMatchClauses(clauses any, mode any, lvl any, env any, stbl any, isAdt any, lastGuarded any, acc any) any {
	if (!pairp(clauses)) {
		acc2 := func() any { if alTruthy(lastGuarded) { return alCons(alCat(xarIndent(lvl), "_ => ", func() any { if alEqual(mode, "void") { return "{}\n" }; return "None\n" }()), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderRustMatchClauses(rem, mode, lvl, env, stbl, isAdt, lastGuarded, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			isWild := alOr(
				alEq(pat, alSym("_")),
				func() any {
					return alAnd(isAdt, func() any { return alEq(pat, true) })
				},
			)
			pstr, env2 := func() any { if alTruthy(isWild) { return alValues("_", env) }; return xarRustCompilePat(pat, env, stbl) }()
			stbl2 := func() any { if alTruthy(isWild) { return xarStblClearMatchScrut(stbl) }; return xarStblPatTys(stbl, pat, env, "rust") }()
			pad := xarIndent(lvl)
			gpart := func() any { if alTruthy(hasG) { return alCat(" if ", xarRenderCond(guard, env2, stbl2, "rust")) }; return "" }()
			hdr := alCat(pad, pstr, gpart, " => {\n")
			b1 := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			bstr := xarRenderStmts(b1, mode, alWrap((lvl + 1)), env2, stbl2, "rust", nil)
			endb := alCat(pad, "}\n")
			return xarRenderRustMatchClauses(
				rem,
				mode,
				lvl,
				env,
				stbl,
				isAdt,
				hasG,
				alCons(endb, alCons(bstr, alCons(hdr, acc))),
			)
		}
	}
}

