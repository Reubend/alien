// [Alien pure view (go) | 52 fns, 0 structs | 2 effectful]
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

// Lowercase symbols of a work list of forms (vectors included) added to `acc`.
func xalSymSetLoop(stk []any, acc XalStrset) XalStrset {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xalSymSetLoop(
				rem,
				func() any { if (x == nil) { return acc }; return alPut(acc, stringDowncase(alStr(x)), true) }(),
			)
		} else if pairp(x) {
			return xalSymSetLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else if vecp(x) {
			return xalSymSetLoop(xalVecOnto(x, alWrap((alLen(x) - 1)), rem), acc)
		} else {
			return xalSymSetLoop(rem, acc)
		}
	}
}

// Elements `0..i` of vector `v` prepended in order onto `rem`.
func xalVecOnto(v []any, i int64, rem []any) []any {
	if (i < 0) {
		return rem
	} else {
		return xalVecOnto(v, alWrap((i - 1)), alCons(alAt(v, i), rem))
	}
}

// Lowercase head name of a symbol-headed form, or "".
func xalFormHead(f any) string {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return ""
	}
}

// True when `hn` is one of the two names.
func xalHead2P(hn string, a string, b string) bool {
	return (alEqual(hn, a) || alEqual(hn, b))
}

// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
func xalListTail(x any, n int64) any {
	if (!pairp(x)) {
		return nil
	} else if (n <= 0) {
		return x
	} else {
		return xalListTail(alTail(x), alWrap((n - 1)))
	}
}

// Element `n` of `x`, or nil when `x` is shorter or improper.
func xalListNth(x any, n int64) any {
	tl := xalListTail(x, n)
	if pairp(tl) {
		return alHead(tl)
	} else {
		return nil
	}
}

// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
func xalBindNames(bs any, bnd XalStrset) XalStrset {
	if (!pairp(bs)) {
		return bnd
	} else {
		return xalBindNames(alTail(bs), xalBindOne(xalBindName(alHead(bs)), bnd))
	}
}

// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
func xalBindName(b any) any {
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
func xalBindOne(nm any, bnd XalStrset) XalStrset {
	if (nm == nil) {
		return bnd
	} else {
		return alNarrow[XalStrset](alPut(bnd, stringDowncase(alStr(nm)), true))
	}
}

// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
func xalUsesPush(xs any, bnd XalStrset, stk []any) []any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xalUsesPush(alTail(xs), bnd, alCons(alCons(alHead(xs), bnd), stk))
	}
}

// Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
// `case` (its keys are data, and bind nothing).
func xalUsesClauses(cs any, bnd XalStrset, patp bool, stk []any) []any {
	if (!pairp(cs)) {
		return stk
	} else {
		return xalUsesClauses(
			alTail(cs),
			bnd,
			patp,
			func() any {
				c := alHead(cs)
				if (!pairp(c)) {
					return stk
				} else {
					return xalUsesPush(
						xalListTail(c, 1),
						func() any { if alTruthy(patp) { return xalSymSetLoop(xalPatVars(alHead(c)), bnd) }; return bnd }(),
						stk,
					)
				}
			}(),
		)
	}
}

// The variable positions of a match pattern: every element but a constructor head, which names a data variant.
func xalPatVars(p any) any {
	if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
		return xalListTail(p, 1)
	} else {
		return []any{p}
	}
}

// Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
// (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
// the unquoted parts of a quasiquote template do.
func xalUsesLoop(stk []any, acc XalStrset) XalStrset {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		x := alHead(it)
		bnd := alTail(it)
		rem := alTail(stk)
		hn := func() any { if pairp(x) { return xalFormHead(x) }; return "" }()
		if (!pairp(x)) {
			return xalUsesLoop(rem, acc)
		} else if alTruthy(xalHead2P(hn, "quote", "__xa_vec_lit")) {
			return xalUsesLoop(rem, acc)
		} else if alEqual(hn, "quasiquote") {
			return xalUsesLoop(xalUsesUnquotes([]any{alCons(xalListNth(x, 1), 0)}, bnd, rem), acc)
		} else if (alTruthy(xalHead2P(hn, "let", "let*")) || alEqual(hn, "par-let")) {
			return xalUsesLoop(xalUsesLet(x, hn, bnd, rem), acc)
		} else if (alTruthy(xalHead2P(hn, "lambda", "bind")) || alEqual(hn, "mv-let")) {
			return xalUsesLoop(
				xalUsesPush(
					xalListTail(x, func() any { if alEqual(hn, "lambda") { return 2 }; return 3 }()),
					xalSymSetLoop([]any{xalListNth(x, 1)}, bnd),
					func() any { if alEqual(hn, "lambda") { return rem }; return xalUsesPush([]any{xalListNth(x, 2)}, bnd, rem) }(),
				),
				acc,
			)
		} else if alTruthy(xalHead2P(hn, "match", "recv-match")) {
			return xalUsesLoop(
				xalUsesClauses(xalListTail(x, 2), bnd, true, xalUsesPush([]any{xalListNth(x, 1)}, bnd, rem)),
				acc,
			)
		} else if alEqual(hn, "case") {
			return xalUsesLoop(
				xalUsesClauses(xalListTail(x, 2), bnd, nil, xalUsesPush([]any{xalListNth(x, 1)}, bnd, rem)),
				acc,
			)
		} else if alEqual(hn, "cond") {
			return xalUsesLoop(xalUsesCondClauses(xalListTail(x, 1), bnd, rem), acc)
		} else if alTruthy(xalHead2P(hn, "->>", "->")) {
			return xalUsesLoop(xalUsesSteps(xalListTail(x, 1), bnd, rem), acc)
		} else {
			h := alHead(x)
			nm := func() any { if (symbolp(h) && (!(h == nil))) { return stringDowncase(alStr(h)) }; return nil }()
			acc2 := func() any { if ((nm == nil) || alHas(bnd, nm)) { return acc }; return alPut(acc, nm, true) }()
			return xalUsesLoop(
				xalUsesPush(func() any { if pairp(h) { return x }; return xalListTail(x, 1) }(), bnd, rem),
				acc2,
			)
		}
	}
}

// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
// it and a `let` or `par-let` initializer only the outer ones.
func xalUsesLet(x any, hn string, bnd XalStrset, rem []any) []any {
	bs := xalListNth(x, 1)
	nb := xalBindNames(bs, bnd)
	return xalUsesLetInits(bs, alEqual(hn, "let*"), bnd, xalUsesPush(xalListTail(x, 2), nb, rem))
}

// Pushes each initializer of a binding list under the binders in scope for it.
func xalUsesLetInits(bs any, seq bool, bnd XalStrset, stk []any) []any {
	if (!pairp(bs)) {
		return stk
	} else {
		return xalUsesLetInits(
			alTail(bs),
			seq,
			func() any { if alTruthy(seq) { return xalBindOne(xalBindName(alHead(bs)), bnd) }; return bnd }(),
			xalUsesPush(xalListTail(alHead(bs), 1), bnd, stk),
		)
	}
}

// Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
func xalUsesQqElems(xs any, depth int64, stk []any) []any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xalUsesQqElems(alTail(xs), depth, alCons(alCons(alHead(xs), depth), stk))
	} else {
		return alCons(alCons(xs, depth), stk)
	}
}

// Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
func xalUsesUnquotes(stk []any, bnd XalStrset, acc []any) []any {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		x := alHead(it)
		depth := alTail(it)
		rem := alTail(stk)
		if vecp(x) {
			return xalUsesUnquotes(
				xalUsesQqElems(xalVecOnto(x, alWrap((alLen(x) - 1)), nil), depth, rem),
				bnd,
				acc,
			)
		} else if (!pairp(x)) {
			return xalUsesUnquotes(rem, bnd, acc)
		} else {
			hn := xalFormHead(x)
			args := alTail(x)
			unary := (pairp(args) && (alTail(args) == nil))
			if alEqual(hn, "__xa_vec_lit") {
				return xalUsesUnquotes(xalUsesQqElems(args, depth, rem), bnd, acc)
			} else if (alTruthy(unary) && alEqual(hn, "quasiquote")) {
				return xalUsesUnquotes(alCons(alCons(alHead(args), alWrap((depth + 1))), rem), bnd, acc)
			} else if (alTruthy(unary) && alTruthy(xalHead2P(hn, "unquote", "unquote-splicing"))) {
				if (depth == 0) {
					return xalUsesUnquotes(rem, bnd, alCons(alCons(alHead(args), bnd), acc))
				} else {
					return xalUsesUnquotes(alCons(alCons(alHead(args), alWrap((depth - 1))), rem), bnd, acc)
				}
			} else {
				return xalUsesUnquotes(alCons(alCons(alHead(x), depth), alCons(alCons(args, depth), rem)), bnd, acc)
			}
		}
	}
}

// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
func xalUsesSteps(xs any, bnd XalStrset, stk []any) []any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xalUsesSteps(
			alTail(xs),
			bnd,
			func() any { if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) { return alCons(alCons([]any{alHead(xs)}, bnd), stk) }; return alCons(alCons(alHead(xs), bnd), stk) }(),
		)
	}
}

// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
func xalUsesCondClauses(cs any, bnd XalStrset, stk []any) []any {
	if (!pairp(cs)) {
		return stk
	} else {
		return xalUsesCondClauses(
			alTail(cs),
			bnd,
			func() any { if pairp(alHead(cs)) { return xalUsesPush(alHead(cs), bnd, stk) }; return stk }(),
		)
	}
}

// Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
// not calls, so the scanner starts after them.
func xalDefBody(rest any) any {
	if (!pairp(rest)) {
		return nil
	} else if (symbolp(alHead(rest)) && alEqual(alStr(alHead(rest)), "->")) {
		return xalDefBody(xalListTail(rest, 2))
	} else if alTruthy(xalEffFormP(alHead(rest))) {
		return xalDefBody(alTail(rest))
	} else {
		return rest
	}
}

// Whether a form is an effect tag (`!io`) or a list of them.
func xalEffFormP(x any) bool {
	if (symbolp(x) && (!(x == nil))) {
		return xalBangNameP(alStr(x))
	} else if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		return xalBangNameP(alStr(alHead(x)))
	} else {
		return nil
	}
}

// Whether a symbol name starts with `!`.
func xalBangNameP(s string) bool {
	return ((alLen(s) > 1) && alEqual(alSub(s, 0, 1), "!"))
}

// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
func xalParamNames(ps any, bnd XalStrset) XalStrset {
	if (!pairp(ps)) {
		return bnd
	} else {
		return xalParamNames(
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

// Call heads of one module-body form (see the compiler's `xa-mod-form-uses`): a definition's body under its
// parameter names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
func xalFormUses(f any, acc XalStrset) XalStrset {
	hn := xalFormHead(f)
	if (alTruthy(xalHead2P(hn, "import", "export")) || alEqual(hn, "type")) {
		return acc
	} else if alTruthy(xalHead2P(hn, "struct", "defstruct")) {
		return xalUsesLoop(xalUsesSpecs(xalListTail(f, 2), map[any]any{}, nil), acc)
	} else if alEqual(hn, "data") {
		return xalUsesLoop(xalUsesVariantSpecs(xalListTail(f, 2), nil), acc)
	} else if alEqual(hn, "trait") {
		return xalTraitUses(xalListTail(f, 2), acc)
	} else if (alEqual(hn, "defmacro") && pairp(alTail(f))) {
		return xalSymSetLoop([]any{xalListTail(f, 2)}, acc)
	} else if ((alTruthy(xalHead2P(hn, "def", "def-")) || alTruthy(xalHead2P(hn, "defun", "defun-local"))) &&
		pairp(alTail(f))) {
		bnd := xalParamNames(xalListNth(f, 2), map[any]any{})
		return xalUsesLoop(
			xalUsesPush(xalDefBody(xalListTail(f, 3)), bnd, xalUsesSpecs(xalListNth(f, 2), bnd, nil)),
			acc,
		)
	} else if (alEqual(hn, "impl") && pairp(alTail(f))) {
		return xalImplUses(xalListTail(f, 2), acc)
	} else {
		return xalUsesLoop([]any{alCons(f, map[any]any{})}, acc)
	}
}

// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
func xalUsesSpecs(ps any, bnd XalStrset, stk []any) []any {
	if (!pairp(ps)) {
		return stk
	} else {
		return xalUsesSpecs(
			alTail(ps),
			bnd,
			func() any { if pairp(alHead(ps)) { return xalUsesPush(xalListTail(alHead(ps), 2), bnd, stk) }; return stk }(),
		)
	}
}

// Pushes the refinement predicates of every variant's fields in a `data` declaration.
func xalUsesVariantSpecs(vs any, stk []any) []any {
	if (!pairp(vs)) {
		return stk
	} else {
		return xalUsesVariantSpecs(
			alTail(vs),
			func() any { if pairp(alHead(vs)) { return xalUsesSpecs(xalListTail(alHead(vs), 1), map[any]any{}, stk) }; return stk }(),
		)
	}
}

// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
func xalTraitUses(ms any, acc XalStrset) XalStrset {
	if (!pairp(ms)) {
		return acc
	} else {
		return xalTraitUses(
			alTail(ms),
			func() any {
				if (pairp(alHead(ms)) &&
					symbolp(alHead(alHead(ms))) &&
					alTruthy(func() any {
						h := stringDowncase(alStr(alHead(alHead(ms))))
						return alOr(xalHead2P(h, "def", "def-"), func() any { return xalHead2P(h, "defun", "defun-local") })
					}())) {
					return xalFormUses(alHead(ms), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Call heads of an impl block's method definitions.
func xalImplUses(ms any, acc XalStrset) XalStrset {
	if (!pairp(ms)) {
		return acc
	} else {
		return xalImplUses(
			alTail(ms),
			func() any { if pairp(alHead(ms)) { return xalFormUses(alHead(ms), acc) }; return acc }(),
		)
	}
}

// Call heads of a whole module body.
func xalModBodyUses(body any, acc XalStrset) XalStrset {
	if (!pairp(body)) {
		return acc
	} else {
		return xalModBodyUses(alTail(body), xalFormUses(alHead(body), acc))
	}
}

// Lowercase method names of the `(trait ...)` forms of a module body.
func xalModOwnMethods(body any, acc XalStrset) XalStrset {
	if (!pairp(body)) {
		return acc
	} else {
		return xalModOwnMethods(
			alTail(body),
			func() any { if alEqual(xalFormHead(alHead(body)), "trait") { return xalSymSetLoop(xalSpecHeads(xalListTail(alHead(body), 2), nil, nil), acc) }; return acc }(),
		)
	}
}

// Method names a trait body declares: a signature names itself by its head, a default method by the name after
// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
func xalSpecHeads(ms any, skip bool, acc []any) []any {
	if (!pairp(ms)) {
		return acc
	} else {
		x := alHead(ms)
		kw := alAnd(
			symbolp(x),
			func() any {
				return alAnd((!(x == nil)), func() any { return xalKwNameP(alStr(x)) })
			},
		)
		nm := func() any { if (alTruthy(skip) || alTruthy(kw)) { return nil }; return xalTraitElemName(x) }()
		return xalSpecHeads(
			alTail(ms),
			kw,
			func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Method name of one trait body element, or nil when it declares none.
func xalTraitElemName(x any) any {
	if (!pairp(x)) {
		return nil
	} else if (!symbolp(alHead(x))) {
		return nil
	} else if alTruthy(func() any {
		h := stringDowncase(alStr(alHead(x)))
		return alOr(xalHead2P(h, "def", "def-"), func() any { return xalHead2P(h, "defun", "defun-local") })
	}()) {
		hdr := xalListNth(x, 1)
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
func xalKwNameP(s string) bool {
	return ((alLen(s) > 1) && alEqual(alSub(s, 0, 1), ":"))
}

// `(name . description)` of each definition, macro, struct, data or type a module body declares, generated struct
// and ADT helpers included (`make-<s>`, `<s>-p`, `<s>-<field>`, `<s>-with-<field>`, variant constructors and their
// accessors), matching the compiler's `xa-mod-scan-body` names.
func xalModLocalNames(body any, acc []any) []any {
	if (!pairp(body)) {
		return acc
	} else {
		f := alHead(body)
		hn := xalFormHead(f)
		return xalModLocalNames(
			alTail(body),
			func() any {
				if ((alTruthy(xalHead2P(hn, "def", "def-")) ||
						alTruthy(xalHead2P(hn, "defun", "defun-local")) ||
						alEqual(hn, "defmacro")) &&
					pairp(alTail(f))) {
					return xalNamedDef(
						func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }(),
						acc,
					)
				} else if (alTruthy(xalHead2P(hn, "struct", "defstruct")) && pairp(alTail(f))) {
					return xalStructNames(xalDeclName(alHead(alTail(f))), xalListTail(f, 2), acc)
				} else if (alEqual(hn, "data") && pairp(alTail(f))) {
					return xalDataNames(xalDeclName(alHead(alTail(f))), xalListTail(f, 2), acc)
				} else if (alEqual(hn, "type") && pairp(alTail(f))) {
					return xalNamedDef(xalDeclSym(alHead(alTail(f))), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Lowercase name of a `struct` / `data` / `type` header, which may carry type parameters.
func xalDeclName(hdr any) string {
	s := xalDeclSym(hdr)
	if symbolp(s) {
		return stringDowncase(alStr(s))
	} else {
		return ""
	}
}

// Head symbol of a declaration header, plain or parameterized.
func xalDeclSym(hdr any) any {
	if (pairp(hdr) && symbolp(alHead(hdr))) {
		return alHead(hdr)
	} else {
		return hdr
	}
}

// Records one declared name with its description, skipping anything that is not a symbol.
func xalNamedDef(s any, acc []any) []any {
	if ((!symbolp(s)) || (s == nil)) {
		return acc
	} else {
		nm := stringDowncase(alStr(s))
		return alCons(alCons(nm, alCat("the definition of ", nm)), acc)
	}
}

// Records a struct's own name plus every helper its expansion generates.
func xalStructNames(nm string, fields any, acc []any) []any {
	if (alLen(nm) == 0) {
		return acc
	} else {
		return xalFieldNames(
			nm,
			fields,
			alCons(alCons(nm, alCat("the definition of ", nm)), alCons(alCons(alCat("make-", nm), alCat("the definition of make-", nm)), alCons(alCons(alCat(nm, "-p"), alCat("the definition of ", alCat(nm, "-p"))), acc))),
		)
	}
}

// Records the accessor and updater of each struct field.
func xalFieldNames(nm string, fields any, acc []any) []any {
	if (!pairp(fields)) {
		return acc
	} else {
		return xalFieldNames(
			nm,
			alTail(fields),
			func() any {
				fn := xalDeclName(alHead(fields))
				if (alLen(fn) == 0) {
					return acc
				} else {
					return alCons(alCons(alCat(nm, alCat("-", fn)), alCat("the definition of ", alCat(nm, alCat("-", fn)))), alCons(alCons(alCat(nm, alCat("-with-", fn)), alCat("the definition of ", alCat(nm, alCat("-with-", fn)))), acc))
				}
			}(),
		)
	}
}

// Records an ADT's own name, its predicate and every variant constructor, predicate and field accessor.
func xalDataNames(nm string, vars any, acc []any) []any {
	if (alLen(nm) == 0) {
		return acc
	} else {
		return xalVariantNames(
			vars,
			alCons(alCons(nm, alCat("the definition of ", nm)), alCons(alCons(alCat(nm, "-p"), alCat("the definition of ", alCat(nm, "-p"))), acc)),
		)
	}
}

// Records one ADT variant's constructor, predicate and field accessors.
func xalVariantNames(vars any, acc []any) []any {
	if (!pairp(vars)) {
		return acc
	} else {
		return xalVariantNames(
			alTail(vars),
			func() any {
				vn := func() any { if pairp(alHead(vars)) { return xalDeclName(alHead(alHead(vars))) }; return xalDeclName(alHead(vars)) }()
				if (alLen(vn) == 0) {
					return acc
				} else {
					return xalVariantFields(
						vn,
						xalListTail(alHead(vars), 1),
						alCons(alCons(vn, alCat("the definition of ", vn)), alCons(alCons(alCat(vn, "-p"), alCat("the definition of ", alCat(vn, "-p"))), acc)),
					)
				}
			}(),
		)
	}
}

// Records the accessor of each ADT variant field; a variant has no `-with-` updater, unlike a struct field.
func xalVariantFields(nm string, fields any, acc []any) []any {
	if (!pairp(fields)) {
		return acc
	} else {
		return xalVariantFields(
			nm,
			alTail(fields),
			func() any {
				fn := xalDeclName(alHead(fields))
				if (alLen(fn) == 0) {
					return acc
				} else {
					return alCons(alCons(alCat(nm, alCat("-", fn)), alCat("the definition of ", alCat(nm, alCat("-", fn)))), acc)
				}
			}(),
		)
	}
}

// Owner map of module-scope captures across all unit sources: each name a `(module ...)` body binds unqualified (an
// import, a definition or a macro, not its own trait methods) and also uses, as `name -> (unit . description)`, so a
// top-level trait method of any unit named like it is rejected as the compiler's `xa-mod-chk-scope-traits` rejects it
// within one unit. Read only when some unit declares a trait.
// !caps: !fs-ro
func xalScopeOwnerMap(paths XalStrlist, modExps map[string]XalStrlist, i int64, acc map[string]any) any {
	if (paths == nil) {
		return acc
	} else {
		src := readFile(alHead(paths))
		n := func() any { if stringp(src) { return alLen(src) }; return 0 }()
		r := func() any { if ((n > 0) && (stringFind(stringDowncase(src), "module", 0) >= 0)) { return tryParseLisp(alSub(src, xalSkipShebang(src, n), n)) }; return nil }()
		return xalScopeOwnerMap(
			alTail(paths),
			modExps,
			alWrap((i + 1)),
			func() any { if ((!(r == nil)) && alEq(alAt(r, 0), alSym("ok"))) { return xalUnitScopeOwners(alAt(r, 1), modExps, i, acc) }; return acc }(),
		)
	}
}

// Adds the module-scope bindings of each `(module ...)` form of one parsed unit to `acc` (see `xal-scope-owner-map`).
func xalUnitScopeOwners(forms []any, modExps map[string]XalStrlist, i int64, acc map[string]any) map[string]any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		return xalUnitScopeOwners(
			alTail(forms),
			modExps,
			i,
			func() any {
				if (alEqual(xalFormHead(f), "module") &&
					pairp(alTail(f)) &&
					symbolp(alHead(alTail(f))) &&
					(!(alHead(alTail(f)) == nil))) {
					body := alTail(alTail(f))
					return xalPutScopeOwners(
						xalModImportNames(body, modExps, xalModLocalNames(body, nil)),
						xalModBodyUses(body, map[any]any{}),
						xalModOwnMethods(body, map[any]any{}),
						stringDowncase(alStr(alHead(alTail(f)))),
						i,
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Records `name -> (unit . "<description> in module <m>")` for every binding of `binds` the module body uses and
// that is not one of its own trait methods.
func xalPutScopeOwners(binds []any, uses XalStrset, own XalStrset, mname string, i int64, acc map[string]any) map[string]any {
	if (binds == nil) {
		return acc
	} else {
		return xalPutScopeOwners(
			alTail(binds),
			uses,
			own,
			mname,
			i,
			func() any {
				nm := alHead(alHead(binds))
				if (alHas(uses, nm) && (!(alHas(own, nm)))) {
					return alPut(acc, nm, alCons(i, alCat(alTail(alHead(binds)), " in module ", mname)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collects unqualified names bound by top-level `(import ...)` forms using `mod-exps`.
func xalImportNamesLoop(forms []any, modExps map[string]XalStrlist, acc XalStrlist) XalStrlist {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "import") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			(!(alHead(alTail(f)) == nil))) {
			tname := stringDowncase(alStr(alHead(alTail(f))))
			op := xalImportOpts(alTail(alTail(f)), nil, nil, nil)
			hasAs := alHead(op)
			hasOnly := alHead(alTail(op))
			onlySyms := alTail(alTail(op))
			if alTruthy(hasAs) {
				return xalImportNamesLoop(alTail(forms), modExps, acc)
			} else if alTruthy(hasOnly) {
				return xalImportNamesLoop(alTail(forms), modExps, xalSymNamesLower(onlySyms, acc))
			} else {
				return xalImportNamesLoop(alTail(forms), modExps, xalStrPrepend(alMapGetOr(modExps, tname, nil), acc))
			}
		} else {
			return xalImportNamesLoop(alTail(forms), modExps, acc)
		}
	}
}

// Unqualified imported names of one unit source (handles uppercase `IMPORT` and `|...|`-escaped spellings).
func xalSrcUnqualImportNames(src string, modExps map[string]XalStrlist) XalStrlist {
	if (!((bytesFindByte(src, 0, 124) >= 0) || (stringFind(stringDowncase(src), "import", 0) >= 0))) {
		return nil
	} else {
		n := alLen(src)
		r := tryParseLisp(alSub(src, xalSkipShebang(src, n), n))
		if alEq(alAt(r, 0), alSym("ok")) {
			return xalImportNamesLoop(alAt(r, 1), modExps, nil)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Owner map of unqualified top-level imported names across all unit sources. Read only when some unit declares a trait.
// !caps: !fs-ro
func xalImportOwnerMap(paths XalStrlist, modExps map[string]XalStrlist, i int64, acc map[string]int64) any {
	if (paths == nil) {
		return acc
	} else {
		src := readFile(alHead(paths))
		return xalImportOwnerMap(
			alTail(paths),
			modExps,
			alWrap((i + 1)),
			func() any { if stringp(src) { return xalPutOwner(xalSrcUnqualImportNames(src, modExps), i, acc) }; return acc }(),
		)
	}
}

// Records unit `i` as the owner of every name in `names`.
func xalPutOwner(names XalStrlist, i int64, acc map[string]int64) map[string]int64 {
	if (names == nil) {
		return acc
	} else {
		return xalPutOwner(alTail(names), i, alPut(acc, alHead(names), i))
	}
}

// Whether a unit's effective source is an authenticated `.xme` macro expansion rather than a user source file: only
// those carry the compiler's module privacy record, and only their compile and interface entry points read one.
func xalXmeSourceP(path string) bool {
	n := alLen(path)
	return ((n > 4) && alTruthy(stringEqAt(path, alWrap((n - 4)), ".xme")))
}

// The `-xme` entry name for an authenticated macro expansion, or `fn` unchanged for a user source file.
func xalXmeCallFn(fn string, path string) string {
	if alTruthy(xalXmeSourceP(path)) {
		return alCat(fn, "-xme")
	} else {
		return fn
	}
}

// Copies `(name -> unit-idx)` entries for `ks` from `src` into `dst`.
func xalMergeOwnerKeys(ks XalStrlist, src map[string]int64, dst map[string]int64) map[string]int64 {
	if (ks == nil) {
		return dst
	} else {
		return xalMergeOwnerKeys(alTail(ks), src, alPut(dst, alHead(ks), src[alHead(ks)]))
	}
}

