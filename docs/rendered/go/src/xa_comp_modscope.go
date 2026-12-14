// [Alien pure view (go) | 158 fns, 0 structs | 17 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alApply(fn any, args any) any { _ = args; return fn }

// Lowercase method names of the `(trait ...)` forms in a module body, as an AVL set.
func xaModOwnTraitMethods(body any, acc any) any {
	if (pairp(body) == nil) {
		return acc
	} else {
		return xaModOwnTraitMethods(
			alTail(body),
			func() any { if alEqual(xaMpmHead(alHead(body)), "trait") { return xaMpmPutSyms(xaModSpecHeads(xaListTailSafe(alHead(body), 2), nil, nil), acc) }; return acc }(),
		)
	}
}

// Method names a trait body declares: a signature names itself by its head, a default method by the name after
// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
func xaModSpecHeads(ms any, skip any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else {
		x := alHead(ms)
		kw := alAnd(
			symbolp(x),
			func() any {
				return alAnd((!(x == nil)), func() any { return xaModKwNameP(alStr(x)) })
			},
		)
		nm := func() any { if (alTruthy(skip) || alTruthy(kw)) { return nil }; return xaModTraitElemName(x) }()
		return xaModSpecHeads(
			alTail(ms),
			kw,
			func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Method name of one trait body element, or nil when it declares none.
func xaModTraitElemName(x any) any {
	if (pairp(x) == nil) {
		return nil
	} else if (symbolp(alHead(x)) == nil) {
		return nil
	} else if alTruthy(xaStrIn(stringDowncase(alStr(alHead(x))), "def", "def-", "defun", "defun-local")) {
		return xaDefHdrName(xaListNthSafe(x, 1))
	} else if (stringFind(alStr(alHead(x)), "/", 0) >= 0) {
		return nil
	} else {
		return alHead(x)
	}
}

// Whether a symbol name is a keyword (`:super`).
func xaModKwNameP(s any) any {
	return ((alLen(s) > 1) && alEqual(alSub(s, 0, 1), ":"))
}

// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
func xaListTailSafe(x any, n any) any {
	if (pairp(x) == nil) {
		return nil
	} else if (n <= 0) {
		return x
	} else {
		return xaListTailSafe(alTail(x), (n - 1))
	}
}

// Element `n` of `x`, or nil when `x` is shorter or improper.
func xaListNthSafe(x any, n any) any {
	tl := xaListTailSafe(x, n)
	if pairp(tl) {
		return alHead(tl)
	} else {
		return nil
	}
}

// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
func xaModUsesBindNames(bs any, bnd any) any {
	if (pairp(bs) == nil) {
		return bnd
	} else {
		return xaModUsesBindNames(alTail(bs), xaModUsesBindOne(xaModUsesBindName(alHead(bs)), bnd))
	}
}

// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
func xaModUsesBindName(b any) any {
	if (pairp(b) == nil) {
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
func xaModUsesBindOne(nm any, bnd any) any {
	if (nm == nil) {
		return bnd
	} else {
		return xaAvlPut(stringDowncase(alStr(nm)), true, bnd)
	}
}

// Adds every lowercase symbol of a parameter list to `bnd`.
func xaModUsesPatNames(stk any, bnd any) any {
	if (stk == nil) {
		return bnd
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (symbolp(x) && (!(x == nil))) {
			return xaModUsesPatNames(rem, xaAvlPut(stringDowncase(alStr(x)), true, bnd))
		} else if pairp(x) {
			return xaModUsesPatNames(alCons(alHead(x), alCons(alTail(x), rem)), bnd)
		} else {
			return xaModUsesPatNames(rem, bnd)
		}
	}
}

// Queues sub-patterns and adds record pun binders from record pattern field items `fs` without throwing on malformed input.
func xaModPatRecFields(fs any, stk any, bnd any) any {
	if (pairp(fs) == nil) {
		return alCons(stk, bnd)
	} else {
		it := alHead(fs)
		n := func() any { if (pairp(it) && alTruthy(xaProperListP(it))) { return xaListLen(it) }; return 0 }()
		if alEqual(n, 1) {
			ks := xaRecKwName(alHead(it))
			if (ks == nil) {
				return xaModPatRecFields(alTail(fs), stk, bnd)
			} else {
				nm := stringDowncase(alSub(ks, 1, alLen(ks)))
				return xaModPatRecFields(
					alTail(fs),
					stk,
					func() any { if alTruthy(xaStrIn(nm, "_", "nil", "t")) { return bnd }; return xaAvlPut(nm, true, bnd) }(),
				)
			}
		} else if alEqual(n, 2) {
			return xaModPatRecFields(alTail(fs), alCons(nth(1, it), stk), bnd)
		} else if (alEqual(n, 3) || alEqual(n, 4)) {
			return xaModPatRecFields(alTail(fs), alCons(nth(2, it), stk), bnd)
		} else {
			return xaModPatRecFields(alTail(fs), stk, bnd)
		}
	}
}

// Explicit-stack walk extracting every lowercase binder name of pattern worklist `stk` into AVL set `bnd`
// (handling `record` puns/defaults, `(: p T)` type patterns, and skipping `quote`, `__xa_vec_lit`, and `_`/`nil`/`t`).
func xaModPatBindLoop(stk any, bnd any) any {
	if (stk == nil) {
		return bnd
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || alEq(p, true) || numberp(p) || stringp(p)) {
			return xaModPatBindLoop(rem, bnd)
		} else if symbolp(p) {
			sn := stringDowncase(alStr(p))
			return xaModPatBindLoop(
				rem,
				func() any { if alTruthy(xaStrIn(sn, "_", "nil", "t")) { return bnd }; return xaAvlPut(sn, true, bnd) }(),
			)
		} else if pairp(p) {
			hn := func() any { if (symbolp(alHead(p)) && (!(alHead(p) == nil))) { return stringDowncase(alStr(alHead(p))) }; return "" }()
			if alTruthy(xaStrIn(hn, "quote", "__xa_vec_lit")) {
				return xaModPatBindLoop(rem, bnd)
			} else if alEqual(hn, ":") {
				return xaModPatBindLoop(
					func() any { if pairp(alTail(p)) { return alCons(nth(1, p), rem) }; return rem }(),
					bnd,
				)
			} else if alEqual(hn, "record") {
				pr := xaModPatRecFields(alTail(p), rem, bnd)
				return xaModPatBindLoop(alHead(pr), alTail(pr))
			} else {
				return xaModPatBindLoop(xaModPushAny(alTail(p), rem), bnd)
			}
		} else {
			return xaModPatBindLoop(rem, bnd)
		}
	}
}

// Adds the binder names of one match clause pattern `pat` to `bnd` (bare top-level `else` catch-all binds nothing).
func xaModClausePatBindAvl(pat any, bnd any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return bnd
	} else {
		return xaModPatBindLoop([]any{pat}, bnd)
	}
}

// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
func xaModUsesPush(xs any, bnd any, stk any) any {
	if (pairp(xs) == nil) {
		return stk
	} else {
		return xaModUsesPush(alTail(xs), bnd, alCons(alCons(alHead(xs), bnd), stk))
	}
}

// Pushes each clause body of a `match` / `recv-match` (`patp`: under the pattern's variables, with `(:after ms)`
// timeouts when `isrecv` and record defaults scanned under outer `bnd`) or of a `case` (keys are data).
func xaModUsesClauses(cs any, bnd any, patp any, isrecv any, stk any) any {
	if (pairp(cs) == nil) {
		return stk
	} else {
		return xaModUsesClauses(
			alTail(cs),
			bnd,
			patp,
			isrecv,
			func() any {
				c := alHead(cs)
				if (pairp(c) == nil) {
					return stk
				} else if (alTruthy(isrecv) &&
					pairp(alHead(c)) &&
					symbolp(alHead(alHead(c))) &&
					alEqual(stringDowncase(alStr(alHead(alHead(c)))), ":after") &&
					pairp(alTail(alHead(c)))) {
					return xaModUsesPush(xaListTailSafe(c, 1), bnd, alCons(alCons(nth(1, alHead(c)), bnd), stk))
				} else {
					return xaModUsesPush(
						xaListTailSafe(c, 1),
						func() any { if alTruthy(patp) { return xaModClausePatBindAvl(alHead(c), bnd) }; return bnd }(),
						func() any { if alTruthy(patp) { return xaModUsesPush(xaMpatDfltExprs(alHead(c)), bnd, stk) }; return stk }(),
					)
				}
			}(),
		)
	}
}

// Pushes `if-some` / `when-some` sequential initializers, then-branch (under new binders), and optional else (outer `bnd`).
func xaModUsesSome(x any, hn any, bnd any, rem any) any {
	spec := xaListNthSafe(x, 1)
	bs := func() any { if (pairp(spec) && symbolp(alHead(spec))) { return []any{spec} }; return spec }()
	nb := xaModUsesBindNames(bs, bnd)
	rest := xaListTailSafe(x, 2)
	s0 := func() any {
		if alEqual(hn, "if-some") {
			s1 := func() any { if (pairp(rest) && pairp(alTail(rest))) { return alCons(alCons(nth(1, rest), bnd), rem) }; return rem }()
			if pairp(rest) {
				return alCons(alCons(alHead(rest), nb), s1)
			} else {
				return s1
			}
		} else {
			return xaModUsesPush(rest, nb, rem)
		}
	}()
	return xaModUsesLetInits(bs, true, bnd, s0)
}

// Pushes `if-match` / `when-match` scrutinee, record defaults, then/body (under pattern binders), and optional else (outer `bnd`).
func xaModUsesIfmatch(x any, hn any, bnd any, rem any) any {
	pat := xaListNthSafe(x, 1)
	scr := xaListNthSafe(x, 2)
	rest := xaListTailSafe(x, 3)
	nb := xaModPatBindLoop([]any{pat}, bnd)
	s0 := func() any {
		if alEqual(hn, "if-match") {
			s1 := func() any { if (pairp(rest) && pairp(alTail(rest))) { return alCons(alCons(nth(1, rest), bnd), rem) }; return rem }()
			if pairp(rest) {
				return alCons(alCons(alHead(rest), nb), s1)
			} else {
				return s1
			}
		} else {
			return xaModUsesPush(rest, nb, rem)
		}
	}()
	return alCons(alCons(scr, bnd), xaModUsesPush(xaMpatDfltExprs(pat), bnd, s0))
}

// Lowercase names called in head position by the work stack's expressions, as an AVL set. Lexically bound names
// (parameters, `let` / `bind` / `lambda` / `match` / `if-some` / `if-match` binders) and quoted data never count:
// only a call of a free name can be captured by a module-scope binding of that name. Threading steps (`->>`, `->`)
// name functions in argument position, and `quasiquote` templates are code wherever they unquote, so both are scanned.
func xaModUsesLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		x := alHead(it)
		bnd := alTail(it)
		rem := alTail(stk)
		hn := func() any { if pairp(x) { return xaMpmHead(x) }; return "" }()
		if (pairp(x) == nil) {
			return xaModUsesLoop(rem, acc)
		} else if alTruthy(xaStrIn(hn, "quote", "__xa_vec_lit")) {
			return xaModUsesLoop(rem, acc)
		} else if alEqual(hn, "quasiquote") {
			return xaModUsesLoop(
				xaModUsesPush(xaChkPushQqUnqRaw([]any{alCons(xaListNthSafe(x, 1), 0)}, nil), bnd, rem),
				acc,
			)
		} else if alTruthy(xaStrIn(hn, "let", "let*", "par-let")) {
			return xaModUsesLoop(xaModUsesLet(x, hn, bnd, rem), acc)
		} else if alTruthy(xaStrIn(hn, "lambda", "bind", "mv-let")) {
			return xaModUsesLoop(
				xaModUsesPush(
					xaListTailSafe(x, func() any { if alEqual(hn, "lambda") { return 2 }; return 3 }()),
					xaModUsesPatNames([]any{xaListNthSafe(x, 1)}, bnd),
					func() any { if alEqual(hn, "lambda") { return rem }; return xaModUsesPush([]any{xaListNthSafe(x, 2)}, bnd, rem) }(),
				),
				acc,
			)
		} else if alEqual(hn, "match") {
			return xaModUsesLoop(
				xaModUsesClauses(
					xaListTailSafe(x, 2),
					bnd,
					true,
					nil,
					xaModUsesPush([]any{xaListNthSafe(x, 1)}, bnd, rem),
				),
				acc,
			)
		} else if alEqual(hn, "recv-match") {
			return xaModUsesLoop(xaModUsesClauses(xaListTailSafe(x, 1), bnd, true, true, rem), acc)
		} else if alTruthy(xaStrIn(hn, "if-some", "when-some")) {
			return xaModUsesLoop(xaModUsesSome(x, hn, bnd, rem), acc)
		} else if alTruthy(xaStrIn(hn, "if-match", "when-match")) {
			return xaModUsesLoop(xaModUsesIfmatch(x, hn, bnd, rem), acc)
		} else if alEqual(hn, "case") {
			return xaModUsesLoop(
				xaModUsesClauses(
					xaListTailSafe(x, 2),
					bnd,
					nil,
					nil,
					xaModUsesPush([]any{xaListNthSafe(x, 1)}, bnd, rem),
				),
				acc,
			)
		} else if alEqual(hn, "cond") {
			return xaModUsesLoop(xaModUsesCondClauses(xaListTailSafe(x, 1), bnd, rem), acc)
		} else if alTruthy(xaStrIn(hn, "->>", "->")) {
			return xaModUsesLoop(xaModUsesSteps(xaListTailSafe(x, 1), bnd, rem), acc)
		} else {
			h := alHead(x)
			nm := func() any { if (symbolp(h) && (!(h == nil))) { return stringDowncase(alStr(h)) }; return nil }()
			acc2 := func() any { if ((nm == nil) || (!(xaSbHasP(nm, bnd) == nil))) { return acc }; return xaAvlPut(nm, true, acc) }()
			return xaModUsesLoop(
				xaModUsesPush(func() any { if pairp(h) { return x }; return xaListTailSafe(x, 1) }(), bnd, rem),
				acc2,
			)
		}
	}
}

// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
// it and a `let` or `par-let` initializer only the outer ones.
func xaModUsesLet(x any, hn any, bnd any, rem any) any {
	bs := xaListNthSafe(x, 1)
	nb := xaModUsesBindNames(bs, bnd)
	return xaModUsesLetInits(bs, alEqual(hn, "let*"), bnd, xaModUsesPush(xaListTailSafe(x, 2), nb, rem))
}

// Pushes each initializer of a binding list under the binders in scope for it.
func xaModUsesLetInits(bs any, seq any, bnd any, stk any) any {
	if (pairp(bs) == nil) {
		return stk
	} else {
		return xaModUsesLetInits(
			alTail(bs),
			seq,
			func() any { if alTruthy(seq) { return xaModUsesBindOne(xaModUsesBindName(alHead(bs)), bnd) }; return bnd }(),
			xaModUsesPush(xaListTailSafe(alHead(bs), 1), bnd, stk),
		)
	}
}

// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
func xaModUsesSteps(xs any, bnd any, stk any) any {
	if (pairp(xs) == nil) {
		return stk
	} else {
		return xaModUsesSteps(
			alTail(xs),
			bnd,
			func() any { if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) { return alCons(alCons([]any{alHead(xs)}, bnd), stk) }; return alCons(alCons(alHead(xs), bnd), stk) }(),
		)
	}
}

// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
func xaModUsesCondClauses(cs any, bnd any, stk any) any {
	if (pairp(cs) == nil) {
		return stk
	} else {
		return xaModUsesCondClauses(
			alTail(cs),
			bnd,
			func() any { if pairp(alHead(cs)) { return xaModUsesPush(alHead(cs), bnd, stk) }; return stk }(),
		)
	}
}

// Body forms of a definition: the `-> <type>` return annotation and the effect tags that follow it name types and
// effects, not calls, so the scanner starts after them.
func xaModDefBody(rest any) any {
	if (pairp(rest) == nil) {
		return nil
	} else if (symbolp(alHead(rest)) && alEqual(alStr(alHead(rest)), "->")) {
		return xaModDefBody(xaListTailSafe(rest, 2))
	} else if alTruthy(xaModEffFormP(alHead(rest))) {
		return xaModDefBody(alTail(rest))
	} else {
		return rest
	}
}

// Whether a form is an effect tag (`!io`) or a list of them.
func xaModEffFormP(x any) any {
	if (symbolp(x) && (!(x == nil))) {
		return xaModBangNameP(alStr(x))
	} else if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		return xaModBangNameP(alStr(alHead(x)))
	} else {
		return nil
	}
}

// Whether a symbol name starts with `!`.
func xaModBangNameP(s any) any {
	return ((alLen(s) > 1) && alEqual(alSub(s, 0, 1), "!"))
}

// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
func xaModUsesParamNames(ps any, bnd any) any {
	if (pairp(ps) == nil) {
		return bnd
	} else {
		return xaModUsesParamNames(
			alTail(ps),
			func() any {
				p := alHead(ps)
				if (symbolp(p) && (!(p == nil))) {
					return xaAvlPut(stringDowncase(alStr(p)), true, bnd)
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return xaAvlPut(stringDowncase(alStr(alHead(p))), true, bnd)
				} else {
					return bnd
				}
			}(),
		)
	}
}

// Call heads of one module-body form: a definition's body under its parameter names, an impl block's methods, or a
// top-level expression. A `defmacro` body is walked raw (every symbol of a template can become a call head), and
// declarations and `import` / `export` clauses name nothing the body calls.
func xaModFormUses(f any, acc any) any {
	hn := xaMpmHead(f)
	if alTruthy(xaStrIn(hn, "import", "export", "type")) {
		return acc
	} else if alTruthy(xaStrIn(hn, "struct", "defstruct")) {
		return xaModUsesLoop(xaModUsesSpecs(xaListTailSafe(f, 2), nil, nil), acc)
	} else if alEqual(hn, "data") {
		return xaModUsesLoop(xaModUsesVariantSpecs(xaListTailSafe(f, 2), nil), acc)
	} else if alEqual(hn, "trait") {
		return xaModTraitUses(xaListTailSafe(f, 2), acc)
	} else if (alEqual(hn, "defmacro") && pairp(alTail(f))) {
		return xaMpmSymSetLoop([]any{xaListTailSafe(f, 2)}, acc)
	} else if (alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) && pairp(alTail(f))) {
		bnd := xaModUsesParamNames(xaListNthSafe(f, 2), nil)
		return xaModUsesLoop(
			xaModUsesPush(
				xaModDefBody(xaListTailSafe(f, 3)),
				bnd,
				xaModUsesSpecs(xaListNthSafe(f, 2), bnd, nil),
			),
			acc,
		)
	} else if (alEqual(hn, "impl") && pairp(alTail(f))) {
		return xaModImplUses(xaListTailSafe(f, 2), acc)
	} else {
		return xaModUsesLoop([]any{alCons(f, nil)}, acc)
	}
}

// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
func xaModUsesSpecs(ps any, bnd any, stk any) any {
	if (pairp(ps) == nil) {
		return stk
	} else {
		return xaModUsesSpecs(
			alTail(ps),
			bnd,
			func() any { if pairp(alHead(ps)) { return xaModUsesPush(xaListTailSafe(alHead(ps), 2), bnd, stk) }; return stk }(),
		)
	}
}

// Pushes the refinement predicates of every variant's fields in a `data` declaration.
func xaModUsesVariantSpecs(vs any, stk any) any {
	if (pairp(vs) == nil) {
		return stk
	} else {
		return xaModUsesVariantSpecs(
			alTail(vs),
			func() any { if pairp(alHead(vs)) { return xaModUsesSpecs(xaListTailSafe(alHead(vs), 1), nil, stk) }; return stk }(),
		)
	}
}

// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
func xaModTraitUses(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else {
		return xaModTraitUses(
			alTail(ms),
			func() any {
				if (pairp(alHead(ms)) &&
					symbolp(alHead(alHead(ms))) &&
					alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(ms)))), "def", "def-", "defun", "defun-local"))) {
					return xaModFormUses(alHead(ms), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Call heads of an impl block's method definitions.
func xaModImplUses(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else {
		return xaModImplUses(
			alTail(ms),
			func() any { if pairp(alHead(ms)) { return xaModFormUses(alHead(ms), acc) }; return acc }(),
		)
	}
}

// Call heads of a whole module body.
func xaModBodyUses(body any, acc any) any {
	if (pairp(body) == nil) {
		return acc
	} else {
		return xaModBodyUses(alTail(body), xaModFormUses(alHead(body), acc))
	}
}

// Adds each name of `ks` the module body calls to `acc` as `name -> "<what> in module <mname>"`, skipping the
// methods of its own traits (`own`), which shadow a top-level trait's method of the same name by design; `pfx` is
// nil for the body's own definitions and macros or the module an unqualified import binds `ks` from.
func xaModScopeBinds(ks any, own any, uses any, pfx any, mname any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaModScopeBinds(
			alTail(ks),
			own,
			uses,
			pfx,
			mname,
			func() any {
				if (alTruthy(xaSbHasP(alHead(ks), own)) || (xaSbHasP(alHead(ks), uses) == nil)) {
					return acc
				} else {
					return xaAvlPut(
						alHead(ks),
						alCat(func() any { if (pfx == nil) { return alCat("the definition of ", alHead(ks)) }; return alCat("imported ", alCat(pfx, alCat("/", alHead(ks)))) }(), alCat(" in module ", mname)),
						acc,
					)
				}
			}(),
		)
	}
}

// Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
// export when there is neither `:as` nor `:only`) to `acc` through `xa-mod-scope-binds`.
func xaModImportBinds(body any, modmap any, uses any, mname any, acc any) any {
	if (pairp(body) == nil) {
		return acc
	} else {
		f := alHead(body)
		tname := func() any { if (alEqual(xaMpmHead(f), "import") && pairp(alTail(f)) && symbolp(nth(1, f))) { return stringDowncase(alStr(nth(1, f))) }; return nil }()
		mhit := func() any { if (tname == nil) { return nil }; return xaAvlGet(tname, modmap) }()
		expmap := func() any { if (mhit == nil) { return nil }; return nth(0, alTail(mhit)) }()
		opts := func() any { if (mhit == nil) { return nil }; return xaModParseImpOpts(alTail(alTail(f)), tname, expmap, nil, nil, nil) }()
		ks := func() any {
			if ((opts == nil) || (!(nth(0, opts) == nil))) {
				return nil
			} else {
				return xaAvlKeysStk(
					[]any{func() any { if alTruthy(nth(2, opts)) { return nth(1, opts) }; return expmap }()},
					nil,
				)
			}
		}()
		return xaModImportBinds(
			alTail(body),
			modmap,
			uses,
			mname,
			xaModScopeBinds(ks, nil, uses, tname, mname, acc),
		)
	}
}

// Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
// `name -> "<what> in module <m>"` for the trait-method capture checks.
func xaModScopeBindsAll(forms any, modmap any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		mname := func() any { if (alEqual(xaMpmHead(f), "module") && pairp(alTail(f)) && symbolp(nth(1, f))) { return stringDowncase(alStr(nth(1, f))) }; return nil }()
		mhit := func() any { if (mname == nil) { return nil }; return xaAvlGet(mname, modmap) }()
		body := func() any { if (mhit == nil) { return nil }; return alTail(alTail(f)) }()
		uses := func() any { if (mhit == nil) { return nil }; return xaModBodyUses(body, nil) }()
		return xaModScopeBindsAll(
			alTail(forms),
			modmap,
			func() any {
				if (uses == nil) {
					return acc
				} else {
					return xaModImportBinds(
						body,
						modmap,
						uses,
						mname,
						xaModScopeBinds(
							xaAvlKeysStk([]any{nth(1, alTail(mhit))}, nil),
							xaModOwnTraitMethods(body, nil),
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

// Module-scope bindings of a unit's own modules, collected before macro expansion flattens them so every wave's
// macro-generated top-level `(trait ...)` is checked against them too (`xa-umac-chk-scope-traits`).
func xaModScopeBindMap(forms any, ifm any) any {
	outerTypes := xaModIfmTypes(ifm, nil)
	seedMods := xaModIfmMods(ifm, nil)
	globalTypes := xaModPrescanTypes(forms, outerTypes)
	globalDecls := xaModPutTdecls(xaAvlKeysStk([]any{globalTypes}, nil), globalTypes, nil)
	modExptyps := xaModPrescanModExptyps(
		forms,
		xaModSeedExptyps(xaAvlKeysStk([]any{seedMods}, nil), seedMods, nil),
	)
	col := xaModCollectLoop(forms, seedMods, nil, nil, nil, globalDecls, modExptyps)
	return xaModScopeBindsAll(forms, nth(0, col), nil)
}

// A trait method visible in a module body (a top-level trait's, or one a sibling interface seeds) may not be called
// there under a name an unqualified binding of that body takes (a definition, a macro or an unqualified import),
// exactly as at the top level: the binding would silently capture the call.
func xaModChkScopeTraits(forms any, ifm any, modmap any) any {
	binds := func() any { if (modmap == nil) { return nil }; return xaModScopeBindsAll(forms, modmap, nil) }()
	if (binds == nil) {
		return true
	} else {
		return xaUmacChkScopeTraits(
			func() any { if (ifm == nil) { return forms }; return xaAppendFast(forms, ifm) }(),
			binds,
		)
	}
}

// Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
// binding of `binds` takes and calls.
func xaUmacChkScopeTraits(forms any, binds any) any {
	if (binds == nil) {
		return true
	} else {
		hit := xaTrMacroHit(xaModTraitForms(forms, nil), binds)
		if (hit == nil) {
			return true
		} else {
			panic(alCat("Trait error: method ", alCat(alHead(hit), alCat(" of trait ", alCat(alTail(hit), alCat(" collides with ", alTail(xaAvlGet(alHead(hit), binds))))))))
		}
	}
}

// The top-level `(trait ...)` forms and seeded `__xa_trait_meta` records of `forms`, in order.
func xaModTraitForms(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		hn := xaMpmHead(alHead(forms))
		return xaModTraitForms(
			alTail(forms),
			func() any { if alTruthy(xaStrIn(hn, "trait", "__xa_trait_meta", "__xa_trait_meta2")) { return alCons(alHead(forms), acc) }; return acc }(),
		)
	}
}

// Union the unit's written module privacy with its authenticated expansion metadata; written ownership wins.
func xaModUnitPrivmap(forms any, ifm any, xme any) any {
	own := func() any { if alTruthy(xaModHasFormsP(forms)) { return alTail(xaModUnitIface(forms, ifm)) }; return nil }()
	if (xme == nil) {
		return own
	} else {
		return xaModPrivUnion(xaAvlKeysStk([]any{xme}, nil), xme, own)
	}
}

// Adds the entries of `src` that `dst` does not already own.
func xaModPrivUnion(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaModPrivUnion(
			alTail(ks),
			src,
			func() any { if (xaAvlGet(alHead(ks), dst) == nil) { return xaAvlPut(alHead(ks), alTail(xaAvlGet(alHead(ks), src)), dst) }; return dst }(),
		)
	}
}

// Write privacy, optional vector aliases, and optional module interface metas in the authenticated XME payload.
func xaModPrivmetaSrcEx(privmap any, aliases any, modMetas any) any {
	if ((privmap == nil) && (aliases == nil) && (modMetas == nil)) {
		return nil
	} else {
		pm := []any{alSym("quote"), xaModPrivAlist(xaAvlKeysStk([]any{privmap}, nil), privmap, nil)}
		if (!(modMetas == nil)) {
			return []any{
				alSym("__xa_mod_priv_meta"),
				pm,
				[]any{alSym("quote"), aliases},
				[]any{alSym("quote"), xaXaoModMetasToEntries(modMetas, nil)},
			}
		} else if (aliases == nil) {
			return []any{alSym("__xa_mod_priv_meta"), pm}
		} else {
			return []any{alSym("__xa_mod_priv_meta"), pm, []any{alSym("quote"), aliases}}
		}
	}
}

// `((name . owner) ...)` of a privacy map, in canonical key order.
func xaModPrivAlist(ks any, privmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaModPrivAlist(
			alTail(ks),
			privmap,
			alCons(alCons(alHead(ks), alTail(xaAvlGet(alHead(ks), privmap))), acc),
		)
	}
}

// Whether `forms` carry a top-level privacy record.
func xaModHasPrivmetaP(forms any) any {
	if (pairp(forms) == nil) {
		return nil
	} else if alEqual(xaMpmHead(alHead(forms)), "__xa_mod_priv_meta") {
		return true
	} else {
		return xaModHasPrivmetaP(alTail(forms))
	}
}

// Decode authenticated XME records into `(list forms privmap mod-metas)` with shared vector identity restored.
func xaModXaoXmeMeta(forms any) any {
	if (xaModHasPrivmetaP(forms) == nil) {
		return []any{forms, nil, nil}
	} else {
		return xaModXaoPrivmetaLoop(forms, nil, nil, nil, nil)
	}
}

// Decode the authenticated XME records, returning `(forms . privmap)` with shared vector identity restored.
func xaModXaoPrivmeta(forms any) any {
	r := xaModXaoXmeMeta(forms)
	return alCons(nth(0, r), nth(1, r))
}

// Separate metadata from code before restoring aliases; ordinary compiler entry points reject the record.
func xaModXaoPrivmetaLoop(forms any, pm any, aliases any, mods any, acc any) any {
	if (pairp(forms) == nil) {
		return []any{xaXmeRestoreAliases(reverse(acc), aliases), pm, mods}
	} else {
		f := alHead(forms)
		if alEqual(xaMpmHead(f), "__xa_mod_priv_meta") {
			a := xaListNthSafe(f, 2)
			m := xaListNthSafe(f, 3)
			nmods := func() any { if (pairp(m) && alEq(alHead(m), alSym("quote"))) { return xaAppendFast(mods, xaXaoReadPreMods(xaListNthSafe(m, 1), nil)) }; return mods }()
			return xaModXaoPrivmetaLoop(
				alTail(forms),
				xaModPrivFromSrc(xaListNthSafe(f, 1), pm),
				func() any { if (pairp(a) && alEq(alHead(a), alSym("quote"))) { return xaListNthSafe(a, 1) }; return aliases }(),
				nmods,
				acc,
			)
		} else {
			return xaModXaoPrivmetaLoop(alTail(forms), pm, aliases, mods, alCons(f, acc))
		}
	}
}

// Rebuilds a privacy map from the `((name . owner) ...)` alist a printed record carries; entries of any other shape
// are ignored, and a hand-written record can only make more names private, never fewer.
func xaModPrivFromSrc(x any, pm any) any {
	return xaModPrivPutAlist(
		func() any { if (alEqual(xaMpmHead(x), "quote") && pairp(alTail(x))) { return xaListNthSafe(x, 1) }; return x }(),
		pm,
	)
}

// Accumulating half of `xa-mod-priv-from-src`.
func xaModPrivPutAlist(al any, pm any) any {
	if (pairp(al) == nil) {
		return pm
	} else {
		return xaModPrivPutAlist(
			alTail(al),
			func() any {
				e := alHead(al)
				if (pairp(e) && stringp(alHead(e)) && stringp(alTail(e))) {
					return xaAvlPut(alHead(e), alTail(e), pm)
				} else {
					panic("Module error: malformed module privacy record")
				}
			}(),
		)
	}
}

// Leading `(module ...)` forms of `forms` and the forms after them: `(mods . rest)`.
func xaMppSplit(forms any, acc any) any {
	if (pairp(forms) && alEqual(xaMpmHead(alHead(forms)), "module")) {
		return xaMppSplit(alTail(forms), alCons(alHead(forms), acc))
	} else {
		return alCons(reverse(acc), forms)
	}
}

// True when no form of `forms` is a `(module ...)` declaration.
func xaMppNoModsP(forms any) any {
	if (pairp(forms) == nil) {
		return true
	} else if alEqual(xaMpmHead(alHead(forms)), "module") {
		return nil
	} else {
		return xaMppNoModsP(alTail(forms))
	}
}

// Body forms of module `mname` without the definitions the reference expansion pruned (`mname/name` absent from
// `rdefs`, e.g. helpers only its macros called).
func xaMppKeepDefs(body any, mname any, rdefs any, acc any) any {
	if (pairp(body) == nil) {
		return reverse(acc)
	} else {
		nm := xaUmacAnyDefName(alHead(body))
		return xaMppKeepDefs(
			alTail(body),
			mname,
			rdefs,
			func() any { if ((!(nm == nil)) && (xaAvlGet(alCat(mname, alCat("/", nm)), rdefs) == nil)) { return acc }; return alCons(alHead(body), acc) }(),
		)
	}
}

// Header clauses with the macro names of `mset` dropped from every `(export ...)`: the expansion consumed the macros.
func xaMppHdrs(hdrs any, mset any, acc any) any {
	if (hdrs == nil) {
		return reverse(acc)
	} else {
		f := alHead(hdrs)
		return xaMppHdrs(
			alTail(hdrs),
			mset,
			alCons(func() any { if alEqual(xaMpmHead(f), "export") { return alCons(alHead(f), xaMppDropSyms(alTail(f), mset, nil)) }; return f }(), acc),
		)
	}
}

// Elements of `syms` other than symbols naming a key of `mset`.
func xaMppDropSyms(syms any, mset any, acc any) any {
	if (pairp(syms) == nil) {
		return reverse(acc)
	} else {
		return xaMppDropSyms(
			alTail(syms),
			mset,
			func() any {
				if (symbolp(alHead(syms)) &&
					(!(alHead(syms) == nil)) &&
					(!(xaAvlGet(stringDowncase(alStr(alHead(syms))), mset) == nil))) {
					return acc
				} else {
					return alCons(alHead(syms), acc)
				}
			}(),
		)
	}
}

// Expands a module body's own macros in isolation, as Tier 1 does (`xa-mpm-body-prep`, the waves, `xa-mpm-body-post`),
// returning `(t . expanded-body)`, or nil when any step rejects the body.
// !caps: (!try !jit)
func xaMppExpandBody(body any) any {
	pr := xaTry(
		func() any {
			return xaMpmBodyPrep(body)
		},
	)
	if (!(alEqual(alAt(pr, 0), alSym("ok")))) {
		return nil
	} else {
		res := xaUmacRunPassTryMpm(
			body,
			alAt(pr, 1),
			0,
			nil,
			xaUmacTotalFuel(),
			nil,
			nil,
			xaMpmSymSetLoop([]any{body}, nil),
		)
		if (alHead(res) == nil) {
			return nil
		} else {
			po := xaTry(
				func() any {
					return xaMpmBodyPost(alHead(alTail(res)), alTail(alTail(res)))
				},
			)
			if alEqual(alAt(po, 0), alSym("ok")) {
				return alCons(true, alAt(po, 1))
			} else {
				return nil
			}
		}
	}
}

// Module form `mf` with its own macros expanded inside its body and the definitions the reference expansion pruned
// dropped (`xa-mpp-keep-defs`), or nil when its body cannot be expanded on its own.
// !caps: (!try !jit)
func xaMppModule(mf any, rdefs any) any {
	sp := xaTry(
		func() any {
			return xaMpmSplitBody(alTail(alTail(mf)), nil, nil)
		},
	)
	if (!(alEqual(alAt(sp, 0), alSym("ok")))) {
		return nil
	} else {
		hdrs := alHead(alAt(sp, 1))
		body := alTail(alAt(sp, 1))
		mset := xaMpmMacroNames(body, nil)
		eb := func() any { if (mset == nil) { return alCons(true, body) }; return xaMppExpandBody(body) }()
		if (eb == nil) {
			return nil
		} else {
			return alCons(alSym("module"), alCons(nth(1, mf), xaAppendFast(
				xaMppHdrs(hdrs, mset, nil),
				xaMppKeepDefs(alTail(eb), stringDowncase(alStr(nth(1, mf))), rdefs, nil),
			)))
		}
	}
}

// `xa-mpp-module` of every leading module form, `(t . modules)`, or nil if any of them fails.
// !caps: (!try !jit)
func xaMppModules(mods any, rdefs any, acc any) any {
	if (mods == nil) {
		return alCons(true, reverse(acc))
	} else {
		m2 := xaMppModule(alHead(mods), rdefs)
		if (m2 == nil) {
			return nil
		} else {
			return xaMppModules(alTail(mods), rdefs, alCons(m2, acc))
		}
	}
}

// `(import <mod> :only ())` for each module of `mods`: canonical qualified access with no unqualified binding.
func xaMppImports(mods any, acc any) any {
	if (mods == nil) {
		return reverse(acc)
	} else {
		return xaMppImports(
			alTail(mods),
			alCons([]any{alSym("import"), nth(1, alHead(mods)), alSym(":only"), nil}, acc),
		)
	}
}

// `xs` without its first `n` elements.
func xaMppDrop(xs any, n any) any {
	if ((n <= 0) || (pairp(xs) == nil)) {
		return xs
	} else {
		return xaMppDrop(alTail(xs), (n - 1))
	}
}

// Module-preserving source of `forms0` equal (up to gensym numbering) to its flattened reference expansion `ref`, or
// nil: the leading modules stay `(module ...)` forms (own macros expanded inside, as in Tier 1), the rest comes from
// `ref`. Flattened text loses the privacy only `__xa_mod_priv_meta` gives struct/data/trait helpers, so a Tier-2
// cached build of it would export what the direct build keeps private; macro-free programs print the same way, so a
// Tier-1 pre-expanded bundle and its uncached original give identical `--expand-macros` text.
// !caps: (!try !jit)
func xaMppSource(forms0 any, ref any) any {
	forms := xaNormVecLits(forms0)
	sp := xaMppSplit(forms, nil)
	mods := alHead(sp)
	mr := func() any { if ((mods == nil) || (xaMppNoModsP(alTail(sp)) == nil)) { return nil }; return xaMppModules(mods, xaMpmDefNames(ref, nil), nil) }()
	fr := func() any {
		if (mr == nil) {
			return nil
		} else {
			return xaTry(
				func() any {
					return xaMpmFlatten(alTail(mr))
				},
			)
		}
	}()
	if ((fr == nil) || (!(alEqual(alAt(fr, 0), alSym("ok"))))) {
		return nil
	} else {
		cand := xaAppendFast(
			alTail(mr),
			xaAppendFast(xaMppImports(mods, nil), xaMppDrop(ref, xaListLen(alAt(fr, 1)))),
		)
		txt := xaFmtSrcProgLoop(cand, nil, xaStdLparen(), xaStdRparen())
		chk := xaTry(
			func() any {
				back := xaNormVecLits(xaStdParseLisp(txt))
				if alTruthy(xaUmacHasDefmacroP(back)) {
					return nil
				} else {
					return xaExpandProgram(back)
				}
			},
		)
		if (alEqual(alAt(chk, 0), alSym("ok")) &&
			(!(alAt(chk, 1) == nil)) &&
			alTruthy(xaMpmAlphaEq(xaNormVecLits(ref), xaNormVecLits(alAt(chk, 1))))) {
			return txt
		} else {
			return nil
		}
	}
}

// The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil. An impl helper
// `__xat_impl_*` is as private as the trait it implements, and a specialization or check copy
// `<mod>/<fn>__xat_<suffix>` as its template `<mod>/<fn>`, so a macro synthesizing such a name reaches nothing
// the module keeps private.
func xaModPrivHit(low any, privmap any) any {
	hit := xaAvlGet(low, privmap)
	if (!(hit == nil)) {
		return alCons(low, alTail(hit))
	} else {
		tr := xaTrHelperTrait(low)
		cut := func() any { if (tr == nil) { return xaTrLastXat(low, 0, -1) }; return -1 }()
		if (!(tr == nil)) {
			if (stringFind(tr, "/", 0) < 0) {
				return nil
			} else {
				return xaModPrivHit(tr, privmap)
			}
		} else if ((cut > 0) && (stringFind(low, "/", 0) >= 0)) {
			return xaModPrivHit(alSub(low, 0, cut), privmap)
		} else {
			return nil
		}
	}
}

// Drops the `__xa_trait_meta` / impl records of traits a module keeps private, so a sibling unit never sees (or can
// name) a trait its owner does not export. A private trait named in a public signature stays visible so that
// signature keeps typechecking, matched by its full `<module>/<trait>` name: an unrelated public type of the same
// base name must not republish it.
func xaXifPubTraitMetas(metas any, privmap any, sigTypes any, acc any) any {
	if (privmap == nil) {
		return metas
	} else if (pairp(metas) == nil) {
		return reverse(acc)
	} else {
		m := alHead(metas)
		nm := func() any { if (pairp(m) && pairp(alTail(m)) && stringp(nth(1, m))) { return stringDowncase(nth(1, m)) }; return nil }()
		keep := ((nm == nil) || (xaModPrivHit(nm, privmap) == nil) || (!(xaSbHasP(nm, sigTypes) == nil)))
		return xaXifPubTraitMetas(
			alTail(metas),
			privmap,
			sigTypes,
			func() any { if alTruthy(keep) { return alCons(m, acc) }; return acc }(),
		)
	}
}

// Print the canonical macro expansion for tooling, preserving module structure when possible.
// !caps: (!try !jit)
func xaExpandProgramSource(forms0 any) any {
	return xaExpandProgramSourceMode(forms0, nil)
}

// Return only the nocache marker when the expansion cannot be safely read back for compilation.
// !caps: (!try !jit)
func xaExpandProgramSourceCacheable(forms0 any) any {
	return xaExpandProgramSourceMode(forms0, true)
}

// Share the source printer, but let tooling request text even when flattening loses privacy or vector identity.
// !caps: (!try !jit)
func xaExpandProgramSourceMode(forms0 any, cacheable any) any {
	fp := xaExpandProgramPm(forms0, nil)
	forms := alHead(fp)
	if (forms == nil) {
		return ""
	} else if (alTruthy(cacheable) && alTruthy(xaEsqLoop(forms, map[any]any{}))) {
		return ";; xa-nocache: shared vector literal\n"
	} else {
		mp := xaMppSource(forms0, forms)
		if stringp(mp) {
			return mp
		} else {
			losesP := xaModFlatDropsPrivacyP(forms, alTail(fp))
			if (alTruthy(cacheable) && alTruthy(losesP)) {
				return ";; xa-nocache: flattened module privacy\n"
			} else {
				return alCat(func() any { if alTruthy(losesP) { return xaModNocacheMarker() }; return "" }(), xaFmtSrcProgLoop(forms, nil, xaStdLparen(), xaStdRparen()))
			}
		}
	}
}

// Whether flattening `forms` loses privacy the expansion knew: a definition keeps it as `defun-local`, but a
// `struct`, `data`, `trait` or `impl` declaration of a module with private names expands into helpers only the
// privacy map can mark, so text carrying one is not reusable.
func xaModFlatDropsPrivacyP(forms any, privmap any) any {
	if (privmap == nil) {
		return nil
	} else {
		return xaModFlatDeclP(forms, xaModPrivOwners(xaAvlKeysStk([]any{privmap}, nil), privmap, nil))
	}
}

// The set of modules that own a private name.
func xaModPrivOwners(ks any, privmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaModPrivOwners(alTail(ks), privmap, xaAvlPut(alTail(xaAvlGet(alHead(ks), privmap)), true, acc))
	}
}

// Whether any flattened declaration belongs to a module of `owners`.
func xaModFlatDeclP(forms any, owners any) any {
	if (pairp(forms) == nil) {
		return nil
	} else if alTruthy(xaModDeclOwnerP(alHead(forms), owners)) {
		return true
	} else {
		return xaModFlatDeclP(alTail(forms), owners)
	}
}

// Whether one form declares a `struct`, `data`, `trait` or `impl` owned by a module of `owners`.
func xaModDeclOwnerP(f any, owners any) any {
	hn := xaMpmHead(f)
	hdr := func() any { if alTruthy(xaStrIn(hn, "struct", "defstruct", "data", "trait", "impl")) { return xaListNthSafe(f, 1) }; return nil }()
	nm0 := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
	nm := func() any { if (symbolp(nm0) && (!(nm0 == nil))) { return stringDowncase(alStr(nm0)) }; return nil }()
	sl := func() any { if (nm == nil) { return -1 }; return xaModLastSlash(nm, 0, -1) }()
	return ((sl > 0) && (!(xaSbHasP(alSub(nm, 0, sl), owners) == nil)))
}

// Leading comment line marking printed source whose module privacy the flattening dropped: the CLI never caches it.
func xaModNocacheMarker() any {
	return ";; xa-mod-flat: module privacy is not preserved in this flattened expansion; not cacheable\n"
}

// Checks a symbol against `privmap` (through `xa-mod-priv-hit`) and raises a privacy error if referenced from
// outside its owning module.
func xaModPrivFail(low any, privmap any, ownmod any) any {
	hit := xaModPrivHit(low, privmap)
	if ((hit == nil) || ((!(ownmod == nil)) && alEqual(alTail(hit), ownmod))) {
		return true
	} else {
		nm := alHead(hit)
		sl := xaModLastSlash(nm, 0, -1)
		mem := func() any { if (sl < 0) { return nm }; return alSub(nm, (sl + 1), alLen(nm)) }()
		panic(alCat("Module error: symbol ", alCat(mem, alCat(" is not exported by module ", alTail(hit)))))
	}
}

// Program frontend expansion returning `(forms . privmap)`: the privacy map of this unit's `(module ...)` forms, or
// the one a cached or cross-unit expansion carried in its `(__xa_mod_priv_meta ...)` record, so the caller can
// localize the struct, data and trait helpers that `xa-prep-forms-opts` generates after this point.
// !caps: !jit
func xaExpandProgramPm(forms0 any, ifm any) any {
	if alTruthy(xaUmacHasDefmacroP(forms0)) {
		return xaExpandUserMacrosPm(forms0, nil, ifm)
	} else {
		forms := xaNormVecLits(forms0)
		spm := nil
		_chk := xaCheckNoInternalOps(forms)
		_chkx := xaUmacChkNoXamDefs(forms)
		_nchk := xaModChkNestedModimp(forms)
		hasm := xaModHasFormsP(forms)
		if (hasm == nil) {
			return alCons(xaNtDesugarForms(forms), spm)
		} else {
			ex := xaExpandModulesIf(xaNtDesugarForms(forms), ifm)
			pm := nth(1, xaModFindPrivmeta(ex, nil, nil, nil, nil))
			return alCons(xaModEnforcePrivs(ex), func() any { if (pm == nil) { return spm }; return pm }())
		}
	}
}

// Shares the frontend with standalone builds while keeping XIF type names visible during module flattening.
// !caps: !jit
func xaExpandProgramIf(forms0 any, ifm any) any {
	return alHead(xaExpandProgramPm(forms0, ifm))
}

// Rejects a top-level `(trait (Name ...) ...)` that a macro wave produced (or a module macro left in a `__xa_mod_top`
// wrapper) whose name an unqualified top-level import binds, exactly as module flattening rejects a written one.
func xaUmacChkTraitNames(forms any, unqual any) any {
	if ((unqual == nil) || (pairp(forms) == nil)) {
		return true
	} else {
		f0 := alHead(forms)
		f := func() any { if (alEqual(xaMpmHead(f0), "__xa_mod_top") && pairp(alTail(f0)) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		hdr := func() any { if (alEqual(xaMpmHead(f), "trait") && pairp(alTail(f))) { return nth(1, f) }; return nil }()
		tn := func() any { if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) { return stringDowncase(alStr(alHead(hdr))) }; return nil }()
		hit := func() any { if (tn == nil) { return nil }; return xaAvlGet(tn, unqual) }()
		if (hit == nil) {
			return xaUmacChkTraitNames(alTail(forms), unqual)
		} else {
			panic(alCat("Module error: top-level definition of ", alCat(tn, alCat(" conflicts with imported ", alTail(alTail(hit))))))
		}
	}
}

// The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
// here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
// !caps: (!jit !io !try)
func xaCompileXaoA64Xme(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXaoA64CoreFmt(forms, objid, alHead(u), nil, alTail(u), nil, true)
}

// `XAO7` sibling of `xa-compile-xao-a64-xme`.
// !caps: (!jit !io !try)
func xaCompileXao7A64Xme(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXaoA64CoreFmt(forms, objid, alHead(u), nil, alTail(u), true, true)
}

// The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
// here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
// !caps: (!jit !io !try)
func xaCompileXaoAirX64Xme(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXaoAirX64CoreFmt(forms, objid, alHead(u), nil, alTail(u), nil, true)
}

// `XAO7` sibling of `xa-compile-xao-air-x64-xme`.
// !caps: (!jit !io !try)
func xaCompileXao7AirX64Xme(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXaoAirX64CoreFmt(forms, objid, alHead(u), nil, alTail(u), true, true)
}

// The `.xme` variant of `xa-xao-iface-with`: reads the privacy record of an authenticated macro expansion.
// !caps: (!jit !try)
func xaXaoIfaceWithXme(forms0 any, extforms any) any {
	_shape := func() any { if ((extforms == nil) || (pairp(extforms) && (alTail(extforms) == nil))) { return true }; return func() any { panic("Malformed XAO extforms") }() }()
	items0 := func() any { if pairp(extforms) { return alHead(extforms) }; return nil }()
	_ok := xaXaoChkIfitems(items0)
	items := xaNteItems(items0)
	_t18 := xaTrefChkItemsT18(items, nil, nil)
	ifm := xaXifPickItemMetas(items, nil)
	return xaXaoIfaceCore(forms0, ifm, xaXifPickDbasePins(items, nil), (ifm == nil), true)
}

// The `.xme` variant of `xa-xao-iface`: reads the privacy record of an authenticated macro expansion.
// !caps: (!jit !try)
func xaXaoIfaceXme(forms0 any) any {
	return xaXaoIfaceCore(forms0, nil, nil, true, true)
}

// Expanded source contains every vector in print order, plus a sparse list of `(use prior)` aliases for source
// objects seen twice. Do not intern equal contents: they only select a bounded identity-lookup bucket.
func xaXmeVecAliases(forms any) any {
	return xaXmeAliasScan([]any{forms}, map[any]any{}, 0, nil)
}

// Match the source printer's raw and normalized vector forms, including quoted and nested data.
func xaXmeVecP(x any) any {
	return alOr(vecp(x), func() any { return xaFmtSrcIsVeclitP(x) })
}

// Return the vector's elements in source order regardless of its representation.
func xaXmeVecElems(x any) any {
	if vecp(x) {
		return xaXmeRawElems(x, alWrap((alLen(x) - 1)), nil)
	} else {
		return alTail(x)
	}
}

// Build the sequence of children without recursion on vector depth.
func xaXmeRawElems(x any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaXmeRawElems(x, alWrap((i - 1)), alCons(alVecRef(x, i), acc))
	}
}

// Search only as far as AIR's identity bucket window, keeping the cost bounded even for identical contents.
func xaXmeAliasFind(entries any, x any, fuel any) any {
	if ((entries == nil) || (fuel == 0)) {
		return nil
	} else if alEq(alHead(alHead(entries)), x) {
		return alTail(alHead(entries))
	} else {
		return xaXmeAliasFind(alTail(entries), x, alWrap((fuel - 1)))
	}
}

// Walk the syntax in the same preorder as the source printer: vector before its children, then left to right.
func xaXmeAliasScan(stk any, seen any, i any, aliases any) any {
	if (stk == nil) {
		return reverse(aliases)
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if alTruthy(xaXmeVecP(x)) {
			key := xaEsqKey(x)
			ents := alGet(seen, key)
			hit := xaXmeAliasFind(ents, x, 256)
			kids := xaAppendFast(xaXmeVecElems(x), rest)
			if (hit == nil) {
				return xaXmeAliasScan(kids, alPut(seen, key, alCons(alCons(x, i), ents)), alWrap((i + 1)), aliases)
			} else {
				return xaXmeAliasScan(kids, seen, alWrap((i + 1)), alCons([]any{i, hit}, aliases))
			}
		} else if pairp(x) {
			return xaXmeAliasScan(alCons(alHead(x), alCons(alTail(x), rest)), seen, i, aliases)
		} else {
			return xaXmeAliasScan(rest, seen, i, aliases)
		}
	}
}

// Index the sparse alias records and mark their referenced ordinals as canonical values to retain during re-read.
func xaXmeAliasIndex(aliases any, idx any, prev any) any {
	if (aliases == nil) {
		return idx
	} else {
		a := func() any { if pairp(aliases) { return alHead(aliases) }; return nil }()
		if (pairp(a) &&
			pairp(alTail(a)) &&
			(alTail(alTail(a)) == nil) &&
			numberp(alHead(a)) &&
			(!f64p(alHead(a))) &&
			numberp(nth(1, a)) &&
			(!(f64p(nth(1, a)))) &&
			(alHead(a) > prev) &&
			(nth(1, a) >= 0) &&
			(nth(1, a) < alHead(a))) {
			prior := nth(1, a)
			return xaXmeAliasIndex(alTail(aliases), alPut(alPut(idx, prior, prior), alHead(a), prior), alHead(a))
		} else {
			panic("Malformed XME vector identity metadata")
		}
	}
}

// Normalize first: normalizing two shared raw vectors separately would rebuild two distinct literal forms again.
func xaXmeRestoreAliases(forms any, aliases any) any {
	if (aliases == nil) {
		return forms
	} else {
		return xaXmeRestoreLoop(
			[]any{alCons(0, xaNormVecLits(forms))},
			nil,
			0,
			xaXmeAliasIndex(aliases, map[any]any{}, -1),
			map[any]any{},
		)
	}
}

// Schedule vector children from right to left so the explicit worklist visits them in source order.
func xaXmeRestoreKids(rev any, stk any) any {
	if (rev == nil) {
		return stk
	} else {
		return xaXmeRestoreKids(alTail(rev), alCons(alCons(0, alHead(rev)), stk))
	}
}

// Rebuild just the paths to aliases, retaining the first vector object for each referenced ordinal.
func xaXmeRestoreLoop(stk any, vals any, i any, pending any, saved any) any {
	if (stk == nil) {
		if (alLen(pending) == 0) {
			return alHead(vals)
		} else {
			panic("Unresolved XME vector identity metadata")
		}
	} else {
		fr := alHead(stk)
		kind := alHead(fr)
		x := alTail(fr)
		rest := alTail(stk)
		if alEq(kind, 1) {
			a := nth(1, vals)
			d := alHead(vals)
			return xaXmeRestoreLoop(
				rest,
				alCons(func() any { if (alEq(a, alHead(x)) && alEq(d, alTail(x))) { return x }; return alCons(a, d) }(), alTail(alTail(vals))),
				i,
				pending,
				saved,
			)
		} else if alEq(kind, 2) {
			ord := nth(0, x)
			orig := nth(1, x)
			kids := nth(2, x)
			p := xaNvlPopN(xaListLen(kids), vals, nil)
			elems := alHead(p)
			prior := alGet(pending, ord)
			if ((!(prior == nil)) && (!(alEq(ord, prior)))) {
				v := alGet(saved, prior)
				if (v == nil) {
					panic("Missing XME vector identity target")
				} else {
					return xaXmeRestoreLoop(rest, alCons(v, alTail(p)), i, alDel(pending, ord), saved)
				}
			} else {
				v := func() any {
					if alTruthy(xaNvlSameP(elems, kids)) {
						return orig
					} else if vecp(orig) {
						return alApply(vec, elems)
					} else {
						return alCons(alSym("__xa_vec_lit"), elems)
					}
				}()
				if (prior == nil) {
					return xaXmeRestoreLoop(rest, alCons(v, alTail(p)), i, pending, saved)
				} else {
					return xaXmeRestoreLoop(rest, alCons(v, alTail(p)), i, alDel(pending, ord), alPut(saved, ord, v))
				}
			}
		} else if alTruthy(xaXmeVecP(x)) {
			kids := xaXmeVecElems(x)
			resume := alCons(alCons(2, []any{i, x, kids}), rest)
			return xaXmeRestoreLoop(xaXmeRestoreKids(reverse(kids), resume), vals, alWrap((i + 1)), pending, saved)
		} else if pairp(x) {
			return xaXmeRestoreLoop(
				alCons(alCons(0, alHead(x)), alCons(alCons(0, alTail(x)), alCons(alCons(1, x), rest))),
				vals,
				i,
				pending,
				saved,
			)
		} else {
			return xaXmeRestoreLoop(rest, alCons(x, vals), i, pending, saved)
		}
	}
}

// Expand one XAO unit. Attach literal aliases alongside privacy metadata, leaving its source readable by the linker.
// !caps: !jit
func xaXaoExpandUnitXme(unitForms any, preludeItems any, unitIdxStr any) any {
	res := xaXaoExpandUnitCore(unitForms, preludeItems, unitIdxStr)
	forms := xaNormVecLits(nth(0, res))
	hdr := alCat(";; xao-xme-meta: ", alCat(xaStdFormatSexp([]any{nth(1, res), nth(2, res)}), "\n"))
	meta := xaModPrivmetaSrcEx(nth(3, res), xaXmeVecAliases(forms), nth(4, res))
	out := func() any { if (meta == nil) { return forms }; return xaAppendFast(forms, []any{meta}) }()
	body := func() any { if (out == nil) { return "" }; return xaFmtSrcProgLoop(out, nil, xaStdLparen(), xaStdRparen()) }()
	return alCat(hdr, body)
}

// Find identical vector datum `d` in bucket `ents`, returning `'hit`, `'miss`, or `'full` after `lim` entries.
func xaEsqFind(ents any, d any, lim any) any {
	if (ents == nil) {
		return alSym("miss")
	} else if (lim <= 0) {
		return alSym("full")
	} else if alEq(alHead(ents), d) {
		return alSym("hit")
	} else {
		return xaEsqFind(alTail(ents), d, alWrap((lim - 1)))
	}
}

// Count the pairs on `x`'s spine (improper tails allowed) for large-vector bucket keys.
func xaEsqPlen(x any, n any) any {
	if pairp(x) {
		return xaEsqPlen(alTail(x), alWrap((n + 1)))
	} else {
		return n
	}
}

// Bucket key for a vector datum: compact printed text when <=128 nodes, else element count or spine length.
func xaEsqKey(d any) any {
	if alTruthy(xaAirLSmallSexpP(d, nil, 128)) {
		return alCat("C:", xaStdFormatSexp(d))
	} else if vecp(d) {
		return alCat("V:", alStr(alLen(d)))
	} else {
		return alCat("L:", alStr(xaEsqPlen(d, 0)))
	}
}

// Check whether `d` is a vector datum (raw vector or `(__xa_vec_lit ...)` form).
func xaEsqVecP(d any) any {
	return (vecp(d) || (pairp(d) && symbolp(alHead(d)) && alEqual(alStr(alHead(d)), "__xa_vec_lit")))
}

// Record vector datum `d` in `seen`, failing closed (nil) on a duplicate object or a >256-entry equal-content bucket.
func xaEsqNote(d any, seen any) any {
	k := xaEsqKey(d)
	ents := alGet(seen, k)
	if alEq(xaEsqFind(ents, d, 256), alSym("miss")) {
		return alPut(seen, k, alCons(d, ents))
	} else {
		return nil
	}
}

// Walk worklist `stk`; t when one quoted or code-position vector datum object is reached from two sites (or hits cap).
func xaEsqLoop(stk any, seen any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if vecp(x) {
			s1 := xaEsqNote(x, seen)
			if (s1 == nil) {
				return true
			} else {
				return xaEsqLoop(rest, s1)
			}
		} else if (!pairp(x)) {
			return xaEsqLoop(rest, seen)
		} else if (symbolp(alHead(x)) && alEqual(alStr(alHead(x)), "quote") && pairp(alTail(x))) {
			d := alHead(alTail(x))
			if alTruthy(xaEsqVecP(d)) {
				s1 := xaEsqNote(d, seen)
				if (s1 == nil) {
					return true
				} else {
					return xaEsqLoop(rest, s1)
				}
			} else {
				return xaEsqLoop(rest, seen)
			}
		} else if alTruthy(xaEsqVecP(x)) {
			s1 := xaEsqNote(x, seen)
			if (s1 == nil) {
				return true
			} else {
				return xaEsqLoop(rest, s1)
			}
		} else {
			return xaEsqLoop(alCons(alHead(x), alCons(alTail(x), rest)), seen)
		}
	}
}

// Enforces module privacy on `(__xa_uniq kind expr (quote T))`, checking the type quote only when `chk-types-p` is set.
func xaModChkPrivUniq(args any, rem any, privmap any, ownmod any, chkTypesP any) any {
	_tok := func() any { if (alTruthy(chkTypesP) && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) { return xaModChkPrivQuote([]any{nth(2, args)}, privmap, ownmod) }; return true }()
	next := func() any { if (pairp(args) && pairp(alTail(args))) { return alCons(nth(1, args), rem) }; return rem }()
	return xaModChkPrivLoopEx(next, privmap, ownmod, chkTypesP)
}

// True when `insts[i..n-1]` contains only `h.const` instructions.
// local
func xaObjFsOnlyConstP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), "h.const") {
		return xaObjFsOnlyConstP(insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True when `fn` (optional module init top-fn) is trivial: 1 block with only `h.const` and `ret`.
// local
func xaObjFsFnTrivialP(fn any) any {
	blks := xaAirFnBlocks(fn)
	if (!(alLen(blks) == 1)) {
		return nil
	} else {
		b0 := alVecRef(blks, 0)
		tm := xaAirBlkTerm(b0)
		insts := xaAirBlkInsts(b0)
		return alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(tm)), "ret"),
					func() any {
						return xaObjFsOnlyConstP(insts, 0, alLen(insts))
					},
				)
			},
		)
	}
}

// Find AIR-L function by name in `fns`, or nil.
// local
func xaObjFsFindFn(fns any, nm any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(alStr(xaAirFnName(alHead(fns))), nm) {
		return alHead(fns)
	} else {
		return xaObjFsFindFn(alTail(fns), nm)
	}
}

// Fail-closed pre-check for `--freestanding` native `--lib --out-obj`.
// local
func xaObjFsValidate(lmod any, cmod0 any, topFn any, exps any, exts any, cbs any) any {
	tf := func() any { if stringp(topFn) { return xaObjFsFindFn(xaAirModFuncs(lmod), topFn) }; return nil }()
	if (exps == nil) {
		panic("--freestanding requires at least one export-c declaration")
	} else if pairp(exts) {
		panic("--freestanding forbids extern-c host imports")
	} else if pairp(cbs) {
		panic("--freestanding forbids callback trampolines")
	} else if pairp(xaCmodXcmglobord(cmod0)) {
		panic("--freestanding forbids mutable/global runtime state")
	} else if ((!(tf == nil)) && (!alTruthy(xaObjFsFnTrivialP(tf)))) {
		panic("--freestanding forbids non-trivial top-level module initialization")
	} else {
		return true
	}
}

// Shared static data IR (`8 B` single atomic guard word + `rt_val_t` + 3 NUL-terminated error strings).
// local
func xaObjFsDataX64() any {
	return []any{
		[]any{50},
		[]any{0, "rt_lib_fs_guard"},
		[]any{46, 1},
		[]any{0, "rt_val_t"},
		[]any{46, 11},
		[]any{0, "rt_fs_msg_uninit"},
		[]any{48, "alien: library not initialized"},
		[]any{49, 1},
		[]any{50},
		[]any{0, "rt_fs_msg_ovf"},
		[]any{48, "alien: integer argument out of fixnum range"},
		[]any{49, 1},
		[]any{50},
		[]any{0, "rt_fs_msg_shut"},
		[]any{48, "alien: library already shut down"},
		[]any{49, 1},
		[]any{50},
	}
}

// Emit x86-64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
// local
func xaObjFsX64RetErr(retTy any, onErr any, acc any) any {
	v := func() any { if numberp(onErr) { return onErr }; return 0 }()
	if alEqual(retTy, "void") {
		return alCons([]any{21}, acc)
	} else if (alEqual(retTy, "f64") || alEqual(retTy, "f32")) {
		return alCons([]any{21}, alCons([]any{168, 0, 0}, acc))
	} else if (v == 0) {
		return alCons([]any{21}, alCons([]any{27, 0, 0}, acc))
	} else {
		return alCons([]any{21}, alCons([]any{4, 0, v}, acc))
	}
}

// Emit the 5 x86-64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
// local
func xaObjFsX64Lifecycle(libPfx any) any {
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	return []any{
		[]any{0, alCat(pfx, "alien_abi_version")},
		[]any{4, 0, 1},
		[]any{21},
		[]any{0, alCat(pfx, "alien_lib_thread_detach")},
		[]any{27, 0, 0},
		[]any{21},
		[]any{0, alCat(pfx, "alien_last_error")},
		[]any{16, 11, "rt_lib_fs_guard"},
		[]any{10, 11, 2},
		[]any{5, "e", ".Lfs_le_ovf"},
		[]any{10, 11, 5},
		[]any{5, "e", ".Lfs_le_shut"},
		[]any{10, 11, 4},
		[]any{5, "e", ".Lfs_le_un"},
		[]any{10, 11, 6},
		[]any{5, "e", ".Lfs_le_un"},
		[]any{27, 0, 0},
		[]any{21},
		[]any{0, ".Lfs_le_ovf"},
		[]any{15, 0, "rt_fs_msg_ovf"},
		[]any{21},
		[]any{0, ".Lfs_le_shut"},
		[]any{15, 0, "rt_fs_msg_shut"},
		[]any{21},
		[]any{0, ".Lfs_le_un"},
		[]any{15, 0, "rt_fs_msg_uninit"},
		[]any{21},
		[]any{0, alCat(pfx, "alien_lib_shutdown")},
		[]any{15, 10, "rt_lib_fs_guard"},
		[]any{4, 11, 3},
		[]any{73, 10, 0, 11},
		[]any{27, 0, 0},
		[]any{21},
		[]any{0, alCat(pfx, "alien_lib_init")},
		[]any{15, 10, "rt_lib_fs_guard"},
		[]any{0, ".Lfs_init_lp"},
		[]any{2, 0, 10, 0},
		[]any{10, 0, 1},
		[]any{5, "e", ".Lfs_init_go"},
		[]any{10, 0, 4},
		[]any{5, "e", ".Lfs_init_go"},
		[]any{10, 0, 0},
		[]any{5, "e", ".Lfs_init_ok"},
		[]any{10, 0, 2},
		[]any{5, "e", ".Lfs_init_ok"},
		[]any{4, 11, 5},
		[]any{74, 10, 0, 11},
		[]any{5, "ne", ".Lfs_init_lp"},
		[]any{4, 0, -1},
		[]any{21},
		[]any{0, ".Lfs_init_go"},
		[]any{27, 11, 11},
		[]any{74, 10, 0, 11},
		[]any{5, "ne", ".Lfs_init_lp"},
		[]any{0, ".Lfs_init_ok"},
		[]any{27, 0, 0},
		[]any{21},
	}
}

// True when export param list `ps` has at least one 64-bit integer param whose range check sets ZF on `%r11`.
// local
func xaObjFsX64HasChk64P(ps any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(func() any {
		fty := xaBeX64ParamFty(alHead(ps))
		return (alEqual(fty, "i64") || alEqual(fty, "int") || alEqual(fty, "u64") || alEqual(fty, "c-ptr"))
	}()) {
		return true
	} else {
		return xaObjFsX64HasChk64P(alTail(ps))
	}
}

// Scan AIR-L instructions `i..n-1` of a freestanding pure-scalar helper; returns `(cons ok callees)`.
// local
func xaObjFsAirInstsCallees(insts any, i any, n any, fnLblMap any, acc any) any {
	if (i >= n) {
		return alCons(true, acc)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call") || alEqual(op, "call.u")) {
			cnm := xaAirVCalleeName(args)
			clbl := func() any { if stringp(cnm) { return xaObjResolveFnLbl(cnm, fnLblMap) }; return nil }()
			if stringp(clbl) {
				return xaObjFsAirInstsCallees(insts, alWrap((i + 1)), n, fnLblMap, alCons(alCons(clbl, nil), acc))
			} else {
				return alCons(nil, nil)
			}
		} else if (!alTruthy(xaBeX64LeafAirOpOkP(op))) {
			return alCons(nil, nil)
		} else if (alEqual(op, "h.const") &&
			alTruthy(func() any {
				a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
				return (!(pairp(a0) &&
					(alEq(alHead(a0), alSym("imm-i")) ||
						alEq(alHead(a0), alSym("imm-nil")) ||
						alEq(alHead(a0), alSym("imm-t")))))
			}())) {
			return alCons(nil, nil)
		} else {
			return xaObjFsAirInstsCallees(insts, alWrap((i + 1)), n, fnLblMap, acc)
		}
	}
}

// Scan AIR-L blocks `b..nb-1` of a freestanding pure-scalar helper; propagates `req-fix` along tailcall edges.
// local
func xaObjFsAirBlksCallees(blks any, b any, nb any, fnLblMap any, vt any, reqFix any, acc any) any {
	if (b >= nb) {
		return alCons(true, acc)
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		ir := xaObjFsAirInstsCallees(insts, 0, alLen(insts), fnLblMap, acc)
		tm := xaAirBlkTerm(blk)
		top0 := func() any { if (tm == nil) { return "" }; return xaAirTermOp(tm) }()
		top := func() any { if stringp(top0) { return top0 }; return alStr(top0) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (alHead(ir) == nil) {
			return alCons(nil, nil)
		} else if (alEqual(top, "ret") && pairp(targs) && (alTail(targs) == nil)) {
			rv := alHead(targs)
			rvOk := alOr(
				(reqFix == nil),
				func() any {
					return alOr(
						alAnd(
							alEq(xaAirVOpTag(rv), alSym("imm-i")),
							func() any {
								return xaAirLFixnumFits(xaAirVOpArg1(rv))
							},
						),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(rv), alSym("var")),
								func() any {
									return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(rv), vt), "fix")
								},
							)
						},
					)
				},
			)
			if alTruthy(rvOk) {
				return xaObjFsAirBlksCallees(blks, alWrap((b + 1)), nb, fnLblMap, vt, reqFix, alTail(ir))
			} else {
				return alCons(nil, nil)
			}
		} else if (alEqual(top, "jump") || alEqual(top, "br")) {
			return xaObjFsAirBlksCallees(blks, alWrap((b + 1)), nb, fnLblMap, vt, reqFix, alTail(ir))
		} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
			cnm := xaAirVCalleeName(targs)
			clbl := func() any { if stringp(cnm) { return xaObjResolveFnLbl(cnm, fnLblMap) }; return nil }()
			if stringp(clbl) {
				return xaObjFsAirBlksCallees(
					blks,
					alWrap((b + 1)),
					nb,
					fnLblMap,
					vt,
					reqFix,
					alCons(alCons(clbl, reqFix), alTail(ir)),
				)
			} else {
				return alCons(nil, nil)
			}
		} else {
			return alCons(nil, nil)
		}
	}
}

// Per-export transitive closure of zero-GC pure-scalar helpers; `todo` holds `(lbl . req-fix)` pairs.
// local
func xaObjFsAirClosure(todo any, idx any, fnLblMap any, vis any) any {
	if (todo == nil) {
		return vis
	} else {
		item := alHead(todo)
		lbl := alHead(item)
		rfx := alTail(item)
		prev := alGet(vis, lbl)
		if (alEq(prev, alSym("fix")) || ((!(prev == nil)) && (rfx == nil))) {
			return xaObjFsAirClosure(alTail(todo), idx, fnLblMap, vis)
		} else {
			hit := alGet(idx, lbl)
			if ((hit == nil) || (!(xaListLen(xaAirFnRets(alHead(hit))) == 1))) {
				return nil
			} else {
				fn := alHead(hit)
				blks := xaAirFnBlocks(fn)
				r := xaObjFsAirBlksCallees(blks, 0, alLen(blks), fnLblMap, xaAirFnValtbl(fn), rfx, nil)
				if (alHead(r) == nil) {
					return nil
				} else {
					return xaObjFsAirClosure(
						xaAppendFast(alTail(r), alTail(todo)),
						idx,
						fnLblMap,
						alPut(vis, lbl, func() any { if alTruthy(rfx) { return alSym("fix") }; return true }()),
					)
				}
			}
		}
	}
}

// local
func xaObjFsMergeKeys(ks any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaObjFsMergeKeys(alTail(ks), alPut(dst, alHead(ks), true))
	}
}

// local
func xaObjFsCallSigOkP(params any, retTy any) any {
	return alAnd(
		xaBeX64LeafSigOkTdP(params, retTy, nil, 0, 0),
		func() any {
			return ((!alTruthy(xaBeLeafHasF64P(params))) &&
				(alEqual(retTy, "i64") ||
					alEqual(retTy, "int") ||
					alEqual(retTy, "bool") ||
					alEqual(retTy, "void")))
		},
	)
}

// Positive opcode allowlist for x86-64 freestanding helper MIR (no indexed heap loads/stores `40..45/190`, no XMM `220`, no `%gs:`, no syscall, no indirect call/jmp).
// local
func xaObjFsX64OpOkP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 51, 52, 56, 57, 58, 61, 62, 63, 64, 65, 66, 67, 69, 76, 77, 78, 137, 138, 139, 140, 141, 142, 143, 144, 145, 148, 163, 183, 189, 191, 207, 261, 263:
		return true
	case alSym("otherwise"):
		return nil
	default:
		return nil
	}
}

// local
func xaObjFsX64CsaveP(r any) any {
	return (numberp(r) && ((r == 3) || (r == 5) || ((r >= 12) && (r <= 15))))
}

// local
func xaObjFsX64LocalDefs(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaObjFsX64LocalDefs(
			alTail(xs),
			func() any { if (pairp(ins) && alEqual(alHead(ins), 0)) { return alPut(m, nth(1, ins), true) }; return m }(),
		)
	}
}

// Split control-transfer vs data targets on x86-64 (prevents jumping to `rt_val_t` or loading code labels).
// local
func xaObjFsX64CtlTarget(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
	if ((op == 5) || (op == 6)) {
		return nth(2, ins)
	} else if ((op == 7) || (op == 8) || (op == 9)) {
		return nth(1, ins)
	} else {
		return nil
	}
}

// local
func xaObjFsX64DataTarget(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
	if ((op == 15) || (op == 16)) {
		return nth(2, ins)
	} else if (op == 17) {
		return nth(1, ins)
	} else {
		return nil
	}
}

// local
func xaObjFsX64DstReg(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
	if ((op == 1) ||
		(op == 2) ||
		(op == 4) ||
		(op == 11) ||
		(op == 12) ||
		(op == 14) ||
		(op == 15) ||
		(op == 16) ||
		(op == 23) ||
		(op == 24) ||
		(op == 25) ||
		(op == 26) ||
		(op == 27) ||
		(op == 29) ||
		(op == 30) ||
		(op == 31) ||
		(op == 32) ||
		(op == 33) ||
		(op == 34) ||
		(op == 35) ||
		(op == 36) ||
		(op == 37) ||
		(op == 38) ||
		(op == 56) ||
		(op == 57) ||
		(op == 58) ||
		(op == 61) ||
		(op == 62) ||
		(op == 63) ||
		(op == 64) ||
		(op == 67) ||
		(op == 69) ||
		(op == 77) ||
		(op == 78) ||
		(op == 137) ||
		(op == 138) ||
		(op == 139) ||
		(op == 141) ||
		(op == 143) ||
		(op == 148) ||
		(op == 163) ||
		(op == 183) ||
		(op == 189) ||
		(op == 207) ||
		(op == 261)) {
		return nth(1, ins)
	} else if ((op == 76) || (op == 140) || (op == 145)) {
		return nth(2, ins)
	} else {
		return -1
	}
}

// Parse contiguous x86-64 canonical prologue starting at `(18 5) (1 5 4)` with NO interior labels.
// Records exact `[rbp + off]` save slot per callee-saved register; forbids any `push` after `sub rsp, N`
// and requires every prologue store strictly below saved `rbp` (`off <= -8`) and disjoint from prior slots.
// local
func xaObjFsX64ParseProlSaves(xs any, slotM any, sOffs any, pushOff any, subSeen any) any {
	if (xs == nil) {
		return []any{slotM, sOffs, nil}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if ((!alTruthy(subSeen)) && (op == 20) && (!(alTruthy(xaObjFsOffHitsSlotP(pushOff, sOffs))))) {
			return xaObjFsX64ParseProlSaves(alTail(xs), slotM, alCons(pushOff, sOffs), alWrap((pushOff - 8)), nil)
		} else if ((!alTruthy(subSeen)) && (op == 18) && (!(alTruthy(xaObjFsOffHitsSlotP(pushOff, sOffs))))) {
			return xaObjFsX64ParseProlSaves(
				alTail(xs),
				alPut(slotM, nth(1, ins), pushOff),
				alCons(pushOff, sOffs),
				alWrap((pushOff - 8)),
				nil,
			)
		} else if ((op == 12) && alEqual(nth(1, ins), 4)) {
			return xaObjFsX64ParseProlSaves(alTail(xs), slotM, sOffs, pushOff, true)
		} else if ((op == 3) &&
			alEqual(nth(1, ins), 5) &&
			alTruthy(xaObjFsX64CsaveP(nth(3, ins))) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) <= -8) &&
			(!(alTruthy(xaObjFsOffHitsSlotP(nth(2, ins), sOffs))))) {
			return xaObjFsX64ParseProlSaves(
				alTail(xs),
				alPut(slotM, nth(3, ins), nth(2, ins)),
				alCons(nth(2, ins), sOffs),
				pushOff,
				subSeen,
			)
		} else {
			return []any{slotM, sOffs, xs}
		}
	}
}

// local
func xaObjFsX64ParseProl(fr any) any {
	if (pairp(fr) &&
		pairp(alTail(fr)) &&
		alEqual(alHead(fr), []any{18, 5}) &&
		alEqual(nth(1, fr), []any{1, 5, 4})) {
		return xaObjFsX64ParseProlSaves(alTail(alTail(fr)), map[any]any{}, nil, -8, nil)
	} else {
		return nil
	}
}

// Walk backwards from epilogue teardown; first-seen (last-before-ret) load per register is its final architectural value.
// local
func xaObjFsX64CollectRestores(revPrev any, m any) any {
	if (revPrev == nil) {
		return m
	} else {
		ins := alHead(revPrev)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if ((op == 2) && alEqual(nth(2, ins), 5) && alTruthy(xaObjFsX64CsaveP(nth(1, ins)))) {
			r := nth(1, ins)
			return xaObjFsX64CollectRestores(
				alTail(revPrev),
				func() any { if alHas(m, r) { return m }; return alPut(m, r, nth(3, ins)) }(),
			)
		} else {
			return m
		}
	}
}

// local
func xaObjFsSlotsMatchP(ks any, slotM any, restM any) any {
	if (ks == nil) {
		return true
	} else if alEqual(alGet(restM, alHead(ks)), alGet(slotM, alHead(ks))) {
		return xaObjFsSlotsMatchP(alTail(ks), slotM, restM)
	} else {
		return nil
	}
}

// Check overlap of an 8-byte slot `[off, off+8)` against accumulated saved slot offsets `offs`.
// local
func xaObjFsOffHitsSlotP(off any, offs any) any {
	if (offs == nil) {
		return nil
	} else if ((off < alWrap((alHead(offs) + 8))) && (alWrap((off + 8)) > alHead(offs))) {
		return true
	} else {
		return xaObjFsOffHitsSlotP(off, alTail(offs))
	}
}

// Truncate an audited block's instructions immediately after its first `ret` or unconditional `jmp`/`b`
// so zero dead trailing instructions after a terminator can ever enter `.text` unaudited.
// local
func xaObjFsTrimBlock(xs any, isA64 any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		termP := func() any { if alTruthy(isA64) { return (alEq(op, alSym("ret")) || alEq(op, alSym("b"))) }; return (numberp(op) && ((op == 21) || (op == 7) || (op == 8))) }()
		if alTruthy(termP) {
			return reverse(alCons(ins, acc))
		} else {
			return xaObjFsTrimBlock(alTail(xs), isA64, alCons(ins, acc))
		}
	}
}

// Re-emit ONLY CFG-audited reachable blocks (trimmed at their audited terminator) in layout order.
// local
func xaObjFsKeepSeenBlks(blks any, seen any, isA64 any, acc any) any {
	if (blks == nil) {
		return xaObjFlattenIrsRev(reverse(acc), nil)
	} else {
		b := alHead(blks)
		lbl := alHead(b)
		if alHas(seen, lbl) {
			hdr := func() any { if alTruthy(isA64) { return []any{alSym("lbl"), lbl} }; return []any{0, lbl} }()
			return xaObjFsKeepSeenBlks(
				alTail(blks),
				seen,
				isA64,
				alCons(alCons(hdr, xaObjFsTrimBlock(alTail(b), isA64, nil)), acc),
			)
		} else {
			return xaObjFsKeepSeenBlks(alTail(blks), seen, isA64, acc)
		}
	}
}

// 2-state CFG frame proof for x86-64 helpers: every reachable block has a unique frame state (`'pre` or `'framed`).
// Pre-frame blocks may not write callee-saved GPRs or call; entering canonical prologue transitions `'pre -> 'framed`;
// framed blocks preserve `rbp` and saved `[rbp+off]` slots immutably, allow `call` only to `need`, and restore exact slots on exit.
// local
func xaObjFsX64BlkStep(xs any, st any, slotM any, sOffs any, codeOk any, need any, prev any, succs any) any {
	if (xs == nil) {
		return []any{true, st, slotM, sOffs, succs}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if (alEq(st, alSym("pre")) && alEqual(ins, []any{18, 5})) {
			pr := xaObjFsX64ParseProl(xs)
			if (pr == nil) {
				return []any{nil, "non-canonical x86-64 prologue"}
			} else {
				return xaObjFsX64BlkStep(nth(2, pr), alSym("framed"), nth(0, pr), nth(1, pr), codeOk, need, nil, succs)
			}
		} else {
			ctl := xaObjFsX64CtlTarget(ins)
			dat := xaObjFsX64DataTarget(ins)
			dst := xaObjFsX64DstReg(ins)
			isJcc := ((op == 5) || (op == 6))
			isJmp := ((op == 7) || (op == 8))
			isCall := (op == 9)
			isTail := alAnd(isJmp, func() any { return (stringp(ctl) && alHas(need, ctl)) })
			isExit := alOr((op == 21), func() any { return isTail })
			isStore := ((op == 3) || (op == 39) || (op == 142) || (op == 144))
			badStore := alAnd(
				isStore,
				func() any {
					return alOr(
						(!(alEq(st, alSym("framed")))),
						func() any {
							return alOr(
								(!(alEqual(nth(1, ins), 5))),
								func() any {
									return alOr(
										(!(numberp(nth(2, ins)))),
										func() any {
											return alOr((nth(2, ins) > -8), func() any { return xaObjFsOffHitsSlotP(nth(2, ins), sOffs) })
										},
									)
								},
							)
						},
					)
				},
			)
			isEpilMovRsp := (alEq(st, alSym("framed")) &&
				alEqual(ins, []any{1, 4, 5}) &&
				pairp(alTail(xs)) &&
				alEqual(alHead(alTail(xs)), []any{19, 5}))
			isEpilPop := alAnd(
				alEq(st, alSym("framed")),
				func() any {
					return alAnd(
						alEqual(ins, []any{19, 5}),
						func() any {
							return alAnd(
								pairp(alTail(xs)),
								func() any {
									return func() any {
										nx := alHead(alTail(xs))
										nop := func() any { if pairp(nx) { return alHead(nx) }; return -1 }()
										return ((nop == 21) || (((nop == 7) || (nop == 8)) && stringp(nth(1, nx)) && alHas(need, nth(1, nx))))
									}()
								},
							)
						},
					)
				},
			)
			epilOk := func() any {
				if ((!(alEq(st, alSym("framed")))) || (!alTruthy(isExit))) {
					return true
				} else {
					return alAnd(
						pairp(prev),
						func() any {
							return alAnd(
								pairp(alTail(prev)),
								func() any {
									return alAnd(
										alEqual(alHead(prev), []any{19, 5}),
										func() any {
											return alAnd(
												alEqual(nth(1, prev), []any{1, 4, 5}),
												func() any {
													return xaObjFsSlotsMatchP(
														mapKeys(slotM),
														slotM,
														xaObjFsX64CollectRestores(alTail(alTail(prev)), map[any]any{}),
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
			}()
			err := func() any {
				if (!alTruthy(xaObjFsX64OpOkP(op))) {
					return alCat("disallowed opcode ", alStr(op))
				} else if (alTruthy(isCall) && ((!stringp(ctl)) || (!(alHas(need, ctl))))) {
					return "call target outside audited helpers"
				} else if ((!alTruthy(isCall)) && stringp(ctl) && (!(alHas(codeOk, ctl)))) {
					return alCat("disallowed ctl target ", ctl)
				} else if (stringp(dat) && (!((op == 16) && alEqual(dat, "rt_val_t")))) {
					return alCat("disallowed data target ", dat)
				} else if (alEq(st, alSym("pre")) && ((op == 18) || (op == 19) || (op == 20) || alTruthy(isCall))) {
					return "stack/call before prologue"
				} else if (alEq(st, alSym("pre")) && alEqual(dst, 4)) {
					return "clobbered rsp before prologue"
				} else if (alEq(st, alSym("pre")) && alTruthy(xaObjFsX64CsaveP(dst))) {
					return alCat("pre-frame csave write ", alStr(dst))
				} else if (alEq(st, alSym("framed")) &&
					((op == 18) || (op == 20) || ((op == 19) && (!alTruthy(isEpilPop))))) {
					return "unbalanced push/pop"
				} else if (alEq(st, alSym("framed")) && alEqual(dst, 5)) {
					return "clobbered rbp"
				} else if (alEq(st, alSym("framed")) && alEqual(dst, 4) && (!alTruthy(isEpilMovRsp))) {
					return "clobbered rsp"
				} else if alTruthy(badStore) {
					return "store outside framed local spill slots"
				} else if (alEq(st, alSym("framed")) && alTruthy(xaObjFsX64CsaveP(dst)) && (!(alHas(slotM, dst)))) {
					return alCat("unsaved csave reg ", alStr(dst))
				} else if (!alTruthy(epilOk)) {
					return "missing/mismatched epilogue restore"
				} else {
					return nil
				}
			}()
			if (!(err == nil)) {
				return []any{nil, alCat(err, " in ", alStr(ins))}
			} else if alTruthy(isExit) {
				return []any{true, st, slotM, sOffs, succs}
			} else if (alTruthy(isJmp) && (!(ctl == nil))) {
				return []any{true, st, slotM, sOffs, alCons([]any{ctl, st, slotM, sOffs}, succs)}
			} else if (alTruthy(isJcc) && (!(ctl == nil))) {
				return xaObjFsX64BlkStep(
					alTail(xs),
					st,
					slotM,
					sOffs,
					codeOk,
					need,
					alCons(ins, prev),
					alCons([]any{ctl, st, slotM, sOffs}, succs),
				)
			} else {
				return xaObjFsX64BlkStep(alTail(xs), st, slotM, sOffs, codeOk, need, alCons(ins, prev), succs)
			}
		}
	}
}

// local
func xaObjFsX64CfgAudit(wl any, bmap any, nmap any, codeOk any, need any, seen any) any {
	if (wl == nil) {
		return alCons(true, seen)
	} else {
		it := alHead(wl)
		lbl := nth(0, it)
		st := nth(1, it)
		sm := nth(2, it)
		so := nth(3, it)
		prev := alGet(seen, lbl)
		if (!(prev == nil)) {
			if (alEq(nth(0, prev), st) && alEqual(nth(1, prev), sm) && alEqual(nth(2, prev), so)) {
				return xaObjFsX64CfgAudit(alTail(wl), bmap, nmap, codeOk, need, seen)
			} else {
				return alCons(nil, alCat("frame-state conflict at block ", alStr(lbl)))
			}
		} else if (!(alHas(bmap, lbl))) {
			return alCons(nil, alCat("missing local block ", alStr(lbl)))
		} else {
			ins := alGet(bmap, lbl)
			r := xaObjFsX64BlkStep(ins, st, sm, so, codeOk, need, nil, nil)
			if (alHead(r) == nil) {
				return alCons(nil, nth(1, r))
			} else {
				ftP := func() any {
					rv := reverse(ins)
					return alOr(
						(rv == nil),
						func() any {
							return func() any {
								op := func() any { if pairp(alHead(rv)) { return alHead(alHead(rv)) }; return -1 }()
								return ((!(op == 21)) && (!(op == 7)) && (!(op == 8)))
							}()
						},
					)
				}()
				nxt := func() any { if alTruthy(ftP) { return alGet(nmap, lbl) }; return nil }()
				wl1 := func() any { if (nxt == nil) { return alTail(wl) }; return alCons([]any{nxt, nth(1, r), nth(2, r), nth(3, r)}, alTail(wl)) }()
				return xaObjFsX64CfgAudit(
					xaAppendFast(nth(4, r), wl1),
					bmap,
					nmap,
					codeOk,
					need,
					alPut(seen, lbl, []any{st, sm, so}),
				)
			}
		}
	}
}

// local
func xaObjFsX64StripLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeX64LeafStackChkP(xs)) {
		return xaObjFsX64StripLoop(alTail(alTail(alTail(xs))), acc)
	} else if alEqual(alHead(xs), []any{150, 224, 0}) {
		return xaObjFsX64StripLoop(alTail(xs), acc)
	} else {
		return xaObjFsX64StripLoop(alTail(xs), alCons(alHead(xs), acc))
	}
}

// local
func xaObjFsX64StripFn(ir any, need any) any {
	if ((ir == nil) || (!pairp(alHead(ir))) || (!(alEqual(alHead(alHead(ir)), 0)))) {
		return alCons(nil, "missing entry label")
	} else {
		hdr := alHead(ir)
		flbl := nth(1, hdr)
		b0 := xaBeX64LeafStripDbg(alTail(ir), nil)
		b1 := xaObjFsX64StripLoop(b0, nil)
		codeOk := xaObjFsX64LocalDefs(ir, need)
		blks := xaBeX64LeafSplit(b1, flbl, nil, nil)
		bmap := xaBeX64LeafBlkMap(blks, map[any]any{})
		nmap := xaBeX64LeafNextMap(blks, map[any]any{})
		ar := func() any {
			if (b1 == nil) {
				return alCons(nil, "empty body")
			} else {
				return xaObjFsX64CfgAudit(
					[]any{[]any{flbl, alSym("pre"), map[any]any{}, nil}},
					bmap,
					nmap,
					codeOk,
					need,
					map[any]any{},
				)
			}
		}()
		if alTruthy(alHead(ar)) {
			return alCons(true, xaObjFsKeepSeenBlks(blks, alTail(ar), nil, nil))
		} else {
			return ar
		}
	}
}

// local
func xaObjFsX64ExtRefs(insts any, defM any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		c := xaObjFsX64CtlTarget(ins)
		d := xaObjFsX64DataTarget(ins)
		lbl := func() any { if stringp(c) { return c }; return d }()
		return xaObjFsX64ExtRefs(
			alTail(insts),
			defM,
			func() any { if (stringp(lbl) && (alGet(defM, lbl) == nil)) { return alCons(lbl, acc) }; return acc }(),
		)
	}
}

// Drop trailing `(141 0)` (`movzbl %al, %eax`) before `(21)` (`ret`) in a straight-line body when `%rax` is already 0 on entry
// and untouched before `(140 cc 0)` (proven by `nn-fast-p` + `nnz-p` where every edge to `l-tag` has `%rax == 0`).
// local
func xaObjFsX64DropRax0Zext(xs any, acc any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 140) &&
		(nth(2, alHead(xs)) == 0) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{141, 0}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(alHead(alTail(alTail(xs))), []any{21}) &&
		(alTail(alTail(alTail(xs))) == nil)) {
		return reverse(alCons([]any{21}, alCons(alHead(xs), acc)))
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 21))
	}()) {
		return nil
	} else {
		m := xaBeX64CcwInsGprMask(alHead(xs))
		if ((m >= 0) && ((m & 1) == 0)) {
			return xaObjFsX64DropRax0Zext(alTail(xs), alCons(alHead(xs), acc))
		} else {
			return nil
		}
	}
}

// Reuse entry-proven `%r11 == 0` in straight-line freestanding leaf body: replace `(163 u u)` + `(76 cc d u)` with `(76 cc d 11)`
// when `r11` is otherwise unused and `u` is only read by `(76 cc d u)`. Returns rewritten body or original `body`.
// local
func xaObjFsX64R11OkP(xs any, u any) any {
	if (xs == nil) {
		return true
	} else if alEqual(alHead(xs), []any{21}) {
		return (alTail(xs) == nil)
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 21))
	}()) {
		return nil
	} else if ((alHead(alHead(xs)) == 76) &&
		(nth(3, alHead(xs)) == u) &&
		(!(nth(2, alHead(xs)) == u)) &&
		(!(nth(2, alHead(xs)) == 11))) {
		return xaObjFsX64R11OkP(alTail(xs), u)
	} else {
		m := xaBeX64CcwInsGprMask(alHead(xs))
		if ((m >= 0) && ((m & alWrap(alShl(1, 11))) == 0) && ((m & alWrap(alShl(1, u))) == 0)) {
			return xaObjFsX64R11OkP(alTail(xs), u)
		} else {
			return nil
		}
	}
}

// local
func xaObjFsX64R11Rw(xs any, u any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		return xaObjFsX64R11Rw(
			alTail(xs),
			u,
			alCons(func() any { if ((alHead(ins) == 76) && (nth(3, ins) == u)) { return []any{76, nth(1, ins), nth(2, ins), 11} }; return ins }(), acc),
		)
	}
}

// local
func xaObjFsX64ReuseR11Zero(xs any, pre any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 163) &&
		(nth(1, alHead(xs)) == nth(2, alHead(xs))) &&
		(!(nth(1, alHead(xs)) == 0)) &&
		(!(nth(1, alHead(xs)) == 11)) &&
		alTruthy(xaObjFsX64R11OkP(alTail(xs), nth(1, alHead(xs))))) {
		return xaRevPrepend(pre, xaObjFsX64R11Rw(alTail(xs), nth(1, alHead(xs)), nil))
	} else if ((alHead(alHead(xs)) == 4) && (!(nth(1, alHead(xs)) == 11))) {
		return xaObjFsX64ReuseR11Zero(alTail(xs), alCons(alHead(xs), pre))
	} else {
		return nil
	}
}

// Emit one x86-64 freestanding export trampoline: single-load fast path + linearizable single-word atomic CAS slow path.
// local
func xaObjFsX64Tramp(d any, flbl any, idx any, fnLblMap any, td any, need any) any {
	cSym := xaFfiExpCSym(d)
	params := xaFfiExpParams(d)
	retTy := alStr(xaFfiExpRet(d))
	onErr := xaFfiExpOnError(d)
	untagR := xaBeX64LeafUntagCloneTryEx(d, flbl, idx, td)
	untag0 := func() any { if (untagR == nil) { return nil }; return alHead(untagR) }()
	nnzP := alAnd((!(untagR == nil)), func() any { return alTail(untagR) })
	clone0 := func() any { if (untag0 == nil) { return xaBeX64LeafCloneTry(d, flbl, idx, td) }; return untag0 }()
	untagP := (!(untag0 == nil))
	clRes := func() any {
		if (!(clone0 == nil)) {
			return alCons(clone0, need)
		} else if (!(alTruthy(xaObjFsCallSigOkP(params, retTy)))) {
			return nil
		} else {
			reqFx := (alEqual(retTy, "i64") || alEqual(retTy, "int"))
			cl := xaObjFsAirClosure([]any{alCons(flbl, reqFx)}, idx, fnLblMap, map[any]any{})
			if (cl == nil) {
				return nil
			} else {
				return alCons(xaAppendFast(
					[]any{[]any{18, 5}, []any{9, flbl}, []any{19, 5}},
					xaAppendFast(xaBeX64LeafRetConv(retTy), []any{[]any{21}}),
				), xaObjFsMergeKeys(mapKeys(cl), need))
			}
		}
	}()
	if (clRes == nil) {
		panic(alCat("--freestanding requires zero-GC pure-scalar exports (failed on ", cSym, ")"))
	} else {
		body0 := alHead(clRes)
		need1 := alTail(clRes)
		has64 := xaObjFsX64HasChk64P(params)
		nnFastP := alAnd(
			untagP,
			func() any {
				return alAnd(has64, func() any { return (xaListLen(params) <= 5) })
			},
		)
		body1 := func() any {
			if (alTruthy(nnFastP) && alTruthy(nnzP) && pairp(body0) && (alHead(alHead(body0)) == 0)) {
				dz := xaObjFsX64DropRax0Zext(alTail(body0), nil)
				if (dz == nil) {
					return body0
				} else {
					return alCons(alHead(body0), dz)
				}
			} else {
				return body0
			}
		}()
		body := func() any {
			if (alTruthy(nnFastP) && pairp(body1) && (alHead(alHead(body1)) == 0)) {
				rz := xaObjFsX64ReuseR11Zero(alTail(body1), nil)
				if (rz == nil) {
					return body1
				} else {
					return alCons(alHead(body1), rz)
				}
			} else {
				return body1
			}
		}()
		lSlow := alCat(".Lfs_slow_", cSym)
		lOvf := alCat(".Lfs_ovf_", cSym)
		lTag := alCat(".Lfs_tag_", cSym)
		lOk := func() any { if alTruthy(nnzP) { return alCat(".Lfs_ok_", cSym) }; return lTag }()
		lUninit := alCat(".Lfs_uninit_", cSym)
		lSh := alCat(".Lfs_sh_", cSym)
		lRetu := alCat(".Lfs_retu_", cSym)
		g0a := alCons([]any{16, 11, "rt_lib_fs_guard"}, alCons([]any{0, cSym}, []any{[]any{51}}))
		g0 := func() any { if alTruthy(has64) { return g0a }; return alCons([]any{10, 11, 0}, g0a) }()
		g1 := alCons([]any{5, "ne", lSlow}, func() any { if alTruthy(nnFastP) { return xaBeX64LeafChkNnArgs(params, g0) }; return xaBeX64LeafChkArgsTd(params, nil, g0) }())
		g2 := func() any { if alTruthy(untagP) { return alCons([]any{0, lTag}, g1) }; return xaBeX64LeafTagArgsTd(params, 0, 0, 0, nil, alCons([]any{0, lTag}, g1)) }()
		s0 := alCons([]any{27, 11, 11}, []any{[]any{0, lSlow}})
		s1 := func() any { if alTruthy(has64) { return alCons([]any{5, "ne", lOvf}, xaBeX64LeafChkArgsTd(params, nil, s0)) }; return s0 }()
		s1b := func() any {
			if alTruthy(nnFastP) {
				__th_1 := s1
				__th_2 := alCons([]any{16, 0, "rt_lib_fs_guard"}, __th_1)
				__th_3 := alCons([]any{10, 0, 0}, __th_2)
				return alCons([]any{5, "e", lOk}, __th_3)
			} else {
				return s1
			}
		}()
		s1c := func() any {
			__th_1 := s1b
			__th_2 := alCons([]any{15, 10, "rt_lib_fs_guard"}, __th_1)
			__th_3 := alCons([]any{4, 0, 2}, __th_2)
			__th_4 := alCons([]any{27, 11, 11}, __th_3)
			__th_5 := alCons([]any{74, 10, 0, 11}, __th_4)
			__th_6 := alCons([]any{5, "e", lOk}, __th_5)
			__th_7 := alCons([]any{10, 0, 0}, __th_6)
			__th_8 := alCons([]any{5, "e", lOk}, __th_7)
			return alCons([]any{7, lUninit}, __th_8)
		}()
		s1d := func() any {
			if alTruthy(nnzP) {
				__th_1 := s1c
				__th_2 := alCons([]any{0, lOk}, __th_1)
				__th_3 := xaBeX64LeafNnTestRax(params, 0, nil, __th_2)
				__th_4 := alCons([]any{5, "e", lTag}, __th_3)
				__th_5 := alCons([]any{27, 0, 0}, __th_4)
				return alCons([]any{21}, __th_5)
			} else {
				return s1c
			}
		}()
		s2 := func() any {
			__th_1 := s1d
			__th_2 := alCons([]any{0, lOvf}, __th_1)
			__th_3 := alCons([]any{15, 10, "rt_lib_fs_guard"}, __th_2)
			__th_4 := alCons([]any{27, 0, 0}, __th_3)
			__th_5 := alCons([]any{4, 11, 2}, __th_4)
			__th_6 := alCons([]any{74, 10, 0, 11}, __th_5)
			__th_7 := alCons([]any{5, "e", lRetu}, __th_6)
			__th_8 := alCons([]any{10, 0, 2}, __th_7)
			__th_9 := alCons([]any{5, "e", lRetu}, __th_8)
			__th_10 := alCons([]any{0, lUninit}, __th_9)
			__th_11 := alCons([]any{10, 0, 1}, __th_10)
			__th_12 := alCons([]any{5, "ne", lSh}, __th_11)
			__th_13 := alCons([]any{4, 11, 4}, __th_12)
			__th_14 := alCons([]any{74, 10, 0, 11}, __th_13)
			__th_15 := alCons([]any{5, "ne", lSlow}, __th_14)
			__th_16 := alCons([]any{7, lRetu}, __th_15)
			__th_17 := alCons([]any{0, lSh}, __th_16)
			__th_18 := alCons([]any{10, 0, 3}, __th_17)
			__th_19 := alCons([]any{5, "e", alCat(lSh, "_w")}, __th_18)
			__th_20 := alCons([]any{10, 0, 5}, __th_19)
			__th_21 := alCons([]any{5, "ne", lRetu}, __th_20)
			__th_22 := alCons([]any{0, alCat(lSh, "_w")}, __th_21)
			__th_23 := alCons([]any{4, 11, 6}, __th_22)
			__th_24 := alCons([]any{74, 10, 0, 11}, __th_23)
			__th_25 := alCons([]any{5, "ne", lSlow}, __th_24)
			__th_26 := alCons([]any{0, lRetu}, __th_25)
			return xaObjFsX64RetErr(retTy, onErr, __th_26)
		}()
		return alCons(xaRevPrepend(g2, xaAppendFast(body, reverse(s2))), need1)
	}
}

// local
func xaObjFsX64EmitHelpers(uIrs any, need any, acc any) any {
	if (uIrs == nil) {
		return xaObjFlattenIrsRev(reverse(acc), nil)
	} else {
		ir := alHead(uIrs)
		lbl := func() any { if (pairp(ir) && pairp(alHead(ir)) && alEqual(alHead(alHead(ir)), 0)) { return nth(1, alHead(ir)) }; return nil }()
		if (stringp(lbl) && alHas(need, lbl)) {
			st := xaObjFsX64StripFn(ir, need)
			if (alHead(st) == nil) {
				panic(alCat("--freestanding rejected non-freestanding x86-64 helper ", alCat(lbl, alCat(": ", alTail(st)))))
			} else {
				return xaObjFsX64EmitHelpers(alTail(uIrs), need, alCons(alTail(st), acc))
			}
		} else {
			return xaObjFsX64EmitHelpers(alTail(uIrs), need, acc)
		}
	}
}

// local
func xaObjFsX64TrampsLoop(exps any, fnLblMap any, idx any, td any, need any, acc any) any {
	if (exps == nil) {
		return alCons(xaObjFlattenIrsRev(reverse(acc), nil), need)
	} else {
		d := alHead(exps)
		flbl := xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap)
		r := xaObjFsX64Tramp(d, flbl, idx, fnLblMap, td, need)
		return xaObjFsX64TrampsLoop(alTail(exps), fnLblMap, idx, td, alTail(r), alCons(alHead(r), acc))
	}
}

// Emit a freestanding zero-GC, zero-libc, `0`-undefined-symbol x86-64-linux ELF64 `.o` object.
// !caps: (!fs-ro !try)
func xaObjEmitX64Freestanding(lmod1 any, cmod0 any, topFn any, exps any, exts any, cbs any, libPfx any, tgtDesc any, fnLblMap any, uIrs any) any {
	_v := xaObjFsValidate(lmod1, cmod0, topFn, exps, exts, cbs)
	idx := xaBeX64LeafIndex(xaAirModFuncs(lmod1), uIrs, map[any]any{})
	lifeIr := xaObjFsX64Lifecycle(libPfx)
	tr := xaObjFsX64TrampsLoop(exps, fnLblMap, idx, tgtDesc, map[any]any{}, nil)
	helpIr := xaObjFsX64EmitHelpers(uIrs, alTail(tr), nil)
	ncode := xaNormInsts(xaAppendFast(lifeIr, xaAppendFast(alHead(tr), helpIr)))
	ndata := xaNormInsts(xaObjFsDataX64())
	defM := func() any {
		__th_1 := map[any]any{}
		__th_2 := xaObjX64CollectDefs(ncode, __th_1)
		return xaObjX64CollectDefs(ndata, __th_2)
	}()
	extSyms := xaObjFsX64ExtRefs(ncode, defM, nil)
	_z := func() any { if (extSyms == nil) { return true }; return func() any { panic(alCat("--freestanding internal error: unresolved external symbols: ", alStr(extSyms))) }() }()
	gdefs := xaAppendFast(xaObjLifeNamesOpt(libPfx, nil), xaObjExportCSyms(exps, nil))
	bopts := []any{
		alCons(alSym("lib-p"), true),
		alCons(alSym("lib-pfx"), func() any { if stringp(libPfx) { return libPfx }; return "" }()),
		alCons(alSym("rt-bss-labels"), nil),
		alCons(alSym("tc-r15"), nil),
		alCons(alSym("win64"), nil),
		alCons(alSym("target"), tgtDesc),
	}
	bundle := xaEmitX64ObjBundleOpts(ncode, ndata, 0, gdefs, nil, bopts)
	return xaObjEmitElfWithDbg(bundle, cmod0, tgtDesc)
}

// Emit AArch64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
// local
func xaObjFsA64RetErr(retTy any, onErr any, acc any) any {
	v := func() any { if numberp(onErr) { return onErr }; return 0 }()
	if alEqual(retTy, "void") {
		return alCons([]any{alSym("ret")}, acc)
	} else if (alEqual(retTy, "f64") || alEqual(retTy, "f32")) {
		return alCons([]any{alSym("ret")}, alCons([]any{alSym("fmov-dx"), 0, 0}, alCons([]any{alSym("movz"), 0, 0, 0}, acc)))
	} else {
		return alCons([]any{alSym("ret")}, xaBeA64EmitImm64Onto(0, v, acc))
	}
}

// Emit the 5 AArch64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
// local
func xaObjFsA64Lifecycle(libPfx any) any {
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	return []any{
		[]any{alSym("lbl"), alCat(pfx, "alien_abi_version")},
		[]any{alSym("movz"), 0, 1, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), alCat(pfx, "alien_lib_thread_detach")},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), alCat(pfx, "alien_last_error")},
		[]any{alSym("adr-lbl"), 9, "rt_lib_fs_guard"},
		[]any{alSym("ldar-x"), 10, 9},
		[]any{alSym("cmp-i"), 10, 2},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_le_ovf"},
		[]any{alSym("cmp-i"), 10, 5},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_le_shut"},
		[]any{alSym("cmp-i"), 10, 4},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_le_un"},
		[]any{alSym("cmp-i"), 10, 6},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_le_un"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".Lfs_a64_le_ovf"},
		[]any{alSym("adr-lbl"), 0, "rt_fs_msg_ovf"},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".Lfs_a64_le_shut"},
		[]any{alSym("adr-lbl"), 0, "rt_fs_msg_shut"},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".Lfs_a64_le_un"},
		[]any{alSym("adr-lbl"), 0, "rt_fs_msg_uninit"},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), alCat(pfx, "alien_lib_shutdown")},
		[]any{alSym("adr-lbl"), 9, "rt_lib_fs_guard"},
		[]any{alSym("movz"), 10, 3, 0},
		[]any{alSym("stlr-x"), 10, 9},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), alCat(pfx, "alien_lib_init")},
		[]any{alSym("adr-lbl"), 9, "rt_lib_fs_guard"},
		[]any{alSym("lbl"), ".Lfs_a64_init_lp"},
		[]any{alSym("ldaxr-x"), 10, 9},
		[]any{alSym("cmp-i"), 10, 1},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_init_go"},
		[]any{alSym("cmp-i"), 10, 4},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_init_go"},
		[]any{alSym("cbz"), 10, ".Lfs_a64_init_ok"},
		[]any{alSym("cmp-i"), 10, 2},
		[]any{alSym("bcond"), "eq", ".Lfs_a64_init_ok"},
		[]any{alSym("movz"), 11, 5, 0},
		[]any{alSym("stlxr-x"), 12, 11, 9},
		[]any{alSym("cbnz"), 12, ".Lfs_a64_init_lp"},
		[]any{alSym("movn"), 0, 0, 0},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), ".Lfs_a64_init_go"},
		[]any{alSym("movz"), 11, 0, 0},
		[]any{alSym("stlxr-x"), 12, 11, 9},
		[]any{alSym("cbnz"), 12, ".Lfs_a64_init_lp"},
		[]any{alSym("lbl"), ".Lfs_a64_init_ok"},
		[]any{alSym("movz"), 0, 0, 0},
		[]any{alSym("ret")},
	}
}

// Positive AArch64 helper MIR audit: opcode allowlist + no `x28` + split code/data target + path/slot-sound frame proof.
// local
func xaObjFsA64InstOkP(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("bl"), alSym("bcond"), alSym("bcond-far"), alSym("ret"), alSym("nop"), alSym("align8"), alSym("align16"), alSym("align32"):
		return true
	case alSym("movz"), alSym("movk"), alSym("movn"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("tst-bm"), alSym("tst-bm0"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("cset"), alSym("ccmp-i"), alSym("adr-lbl"), alSym("adr-ldr-x"), alSym("adrp-ldr-lbl"):
		return (!(alEqual(nth(1, ins), 28)))
	case alSym("mov-rr"), alSym("mov-sp"), alSym("add-sp"), alSym("sub-sp"), alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("tst-r"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("ror-i32"), alSym("ubfm"), alSym("sbfm"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"), alSym("ldr-x"), alSym("str-x"), alSym("ldur-x"), alSym("stur-x"), alSym("ldr-w"), alSym("str-w"), alSym("ldur-w"), alSym("stur-w"), alSym("ldr-b"), alSym("str-b"), alSym("ldur-b"), alSym("stur-b"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"):
		return ((!(alEqual(nth(1, ins), 28))) && (!(alEqual(nth(2, ins), 28))))
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("orn-r"), alSym("eor-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-off"), alSym("ldp-off"):
		return ((!(alEqual(nth(1, ins), 28))) &&
			(!(alEqual(nth(2, ins), 28))) &&
			(!(alEqual(nth(3, ins), 28))))
	case alSym("madd"), alSym("msub"):
		return ((!(alEqual(nth(1, ins), 28))) &&
			(!(alEqual(nth(2, ins), 28))) &&
			(!(alEqual(nth(3, ins), 28))) &&
			(!(alEqual(nth(4, ins), 28))))
	case alSym("otherwise"):
		return nil
	default:
		return nil
	}
}

// local
func xaObjFsA64LocalDefs(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaObjFsA64LocalDefs(
			alTail(xs),
			func() any { if (pairp(ins) && alEq(alHead(ins), alSym("lbl"))) { return alPut(m, nth(1, ins), true) }; return m }(),
		)
	}
}

// local
func xaObjFsA64CtlTarget(ins any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case alSym("b"), alSym("bl"):
			return nth(1, ins)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"):
			return nth(2, ins)
		case alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"):
			return nth(3, ins)
		case alSym("otherwise"):
			return nil
		default:
			return nil
		}
	}
}

// local
func xaObjFsA64DataTarget(ins any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case alSym("adr-lbl"), alSym("adr-ldr-x"), alSym("adrp-ldr-lbl"):
			return nth(2, ins)
		case alSym("otherwise"):
			return nil
		default:
			return nil
		}
	}
}

// local
func xaObjFsA64CsaveP(r any) any {
	return (numberp(r) && (((r >= 19) && (r <= 27)) || (r == 29) || (r == 30)))
}

// local
func xaObjFsA64WrReg(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("movk"), alSym("movn"), alSym("cset"), alSym("adr-lbl"), alSym("adr-ldr-x"), alSym("adrp-ldr-lbl"), alSym("mov-rr"), alSym("mov-sp"), alSym("add-sp"), alSym("sub-sp"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("ror-i32"), alSym("ubfm"), alSym("sbfm"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"), alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("orn-r"), alSym("eor-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("madd"), alSym("msub"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldar-x"):
		return nth(1, ins)
	case alSym("otherwise"):
		return -1
	default:
		return nil
	}
}

// Split AArch64 helper body into layout-ordered blocks `(lbl . insts)`.
// local
func xaObjFsA64SplitBlks(xs any, cur any, insts any, acc any) any {
	if (xs == nil) {
		return reverse(alCons(alCons(cur, reverse(insts)), acc))
	} else if (pairp(alHead(xs)) && alEq(alHead(alHead(xs)), alSym("lbl"))) {
		return xaObjFsA64SplitBlks(
			alTail(xs),
			nth(1, alHead(xs)),
			nil,
			alCons(alCons(cur, reverse(insts)), acc),
		)
	} else {
		return xaObjFsA64SplitBlks(alTail(xs), cur, alCons(alHead(xs), insts), acc)
	}
}

// Parse contiguous AArch64 canonical prologue starting at `(stp-pre 29 30 31 -2) (mov-rr 29 31)` with NO interior labels.
// Requires every prologue store strictly below saved `x29`/`x30` (`off <= -8`, `stp-off <= -16`) and disjoint from prior slots.
// local
func xaObjFsA64ParseProlSaves(xs any, slotM any, sOffs any) any {
	if (xs == nil) {
		return []any{slotM, sOffs, nil}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if ((alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12")) || alEq(op, alSym("sub-ext"))) &&
			alEqual(nth(1, ins), 31) &&
			alEqual(nth(2, ins), 31)) {
			return xaObjFsA64ParseProlSaves(alTail(xs), slotM, sOffs)
		} else if (alEq(op, alSym("stp-off")) &&
			alEqual(nth(3, ins), 29) &&
			numberp(nth(4, ins)) &&
			alTruthy(func() any {
				b0 := alWrap((nth(4, ins) * 8))
				return ((b0 <= -16) &&
					(!(alTruthy(xaObjFsOffHitsSlotP(b0, sOffs)))) &&
					(!(alTruthy(xaObjFsOffHitsSlotP(alWrap((b0 + 8)), sOffs)))))
			}())) {
			r1 := nth(1, ins)
			r2 := nth(2, ins)
			b0 := alWrap((nth(4, ins) * 8))
			b1 := alWrap((b0 + 8))
			m1 := func() any { if ((r1 >= 19) && (r1 <= 27)) { return alPut(slotM, r1, b0) }; return slotM }()
			m2 := func() any { if ((r2 >= 19) && (r2 <= 27)) { return alPut(m1, r2, b1) }; return m1 }()
			return xaObjFsA64ParseProlSaves(alTail(xs), m2, alCons(b1, alCons(b0, sOffs)))
		} else if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
			alEqual(nth(2, ins), 29) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) <= -8) &&
			(!(alTruthy(xaObjFsOffHitsSlotP(nth(3, ins), sOffs))))) {
			r1 := nth(1, ins)
			off := nth(3, ins)
			return xaObjFsA64ParseProlSaves(
				alTail(xs),
				func() any { if ((r1 >= 19) && (r1 <= 27)) { return alPut(slotM, r1, off) }; return slotM }(),
				alCons(off, sOffs),
			)
		} else if (alEq(op, alSym("movz")) || alEq(op, alSym("movk")) || alEq(op, alSym("nop"))) {
			if alEqual(nth(1, ins), 16) {
				return xaObjFsA64ParseProlSaves(alTail(xs), slotM, sOffs)
			} else {
				return []any{slotM, sOffs, xs}
			}
		} else {
			return []any{slotM, sOffs, xs}
		}
	}
}

// local
func xaObjFsA64ParseProl(fr any) any {
	if (pairp(fr) &&
		pairp(alTail(fr)) &&
		alEqual(alHead(fr), []any{alSym("stp-pre"), 29, 30, 31, -2}) &&
		alEqual(nth(1, fr), []any{alSym("mov-rr"), 29, 31})) {
		return xaObjFsA64ParseProlSaves(alTail(alTail(fr)), map[any]any{}, nil)
	} else {
		return nil
	}
}

// Walk backwards from epilogue teardown; first-seen (last-before-ret) restore per reg is its final architectural value.
// local
func xaObjFsA64CollectRestores(revPrev any, m any) any {
	if (revPrev == nil) {
		return m
	} else {
		ins := alHead(revPrev)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if (alEq(op, alSym("ldp-off")) && alEqual(nth(3, ins), 29)) {
			r1 := nth(1, ins)
			r2 := nth(2, ins)
			b0 := alWrap((nth(4, ins) * 8))
			m1 := func() any { if ((r1 >= 19) && (r1 <= 27) && (!(alHas(m, r1)))) { return alPut(m, r1, b0) }; return m }()
			m2 := func() any { if ((r2 >= 19) && (r2 <= 27) && (!(alHas(m1, r2)))) { return alPut(m1, r2, alWrap((b0 + 8))) }; return m1 }()
			return xaObjFsA64CollectRestores(alTail(revPrev), m2)
		} else if ((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) &&
			alEqual(nth(2, ins), 29) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 27)) {
			r := nth(1, ins)
			return xaObjFsA64CollectRestores(
				alTail(revPrev),
				func() any { if alHas(m, r) { return m }; return alPut(m, r, nth(3, ins)) }(),
			)
		} else {
			return m
		}
	}
}

// 2-state CFG frame proof for AArch64 helpers (`'pre` vs `'framed`, `bl` restricted to `need`, immutable saved slots, reachable-only emit).
// local
func xaObjFsA64BlkStep(xs any, st any, slotM any, sOffs any, codeOk any, need any, prev any, succs any) any {
	if (xs == nil) {
		return []any{true, st, slotM, sOffs, succs}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if (alEq(st, alSym("pre")) && alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2})) {
			pr := xaObjFsA64ParseProl(xs)
			if (pr == nil) {
				return []any{nil, nil, nil, nil, nil}
			} else {
				return xaObjFsA64BlkStep(nth(2, pr), alSym("framed"), nth(0, pr), nth(1, pr), codeOk, need, nil, succs)
			}
		} else {
			ctl := xaObjFsA64CtlTarget(ins)
			dat := xaObjFsA64DataTarget(ins)
			wr1 := func() any { if alEq(op, alSym("ldp-off")) { return nth(1, ins) }; return xaObjFsA64WrReg(ins) }()
			wr2 := func() any { if alEq(op, alSym("ldp-off")) { return nth(2, ins) }; return -1 }()
			isB := alEq(op, alSym("b"))
			isBl := alEq(op, alSym("bl"))
			isTail := alAnd(isB, func() any { return (stringp(ctl) && alHas(need, ctl)) })
			isExit := alOr(alEq(op, alSym("ret")), func() any { return isTail })
			isCond := (alEq(op, alSym("bcond")) ||
				alEq(op, alSym("bcond-far")) ||
				alEq(op, alSym("cbz")) ||
				alEq(op, alSym("cbnz")) ||
				alEq(op, alSym("cbz-far")) ||
				alEq(op, alSym("cbnz-far")) ||
				alEq(op, alSym("tbz")) ||
				alEq(op, alSym("tbnz")) ||
				alEq(op, alSym("tbz-far")) ||
				alEq(op, alSym("tbnz-far")))
			isStp := alEq(op, alSym("stp-off"))
			isStr := (alEq(op, alSym("stur-x")) ||
				alEq(op, alSym("str-x")) ||
				alEq(op, alSym("stur-w")) ||
				alEq(op, alSym("str-w")) ||
				alEq(op, alSym("stur-b")) ||
				alEq(op, alSym("str-b")))
			badStore := alOr(
				alAnd(
					isStp,
					func() any {
						return alOr(
							(!(alEq(st, alSym("framed")))),
							func() any {
								return alOr(
									(!(alEqual(nth(3, ins), 29))),
									func() any {
										return alOr(
											(!(numberp(nth(4, ins)))),
											func() any {
												return alOr(
													(alWrap((nth(4, ins) * 8)) > -16),
													func() any {
														return alOr(
															xaObjFsOffHitsSlotP(alWrap((nth(4, ins) * 8)), sOffs),
															func() any {
																return xaObjFsOffHitsSlotP(alWrap((alWrap((nth(4, ins) * 8)) + 8)), sOffs)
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
				),
				func() any {
					return alAnd(
						isStr,
						func() any {
							return alOr(
								(!(alEq(st, alSym("framed")))),
								func() any {
									return alOr(
										(!(alEqual(nth(2, ins), 29))),
										func() any {
											return alOr(
												(!(numberp(nth(3, ins)))),
												func() any {
													return alOr((nth(3, ins) > -8), func() any { return xaObjFsOffHitsSlotP(nth(3, ins), sOffs) })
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
			isEpilMovSp := (alEq(st, alSym("framed")) &&
				alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
				pairp(alTail(xs)) &&
				alEqual(alHead(alTail(xs)), []any{alSym("ldp-post"), 29, 30, 31, 2}))
			isEpilLdp := alAnd(
				alEq(st, alSym("framed")),
				func() any {
					return alAnd(
						alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}),
						func() any {
							return alAnd(
								pairp(alTail(xs)),
								func() any {
									return func() any {
										nx := alHead(alTail(xs))
										nop := func() any { if pairp(nx) { return alHead(nx) }; return nil }()
										return (alEq(nop, alSym("ret")) ||
											(alEq(nop, alSym("b")) && stringp(nth(1, nx)) && alHas(need, nth(1, nx))))
									}()
								},
							)
						},
					)
				},
			)
			epilOk := func() any {
				if ((!(alEq(st, alSym("framed")))) || (!alTruthy(isExit))) {
					return true
				} else {
					return alAnd(
						pairp(prev),
						func() any {
							return alAnd(
								pairp(alTail(prev)),
								func() any {
									return alAnd(
										alEqual(alHead(prev), []any{alSym("ldp-post"), 29, 30, 31, 2}),
										func() any {
											return alAnd(
												alEqual(nth(1, prev), []any{alSym("mov-rr"), 31, 29}),
												func() any {
													return xaObjFsSlotsMatchP(
														mapKeys(slotM),
														slotM,
														xaObjFsA64CollectRestores(alTail(alTail(prev)), map[any]any{}),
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
			}()
			wrOk := func() any {
				if alEq(st, alSym("pre")) {
					return ((!(alEqual(wr1, 31))) &&
						(!(alEqual(wr2, 31))) &&
						(!alTruthy(xaObjFsA64CsaveP(wr1))) &&
						(!alTruthy(xaObjFsA64CsaveP(wr2))))
				} else {
					return alAnd(
						alOr((!(alEqual(wr1, 31))), func() any { return isEpilMovSp }),
						func() any {
							return ((!(alEqual(wr2, 31))) &&
								(!(alEqual(wr1, 29))) &&
								(!(alEqual(wr1, 30))) &&
								(!(alEqual(wr2, 29))) &&
								(!(alEqual(wr2, 30))) &&
								((!alTruthy(xaObjFsA64CsaveP(wr1))) || alHas(slotM, wr1)) &&
								((!alTruthy(xaObjFsA64CsaveP(wr2))) || alHas(slotM, wr2)))
						},
					)
				}
			}()
			ok := alAnd(
				xaObjFsA64InstOkP(ins),
				func() any {
					return alAnd(
						((!alTruthy(isBl)) || (stringp(ctl) && alHas(need, ctl))),
						func() any {
							return alAnd(
								alOr(isBl, func() any { return ((ctl == nil) || (!stringp(ctl)) || alHas(codeOk, ctl)) }),
								func() any {
									return alAnd(
										((dat == nil) || (alEq(op, alSym("adr-ldr-x")) && alEqual(dat, "rt_val_t"))),
										func() any {
											return alAnd(
												(alEq(st, alSym("framed")) ||
													((!alTruthy(isBl)) && (!(alEq(op, alSym("stp-pre")))) && (!(alEq(op, alSym("ldp-post")))))),
												func() any {
													return alAnd(
														alOr(
															alEq(st, alSym("pre")),
															func() any {
																return alAnd(
																	(!(alEq(op, alSym("stp-pre")))),
																	func() any {
																		return alOr((!(alEq(op, alSym("ldp-post")))), func() any { return isEpilLdp })
																	},
																)
															},
														),
														func() any {
															return alAnd((!alTruthy(badStore)), func() any { return alAnd(wrOk, func() any { return epilOk }) })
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
			if (!alTruthy(ok)) {
				return []any{nil, nil, nil, nil, nil}
			} else if alTruthy(isExit) {
				return []any{true, st, slotM, sOffs, succs}
			} else if (alTruthy(isB) && (!(ctl == nil))) {
				return []any{true, st, slotM, sOffs, alCons([]any{ctl, st, slotM, sOffs}, succs)}
			} else if (alTruthy(isCond) && (!(ctl == nil))) {
				return xaObjFsA64BlkStep(
					alTail(xs),
					st,
					slotM,
					sOffs,
					codeOk,
					need,
					alCons(ins, prev),
					alCons([]any{ctl, st, slotM, sOffs}, succs),
				)
			} else {
				return xaObjFsA64BlkStep(alTail(xs), st, slotM, sOffs, codeOk, need, alCons(ins, prev), succs)
			}
		}
	}
}

// local
func xaObjFsA64CfgAudit(wl any, bmap any, nmap any, codeOk any, need any, seen any) any {
	if (wl == nil) {
		return seen
	} else {
		it := alHead(wl)
		lbl := nth(0, it)
		st := nth(1, it)
		sm := nth(2, it)
		so := nth(3, it)
		prev := alGet(seen, lbl)
		if (!(prev == nil)) {
			if (alEq(nth(0, prev), st) && alEqual(nth(1, prev), sm) && alEqual(nth(2, prev), so)) {
				return xaObjFsA64CfgAudit(alTail(wl), bmap, nmap, codeOk, need, seen)
			} else {
				return nil
			}
		} else if (!(alHas(bmap, lbl))) {
			return nil
		} else {
			ins := alGet(bmap, lbl)
			r := xaObjFsA64BlkStep(ins, st, sm, so, codeOk, need, nil, nil)
			if (alHead(r) == nil) {
				return nil
			} else {
				ftP := func() any {
					rv := reverse(ins)
					return alOr(
						(rv == nil),
						func() any {
							return func() any {
								op := func() any { if pairp(alHead(rv)) { return alHead(alHead(rv)) }; return nil }()
								return ((!(alEq(op, alSym("ret")))) && (!(alEq(op, alSym("b")))))
							}()
						},
					)
				}()
				nxt := func() any { if alTruthy(ftP) { return alGet(nmap, lbl) }; return nil }()
				wl1 := func() any { if (nxt == nil) { return alTail(wl) }; return alCons([]any{nxt, nth(1, r), nth(2, r), nth(3, r)}, alTail(wl)) }()
				return xaObjFsA64CfgAudit(
					xaAppendFast(nth(4, r), wl1),
					bmap,
					nmap,
					codeOk,
					need,
					alPut(seen, lbl, []any{st, sm, so}),
				)
			}
		}
	}
}

// local
func xaObjFsA64StripLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(alHead(xs), []any{alSym("ldr-x"), 16, 28, 504}) &&
		alEqual(nth(1, xs), []any{alSym("cmp-sp"), 31, 16}) &&
		alEqual(nth(2, xs), []any{alSym("bcond"), "ls", "rt_sb_stack_err"})) {
		return xaObjFsA64StripLoop(alTail(alTail(alTail(xs))), acc)
	} else if alEqual(alHead(xs), []any{alSym("str-x"), 31, 28, 224}) {
		return xaObjFsA64StripLoop(alTail(xs), acc)
	} else {
		return xaObjFsA64StripLoop(alTail(xs), alCons(alHead(xs), acc))
	}
}

// local
func xaObjFsA64StripFn(ir any, need any) any {
	if ((ir == nil) || (!pairp(alHead(ir))) || (!(alEq(alHead(alHead(ir)), alSym("lbl"))))) {
		return nil
	} else {
		flbl := nth(1, alHead(ir))
		body := xaObjFsA64StripLoop(alTail(ir), nil)
		codeOk := xaObjFsA64LocalDefs(ir, need)
		blks := xaObjFsA64SplitBlks(body, flbl, nil, nil)
		bmap := xaBeX64LeafBlkMap(blks, map[any]any{})
		nmap := xaBeX64LeafNextMap(blks, map[any]any{})
		seen := func() any {
			if (body == nil) {
				return nil
			} else {
				return xaObjFsA64CfgAudit(
					[]any{[]any{flbl, alSym("pre"), map[any]any{}, nil}},
					bmap,
					nmap,
					codeOk,
					need,
					map[any]any{},
				)
			}
		}()
		if (seen == nil) {
			return nil
		} else {
			return xaObjFsKeepSeenBlks(blks, seen, true, nil)
		}
	}
}

// Emit one AArch64 freestanding export trampoline: single acquire load fast path + linearizable single-word LL/SC CAS slow path.
// local
func xaObjFsA64Tramp(d any, flbl any, idx any, fnLblMap any, need any) any {
	cSym := xaFfiExpCSym(d)
	params := xaFfiExpParams(d)
	retTy := alStr(xaFfiExpRet(d))
	onErr := xaFfiExpOnError(d)
	untag0 := xaBeA64LeafUntagCloneTry(d, flbl, idx)
	clone0 := func() any { if (untag0 == nil) { return xaBeA64LeafCloneTry(d, flbl, idx) }; return untag0 }()
	untagP := (!(untag0 == nil))
	clRes := func() any {
		if (!(clone0 == nil)) {
			return alCons(clone0, need)
		} else if (!(alTruthy(xaObjFsCallSigOkP(params, retTy)))) {
			return nil
		} else {
			reqFx := (alEqual(retTy, "i64") || alEqual(retTy, "int"))
			cl := xaObjFsAirClosure([]any{alCons(flbl, reqFx)}, idx, fnLblMap, map[any]any{})
			rc := func() any {
				if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
					return []any{[]any{alSym("sbfm"), 0, 0, 3, 63}, []any{alSym("ret")}}
				} else if alEqual(retTy, "bool") {
					return []any{[]any{alSym("cmp-i"), 0, 7}, []any{alSym("cset"), 0, "ne"}, []any{alSym("ret")}}
				} else {
					return []any{[]any{alSym("ret")}}
				}
			}()
			if (cl == nil) {
				return nil
			} else {
				return alCons(xaAppendFast(
					[]any{
						[]any{alSym("stp-pre"), 29, 30, 31, -2},
						[]any{alSym("bl"), flbl},
						[]any{alSym("ldp-post"), 29, 30, 31, 2},
					},
					rc,
				), xaObjFsMergeKeys(mapKeys(cl), need))
			}
		}
	}()
	if (clRes == nil) {
		panic(alCat("--freestanding requires zero-GC pure-scalar exports (failed on ", cSym, ")"))
	} else {
		body := alHead(clRes)
		need1 := alTail(clRes)
		lSlow := alCat(".Lfs_a64_slow_", cSym)
		lCas := alCat(".Lfs_a64_cas_", cSym)
		lTag := alCat(".Lfs_a64_tag_", cSym)
		lOvf := alCat(".Lfs_a64_ovf_", cSym)
		lOcas := alCat(".Lfs_a64_ocas_", cSym)
		lUninit := alCat(".Lfs_a64_un_", cSym)
		lSh := alCat(".Lfs_a64_sh_", cSym)
		lShw := alCat(".Lfs_a64_shw_", cSym)
		lRetu := alCat(".Lfs_a64_ru_", cSym)
		g0 := func() any {
			__th_1 := []any{[]any{alSym("lbl"), cSym}}
			__th_2 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_fs_guard"}, __th_1)
			__th_3 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_2)
			return alCons([]any{alSym("cbnz"), 9, lSlow}, __th_3)
		}()
		g1 := xaBeA64LeafCheckArgs(params, 0, lSlow, g0)
		g2 := func() any { if alTruthy(untagP) { return alCons([]any{alSym("lbl"), lTag}, g1) }; return xaBeA64LeafTagArgs(params, 0, alCons([]any{alSym("lbl"), lTag}, g1)) }()
		s0 := xaBeA64LeafCheckArgs(params, 0, lOvf, []any{[]any{alSym("lbl"), lSlow}})
		s1 := func() any {
			__th_1 := s0
			__th_2 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_fs_guard"}, __th_1)
			__th_3 := alCons([]any{alSym("lbl"), lCas}, __th_2)
			__th_4 := alCons([]any{alSym("ldaxr-x"), 10, 9}, __th_3)
			__th_5 := alCons([]any{alSym("cbz"), 10, lTag}, __th_4)
			__th_6 := alCons([]any{alSym("cmp-i"), 10, 2}, __th_5)
			__th_7 := alCons([]any{alSym("bcond"), "ne", lUninit}, __th_6)
			__th_8 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_7)
			__th_9 := alCons([]any{alSym("stlxr-x"), 12, 11, 9}, __th_8)
			__th_10 := alCons([]any{alSym("cbnz"), 12, lCas}, __th_9)
			__th_11 := alCons([]any{alSym("b"), lTag}, __th_10)
			__th_12 := alCons([]any{alSym("lbl"), lOvf}, __th_11)
			__th_13 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_fs_guard"}, __th_12)
			__th_14 := alCons([]any{alSym("lbl"), lOcas}, __th_13)
			__th_15 := alCons([]any{alSym("ldaxr-x"), 10, 9}, __th_14)
			__th_16 := alCons([]any{alSym("cmp-i"), 10, 2}, __th_15)
			__th_17 := alCons([]any{alSym("bcond"), "eq", lRetu}, __th_16)
			__th_18 := alCons([]any{alSym("cbnz"), 10, lUninit}, __th_17)
			__th_19 := alCons([]any{alSym("movz"), 11, 2, 0}, __th_18)
			__th_20 := alCons([]any{alSym("stlxr-x"), 12, 11, 9}, __th_19)
			__th_21 := alCons([]any{alSym("cbnz"), 12, lOcas}, __th_20)
			__th_22 := alCons([]any{alSym("b"), lRetu}, __th_21)
			__th_23 := alCons([]any{alSym("lbl"), lUninit}, __th_22)
			__th_24 := alCons([]any{alSym("cmp-i"), 10, 1}, __th_23)
			__th_25 := alCons([]any{alSym("bcond"), "ne", lSh}, __th_24)
			__th_26 := alCons([]any{alSym("movz"), 11, 4, 0}, __th_25)
			__th_27 := alCons([]any{alSym("stlxr-x"), 12, 11, 9}, __th_26)
			__th_28 := alCons([]any{alSym("cbnz"), 12, lSlow}, __th_27)
			__th_29 := alCons([]any{alSym("b"), lRetu}, __th_28)
			__th_30 := alCons([]any{alSym("lbl"), lSh}, __th_29)
			__th_31 := alCons([]any{alSym("cmp-i"), 10, 3}, __th_30)
			__th_32 := alCons([]any{alSym("bcond"), "eq", lShw}, __th_31)
			__th_33 := alCons([]any{alSym("cmp-i"), 10, 5}, __th_32)
			__th_34 := alCons([]any{alSym("bcond"), "ne", lRetu}, __th_33)
			__th_35 := alCons([]any{alSym("lbl"), lShw}, __th_34)
			__th_36 := alCons([]any{alSym("movz"), 11, 6, 0}, __th_35)
			__th_37 := alCons([]any{alSym("stlxr-x"), 12, 11, 9}, __th_36)
			__th_38 := alCons([]any{alSym("cbnz"), 12, lSlow}, __th_37)
			__th_39 := alCons([]any{alSym("lbl"), lRetu}, __th_38)
			return xaObjFsA64RetErr(retTy, onErr, __th_39)
		}()
		return alCons(xaRevPrepend(g2, xaAppendFast(body, reverse(s1))), need1)
	}
}

// local
func xaObjFsA64EmitHelpers(uIrs any, need any, acc any) any {
	if (uIrs == nil) {
		return xaObjFlattenIrsRev(reverse(acc), nil)
	} else {
		ir := alHead(uIrs)
		lbl := func() any { if (pairp(ir) && pairp(alHead(ir)) && alEq(alHead(alHead(ir)), alSym("lbl"))) { return nth(1, alHead(ir)) }; return nil }()
		if (stringp(lbl) && alHas(need, lbl)) {
			st := xaObjFsA64StripFn(ir, need)
			if (st == nil) {
				panic(alCat("--freestanding rejected non-freestanding AArch64 helper ", lbl))
			} else {
				return xaObjFsA64EmitHelpers(alTail(uIrs), need, alCons(st, acc))
			}
		} else {
			return xaObjFsA64EmitHelpers(alTail(uIrs), need, acc)
		}
	}
}

// local
func xaObjFsA64TrampsLoop(exps any, fnLblMap any, idx any, need any, acc any) any {
	if (exps == nil) {
		return alCons(xaObjFlattenIrsRev(reverse(acc), nil), need)
	} else {
		d := alHead(exps)
		flbl := xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap)
		r := xaObjFsA64Tramp(d, flbl, idx, fnLblMap, need)
		return xaObjFsA64TrampsLoop(alTail(exps), fnLblMap, idx, alTail(r), alCons(alHead(r), acc))
	}
}

// Collect any control/data label referenced in AArch64 freestanding IR that is missing from `def-m`.
// local
func xaObjFsA64ExtRefs(insts any, defM any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		c := xaObjFsA64CtlTarget(ins)
		d := xaObjFsA64DataTarget(ins)
		lbl := func() any { if stringp(c) { return c }; return d }()
		return xaObjFsA64ExtRefs(
			alTail(insts),
			defM,
			func() any { if (stringp(lbl) && (alGet(defM, lbl) == nil)) { return alCons(lbl, acc) }; return acc }(),
		)
	}
}

// Build freestanding zero-GC, zero-libc, `0`-undefined-symbol AArch64 IR payload for `xa-obj-a64-build-bundle`.
func xaObjBuildA64FreestandingIr(lmod1 any, cmod0 any, topFn any, exps any, exts any, cbs any, libPfx any, fnLblMap any, uIrs any) any {
	_v := xaObjFsValidate(lmod1, cmod0, topFn, exps, exts, cbs)
	idx := xaBeA64LeafIndex(xaAirModFuncs(lmod1), uIrs, map[any]any{})
	tr := xaObjFsA64TrampsLoop(exps, fnLblMap, idx, map[any]any{}, nil)
	helpIr := xaObjFsA64EmitHelpers(uIrs, alTail(tr), nil)
	codeAll := xaAppendFast(xaObjFsA64Lifecycle(libPfx), xaAppendFast(alHead(tr), helpIr))
	dataAll := xaBeA64X86dataToA64Loop(xaObjFsDataX64(), nil)
	defM := xaObjFsA64LocalDefs(dataAll, xaObjFsA64LocalDefs(codeAll, map[any]any{}))
	extSyms := xaObjFsA64ExtRefs(codeAll, defM, nil)
	_z := func() any { if (extSyms == nil) { return true }; return func() any { panic(alCat("--freestanding internal error: unresolved AArch64 external symbols: ", alStr(extSyms))) }() }()
	gdefs := xaAppendFast(xaObjLifeNamesOpt(libPfx, nil), xaObjExportCSyms(exps, nil))
	return []any{codeAll, dataAll, 0, gdefs, nil, xaCmodXcmdbg(cmod0)}
}

