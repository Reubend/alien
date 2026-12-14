// [Alien pure view (go) | 38 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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

// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
func xaeListTail(x any, n int64) any {
	if (!pairp(x)) {
		return nil
	} else if (n <= 0) {
		return x
	} else {
		return xaeListTail(alTail(x), alWrap((n - 1)))
	}
}

// Element `n` of `x`, or nil when `x` is shorter or improper.
func xaeListNth(x any, n int64) any {
	tl := xaeListTail(x, n)
	if pairp(tl) {
		return alHead(tl)
	} else {
		return nil
	}
}

// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
func xaeBindNames(bs any, bnd XaeStrSet) XaeStrSet {
	if (!pairp(bs)) {
		return bnd
	} else {
		return xaeBindNames(alTail(bs), xaeBindOne(xaeBindName(alHead(bs)), bnd))
	}
}

// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
func xaeBindName(b any) any {
	if (!pairp(b)) {
		return nil
	} else {
		h := alHead(b)
		if (symbolp(h) && (!(h == nil))) {
			return h
		} else if (pairp(h) && symbolp(alHead(h)) && (!(alHead(h) == nil))) {
			return alHead(h)
		} else {
			return nil
		}
	}
}

// Adds one binder name to `bnd`.
func xaeBindOne(nm any, bnd XaeStrSet) XaeStrSet {
	if (nm == nil) {
		return bnd
	} else {
		return alNarrow[XaeStrSet](alPut(bnd, stringDowncase(alStr(nm)), true))
	}
}

// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
func xaeUsesPush(xs any, bnd XaeStrSet, stk []any) []any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xaeUsesPush(alTail(xs), bnd, alCons(alCons(alHead(xs), bnd), stk))
	}
}

// Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
// `case` (its keys are data, and bind nothing).
func xaeUsesClauses(cs any, bnd XaeStrSet, patp bool, stk []any) []any {
	if (!pairp(cs)) {
		return stk
	} else {
		return xaeUsesClauses(
			alTail(cs),
			bnd,
			patp,
			func() any {
				c := alHead(cs)
				if (!pairp(c)) {
					return stk
				} else {
					return xaeUsesPush(
						xaeListTail(c, 1),
						func() any { if alTruthy(patp) { return xaeSymSetLoop(xaePatVars(alHead(c)), bnd) }; return bnd }(),
						stk,
					)
				}
			}(),
		)
	}
}

// The variable positions of a match pattern: every element but a constructor head, which names a data variant.
func xaePatVars(p any) any {
	if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
		return xaeListTail(p, 1)
	} else {
		return []any{p}
	}
}

// Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
// (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
// the unquoted parts of a quasiquote template do.
func xaeUsesLoop(stk []any, acc XaeStrSet) XaeStrSet {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		x := alHead(it)
		bnd := alTail(it)
		rem := alTail(stk)
		hn := func() any { if pairp(x) { return xaeTopHead(x) }; return "" }()
		if (!pairp(x)) {
			return xaeUsesLoop(rem, acc)
		} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeUsesLoop(rem, acc)
		} else if alEqual(hn, "quasiquote") {
			return xaeUsesLoop(xaeUsesUnquotes([]any{alCons(xaeListNth(x, 1), 0)}, bnd, rem), acc)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			return xaeUsesLoop(xaeUsesLet(x, hn, bnd, rem), acc)
		} else if (alEqual(hn, "lambda") || alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			return xaeUsesLoop(
				xaeUsesPush(
					xaeListTail(x, func() any { if alEqual(hn, "lambda") { return 2 }; return 3 }()),
					xaeSymSetLoop([]any{xaeListNth(x, 1)}, bnd),
					func() any { if alEqual(hn, "lambda") { return rem }; return xaeUsesPush([]any{xaeListNth(x, 2)}, bnd, rem) }(),
				),
				acc,
			)
		} else if (alEqual(hn, "match") || alEqual(hn, "recv-match")) {
			return xaeUsesLoop(
				xaeUsesClauses(xaeListTail(x, 2), bnd, true, xaeUsesPush([]any{xaeListNth(x, 1)}, bnd, rem)),
				acc,
			)
		} else if alEqual(hn, "case") {
			return xaeUsesLoop(
				xaeUsesClauses(xaeListTail(x, 2), bnd, nil, xaeUsesPush([]any{xaeListNth(x, 1)}, bnd, rem)),
				acc,
			)
		} else if alEqual(hn, "cond") {
			return xaeUsesLoop(xaeUsesCondClauses(xaeListTail(x, 1), bnd, rem), acc)
		} else if (alEqual(hn, "->>") || alEqual(hn, "->")) {
			return xaeUsesLoop(xaeUsesSteps(xaeListTail(x, 1), bnd, rem), acc)
		} else {
			h := alHead(x)
			nm := func() any { if (symbolp(h) && (!(h == nil))) { return stringDowncase(alStr(h)) }; return nil }()
			acc2 := func() any { if ((nm == nil) || alHas(bnd, nm)) { return acc }; return alPut(acc, nm, true) }()
			return xaeUsesLoop(
				xaeUsesPush(func() any { if pairp(h) { return x }; return xaeListTail(x, 1) }(), bnd, rem),
				acc2,
			)
		}
	}
}

// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
// it and a `let` or `par-let` initializer only the outer ones.
func xaeUsesLet(x any, hn string, bnd XaeStrSet, rem []any) []any {
	bs := xaeListNth(x, 1)
	nb := xaeBindNames(bs, bnd)
	return xaeUsesLetInits(bs, alEqual(hn, "let*"), bnd, xaeUsesPush(xaeListTail(x, 2), nb, rem))
}

// Pushes each initializer of a binding list under the binders in scope for it.
func xaeUsesLetInits(bs any, seq bool, bnd XaeStrSet, stk []any) []any {
	if (!pairp(bs)) {
		return stk
	} else {
		return xaeUsesLetInits(
			alTail(bs),
			seq,
			func() any { if alTruthy(seq) { return xaeBindOne(xaeBindName(alHead(bs)), bnd) }; return bnd }(),
			xaeUsesPush(xaeListTail(alHead(bs), 1), bnd, stk),
		)
	}
}

// Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
func xaeUsesQqElems(xs any, depth int64, stk []any) []any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaeUsesQqElems(alTail(xs), depth, alCons(alCons(alHead(xs), depth), stk))
	} else {
		return alCons(alCons(xs, depth), stk)
	}
}

// Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
func xaeUsesUnquotes(stk []any, bnd XaeStrSet, acc []any) []any {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		x := alHead(it)
		depth := alTail(it)
		rem := alTail(stk)
		if vecp(x) {
			return xaeUsesUnquotes(xaeMflPushVec(x, alWrap((alLen(x) - 1)), depth, rem), bnd, acc)
		} else if (!pairp(x)) {
			return xaeUsesUnquotes(rem, bnd, acc)
		} else {
			hn := xaeTopHead(x)
			args := alTail(x)
			unary := (pairp(args) && (alTail(args) == nil))
			if alEqual(hn, "__xa_vec_lit") {
				return xaeUsesUnquotes(xaeUsesQqElems(args, depth, rem), bnd, acc)
			} else if (alTruthy(unary) && alEqual(hn, "quasiquote")) {
				return xaeUsesUnquotes(alCons(alCons(alHead(args), alWrap((depth + 1))), rem), bnd, acc)
			} else if (alTruthy(unary) && (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))) {
				if (depth == 0) {
					return xaeUsesUnquotes(rem, bnd, alCons(alCons(alHead(args), bnd), acc))
				} else {
					return xaeUsesUnquotes(alCons(alCons(alHead(args), alWrap((depth - 1))), rem), bnd, acc)
				}
			} else {
				return xaeUsesUnquotes(alCons(alCons(alHead(x), depth), alCons(alCons(args, depth), rem)), bnd, acc)
			}
		}
	}
}

// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
func xaeUsesSteps(xs any, bnd XaeStrSet, stk []any) []any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xaeUsesSteps(
			alTail(xs),
			bnd,
			func() any { if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) { return alCons(alCons([]any{alHead(xs)}, bnd), stk) }; return alCons(alCons(alHead(xs), bnd), stk) }(),
		)
	}
}

// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
func xaeUsesCondClauses(cs any, bnd XaeStrSet, stk []any) []any {
	if (!pairp(cs)) {
		return stk
	} else {
		return xaeUsesCondClauses(
			alTail(cs),
			bnd,
			func() any { if pairp(alHead(cs)) { return xaeUsesPush(alHead(cs), bnd, stk) }; return stk }(),
		)
	}
}

// Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
// not calls, so the scanner starts after them.
func xaeDefBody(rest any) any {
	if (!pairp(rest)) {
		return nil
	} else if (symbolp(alHead(rest)) && alEqual(alStr(alHead(rest)), "->")) {
		return xaeDefBody(xaeListTail(rest, 2))
	} else if alTruthy(xaeEffFormP(alHead(rest))) {
		return xaeDefBody(alTail(rest))
	} else {
		return rest
	}
}

// Whether a form is an effect tag (`!io`) or a list of them.
func xaeEffFormP(x any) bool {
	if (symbolp(x) && (!(x == nil))) {
		return xaeBangNameP(alStr(x))
	} else if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		return xaeBangNameP(alStr(alHead(x)))
	} else {
		return nil
	}
}

// Whether a symbol name starts with `!`.
func xaeBangNameP(s string) bool {
	return ((alLen(s) > 1) && alEqual(alSub(s, 0, 1), "!"))
}

// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
func xaeParamNames(ps any, bnd XaeStrSet) XaeStrSet {
	if (!pairp(ps)) {
		return bnd
	} else {
		return xaeParamNames(
			alTail(ps),
			func() any {
				p := alHead(ps)
				if (symbolp(p) && (!(p == nil))) {
					return alPut(bnd, stringDowncase(alStr(p)), true)
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alPut(bnd, stringDowncase(alStr(alHead(p))), true)
				} else {
					return bnd
				}
			}(),
		)
	}
}

// Call heads of one module-body form (the compiler's `xa-mod-form-uses`): a definition's body under its parameter
// names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
func xaeFormUses(f any, acc XaeStrSet) XaeStrSet {
	hn := xaeTopHead(f)
	if (alEqual(hn, "import") || alEqual(hn, "export") || alEqual(hn, "type")) {
		return acc
	} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
		return xaeUsesLoop(xaeUsesSpecs(xaeListTail(f, 2), map[any]any{}, nil), acc)
	} else if alEqual(hn, "data") {
		return xaeUsesLoop(xaeUsesVariantSpecs(xaeListTail(f, 2), nil), acc)
	} else if alEqual(hn, "trait") {
		return xaeTraitUses(xaeListTail(f, 2), acc)
	} else if (alEqual(hn, "defmacro") && pairp(alTail(f))) {
		return xaeSymSetLoop([]any{xaeListTail(f, 2)}, acc)
	} else if ((alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local")) &&
		pairp(alTail(f))) {
		bnd := xaeParamNames(xaeListNth(f, 2), map[any]any{})
		return xaeUsesLoop(
			xaeUsesPush(xaeDefBody(xaeListTail(f, 3)), bnd, xaeUsesSpecs(xaeListNth(f, 2), bnd, nil)),
			acc,
		)
	} else if (alEqual(hn, "impl") && pairp(alTail(f))) {
		return xaeModImplUses(xaeListTail(f, 2), acc)
	} else {
		return xaeUsesLoop([]any{alCons(f, map[any]any{})}, acc)
	}
}

// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
func xaeUsesSpecs(ps any, bnd XaeStrSet, stk []any) []any {
	if (!pairp(ps)) {
		return stk
	} else {
		return xaeUsesSpecs(
			alTail(ps),
			bnd,
			func() any { if pairp(alHead(ps)) { return xaeUsesPush(xaeListTail(alHead(ps), 2), bnd, stk) }; return stk }(),
		)
	}
}

// Pushes the refinement predicates of every variant's fields in a `data` declaration.
func xaeUsesVariantSpecs(vs any, stk []any) []any {
	if (!pairp(vs)) {
		return stk
	} else {
		return xaeUsesVariantSpecs(
			alTail(vs),
			func() any { if pairp(alHead(vs)) { return xaeUsesSpecs(xaeListTail(alHead(vs), 1), map[any]any{}, stk) }; return stk }(),
		)
	}
}

// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
func xaeTraitUses(ms any, acc XaeStrSet) XaeStrSet {
	if (!pairp(ms)) {
		return acc
	} else {
		return xaeTraitUses(
			alTail(ms),
			func() any {
				if (pairp(alHead(ms)) &&
					symbolp(alHead(alHead(ms))) &&
					alTruthy(func() any {
						h := stringDowncase(alStr(alHead(alHead(ms))))
						return (alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local"))
					}())) {
					return xaeFormUses(alHead(ms), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Call heads of an impl block's method definitions.
func xaeModImplUses(ms any, acc XaeStrSet) XaeStrSet {
	if (!pairp(ms)) {
		return acc
	} else {
		return xaeModImplUses(
			alTail(ms),
			func() any { if pairp(alHead(ms)) { return xaeFormUses(alHead(ms), acc) }; return acc }(),
		)
	}
}

// Call heads of a whole module body.
func xaeModBodyUses(body any, acc XaeStrSet) XaeStrSet {
	if (!pairp(body)) {
		return acc
	} else {
		return xaeModBodyUses(alTail(body), xaeFormUses(alHead(body), acc))
	}
}

// Lowercase method names of the `(trait ...)` forms in a module body, as a set.
func xaeModOwnTraitMethods(body any, acc XaeStrSet) XaeStrSet {
	if (!pairp(body)) {
		return acc
	} else {
		return xaeModOwnTraitMethods(
			alTail(body),
			func() any { if alEqual(xaeTopHead(alHead(body)), "trait") { return xaeModSpecHeadSet(xaeListTail(alHead(body), 2), nil, acc) }; return acc }(),
		)
	}
}

// Method names a trait body declares: a signature names itself by its head, a default method by the name after
// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
func xaeModSpecHeadSet(ms any, skip bool, acc XaeStrSet) XaeStrSet {
	if (!pairp(ms)) {
		return acc
	} else {
		x := alHead(ms)
		kw := alAnd(
			symbolp(x),
			func() any {
				return alAnd((!(x == nil)), func() any { return xaeKwNameP(alStr(x)) })
			},
		)
		nm := func() any { if (alTruthy(skip) || alTruthy(kw)) { return nil }; return xaeTraitElemName(x) }()
		return xaeModSpecHeadSet(
			alTail(ms),
			kw,
			func() any { if (nm == nil) { return acc }; return alPut(acc, stringDowncase(alStr(nm)), true) }(),
		)
	}
}

// Method name of one trait body element, or nil when it declares none.
func xaeTraitElemName(x any) any {
	if (!pairp(x)) {
		return nil
	} else if (!symbolp(alHead(x))) {
		return nil
	} else if alTruthy(func() any {
		h := stringDowncase(alStr(alHead(x)))
		return (alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local"))
	}()) {
		hdr := xaeListNth(x, 1)
		if pairp(hdr) {
			return alHead(hdr)
		} else {
			return hdr
		}
	} else if (stringFind(alStr(alHead(x)), "/", 0) >= 0) {
		return nil
	} else {
		return alHead(x)
	}
}

// Whether a symbol name is a keyword (`:super`).
func xaeKwNameP(s string) bool {
	return ((alLen(s) > 1) && alEqual(alSub(s, 0, 1), ":"))
}

// Adds each name of `ks` the body calls to `acc` as `name -> "<what> in module <mname>"`, skipping its own trait
// methods (`own`); `pfx` is nil for the body's own definitions and macros or the module an import binds `ks` from.
func xaeModScopeBinds(ks XaeStrList, own XaeStrSet, uses XaeStrSet, pfx any, mname string, acc XaeStrMap) XaeStrMap {
	if (ks == nil) {
		return acc
	} else {
		return xaeModScopeBinds(
			alTail(ks),
			own,
			uses,
			pfx,
			mname,
			func() any { if (alHas(own, alHead(ks)) || (!(alHas(uses, alHead(ks))))) { return acc }; return alPut(acc, alHead(ks), alCat(func() any { if (pfx == nil) { return alCat("the definition of ", alHead(ks)) }; return alCat("imported ", pfx, "/", alHead(ks)) }(), " in module ", mname)) }(),
		)
	}
}

// Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
// export when there is neither `:as` nor `:only`) to `acc` through `xae-mod-scope-binds`.
func xaeModImportBinds(body any, modmap map[string][]any, uses XaeStrSet, mname string, acc XaeStrMap) XaeStrMap {
	if (!pairp(body)) {
		return acc
	} else {
		f := alHead(body)
		tname := func() any {
			if (alEqual(xaeTopHead(f), "import") &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil))) {
				return stringDowncase(alStr(alHead(alTail(f))))
			} else {
				return nil
			}
		}()
		mrec := func() any { if (tname == nil) { return nil }; return modmap[tname] }()
		opts := func() any { if (mrec == nil) { return nil }; return xaeModParseImpOpts(alTail(alTail(f)), tname, alAt(mrec, 0), nil, map[any]any{}, nil) }()
		ks := func() any { if ((opts == nil) || (!(alAt(opts, 0) == nil))) { return nil }; return mapKeys(func() any { if alTruthy(alAt(opts, 2)) { return alAt(opts, 1) }; return alAt(mrec, 0) }()) }()
		return xaeModImportBinds(
			alTail(body),
			modmap,
			uses,
			mname,
			xaeModScopeBinds(ks, map[any]any{}, uses, tname, mname, acc),
		)
	}
}

// Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
// `name -> "<what> in module <m>"` for the trait-method capture checks.
func xaeModScopeBindsAll(forms any, modmap map[string][]any, acc XaeStrMap) XaeStrMap {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		mname := func() any {
			if (alEqual(xaeTopHead(f), "module") &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil))) {
				return stringDowncase(alStr(alHead(alTail(f))))
			} else {
				return nil
			}
		}()
		mrec := func() any { if (mname == nil) { return nil }; return modmap[mname] }()
		body := func() any { if (mrec == nil) { return nil }; return alTail(alTail(f)) }()
		uses := func() any { if (mrec == nil) { return map[any]any{} }; return xaeModBodyUses(body, map[any]any{}) }()
		return xaeModScopeBindsAll(
			alTail(forms),
			modmap,
			func() any {
				if (mrec == nil) {
					return acc
				} else {
					return xaeModImportBinds(
						body,
						modmap,
						uses,
						mname,
						xaeModScopeBinds(
							mapKeys(alAt(mrec, 1)),
							xaeModOwnTraitMethods(body, map[any]any{}),
							uses,
							nil,
							mname,
							acc,
						),
					)
				}
			}(),
		)
	}
}

// First `(method . trait)` of the top-level traits of `forms` whose method name is a key of `binds`, or nil.
func xaeModTraitBindHit(forms any, binds XaeStrMap) any {
	if (!pairp(forms)) {
		return nil
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		hit := func() any {
			if (alEqual(xaeTopHead(f), "trait") &&
				pairp(alTail(f)) &&
				pairp(alHead(alTail(f))) &&
				symbolp(alHead(alHead(alTail(f))))) {
				return xaeTraitMacroHitMs(alTail(alTail(f)), stringDowncase(alStr(alHead(alHead(alTail(f))))), binds)
			} else {
				return nil
			}
		}()
		if (hit == nil) {
			return xaeModTraitBindHit(alTail(forms), binds)
		} else {
			return hit
		}
	}
}

// Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
// binding of `binds` takes and calls.
func xaeModChkScopeBinds(forms any, binds XaeStrMap) bool {
	if (alLen(binds) == 0) {
		return true
	} else {
		hit := xaeModTraitBindHit(forms, binds)
		if (hit == nil) {
			return true
		} else {
			return xaeRaise(alCat("Trait error: method ", alHead(hit), " of trait ", alTail(hit), " collides with ", alGet(binds, alHead(hit))))
		}
	}
}

// The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil: an impl helper is as private
// as the trait it implements and a `<mod>/<fn>__xat_<suffix>` specialization as `<mod>/<fn>` (`xa-mod-priv-hit`).
func xaeModPrivHit(low string, privmap XaeStrMap) any {
	pmod := alGet(privmap, low)
	if (!(pmod == nil)) {
		return alCons(low, pmod)
	} else {
		tr := xaeXatHelperTrait(low)
		cut := func() any { if (tr == nil) { return xaeXatRfind(low, "__xat_") }; return -1 }()
		if (!(tr == nil)) {
			if (stringFind(tr, "/", 0) >= 0) {
				return xaeModPrivHit(tr, privmap)
			} else {
				return nil
			}
		} else if ((cut > 0) && (stringFind(low, "/", 0) >= 0)) {
			return xaeModPrivHit(alSub(low, 0, cut), privmap)
		} else {
			return nil
		}
	}
}

// Pre-macro privacy audit checking that no form (including defmacro bodies) references another module's private symbols.
func xaeModChkAllPrivsPre(forms any, privmap any) any {
	if ((alLen(privmap) == 0) || (forms == nil)) {
		return true
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "__xa_mod_top") &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				(alTail(alTail(alTail(f))) == nil)) {
				xaeModChkPrivStk([]any{nth(2, f)}, privmap, alHead(alTail(f)))
				return xaeModChkAllPrivsPre(alTail(forms), privmap)
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "defmacro")) &&
				pairp(alTail(f)) &&
				(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
				chk := func() any { if pairp(alHead(alTail(f))) { return alCons(alTail(alHead(alTail(f))), alTail(alTail(f))) }; return alTail(alTail(f)) }()
				xaeModChkPrivStk([]any{chk}, privmap, xaeModPrivOfFn(alStr(xaeDefHdrName(alHead(alTail(f))))))
				return xaeModChkAllPrivsPre(alTail(forms), privmap)
			} else if ((alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "type")) &&
				pairp(alTail(f)) &&
				(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
				xaeModChkPrivStk(
					[]any{alTail(alTail(f))},
					privmap,
					xaeModPrivOfFn(alStr(xaeDefHdrName(alHead(alTail(f))))),
				)
				return xaeModChkAllPrivsPre(alTail(forms), privmap)
			} else if alEqual(hn, "export") {
				xaeModChkExportPriv(alTail(f), privmap)
				return xaeModChkAllPrivsPre(alTail(forms), privmap)
			} else {
				xaeModChkPrivStk([]any{f}, privmap, nil)
				return xaeModChkAllPrivsPre(alTail(forms), privmap)
			}
		} else {
			xaeModChkPrivStk([]any{f}, privmap, nil)
			return xaeModChkAllPrivsPre(alTail(forms), privmap)
		}
	}
}

// Rejects a top-level `trait` (a macro-generated one included) whose name an unqualified top-level import binds,
// exactly as module flattening rejects a written one (the compiler's `xa-umac-chk-trait-names`).
func xaeTraitChkUnqualNames(forms any, unqual any) bool {
	if ((!pairp(forms)) || (alLen(unqual) == 0)) {
		return true
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		tn := func() any {
			if (alEqual(xaeTopHead(f), "trait") &&
				pairp(alTail(f)) &&
				pairp(alHead(alTail(f))) &&
				symbolp(alHead(alHead(alTail(f)))) &&
				(!(alHead(alHead(alTail(f))) == nil))) {
				return stringDowncase(alStr(alHead(alHead(alTail(f)))))
			} else {
				return nil
			}
		}()
		hit := func() any { if (tn == nil) { return nil }; return alGet(unqual, tn) }()
		if (hit == nil) {
			return xaeTraitChkUnqualNames(alTail(forms), unqual)
		} else {
			return xaeRaise(alCat("Module error: top-level definition of ", tn, " conflicts with imported ", alTail(hit)))
		}
	}
}

// Extracts the owning module prefix from a qualified function name, or nil for top-level definitions.
func xaeModPrivOfFn(fnm string) any {
	low := stringDowncase(fnm)
	sl := xaeModLastSlash(low, 0, -1)
	if (sl < 0) {
		return nil
	} else {
		return alSub(low, 0, sl)
	}
}

