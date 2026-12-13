// [Alien pure view (go) | 146 fns, 0 structs | 0 effectful]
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

// Lowercased name of a non-nil symbol, or "" for anything else.
// local
func xanT18aNm(x any) string {
	if (symbolp(x) && (!(x == nil))) {
		return stringDowncase(alStr(x))
	} else {
		return ""
	}
}

// True for one of the four reserved optional-binding form names.
func xanT18aBformP(x any) bool {
	s := xanT18aNm(x)
	return (alEqual(s, "if-some") ||
		alEqual(s, "when-some") ||
		alEqual(s, "if-match") ||
		alEqual(s, "when-match"))
}

// A bindable variable of a binding form: a name symbol that is not a keyword.
// local
func xanT18aVarP(x any) bool {
	return (alTruthy(xanNameSymP(x)) && (!alTruthy(xanT15KwP(x))))
}

// Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
// local
func xanT18aFindRes(stk any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xanT18aFindRes(alTail(stk))
		} else {
			return xanT18aFindRes(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
		}
	} else if alTruthy(xanStrContainsP(xanT18aNm(alHead(stk)), "__xt18a_")) {
		return alHead(stk)
	} else {
		return xanT18aFindRes(alTail(stk))
	}
}

// Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
// local
func xanT18aPresentP(stk any) bool {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xanT18aPresentP(alTail(stk))
		} else {
			return xanT18aPresentP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
		}
	} else if alTruthy(func() any {
		s := xanT18aNm(alHead(stk))
		return alOr(
			alEqual(s, "record"),
			func() any {
				return alOr(alEqual(s, ":"), func() any { return xanT18aBformP(alHead(stk)) })
			},
		)
	}()) {
		return true
	} else {
		return xanT18aPresentP(alTail(stk))
	}
}

// Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
func xanT18aDesugar(forms any) any {
	rs := xanT18aFindRes([]any{forms})
	if (!(rs == nil)) {
		return alCons(nil, alCat("Reserved verifier name is not allowed in source: ", alStr(rs)))
	} else if (!alTruthy(xanT18aPresentP([]any{forms}))) {
		return alCons(true, xanT18aAdtPass(forms, xanT18aVariants(forms, map[any]any{})))
	} else {
		return xanLetOk(
			(fs(xanT18aDxList(forms, 0, nil)))(),
			alCons(true, xanT18aAdtPass(fs, xanT18aVariants(fs, map[any]any{}))),
		)
	}
}

// Rewrite every element of a list at gensym depth `d`.
// local
func xanT18aDxList(xs any, d int64, acc any) any {
	if (!pairp(xs)) {
		return alCons(true, xanAppendFast(reverse(acc), xs))
	} else {
		return xanLetOk((e(xanT18aDx(alHead(xs), d)))(), xanT18aDxList(alTail(xs), d, alCons(e, acc)))
	}
}

// Name a definition form binds, or nil.
// local
func xanT18aDefName(e any) any {
	if (!pairp(alTail(e))) {
		return nil
	} else if pairp(alHead(alTail(e))) {
		return alHead(alHead(alTail(e)))
	} else {
		return alHead(alTail(e))
	}
}

// Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
// local
func xanT18aDx(e any, d int64) any {
	if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return alCons(true, e)
	} else if alEq(alHead(e), alSym("quote")) {
		return alCons(true, e)
	} else if alTruthy(xanT18aBformP(alHead(e))) {
		return xanLetOk((lo(xanT18aLowerBform(e, d)))(), xanT18aDx(lo, alWrap((d + 1))))
	} else if ((alTruthy(xanDefHeadP(alHead(e))) || alEq(alHead(e), alSym("defmacro"))) &&
		alTruthy(xanT18aBformP(xanT18aDefName(e)))) {
		return alCons(nil, alCat("Cannot redefine builtin/special op '", xanT18aNm(xanT18aDefName(e)), "'"))
	} else if alEq(alHead(e), alSym("match")) {
		return xanT18aDxMatch(e, d)
	} else if (alEq(alHead(e), alSym("case")) && pairp(alTail(e))) {
		return xanLetOk(
			(k(xanT18aDx(alHead(alTail(e)), d)))(cls(xanT18aDxCase(alTail(alTail(e)), d, nil))),
			alCons(true, alCons(alSym("case"), alCons(k, cls))),
		)
	} else if alEq(alHead(e), alSym("->>")) {
		bad := xanT18aBadStep(alTail(e))
		if (bad == nil) {
			return xanT18aDxList(e, d, nil)
		} else {
			return alCons(nil, alCat("Invalid ->> step: ", formatSexp(bad)))
		}
	} else {
		return xanT18aDxList(e, d, nil)
	}
}

// `case` clauses: datums verbatim, bodies rewritten.
// local
func xanT18aDxCase(cls any, d int64, acc any) any {
	if (!pairp(cls)) {
		return alCons(true, reverse(acc))
	} else if (!(pairp(alHead(cls)) && alTruthy(xanProperListP(alHead(cls))))) {
		return xanT18aDxCase(alTail(cls), d, alCons(alHead(cls), acc))
	} else {
		return xanLetOk(
			(b(xanT18aDxList(alTail(alHead(cls)), d, nil)))(),
			xanT18aDxCase(alTail(cls), d, alCons(alCons(alHead(alHead(cls)), b), acc)),
		)
	}
}

// First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
// local
func xanT18aBadStep(steps any) any {
	if (!pairp(steps)) {
		return nil
	} else if (alTruthy(xanT18aBformP(alHead(steps))) ||
		(pairp(alHead(steps)) && alTruthy(xanT18aBformP(alHead(alHead(steps)))))) {
		return alHead(steps)
	} else {
		return xanT18aBadStep(alTail(steps))
	}
}

// Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
// local
func xanT18aGs(d int64, i int64) any {
	return alSym(alCat("__xt18a_g", alStr(d), "_", alStr(i)))
}

// Validate one binding-list entry `(x e)` or `((x T) e)`.
// local
func xanT18aBindOkP(b any) bool {
	return (pairp(b) &&
		alTruthy(xanProperListP(b)) &&
		(xanProperListLen(b) == 2) &&
		(alTruthy(xanT18aVarP(alHead(b))) ||
			(pairp(alHead(b)) &&
				alTruthy(xanProperListP(alHead(b))) &&
				(xanProperListLen(alHead(b)) == 2) &&
				alTruthy(xanT18aVarP(alHead(alHead(b)))))))
}

// Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
// local
func xanT18aParseBinds(b any, who string) any {
	msg := alCat(who, ": expected (var expr) or ((var expr) ...) with valid variable symbols")
	if (!(pairp(b) && alTruthy(xanProperListP(b)))) {
		return alCons(nil, msg)
	} else if symbolp(alHead(b)) {
		if alTruthy(xanT18aBindOkP(b)) {
			return alCons(true, []any{b})
		} else {
			return alCons(nil, msg)
		}
	} else if alTruthy(xanListAllP(
		func(x any) any {
			return xanT18aBindOkP(x)
		},
		b,
	)) {
		return alCons(true, b)
	} else {
		return alCons(nil, msg)
	}
}

// `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
// local
func xanT18aNest(gs any, dflt any, inner any) any {
	if (gs == nil) {
		return inner
	} else {
		return []any{alSym("if"), []any{alSym("null"), alHead(gs)}, dflt, xanT18aNest(alTail(gs), dflt, inner)}
	}
}

// `let*` binding each user binder (exactly as written, typed or not) to its gensym, matching compiler `xa-mpat-if-some`.
// local
func xanT18aUserLet(bs any, gs any, body any) any {
	return []any{alSym("let*"), xanT18aZipBinds(bs, gs, nil), body}
}

// Pair binders with gensyms: `((lhs1 g1) ...)`.
// local
func xanT18aZipBinds(bs any, gs any, acc any) any {
	if ((bs == nil) || (gs == nil)) {
		return reverse(acc)
	} else {
		return xanT18aZipBinds(alTail(bs), alTail(gs), alCons([]any{alHead(alHead(bs)), alHead(gs)}, acc))
	}
}

// Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
// gensym is non-nil only when every earlier one was).
// local
func xanT18aLowerSome(bs any, then any, els any, d int64) any {
	gs := xanT18aGens(xanProperListLen(bs), d, 0, nil)
	inits := xanT18aInitsFull(bs, gs, nil, nil)
	lastG := alHead(reverse(gs))
	body := xanT18aNest(reverse(alTail(reverse(gs))), els, xanT18aUserLet(bs, gs, then))
	return []any{alSym("let*"), inits, []any{alSym("if"), []any{alSym("null"), lastG}, els, body}}
}

// Gensyms g0 .. g(n-1) at depth `d`.
// local
func xanT18aGens(n int64, d int64, i int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xanT18aGens(n, d, alWrap((i + 1)), alCons(xanT18aGs(d, i), acc))
	}
}

// Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
// local
func xanT18aInitsFull(bs any, gs any, pbs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		pgs := xanT18aTaken(gs, xanProperListLen(pbs))
		e := alHead(alTail(alHead(bs)))
		init := func() any { if (pbs == nil) { return e }; return xanT18aNest(pgs, nil, xanT18aUserLet(reverse(pbs), pgs, e)) }()
		return xanT18aInitsFull(
			alTail(bs),
			gs,
			alCons(alHead(bs), pbs),
			alCons([]any{nth(xanProperListLen(pbs), gs), init}, acc),
		)
	}
}

// First `n` elements of a list.
// local
func xanT18aTaken(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return nil
	} else {
		return alCons(alHead(xs), xanT18aTaken(alTail(xs), alWrap((n - 1))))
	}
}

// `(progn body ...)` or nil for an empty body.
// local
func xanT18aProgn(body any) any {
	if (body == nil) {
		return nil
	} else {
		return alCons(alSym("progn"), body)
	}
}

// Lower one binding form (contract section 5), with the expander's diagnostics.
// local
func xanT18aLowerBform(e any, d int64) any {
	s := xanT18aNm(alHead(e))
	n := xanProperListLen(e)
	if alEqual(s, "if-some") {
		if (n < 3) {
			return alCons(nil, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
		} else if (n > 4) {
			return alCons(nil, "if-some: expected at most 1 else expression")
		} else {
			return xanLetOk(
				(bs(xanT18aParseBinds(nth(1, e), "if-some")))(),
				alCons(true, xanT18aLowerSome(
					bs,
					nth(2, e),
					func() any { if (n == 4) { return nth(3, e) }; return nil }(),
					d,
				)),
			)
		}
	} else if alEqual(s, "when-some") {
		if (n < 2) {
			return alCons(nil, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
		} else {
			return xanLetOk(
				(bs(xanT18aParseBinds(nth(1, e), "when-some")))(),
				alCons(true, xanT18aLowerSome(bs, xanT18aProgn(alTail(alTail(e))), nil, d)),
			)
		}
	} else if alEqual(s, "if-match") {
		if ((n < 4) || (n > 5)) {
			return alCons(nil, "if-match: expected (if-match pattern expr then [else])")
		} else {
			return alCons(true, []any{
				alSym("match"),
				nth(2, e),
				[]any{nth(1, e), nth(3, e)},
				[]any{alSym("_"), func() any { if (n == 5) { return nth(4, e) }; return nil }()},
			})
		}
	} else {
		if (n < 3) {
			return alCons(nil, "when-match: expected (when-match pattern expr body ...)")
		} else {
			return alCons(true, []any{
				alSym("match"),
				nth(2, e),
				[]any{nth(1, e), xanT18aProgn(alTail(alTail(alTail(e))))},
				[]any{alSym("_"), nil},
			})
		}
	}
}

// Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
// local
func xanT18aPr(p any, ds any) any {
	return []any{true, p, ds}
}

// Failure result of the pattern rewrite.
// local
func xanT18aPbad(msg string) any {
	return []any{nil, msg, nil}
}

// The malformed-field diagnostic.
// local
func xanT18aBadField(it any) any {
	return xanT18aPbad(alCat("Match error: malformed record field pattern ", formatSexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
}

// The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
// local
func xanT18aTnilErr(it any, k string, nm string) any {
	return xanT18aPbad(alCat("Match error: record pattern pun ", formatSexp(it), " cannot bind ", nm, "; write (", k, " name)"))
}

// `t` or `nil` (also spelled as symbols), the literals that may never bind.
// local
func xanT18aTnilP(x any) bool {
	return ((x == nil) || alEq(x, true) || alEqual(xanT18aNm(x), "t") || alEqual(xanT18aNm(x), "nil"))
}

// Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
// local
func xanT18aRecItems(xs any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), nil)
	} else if alEqual(xanT18aNm(alHead(xs)), "&open") {
		if (alTail(xs) == nil) {
			return alCons(reverse(acc), true)
		} else {
			return nil
		}
	} else {
		return xanT18aRecItems(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
// local
func xanT18aParseField(it any) any {
	if (!(pairp(it) && alTruthy(xanProperListP(it)))) {
		return xanT18aBadField(it)
	} else {
		k := alHead(it)
		ks := xanT18aNm(k)
		n := xanProperListLen(it)
		opt2 := ((n >= 2) && alEqual(xanT18aNm(nth(1, it)), ":opt"))
		if (!alTruthy(xanT15KwP(k))) {
			return xanT18aPbad(alCat("Match error: record pattern key must be a keyword symbol, got ", formatSexp(k)))
		} else if (n == 1) {
			nm := alSub(ks, 1, alLen(ks))
			if (alEqual(nm, "t") || alEqual(nm, "nil")) {
				return xanT18aTnilErr(it, ks, nm)
			} else {
				return []any{true, []any{ks, alSym("req"), alSym(nm), nil}, nil}
			}
		} else if ((n == 2) && (!alTruthy(opt2))) {
			return []any{true, []any{ks, alSym("req"), nth(1, it), nil}, nil}
		} else if ((n == 3) && alTruthy(opt2)) {
			return []any{true, []any{ks, alSym("opt"), nth(2, it), nil}, nil}
		} else if ((n == 4) && alTruthy(opt2)) {
			x := nth(2, it)
			if alTruthy(xanT18aTnilP(x)) {
				return xanT18aTnilErr(it, ks, func() any { if (x == nil) { return "nil" }; return xanT18aNm(x) }())
			} else if symbolp(x) {
				return []any{true, []any{ks, alSym("dflt"), x, nth(3, it)}, nil}
			} else {
				return xanT18aPbad(alCat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"))
			}
		} else {
			return xanT18aBadField(it)
		}
	}
}

// A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
// so the model never compares an unvalidated map value against a literal directly.
// local
func xanT18aLitLower(p any) any {
	if stringp(p) {
		return []any{alSym("__xt18a_ty"), []any{alSym("quote"), alSym("str")}, p}
	} else if numberp(p) {
		return []any{
			alSym("__xt18a_ty"),
			[]any{
				alSym("quote"),
				func() any { if ((p >= xanFxMin()) && (p <= xanFxMax())) { return alSym("i64") }; return alSym("int") }(),
			},
			p,
		}
	} else if (p == nil) {
		return []any{alSym("__xt18a_ty"), []any{alSym("quote"), nil}, alSym("_")}
	} else if alEq(p, true) {
		return []any{alSym("__xt18a_ty"), []any{alSym("quote"), []any{alSym("quote"), true}}, alSym("_")}
	} else if (pairp(p) && alEq(alHead(p), alSym("quote"))) {
		return []any{alSym("__xt18a_ty"), []any{alSym("quote"), p}, alSym("_")}
	} else {
		return p
	}
}

// Rewrite the fields of one record pattern in written order, threading the arm's default list.
// local
func xanT18aRwFields(its any, inor bool, seen any, ds any, acc any) any {
	if (its == nil) {
		return []any{true, reverse(acc), ds}
	} else {
		fr := xanT18aParseField(alHead(its))
		if (alAt(fr, 0) == nil) {
			return fr
		} else {
			f := alAt(fr, 1)
			k := nth(0, f)
			mode := nth(1, f)
			if alHas(seen, k) {
				return xanT18aPbad(alCat("Match error: duplicate record pattern key ", k))
			} else if (alTruthy(inor) && alEq(mode, alSym("dflt"))) {
				return xanT18aPbad("Match error: record pattern defaults are not allowed inside an or pattern")
			} else if alEq(mode, alSym("dflt")) {
				enc := []any{
					alSym("__xt18a_f"),
					[]any{alSym("quote"), []any{alSym(k), alSym("dflt"), xanProperListLen(ds)}},
					nth(2, f),
				}
				return xanT18aRwFields(
					alTail(its),
					inor,
					alPut(seen, k, true),
					xanAppendFast(ds, []any{nth(3, f)}),
					alCons(enc, acc),
				)
			} else {
				sr := xanT18aRwPat(nth(2, f), inor, ds)
				if (alAt(sr, 0) == nil) {
					return sr
				} else {
					return xanT18aRwFields(
						alTail(its),
						inor,
						alPut(seen, k, true),
						alAt(sr, 2),
						alCons([]any{
							alSym("__xt18a_f"),
							[]any{alSym("quote"), []any{alSym(k), mode, 0}},
							xanT18aLitLower(alAt(sr, 1)),
						}, acc),
					)
				}
			}
		}
	}
}

// Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
// is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
// local
func xanT18aRwPat(p any, inor bool, ds any) any {
	hn := func() any { if (pairp(p) && alTruthy(xanProperListP(p))) { return xanT18aNm(alHead(p)) }; return "" }()
	if alEqual(hn, "") {
		return xanT18aPr(p, ds)
	} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "__xan_float")) {
		return xanT18aPr(p, ds)
	} else if alEqual(hn, "record") {
		ir := xanT18aRecItems(alTail(p), nil)
		if (ir == nil) {
			return xanT18aPbad("Match error: &open must end a record pattern")
		} else {
			fr := xanT18aRwFields(alHead(ir), inor, map[any]any{}, ds, nil)
			if (alAt(fr, 0) == nil) {
				return fr
			} else {
				return xanT18aPr(
					alCons(alSym("__xt18a_rec"), alCons([]any{
						alSym("quote"),
						[]any{func() any { if alTruthy(alTail(ir)) { return alSym("open") }; return alSym("closed") }()},
					}, alAt(fr, 1))),
					alAt(fr, 2),
				)
			}
		}
	} else if alEqual(hn, ":") {
		if (!(xanProperListLen(p) == 3)) {
			return xanT18aPbad(alCat("Match error: type pattern expects (: pattern type), got ", formatSexp(p)))
		} else {
			sr := xanT18aRwPat(nth(1, p), inor, ds)
			if (alAt(sr, 0) == nil) {
				return sr
			} else {
				return xanT18aPr(
					[]any{alSym("__xt18a_ty"), []any{alSym("quote"), nth(2, p)}, alAt(sr, 1)},
					alAt(sr, 2),
				)
			}
		}
	} else {
		ar := xanT18aRwPatList(alTail(p), alOr(inor, func() any { return alEqual(hn, "or") }), ds, nil)
		if (alAt(ar, 0) == nil) {
			return ar
		} else {
			return xanT18aPr(alCons(alHead(p), alAt(ar, 1)), alAt(ar, 2))
		}
	}
}

// Rewrite a list of sub-patterns left to right.
// local
func xanT18aRwPatList(ps any, inor bool, ds any, acc any) any {
	if (ps == nil) {
		return []any{true, reverse(acc), ds}
	} else {
		r := xanT18aRwPat(alHead(ps), inor, ds)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18aRwPatList(alTail(ps), inor, alAt(r, 2), alCons(alAt(r, 1), acc))
		}
	}
}

// Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
// local
func xanT18aPatSyms(p any, acc any) any {
	if (symbolp(p) && (!(p == nil))) {
		return alCons(p, acc)
	} else if (!(pairp(p) && alTruthy(xanProperListP(p)))) {
		return acc
	} else if alEq(alHead(p), alSym("quote")) {
		return acc
	} else {
		return xanT18aPatSymsList(alTail(p), acc)
	}
}

// xan-t18a-pat-syms over a list.
// local
func xanT18aPatSymsList(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xanT18aPatSymsList(alTail(ps), xanT18aPatSyms(alHead(ps), acc))
	}
}

// First symbol of an expression (outside quoted data) that is in `names`, or nil.
// local
func xanT18aMentions(stk any, names any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xanT18aMentions(alTail(stk), names)
		} else {
			return xanT18aMentions(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), names)
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(!(alEq(alHead(stk), alSym("_")))) &&
		alTruthy(member(alHead(stk), names))) {
		return alHead(stk)
	} else {
		return xanT18aMentions(alTail(stk), names)
	}
}

// True for a rewritten record or type pattern head.
func xanT18aNewPatP(p any) bool {
	return (pairp(p) && (alEq(alHead(p), alSym("__xt18a_rec")) || alEq(alHead(p), alSym("__xt18a_ty"))))
}

// Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
// rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
// local
func xanT18aDxArm(cl any, d int64) any {
	sr := xanSplitMatchClause(cl)
	if (alAt(sr, 0) == nil) {
		return []any{true, cl, nil}
	} else {
		pr := xanT18aRwPat(alAt(sr, 1), nil, nil)
		if (alAt(pr, 0) == nil) {
			return pr
		} else {
			ds := alAt(pr, 2)
			hit := xanT18aMentions([]any{ds}, xanT18aPatSyms(alAt(pr, 1), nil))
			if (!(hit == nil)) {
				return xanT18aPbad(alCat("Unmodelled record pattern default: a default names ", alStr(hit), ", a binder of its own arm (a default sees only the scope enclosing the match)"))
			} else {
				return xanT18aArmOut(alAt(pr, 1), ds, sr, d)
			}
		}
	}
}

// Rewrite the guard, body and defaults of a clause and assemble it.
// local
func xanT18aArmOut(pat any, ds any, sr any, d int64) any {
	gr := func() any { if alTruthy(alAt(sr, 2)) { return xanT18aDx(alAt(sr, 3), d) }; return alCons(true, true) }()
	br := xanT18aDxList(alAt(sr, 4), d, nil)
	dr := xanT18aDxList(ds, d, nil)
	if (alHead(gr) == nil) {
		return []any{nil, alTail(gr), nil}
	} else if (alHead(br) == nil) {
		return []any{nil, alTail(br), nil}
	} else if (alHead(dr) == nil) {
		return []any{nil, alTail(dr), nil}
	} else {
		g := func() any {
			if (!(ds == nil)) {
				return []any{alSym("__xt18a_dg"), alCons(alSym("__xt18a_ds"), alTail(dr)), alTail(gr)}
			} else if alTruthy(alAt(sr, 2)) {
				return alTail(gr)
			} else {
				return nil
			}
		}()
		return []any{
			true,
			func() any { if (g == nil) { return alCons(pat, alTail(br)) }; return alCons(pat, alCons(alSym(":when"), alCons(g, alTail(br)))) }(),
			xanT18aNewPatP(pat),
		}
	}
}

// Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
// runtime `Match failure` fallthrough.
// local
func xanT18aDxArms(cls any, d int64, typed bool, acc any) any {
	if (!pairp(cls)) {
		return alCons(true, reverse(func() any { if alTruthy(typed) { return alCons([]any{alSym("__xt18a_end"), nil}, acc) }; return acc }()))
	} else {
		r := xanT18aDxArm(alHead(cls), d)
		if (alAt(r, 0) == nil) {
			return alCons(nil, alAt(r, 1))
		} else {
			return xanT18aDxArms(
				alTail(cls),
				d,
				alOr(typed, func() any { return alAt(r, 2) }),
				alCons(alAt(r, 1), acc),
			)
		}
	}
}

// `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
// by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
// local
func xanT18aDxMatch(e any, d int64) any {
	if (!pairp(alTail(e))) {
		return alCons(true, e)
	} else {
		return xanLetOk(
			(s(xanT18aDx(alHead(alTail(e)), d)))(cls(xanT18aDxArms(alTail(alTail(e)), d, nil, nil))),
			alCons(true, alCons(alSym("match"), alCons(s, func() any {
				if alTruthy(xanT18aTypedClsP(cls)) {
					return xanListMap(
						func(cl any) any {
							return xanT18aLowerTop(cl)
						},
						cls,
					)
				} else {
					return cls
				}
			}()))),
		)
	}
}

// Variant name -> data type name over every `data` declaration of the program (module bodies included).
// local
func xanT18aVariants(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else if (!(pairp(alHead(forms)) && pairp(alTail(alHead(forms))))) {
		return xanT18aVariants(alTail(forms), acc)
	} else if alEqual(xanT18aNm(alHead(alHead(forms))), "module") {
		return xanT18aVariants(alTail(forms), xanT18aVariants(alTail(alTail(alHead(forms))), acc))
	} else if alEqual(xanT18aNm(alHead(alHead(forms))), "data") {
		dn := func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }()
		return xanT18aVariants(alTail(forms), xanT18aPutVariants(alTail(alTail(alHead(forms))), dn, acc))
	} else {
		return xanT18aVariants(alTail(forms), acc)
	}
}

// Record the variants of one data declaration.
// local
func xanT18aPutVariants(vs any, dn any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else if pairp(alHead(vs)) {
		return xanT18aPutVariants(alTail(vs), dn, alPut(acc, alHead(alHead(vs)), dn))
	} else if symbolp(alHead(vs)) {
		return xanT18aPutVariants(alTail(vs), dn, alPut(acc, alHead(vs), dn))
	} else {
		return xanT18aPutVariants(alTail(vs), dn, acc)
	}
}

// Data type of a top-level variant arm pattern, or nil.
// local
func xanT18aArmData(pat any, vars any) any {
	if (symbolp(pat) && (!(pat == nil)) && alHas(vars, pat)) {
		return alGet(vars, pat)
	} else if (pairp(pat) && symbolp(alHead(pat)) && (!(alHead(pat) == nil)) && alHas(vars, alHead(pat))) {
		return alGet(vars, alHead(pat))
	} else {
		return nil
	}
}

// Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
// local
func xanT18aAdtTypedP(cls any, vars any) bool {
	ds := xanT18aFilter(
		func(x any) any {
			return (!(x == nil))
		},
		xanT18aMap(
			func(cl any) any {
				if pairp(cl) {
					return xanT18aArmData(alHead(cl), vars)
				} else {
					return nil
				}
			},
			cls,
		),
	)
	return ((!(ds == nil)) &&
		(alTruthy(xanListAnyP(
				func(cl any) any {
					return (pairp(cl) && (alHead(cl) == nil))
				},
				cls,
			)) ||
			alTruthy(xanListAnyP(
				func(d any) any {
					return (!(alEq(d, alHead(ds))))
				},
				ds,
			))))
}

// Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
// typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
// local
func xanT18aAdtPass(e any, vars any) any {
	if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else if (alEq(alHead(e), alSym("match")) && pairp(alTail(e))) {
		cls := xanT18aMap(
			func(cl any) any {
				if pairp(cl) {
					return alCons(alHead(cl), xanT18aAdtPass(alTail(cl), vars))
				} else {
					return cl
				}
			},
			alTail(alTail(e)),
		)
		typed := alOr(xanT18aTypedClsP(cls), func() any { return xanT18aAdtTypedP(cls, vars) })
		cls2 := func() any {
			if (!alTruthy(typed)) {
				return cls
			} else if alTruthy(xanT18aTypedClsP(cls)) {
				return cls
			} else {
				return xanAppendFast(
					xanT18aMap(
						func(cl any) any {
							return xanT18aLowerTop(cl)
						},
						cls,
					),
					[]any{[]any{alSym("__xt18a_end"), nil}},
				)
			}
		}()
		return alCons(alSym("match"), alCons(xanT18aAdtPass(alHead(alTail(e)), vars), func() any {
			if alTruthy(typed) {
				return xanT18aMap(
					func(cl any) any {
						return xanT18aWrapVariant(cl, vars)
					},
					cls2,
				)
			} else {
				return cls2
			}
		}()))
	} else {
		return xanT18aMap(
			func(x any) any {
				return xanT18aAdtPass(x, vars)
			},
			e,
		)
	}
}

// A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
// local
func xanT18aWrapVariant(cl any, vars any) any {
	d := func() any { if pairp(cl) { return xanT18aArmData(alHead(cl), vars) }; return nil }()
	if (d == nil) {
		return cl
	} else {
		return alCons([]any{alSym("__xt18a_ty"), []any{alSym("quote"), d}, alHead(cl)}, alTail(cl))
	}
}

// Untyped map (the pre-pass walks arbitrary source data).
// local
func xanT18aMap(f any, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(f(alHead(xs)), xanT18aMap(f, alTail(xs)))
	}
}

// Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
// local
func xanT18aLowerTop(cl any) any {
	if (pairp(cl) && (!(alEq(alHead(cl), alSym("__xt18a_end"))))) {
		return alCons(xanT18aLitLower(alHead(cl)), alTail(cl))
	} else {
		return cl
	}
}

// Class of a type pattern's type: `fix` (i64 / fixnum), `int`, `num`, `float`, `str`, `sym`, `bool`, `nilc`,
// `any`, `list`, `vec`, `map`, `(pk pred kind)` for packed vectors, `(symlit "s")`, `(nom kind)` for a declared
// 0-arity struct or data type, `(rec kind)` for a structural record, `(opt C)` and `(or C ...)`. Returns
// `(cons t class)`, or the fail-closed `Unmodelled type pattern <T>` / `Match error: type pattern cannot test <T>`.
func xanT18aTyClass(ty any, genv any) any {
	if (ty == nil) {
		return alCons(true, alSym("nilc"))
	} else if symbolp(ty) {
		return xanT18aTyClassSym(ty, genv)
	} else if (!(pairp(ty) && alTruthy(xanProperListP(ty)))) {
		return xanT18aCannot(ty)
	} else {
		return xanT18aTyClassForm(ty, genv)
	}
}

// The fail-closed diagnostic of a type with no model in alien-verify.
// local
func xanT18aUnmod(ty any) any {
	return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
}

// The expander's diagnostic for a type with no runtime test.
// local
func xanT18aCannot(ty any) any {
	return alCons(nil, alCat("Match error: type pattern cannot test ", formatSexp(ty)))
}

// Class of a bare type name.
// local
func xanT18aTyClassSym(ty any, genv any) any {
	s := xanT18aNm(ty)
	tctx := xanGeTctx(genv)
	tps := func() any { if (tctx == nil) { return map[any]any{} }; return alAt(tctx, 3) }()
	pk := xanPackedVecKind(s)
	if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return alCons(true, alSym("fix"))
	} else if (alEqual(s, "int") || alEqual(s, "integer")) {
		return alCons(true, alSym("int"))
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return alCons(true, alSym("num"))
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return alCons(true, alSym("float"))
	} else if (alEqual(s, "str") || alEqual(s, "string")) {
		return alCons(true, alSym("str"))
	} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
		return alCons(true, alSym("sym"))
	} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
		return alCons(true, alSym("bool"))
	} else if (alEqual(s, "any") || alEqual(s, "val")) {
		return alCons(true, alSym("any"))
	} else if alEqual(s, "list") {
		return alCons(true, alSym("list"))
	} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
		return alCons(true, alSym("vec"))
	} else if alEqual(s, "map") {
		return alCons(true, alSym("map"))
	} else if (!(pk == nil)) {
		return alCons(true, []any{alSym("pk"), alSym(alCat(s, "p")), pk})
	} else if alTruthy(member(
		s,
		[]any{"fn", "function", "slice", "pid", "future", "strbuf", "ext-bytes", "mut-bytes", "pvec"},
	)) {
		return xanT18aUnmod(ty)
	} else if ((!(tps == nil)) && alHas(tps, ty)) {
		return xanT18aCannot(ty)
	} else {
		return xanT18aTyClassNamed(ty, genv)
	}
}

// Class of a declared name (struct, data, alias): resolve it through the function's type context.
// local
func xanT18aTyClassNamed(ty any, genv any) any {
	if (xanGeTctx(genv) == nil) {
		return xanT18aCannot(ty)
	} else {
		rr := xanVcResolveLocalKind(ty, genv, nil, "type pattern")
		if (alHead(rr) == nil) {
			return xanT18aCannot(ty)
		} else {
			ex := alHead(alTail(rr))
			k := alTail(alTail(rr))
			if (pairp(k) && alEq(alHead(k), alSym("struct")) && (alTail(alTail(k)) == nil)) {
				return alCons(true, func() any { if alTruthy(xanStrContainsP(xanT18aNm(alHead(alTail(k))), xanT15RecPfx())) { return []any{alSym("rec"), k} }; return []any{alSym("nom"), k} }())
			} else if (pairp(k) && alEq(alHead(k), alSym("data")) && (alTail(alTail(k)) == nil)) {
				return alCons(true, []any{alSym("nom"), k})
			} else if (pairp(k) && (alEq(alHead(k), alSym("struct")) || alEq(alHead(k), alSym("data")))) {
				return xanT18aUnmod(ty)
			} else if alEqual(ex, ty) {
				return xanT18aCannot(ty)
			} else {
				return xanT18aAliasClass(ty, ex, genv)
			}
		}
	}
}

// An alias expands to a structural type: classify the expansion, failing closed on a refined alias (a pattern
// tests only the base, so its binder may not carry the refinement).
// local
func xanT18aAliasClass(ty any, ex any, genv any) any {
	if (pairp(ex) && alEq(alHead(ex), alSym("__xan_ref"))) {
		return xanT18aUnmod(ty)
	} else {
		r := xanT18aTyClass(ex, genv)
		if alTruthy(alHead(r)) {
			return r
		} else {
			return alCons(nil, alTail(r))
		}
	}
}

// Class of a compound type form.
// local
func xanT18aTyClassForm(ty any, genv any) any {
	s := xanT18aNm(alHead(ty))
	n := xanProperListLen(alTail(ty))
	if (alEqual(s, "quote") && (n == 1) && alTruthy(xanNameSymP(alHead(alTail(ty))))) {
		return alCons(true, []any{alSym("symlit"), xanT18aNm(alHead(alTail(ty)))})
	} else if (alEqual(s, "quote") && (n == 1) && alEq(alHead(alTail(ty)), true)) {
		return alCons(true, []any{alSym("symlit"), "t"})
	} else if (alEqual(s, "?") && (n == 1)) {
		return xanLetOk((c(xanT18aTyClass(alHead(alTail(ty)), genv)))(), alCons(true, []any{alSym("opt"), c}))
	} else if (alEqual(s, "or") && (n >= 2)) {
		return xanLetOk(
			(cs(xanT18aTyClassList(alTail(ty), genv, nil)))(),
			alCons(true, alCons(alSym("or"), cs)),
		)
	} else if (alEqual(s, "list") && (n == 1)) {
		return alCons(true, alSym("list"))
	} else if ((alEqual(s, "vec") && (n >= 1)) || alEqual(s, "tuple")) {
		return alCons(true, alSym("vec"))
	} else if (alEqual(s, "map") && (n == 2)) {
		return alCons(true, alSym("map"))
	} else if (alEqual(s, "__xan_nom") && (n == 1)) {
		return xanT18aTyClassNamed(alHead(alTail(ty)), genv)
	} else if alTruthy(member(
		s,
		[]any{"fn", "pid", "future", "pvec", "record", "!record", "pair", "values", "__xan_ref"},
	)) {
		return xanT18aUnmod(ty)
	} else if alTruthy(xanT15RecFormP(ty)) {
		return xanT18aUnmod(ty)
	} else {
		return xanT18aTyClassNamed(ty, genv)
	}
}

// Classes of the members of an `or` type.
// local
func xanT18aTyClassList(tys any, genv any, acc any) any {
	if (tys == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(c(xanT18aTyClass(alHead(tys), genv)))(),
			xanT18aTyClassList(alTail(tys), genv, alCons(c, acc)),
		)
	}
}

// Can a value of atomic member kind `m` pass class `c`'s runtime test: `yes` (always), `no` (never) or `maybe`?
func xanT18aCm(c any, m0 any) any {
	m := func() any { if alTruthy(xanT12RefKP(m0)) { return xanT12RefKBase(m0) }; return m0 }()
	if alEq(c, alSym("any")) {
		return alSym("yes")
	} else if (alEq(m, alSym("any")) ||
		(pairp(m) && alEq(alHead(m), alSym("tparam"))) ||
		alTruthy(xanUtdP(m))) {
		return alSym("maybe")
	} else if pairp(c) {
		return xanT18aCmForm(c, m)
	} else {
		return xanT18aCmLeaf(c, m)
	}
}

// xan-t18a-cm for the scalar and container leaf classes.
// local
func xanT18aCmLeaf(c any, m any) any {
	lst := alOr(
		alEq(m, alSym("null")),
		func() any {
			return alOr(
				alEq(m, alSym("empty-list")),
				func() any {
					return alOr(
						xanListKindP(m),
						func() any {
							return (alEq(m, alSym("pair")) || (pairp(m) && alEq(alHead(m), alSym("pair"))))
						},
					)
				},
			)
		},
	)
	nilv := (alEq(m, alSym("null")) || alEq(m, alSym("empty-list")))
	__xar_case_k := c
	switch __xar_case_k {
	case alSym("fix"):
		if alEq(m, alSym("int")) {
			return alSym("yes")
		} else if (alEq(m, alSym("exint")) || alEq(m, alSym("num"))) {
			return alSym("maybe")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("int"):
		if alTruthy(xanIntKP(m)) {
			return alSym("yes")
		} else if alEq(m, alSym("num")) {
			return alSym("maybe")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("num"):
		if (alTruthy(xanIntKP(m)) || alEq(m, alSym("num")) || alEq(m, alSym("float"))) {
			return alSym("yes")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("float"):
		if alEq(m, alSym("float")) {
			return alSym("yes")
		} else if alEq(m, alSym("num")) {
			return alSym("maybe")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("str"):
		if alEq(m, alSym("str")) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	case alSym("sym"):
		if (alEq(m, alSym("sym")) || alTruthy(xanT12SymsetKP(m))) {
			return alSym("yes")
		} else if alEq(m, alSym("bool")) {
			return alSym("maybe")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("bool"):
		if (alEq(m, alSym("bool")) || alTruthy(nilv)) {
			return alSym("yes")
		} else if (alTruthy(lst) || alEq(m, alSym("sym"))) {
			return alSym("maybe")
		} else if alTruthy(xanT12SymsetKP(m)) {
			if alTruthy(member("t", alTail(m))) {
				return alSym("maybe")
			} else {
				return alSym("no")
			}
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("nilc"):
		if alTruthy(nilv) {
			return alSym("yes")
		} else if (alEq(m, alSym("bool")) || alTruthy(lst)) {
			return alSym("maybe")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("list"):
		if alTruthy(lst) {
			return alSym("yes")
		} else if alEq(m, alSym("bool")) {
			return alSym("maybe")
		} else if alTruthy(else_) {
			return alSym("no")
		} else {
			return nil
		}
	case alSym("vec"):
		if ((!alTruthy(xanT18aRecKindP(m))) &&
			(alTruthy(xanVecKindP(m)) ||
				alTruthy(xanTupleKindP(m)) ||
				alEq(m, alSym("pvec")) ||
				(pairp(m) &&
					(alEq(alHead(m), alSym("pvec")) ||
						alEq(alHead(m), alSym("struct")) ||
						alEq(alHead(m), alSym("data")))))) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	case alSym("map"):
		if (alEq(m, alSym("map")) ||
			(pairp(m) && alEq(alHead(m), alSym("map"))) ||
			alTruthy(xanT18aRecKindP(m))) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	default:
		return alSym("maybe")
	}
}

// True for the struct kind a structural record (Wave-T15 encoding) has.
// local
func xanT18aRecKindP(m any) bool {
	return (pairp(m) &&
		alEq(alHead(m), alSym("struct")) &&
		alTruthy(xanStrContainsP(xanT18aNm(alHead(alTail(m))), xanT15RecPfx())))
}

// xan-t18a-cm for compound classes.
// local
func xanT18aCmForm(c any, m any) any {
	hd := alHead(c)
	if alEq(hd, alSym("pk")) {
		if alEq(m, nth(2, c)) {
			return alSym("yes")
		} else {
			return alSym("no")
		}
	} else if alEq(hd, alSym("symlit")) {
		if alTruthy(xanT12SymsetKP(m)) {
			if alTruthy(member(alHead(alTail(c)), alTail(m))) {
				if (alTail(alTail(m)) == nil) {
					return alSym("yes")
				} else {
					return alSym("maybe")
				}
			} else {
				return alSym("no")
			}
		} else if alEq(m, alSym("sym")) {
			return alSym("maybe")
		} else if alEq(m, alSym("bool")) {
			if alEqual(alHead(alTail(c)), "t") {
				return alSym("maybe")
			} else {
				return alSym("no")
			}
		} else {
			return alSym("no")
		}
	} else if alEq(hd, alSym("nom")) {
		if alEqual(m, alHead(alTail(c))) {
			return alSym("yes")
		} else if (pairp(m) && (alEq(alHead(m), alSym("struct")) || alEq(alHead(m), alSym("data")))) {
			return alSym("no")
		} else if (alTruthy(xanVecKindP(m)) ||
			alTruthy(xanTupleKindP(m)) ||
			alEq(m, alSym("pvec")) ||
			(pairp(m) && alEq(alHead(m), alSym("pvec")))) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(hd, alSym("rec")) {
		if alEqual(m, alHead(alTail(c))) {
			return alSym("yes")
		} else if (alTruthy(xanT18aRecKindP(m)) ||
			alEq(m, alSym("map")) ||
			(pairp(m) && alEq(alHead(m), alSym("map")))) {
			return alSym("maybe")
		} else {
			return alSym("no")
		}
	} else if alEq(hd, alSym("opt")) {
		return xanT18aCmOr2(xanT18aCm(alSym("nilc"), m), xanT18aCm(alHead(alTail(c)), m))
	} else {
		return xanT18aCmOr(alTail(c), m, alSym("no"))
	}
}

// Join of two verdicts (a value passes `(? C)` when it passes `nilc` or `C`): yes if either is yes, no if both are.
// local
func xanT18aCmOr2(a any, b any) any {
	if (alEq(a, alSym("yes")) || alEq(b, alSym("yes"))) {
		return alSym("yes")
	} else if (alEq(a, alSym("maybe")) || alEq(b, alSym("maybe"))) {
		return alSym("maybe")
	} else {
		return alSym("no")
	}
}

// Join of the member verdicts of an `or` class: yes if any part says yes, no if all say no.
// local
func xanT18aCmOr(cs any, m any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		r := xanT18aCm(alHead(cs), m)
		if alEq(r, alSym("yes")) {
			return alSym("yes")
		} else if alEq(r, alSym("maybe")) {
			return xanT18aCmOr(alTail(cs), m, alSym("maybe"))
		} else {
			return xanT18aCmOr(alTail(cs), m, acc)
		}
	}
}

// Natural kind of a value that passed class `c`'s runtime test when its static kind says nothing, or nil.
// local
func xanT18aNatKind(c any) any {
	if pairp(c) {
		__xar_case_k := alHead(c)
		switch __xar_case_k {
		case alSym("pk"):
			return nth(2, c)
		case alSym("symlit"):
			return alCons(alSym("symset-inf"), []any{alHead(alTail(c))})
		case alSym("opt"):
			k := xanT18aNatKind(alHead(alTail(c)))
			if (k == nil) {
				return nil
			} else {
				return xanMakeUnionKind([]any{alSym("null"), k})
			}
		case alSym("or"):
			ks := xanListMap(
				func(x any) any {
					return xanT18aNatKind(x)
				},
				alTail(c),
			)
			if alTruthy(member(nil, ks)) {
				return nil
			} else {
				return xanMakeUnionKind(ks)
			}
		default:
			return nil
		}
	} else {
		__xar_case_k := c
		switch __xar_case_k {
		case alSym("fix"):
			return alSym("int")
		case alSym("int"):
			return alSym("exint")
		case alSym("num"):
			return alSym("num")
		case alSym("float"):
			return alSym("float")
		case alSym("str"):
			return alSym("str")
		case alSym("sym"):
			return alSym("sym")
		case alSym("bool"):
			return alSym("bool")
		case alSym("nilc"):
			return alSym("null")
		case alSym("list"):
			return alSym("list")
		case alSym("vec"):
			return alSym("vec")
		case alSym("map"):
			return alSym("map")
		default:
			return nil
		}
	}
}

// Atomic member kinds of a scrutinee kind with refinement views stripped to their runtime base.
// local
func xanT18aMembers(k any) any {
	return xanListMap(
		func(m any) any {
			if alTruthy(xanT12RefKP(m)) {
				return xanT12RefKBase(m)
			} else {
				return m
			}
		},
		xanKindAtomicMembers(k),
	)
}

// Runtime view of a scrutinee kind: an unvalidated value may hold anything (`any`); refinements are stripped.
// local
func xanT18aBase(sk0 any) any {
	if alTruthy(xanUtdP(sk0)) {
		return alSym("any")
	} else {
		return xanMakeUnionKind(xanT18aMembers(sk0))
	}
}

// Split one state on a 1-argument runtime predicate, pruning dead states: `(cons t (vec true-sts false-sts))`.
// local
func xanT18aPredSplit(op any, sv any, k any, st any) any {
	sp := xanVcSplitTypePredOne(op, sv, k, st)
	return xanLetOk(
		(tp(xanVcPruneStates(alHead(sp), nil)))(fp(xanVcPruneStates(alTail(sp), nil))),
		alCons(true, []any{tp, fp}),
	)
}

// Split one state on `fixnump`: the true side is an exact integer inside [-2^60, 2^60-1] (the range itself is
// attached to the narrowed binder); neither side is pruned by kind, as `fixnump` refines `numberp`.
// local
func xanT18aFixSplit(sv any, st any) any {
	root := xanVcNarrowRootVid(sv, alAt(st, 1))
	ar := xanStApp(
		st,
		"pred:fixnump",
		alCons(alSym("pred"), alSym("fixnump")),
		[]any{root},
		alSym("bool"),
	)
	tSt := xanStAssertValTagEq(xanStAddTne(alTail(ar), alHead(ar), xanStFalseId()), root, 1)
	fSt := xanStAddTeq(alTail(ar), alHead(ar), xanStFalseId())
	return xanLetOk(
		(tp(xanVcPruneStates([]any{tSt}, nil)))(fp(xanVcPruneStates([]any{fSt}, nil))),
		alCons(true, []any{tp, fp}),
	)
}

// Split one state on identity with a symbol literal (`t` is the canonical true term).
// local
func xanT18aEqSplit(sv any, s string, st any) any {
	lr := func() any { if alEqual(s, "t") { return alCons(xanStTrueId(), st) }; return xanStLit(st, alSym(s), alSym("sym")) }()
	s1 := alTail(lr)
	return xanLetOk(
		(tp(xanVcPruneStates([]any{xanStAddTeq(s1, sv, alHead(lr))}, nil)))(fp(xanVcPruneStates([]any{xanStAddTne(s1, sv, alHead(lr))}, nil))),
		alCons(true, []any{tp, fp}),
	)
}

// Split every state of a list by class `c`, accumulating both sides.
// local
func xanT18aSplitSts(c any, ty any, sv any, k any, sts any, tacc any, facc any) any {
	if (sts == nil) {
		return alCons(true, []any{tacc, facc})
	} else {
		return xanLetOk(
			(r(xanT18aClsSplit(c, ty, sv, k, alHead(sts))))(),
			xanT18aSplitSts(
				c,
				ty,
				sv,
				k,
				alTail(sts),
				xanAppendFast(tacc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Two-step split: `c1` first, then `c2` on the states `c1` rejected (bool, list, num, `(? T)`).
// local
func xanT18aSplit2(c1 any, c2 any, ty any, sv any, k any, st any) any {
	return xanLetOk(
		(r1(xanT18aClsSplit(c1, ty, sv, k, st)))(r2(xanT18aSplitSts(c2, ty, sv, k, alAt(r1, 1), nil, nil))),
		alCons(true, []any{xanAppendFast(alAt(r1, 0), alAt(r2, 0)), alAt(r2, 1)}),
	)
}

// Sequential split over the parts of an `or` class.
// local
func xanT18aSplitOr(cs any, ty any, sv any, k any, sts any, tacc any) any {
	if (cs == nil) {
		return alCons(true, []any{tacc, sts})
	} else {
		return xanLetOk(
			(r(xanT18aSplitSts(alHead(cs), ty, sv, k, sts, nil, nil)))(),
			xanT18aSplitOr(alTail(cs), ty, sv, k, alAt(r, 1), xanAppendFast(tacc, alAt(r, 0))),
		)
	}
}

// Runtime split of one state by the exact runtime test of class `c` (contract section 3).
// local
func xanT18aClsSplit(c any, ty any, sv any, k any, st any) any {
	if alEq(c, alSym("any")) {
		return alCons(true, []any{[]any{st}, nil})
	} else if alEq(c, alSym("fix")) {
		return xanT18aFixSplit(sv, st)
	} else if pairp(c) {
		__xar_case_k := alHead(c)
		switch __xar_case_k {
		case alSym("pk"):
			return xanT18aPredSplit(nth(1, c), sv, k, st)
		case alSym("symlit"):
			return xanT18aEqSplit(sv, alHead(alTail(c)), st)
		case alSym("opt"):
			return xanT18aSplit2(alSym("nilc"), alHead(alTail(c)), ty, sv, k, st)
		case alSym("or"):
			return xanT18aSplitOr(alTail(c), ty, sv, k, []any{st}, nil)
		default:
			return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty), " against a value of kind ", alStr(k)))
		}
	} else {
		__xar_case_k := c
		switch __xar_case_k {
		case alSym("int"):
			return xanT18aPredSplit(alSym("numberp"), sv, k, st)
		case alSym("float"):
			return xanT18aPredSplit(alSym("f64p"), sv, k, st)
		case alSym("str"):
			return xanT18aPredSplit(alSym("stringp"), sv, k, st)
		case alSym("sym"):
			return xanT18aPredSplit(alSym("symbolp"), sv, k, st)
		case alSym("nilc"):
			return xanT18aPredSplit(alSym("null"), sv, k, st)
		case alSym("vec"):
			return xanT18aPredSplit(alSym("vecp"), sv, k, st)
		case alSym("map"):
			return xanT18aPredSplit(alSym("mapp"), sv, k, st)
		case alSym("list"):
			return xanT18aSplit2(alSym("nilc"), []any{alSym("pk"), alSym("pairp"), alSym("pair")}, ty, sv, k, st)
		case alSym("bool"):
			return xanT18aSplit2(alSym("nilc"), []any{alSym("symlit"), "t"}, ty, sv, k, st)
		case alSym("num"):
			return xanT18aSplit2(alSym("int"), alSym("float"), ty, sv, k, st)
		default:
			return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
		}
	}
}

// Runtime predicates whose kind-level verdicts can decide a union exactly.
// local
func xanT18aPreds() any {
	return []any{
		alSym("numberp"),
		alSym("stringp"),
		alSym("f64p"),
		alSym("symbolp"),
		alSym("null"),
		alSym("pairp"),
		alSym("vecp"),
		alSym("mapp"),
		alSym("pvecp"),
		alSym("i64-vecp"),
		alSym("i32-vecp"),
		alSym("u8-vecp"),
		alSym("f32-vecp"),
		alSym("f64-vecp"),
		alSym("pidp"),
		alSym("slicep"),
		alSym("strbufp"),
		alSym("ext-bytes-p"),
		alSym("mut-bytes-p"),
		alSym("functionp"),
	}
}

// Does `(op v)` with polarity `pol` select exactly the `yes` members (no member undecided either way)?
// local
func xanT18aExactP(op any, pol bool, ms any, vs any) bool {
	if (ms == nil) {
		return true
	} else if alEq(alHead(vs), alSym("maybe")) {
		return nil
	} else {
		p := xanPredKindMatch(op, alHead(ms))
		want := func() any { if alTruthy(pol) { return alEq(alHead(vs), alSym("yes")) }; return alEq(alHead(vs), alSym("no")) }()
		return ((!(alEq(p, alSym("maybe")))) &&
			alEq(alEq(p, alSym("yes")), want) &&
			alTruthy(xanT18aExactP(op, pol, alTail(ms), alTail(vs))))
	}
}

// First `(op . pol)` deciding the member verdicts exactly, or nil.
// local
func xanT18aFindPred(ops any, ms any, vs any) any {
	if (ops == nil) {
		return nil
	} else if alTruthy(xanT18aExactP(alHead(ops), true, ms, vs)) {
		return alCons(alHead(ops), true)
	} else if alTruthy(xanT18aExactP(alHead(ops), nil, ms, vs)) {
		return alCons(alHead(ops), nil)
	} else {
		return xanT18aFindPred(alTail(ops), ms, vs)
	}
}

// Members whose verdict is `yes`.
// local
func xanT18aYesMembers(ms any, vs any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if alEq(alHead(vs), alSym("yes")) {
		return xanT18aYesMembers(alTail(ms), alTail(vs), alCons(alHead(ms), acc))
	} else {
		return xanT18aYesMembers(alTail(ms), alTail(vs), acc)
	}
}

// The binder value of a state that passed a test, at kind `k`: a `union-narrow` view of the scrutinee's root
// term (so later narrowing peels it), carrying the fixnum range when `k` is `int`.
// local
func xanT18aNarrow(sv any, k any, st any) any {
	if alEq(k, alSym("null")) {
		return []any{sv, alSym("null"), st}
	} else {
		root := xanVcNarrowRootVid(sv, alAt(st, 1))
		ur := xanStApp(st, alCat("union-narrow:", alStr(k)), alCons(alSym("union-narrow"), k), []any{root}, k)
		s2 := func() any { if alEq(k, alSym("int")) { return xanStAssumeRange(alTail(ur), alHead(ur), xanFxMin(), xanFxMax()) }; return alTail(ur) }()
		return []any{alHead(ur), k, s2}
	}
}

// Narrowed binder values for every matched state.
// local
func xanT18aNarrowAll(sv any, k any, sts any, acc any) any {
	if (sts == nil) {
		return reverse(acc)
	} else {
		return xanT18aNarrowAll(sv, k, alTail(sts), alCons(xanT18aNarrow(sv, k, alHead(sts)), acc))
	}
}

// Split one state by type pattern class `c`: `(cons t (vec matched-values fall-states))` where each matched
// value is `(vec vid kind st)`. Static kinds decide what they can; an exact predicate narrows a union; anything
// else runs the class's own runtime test and gives the binder the class's natural kind.
func xanT18aTySplit(c any, ty any, sv any, sk0 any, st any) any {
	base := xanT18aBase(sk0)
	ms := xanT18aMembers(base)
	vs := xanListMap(
		func(m any) any {
			return xanT18aCm(c, m)
		},
		ms,
	)
	if alTruthy(xanListAllP(
		func(v any) any {
			return alEq(v, alSym("yes"))
		},
		vs,
	)) {
		return alCons(true, []any{[]any{[]any{sv, sk0, st}}, nil})
	} else if alTruthy(xanListAllP(
		func(v any) any {
			return alEq(v, alSym("no"))
		},
		vs,
	)) {
		return alCons(true, []any{nil, []any{st}})
	} else if alTruthy(xanListAnyP(
		func(m any) any {
			return xanT18aRecKindP(m)
		},
		ms,
	)) {
		return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty), " against a value of kind ", alStr(base), " (structural record member)"))
	} else {
		fp := xanT18aFindPred(xanT18aPreds(), ms, vs)
		if (!(fp == nil)) {
			return xanT18aTySplitPred(
				alHead(fp),
				alTail(fp),
				sv,
				base,
				xanMakeUnionKind(xanT18aYesMembers(ms, vs, nil)),
				st,
			)
		} else if alTruthy(xanT18aNominalMembersP(ms, vs)) {
			return xanT18aMemberSplit(sv, ms, vs, st)
		} else {
			return xanT18aTySplitCls(c, ty, sv, base, st)
		}
	}
}

// Members that are pairwise-disjoint runtime classes decided by the verdicts: distinct struct / data types and nil.
// local
func xanT18aNominalMembersP(ms any, vs any) bool {
	return (alTruthy(xanListAllP(
			func(v any) any {
				return (!(alEq(v, alSym("maybe"))))
			},
			vs,
		)) &&
		alTruthy(xanListAllP(
			func(m any) any {
				return (alEq(m, alSym("null")) ||
					(pairp(m) &&
						(alEq(alHead(m), alSym("struct")) || alEq(alHead(m), alSym("data"))) &&
						(alTail(alTail(m)) == nil) &&
						(!alTruthy(xanT18aRecKindP(m)))))
			},
			ms,
		)))
}

// Case split on which member a value of a union of disjoint nominal types holds: a member-index term keyed by the
// exact member list (a value holds exactly one of them), so a later test of the same scrutinee closes the split.
// local
func xanT18aMemberSplit(sv any, ms any, vs any, st any) any {
	root := xanVcNarrowRootVid(sv, alAt(st, 1))
	ir := xanStApp(
		st,
		alCat("t18a-member:", formatSexp(ms)),
		alSym("t18a-member"),
		[]any{root},
		alSym("int"),
	)
	return xanT18aMemberStates(sv, alHead(ir), ms, vs, 0, alTail(ir), nil, nil)
}

// One state per member: matched members bind the value narrowed to that member, the others fall through.
// local
func xanT18aMemberStates(sv any, mid int64, ms any, vs any, i int64, st any, macc any, facc any) any {
	if (ms == nil) {
		return xanLetOk((fp(xanVcPruneStates(reverse(facc), nil)))(), alCons(true, []any{reverse(macc), fp}))
	} else {
		si := xanStAddEqInt(st, xanLinAdd(xanLinVar(mid), xanLinConst((0 - i))))
		return xanLetOk(
			(pr(xanVcPruneStates([]any{si}, nil)))(),
			func() any {
				if (pr == nil) {
					return xanT18aMemberStates(sv, mid, alTail(ms), alTail(vs), alWrap((i + 1)), st, macc, facc)
				} else if alEq(alHead(vs), alSym("yes")) {
					return xanT18aMemberStates(
						sv,
						mid,
						alTail(ms),
						alTail(vs),
						alWrap((i + 1)),
						st,
						alCons(xanT18aNarrow(sv, alHead(ms), alHead(pr)), macc),
						facc,
					)
				} else {
					return xanT18aMemberStates(
						sv,
						mid,
						alTail(ms),
						alTail(vs),
						alWrap((i + 1)),
						st,
						macc,
						alCons(alHead(pr), facc),
					)
				}
			}(),
		)
	}
}

// Exact-predicate split: the matched side narrows to the `yes` members (an unchecked `bool` stays unvalidated);
// the rejected side is case-split on the runtime tags of the `no` members, so later arms can close it.
// local
func xanT18aTySplitPred(op any, pol bool, sv any, base any, nk any, st any) any {
	return xanLetOk(
		(r(xanT18aPredSplit(op, sv, base, st)))(),
		func() any {
			ms := func() any { if alTruthy(pol) { return alAt(r, 0) }; return alAt(r, 1) }()
			fs := func() any { if alTruthy(pol) { return alAt(r, 1) }; return alAt(r, 0) }()
			k := func() any { if alTruthy(xanBoolOrOptBoolP(nk)) { return xanUtdKind(nk) }; return nk }()
			tags := xanT18aNoTags(
				xanT18aMembers(base),
				xanListMap(
					func(m any) any {
						return xanT18aCmOrYes(op, pol, m)
					},
					xanT18aMembers(base),
				),
				nil,
			)
			return xanLetOk(
				(fs2(func() any { if (tags == nil) { return alCons(true, fs) }; return xanT18aTagSplit(sv, fs, tags, nil) }()))(),
				alCons(true, []any{xanT18aNarrowAll(sv, k, ms, nil), fs2}),
			)
		}(),
	)
}

// Membership of `m` on the rejected side of `(op v)` with polarity `pol`: `no` when the predicate selects it.
// local
func xanT18aCmOrYes(op any, pol bool, m any) any {
	p := alEq(xanPredKindMatch(op, m), alSym("yes"))
	if alEq(p, pol) {
		return alSym("yes")
	} else {
		return alSym("no")
	}
}

// Distinct runtime tags of the rejected members, or nil when one has none (then no case split is made).
// local
func xanT18aNoTags(ms any, vs any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if alEq(alHead(vs), alSym("yes")) {
		return xanT18aNoTags(alTail(ms), alTail(vs), acc)
	} else {
		tg := xanKindDisjointTag(alHead(ms))
		if (tg == nil) {
			return nil
		} else if alTruthy(member(tg, acc)) {
			return xanT18aNoTags(alTail(ms), alTail(vs), acc)
		} else {
			return xanT18aNoTags(alTail(ms), alTail(vs), alCons(tg, acc))
		}
	}
}

// One state per possible runtime tag of the value (a validated union holds one of its members' tags).
// local
func xanT18aTagSplit(sv any, sts any, tags any, acc any) any {
	if (sts == nil) {
		return xanVcPruneStates(reverse(acc), nil)
	} else {
		root := xanVcNarrowRootVid(sv, alAt(alHead(sts), 1))
		return xanT18aTagSplit(
			sv,
			alTail(sts),
			tags,
			xanRevAppend(
				xanListMap(
					func(tg any) any {
						return xanStAssertValTagEq(alHead(sts), root, tg)
					},
					tags,
				),
				acc,
			),
		)
	}
}

// Class-test split: the matched side gets the class's natural kind (its runtime test establishes it).
// local
func xanT18aTySplitCls(c any, ty any, sv any, base any, st any) any {
	nk := xanT18aNatKind(c)
	if (nk == nil) {
		return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty), " against a value of kind ", alStr(base)))
	} else {
		return xanLetOk(
			(r(xanT18aClsSplit(c, ty, sv, base, st)))(),
			alCons(true, []any{xanT18aSameInt(sv, base, xanT18aNarrowAll(sv, nk, alAt(r, 0), nil), nil), alAt(r, 1)}),
		)
	}
}

// A fixnum view of an exact-integer scrutinee equals it (LIA), as the `fixnump` narrowing of a typed `if` does.
// local
func xanT18aSameInt(sv any, base any, brs any, acc any) any {
	if (brs == nil) {
		return reverse(acc)
	} else if (alEq(alAt(alHead(brs), 1), alSym("int")) && alTruthy(xanIntKP(base))) {
		b := alHead(brs)
		return xanT18aSameInt(
			sv,
			base,
			alTail(brs),
			alCons([]any{
				alAt(b, 0),
				alSym("int"),
				xanStAddEqInt(alAt(b, 2), xanLinAdd(xanLinVar(alAt(b, 0)), xanLinVarC(sv, -1))),
			}, acc),
		)
	} else {
		return xanT18aSameInt(sv, base, alTail(brs), alCons(alHead(brs), acc))
	}
}

// Value kind of a map kind (`any` for a bare `map`).
// local
func xanT18aMapVk(k any) any {
	if (pairp(k) && alEq(alHead(k), alSym("map")) && pairp(alTail(k))) {
		return alTail(alTail(k))
	} else {
		return alSym("any")
	}
}

// True for a bare or parameterized map kind.
// local
func xanT18aMapKP(k any) bool {
	return (alEq(k, alSym("map")) || (pairp(k) && alEq(alHead(k), alSym("map"))))
}

// Map views of a scrutinee: `(cons t (vec rows fall-states))`, each row `(vec map-term value-kind st)`. A value
// that may not be a map is split on `mapp` first; a structural record (struct-encoded) fails closed.
// local
func xanT18aMapView(sv any, sk0 any, st any) any {
	base := xanT18aBase(sk0)
	ms := xanT18aMembers(base)
	maps := xanT18aFilter(
		func(m any) any {
			return xanT18aMapKP(m)
		},
		ms,
	)
	anyp := xanListAnyP(
		func(m any) any {
			return xanT18aOpaqueP(m)
		},
		ms,
	)
	if alTruthy(xanT18aMapKP(base)) {
		return alCons(true, []any{[]any{[]any{sv, xanT18aMapVk(base), st}}, nil})
	} else if alTruthy(xanListAnyP(
		func(m any) any {
			return xanT18aRecKindP(m)
		},
		ms,
	)) {
		return alCons(nil, alCat("Unmodelled record pattern on a structural record value of kind ", alStr(base), " (alien-verify models record patterns over map values)"))
	} else if ((maps == nil) && (!alTruthy(anyp))) {
		return alCons(true, []any{nil, []any{st}})
	} else {
		mk := func() any { if ((!alTruthy(anyp)) && (alTail(maps) == nil)) { return alHead(maps) }; return alSym("map") }()
		return xanLetOk(
			(r(xanT18aPredSplit(alSym("mapp"), sv, base, st)))(),
			alCons(true, []any{
				xanListMap(
					func(b any) any {
						return []any{alAt(b, 0), xanT18aMapVk(mk), alAt(b, 2)}
					},
					xanT18aNarrowAll(sv, mk, alAt(r, 0), nil),
				),
				alAt(r, 1),
			}),
		)
	}
}

// Keep the elements satisfying `pred`.
// local
func xanT18aFilter(pred any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return alCons(alHead(xs), xanT18aFilter(pred, alTail(xs)))
	} else {
		return xanT18aFilter(pred, alTail(xs))
	}
}

// A member kind that says nothing about the runtime value (`any`, a type parameter or an unvalidated kind).
// local
func xanT18aOpaqueP(m any) bool {
	return (alEq(m, alSym("any")) ||
		(pairp(m) && alEq(alHead(m), alSym("tparam"))) ||
		alTruthy(xanUtdP(m)))
}

// Match a sub-pattern against one value on one state (field values are never trusted invariant carriers).
// local
func xanT18aSub(p any, vid any, k any, env any, st any, genv any) any {
	return xanVcMatchArmSts(p, vid, k, env, []any{st}, genv, nil, nil, nil, nil)
}

// Pending defaults of an arm, in written order, under a reserved environment key.
// local
func xanT18aPendKey() any {
	return alSym("__xt18a_pend")
}

// Rows `(vec env st present-count)` from matched `(env . st)` pairs.
// local
func xanT18aRows(ests any, cnt int64, acc any) any {
	if (ests == nil) {
		return acc
	} else {
		return xanT18aRows(
			alTail(ests),
			cnt,
			alCons([]any{alHead(alHead(ests)), alTail(alHead(ests)), cnt}, acc),
		)
	}
}

// One field on one row: probe presence (`map-has`, the same term user code reads) and the value, then apply the
// field's mode. Returns `(cons t (vec rows fall-states))`.
// local
func xanT18aFieldRow(k any, mode any, idx int64, sub any, mid any, vk any, row any, genv any) any {
	env := alAt(row, 0)
	cnt := alAt(row, 2)
	kr := xanStLit(alAt(row, 1), k, alSym("sym"))
	hr := xanStApp(alTail(kr), "map-has", alSym("map-has"), []any{mid, alHead(kr)}, alSym("bool"))
	vr := xanStApp(alTail(hr), "t18a-map-get", alSym("t18a-map-get"), []any{mid, alHead(kr)}, vk)
	s0 := alTail(vr)
	uk := xanUtdKind(vk)
	return xanLetOk(
		(ps(xanVcPruneStates([]any{xanStAddTne(s0, alHead(hr), xanStFalseId())}, nil)))(as(xanVcPruneStates([]any{xanStAddTeq(s0, alHead(hr), xanStFalseId())}, nil))),
		func() any {
			if alEq(mode, alSym("dflt")) {
				return alCons(true, []any{
					xanAppendFast(
						xanListMap(
							func(s any) any {
								return []any{
									func() any { if alEq(sub, alSym("_")) { return env }; return alPut(env, sub, alCons(alHead(vr), uk)) }(),
									s,
									alWrap((cnt + 1)),
								}
							},
							ps,
						),
						xanListMap(
							func(s any) any {
								return []any{
									alPut(env, xanT18aPendKey(), xanAppendFast(alMapGetOr(env, xanT18aPendKey(), nil), []any{alCons(sub, idx)})),
									s,
									cnt,
								}
							},
							as,
						),
					),
					nil,
				})
			} else {
				return xanT18aFieldSub(mode, sub, alHead(vr), uk, env, cnt, ps, as, genv)
			}
		}(),
	)
}

// Required / optional field: the sub-pattern runs on the present value; an absent optional key matches it
// against nil, an absent required key falls through.
// local
func xanT18aFieldSub(mode any, sub any, vid any, uk any, env any, cnt int64, ps any, as any, genv any) any {
	return xanLetOk(
		(pr(func() any { if (ps == nil) { return alCons(true, []any{nil, nil}) }; return xanT18aSub(sub, vid, uk, env, alHead(ps), genv) }()))(ar(func() any { if ((as == nil) || alEq(mode, alSym("req"))) { return alCons(true, []any{nil, nil}) }; return xanT18aSub(sub, xanStFalseId(), alSym("null"), env, alHead(as), genv) }())),
		alCons(true, []any{
			xanT18aRows(alAt(ar, 0), cnt, xanT18aRows(alAt(pr, 0), alWrap((cnt + 1)), nil)),
			xanAppendFast(
				alAt(pr, 1),
				xanAppendFast(
					alAt(ar, 1),
					func() any { if alEq(mode, alSym("req")) { return as }; return nil }(),
				),
			),
		}),
	)
}

// Apply one field to every row.
// local
func xanT18aFieldRows(f any, mid any, vk any, rows any, genv any, racc any, facc any) any {
	if (rows == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		spec := alHead(alTail(alHead(alTail(f))))
		return xanLetOk(
			(r(
				xanT18aFieldRow(
					nth(0, spec),
					nth(1, spec),
					nth(2, spec),
					nth(2, f),
					mid,
					vk,
					alHead(rows),
					genv,
				),
			))(),
			xanT18aFieldRows(
				f,
				mid,
				vk,
				alTail(rows),
				genv,
				xanAppendFast(racc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Apply the fields in written order (a nested record's probes run only on rows where its parent field matched).
// local
func xanT18aFields(fs any, mid any, vk any, rows any, genv any, facc any) any {
	if ((fs == nil) || (rows == nil)) {
		return alCons(true, []any{rows, facc})
	} else {
		return xanLetOk(
			(r(xanT18aFieldRows(alHead(fs), mid, vk, rows, genv, nil, nil)))(),
			xanT18aFields(alTail(fs), mid, vk, alAt(r, 0), genv, xanAppendFast(facc, alAt(r, 1))),
		)
	}
}

// Number of distinct literal keys a state's hypotheses prove present in map term `mid` (`map-has` terms
// recorded as not false): a sound lower bound on the map's length.
// local
func xanT18aKnownKeys(mid any, st any) any {
	return xanProperListLen(xanT18aKnownLoop(mid, alAt(st, 1), alAt(st, 5), nil))
}

// Loop of xan-t18a-known-keys over the term-disequality hypotheses.
// local
func xanT18aKnownLoop(mid any, terms any, tnes any, acc any) any {
	if (tnes == nil) {
		return acc
	} else {
		p := alHead(tnes)
		hid := func() any {
			if (alTail(p) == xanStFalseId()) {
				return alHead(p)
			} else if (alHead(p) == xanStFalseId()) {
				return alTail(p)
			} else {
				return -1
			}
		}()
		d := func() any { if alHas(terms, hid) { return alGet(terms, hid) }; return nil }()
		kid := func() any {
			if ((!(d == nil)) &&
				alEq(alAt(d, 0), alSym("app")) &&
				alEq(alAt(d, 1), alSym("map-has")) &&
				pairp(alAt(d, 2)) &&
				(alHead(alAt(d, 2)) == mid) &&
				pairp(alTail(alAt(d, 2))) &&
				alTruthy(xanT18aLitSymTermP(alHead(alTail(alAt(d, 2))), terms))) {
				return alHead(alTail(alAt(d, 2)))
			} else {
				return nil
			}
		}()
		return xanT18aKnownLoop(
			mid,
			terms,
			alTail(tnes),
			func() any { if ((kid == nil) || alTruthy(member(kid, acc))) { return acc }; return alCons(kid, acc) }(),
		)
	}
}

// True for a hash-consed symbol literal term (distinct ids are distinct symbols).
// local
func xanT18aLitSymTermP(tid any, terms any) bool {
	d := func() any { if alHas(terms, tid) { return alGet(terms, tid) }; return nil }()
	return ((!(d == nil)) &&
		alEq(alAt(d, 0), alSym("app")) &&
		pairp(alAt(d, 1)) &&
		alEq(alHead(alAt(d, 1)), alSym("lit")) &&
		symbolp(alTail(alAt(d, 1))) &&
		(!(alTail(alAt(d, 1)) == nil)) &&
		alEq(alAt(d, 3), alSym("sym")))
}

// Closed record: the map's length equals the number of listed keys present on the row (and is at least the
// number of distinct keys the path already proves present).
// local
func xanT18aClosedRows(mid any, rows any, macc any, facc any) any {
	if (rows == nil) {
		return alCons(true, []any{macc, facc})
	} else {
		row := alHead(rows)
		cnt := alAt(row, 2)
		lr := xanStApp(alAt(row, 1), "t18a-map-len", alSym("t18a-map-len"), []any{mid}, alSym("int"))
		lid := alHead(lr)
		s1 := xanStAddLe(
			alTail(lr),
			xanLinAdd(xanLinVarC(lid, -1), xanLinConst(xanT18aKnownKeys(mid, alTail(lr)))),
		)
		return xanLetOk(
			(mp(
				xanVcPruneStates(
					[]any{xanStAddEqInt(s1, xanLinAdd(xanLinVar(lid), xanLinConst((0 - cnt))))},
					nil,
				),
			))(
				fp(
					xanVcPruneStates(
						[]any{
							xanStAddLe(s1, xanLinAdd(xanLinVar(lid), xanLinConst((1 - cnt)))),
							xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1), xanLinConst((cnt + 1)))),
						},
						nil,
					),
				),
			),
			xanT18aClosedRows(
				mid,
				alTail(rows),
				xanAppendFast(
					macc,
					xanListMap(
						func(s any) any {
							return alCons(alAt(row, 0), s)
						},
						mp,
					),
				),
				xanAppendFast(facc, fp),
			),
		)
	}
}

// A record pattern on one map view.
// local
func xanT18aRecRow(closed any, fs any, mv any, env any, genv any) any {
	return xanLetOk(
		(r(xanT18aFields(fs, alAt(mv, 0), alAt(mv, 1), []any{[]any{env, alAt(mv, 2), 0}}, genv, nil)))(),
		func() any {
			if alTruthy(closed) {
				return xanLetOk(
					(c(xanT18aClosedRows(alAt(mv, 0), alAt(r, 0), nil, nil)))(),
					alCons(true, []any{alAt(c, 0), xanAppendFast(alAt(r, 1), alAt(c, 1))}),
				)
			} else {
				return alCons(true, []any{
					xanListMap(
						func(row any) any {
							return alCons(alAt(row, 0), alAt(row, 1))
						},
						alAt(r, 0),
					),
					alAt(r, 1),
				})
			}
		}(),
	)
}

// A record pattern on every map view.
// local
func xanT18aRecViews(closed any, fs any, mvs any, env any, genv any, macc any, facc any) any {
	if (mvs == nil) {
		return alCons(true, []any{macc, facc})
	} else {
		return xanLetOk(
			(r(xanT18aRecRow(closed, fs, alHead(mvs), env, genv)))(),
			xanT18aRecViews(
				closed,
				fs,
				alTail(mvs),
				env,
				genv,
				xanAppendFast(macc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// True for a pattern this shard models (`__xt18a_end` is the typed-match fallthrough marker).
func xanT18aPatP(pat any) bool {
	return (alEq(pat, alSym("__xt18a_end")) ||
		alTruthy(xanT18aNewPatP(pat)) ||
		(pairp(pat) && alEq(alHead(pat), alSym("__xt18a_srec"))))
}

// Match a Wave-T18A pattern on one state: `(cons t (vec matched-(env . st) fall-states))` like xan-vc-match-pat.
func xanT18aVcMatchPat(pat any, sv any, sk0 any, env any, st any, genv any, trustInv any) any {
	if alEq(pat, alSym("__xt18a_end")) {
		return alCons(nil, "Match failure: a typed match falls through every arm on a reachable path (runtime error \"Match failure\")")
	} else if alEq(alHead(pat), alSym("__xt18a_ty")) {
		ty := alHead(alTail(alHead(alTail(pat))))
		return xanLetOk(
			(c(xanT18aTyClass(ty, genv)))(
				cs(xanT18aBoolCases(sv, sk0, st)),
				sp(xanT18aTySplitSts(c, ty, sv, sk0, cs, nil, nil)),
			),
			xanT18aTySubs(nth(2, pat), alAt(sp, 0), env, genv, trustInv, nil, alAt(sp, 1)),
		)
	} else if alEq(alHead(pat), alSym("__xt18a_srec")) {
		return xanT18aVcSrec(pat, sv, sk0, env, st, genv)
	} else {
		return xanLetOk(
			(mv(xanT18aMapView(sv, sk0, st)))(
				r(
					xanT18aRecViews(
						alEq(alHead(alHead(alTail(alHead(alTail(pat))))), alSym("closed")),
						alTail(alTail(pat)),
						alAt(mv, 0),
						env,
						genv,
						nil,
						nil,
					),
				),
			),
			alCons(true, []any{alAt(r, 0), xanAppendFast(alAt(mv, 1), alAt(r, 1))}),
		)
	}
}

// Type pattern split over several states: `(cons t (vec matched-values fall-states))` as `xan-t18a-ty-split`.
// local
func xanT18aTySplitSts(c any, ty any, sv any, sk0 any, sts any, macc any, facc any) any {
	if (sts == nil) {
		return alCons(true, []any{macc, facc})
	} else {
		return xanLetOk(
			(r(xanT18aTySplit(c, ty, sv, sk0, alHead(sts))))(),
			xanT18aTySplitSts(
				c,
				ty,
				sv,
				sk0,
				alTail(sts),
				xanAppendFast(macc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Case split of a validated scrutinee with a `bool` member (a validated `bool` is exactly `t` or `nil`): the value is
// `t` (symbol tag), `nil` (null tag) or, when other members remain, neither (tagged by those members when each has a
// disjoint tag), so the `t` and `nil` arms of a typed match each close their half. An unvalidated value is not split.
// local
func xanT18aBoolCases(sv any, sk0 any, st any) any {
	ms := func() any { if alTruthy(xanUtdP(sk0)) { return nil }; return xanT18aMembers(xanT18aBase(sk0)) }()
	if (!(alTruthy(member(alSym("bool"), ms)))) {
		return alCons(true, []any{st})
	} else {
		root := xanVcNarrowRootVid(sv, alAt(st, 1))
		others := xanT18aFilter(
			func(m any) any {
				return (!(alEq(m, alSym("bool"))))
			},
			ms,
		)
		tags := xanT18aNoTags(
			others,
			xanListMap(
				func(m any) any {
					return alSym("no")
				},
				others,
			),
			nil,
		)
		rest := xanT18aBoolNe(sv, root, st)
		rs := func() any {
			if (others == nil) {
				return nil
			} else if (tags == nil) {
				return []any{rest}
			} else {
				return xanListMap(
					func(tg any) any {
						return xanStAssertValTagEq(rest, root, tg)
					},
					tags,
				)
			}
		}()
		return xanVcPruneStates(
			alCons(xanT18aBoolIs(sv, root, xanStTrueId(), 3, st), alCons(xanT18aBoolIs(sv, root, xanStFalseId(), 14, st), rs)),
			nil,
		)
	}
}

// State where the scrutinee (its narrowed view and root term alike, one runtime value) is the boolean term `b`.
// local
func xanT18aBoolIs(sv any, root any, b int64, tag int64, st any) any {
	return xanStAssertValTagEq(xanStAddTeq(xanStAddTeq(st, sv, b), root, b), root, tag)
}

// State where the scrutinee is neither `t` nor `nil`.
// local
func xanT18aBoolNe(sv any, root any, st any) any {
	s1 := xanStAddTne(xanStAddTne(st, sv, xanStTrueId()), sv, xanStFalseId())
	return xanStAddTne(xanStAddTne(s1, root, xanStTrueId()), root, xanStFalseId())
}

// The inner pattern of a type pattern on every narrowed value.
// A value narrowed to a data type is expanded into its variants first, as the ADT match does for its scrutinee.
// local
func xanT18aTySubs(p any, brs any, env any, genv any, trustInv any, macc any, facc any) any {
	if (brs == nil) {
		return alCons(true, []any{macc, facc})
	} else {
		b := alHead(brs)
		k := alAt(b, 1)
		adt := (pairp(k) && alEq(alHead(k), alSym("data")))
		return xanLetOk(
			(sts(func() any { if alTruthy(adt) { return xanVcExpandAdtSts(alAt(b, 0), k, []any{alAt(b, 2)}, genv, nil) }; return alCons(true, []any{alAt(b, 2)}) }()))(
				r(
					xanVcMatchArmSts(
						p,
						alAt(b, 0),
						k,
						env,
						sts,
						genv,
						nil,
						alAnd(trustInv, func() any { return (!alTruthy(xanUtdP(k))) }),
						nil,
						nil,
					),
				),
			),
			xanT18aTySubs(
				p,
				alTail(brs),
				env,
				genv,
				trustInv,
				xanAppendFast(macc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
func xanT18aDgP(g any) bool {
	return (pairp(g) &&
		alEq(alHead(g), alSym("__xt18a_dg")) &&
		pairp(alTail(g)) &&
		pairp(alHead(alTail(g))) &&
		alEq(alHead(alHead(alTail(g))), alSym("__xt18a_ds")))
}

// True when a clause guard is a real `:when` guard (not only the carrier of defaults).
func xanT18aRealGuardP(hasg any, g any) bool {
	return (alTruthy(hasg) && (!(alTruthy(xanT18aDgP(g)) && alEq(nth(2, g), true))))
}

// Guard phase of a match arm: phase 2 first (every pending default of each matched state, in written order,
// evaluated in the scope enclosing the match), then the real `:when` guard. Returns `(cons t (run . guard-false))`.
func xanT18aGuardEsts(hasg any, guard any, ests any, env any, genv any) any {
	if alTruthy(xanT18aDgP(guard)) {
		return xanLetOk(
			(e2(xanT18aRunDflts(ests, alTail(alHead(alTail(guard))), env, genv, nil)))(),
			func() any { if alEq(nth(2, guard), true) { return alCons(true, alCons(e2, nil)) }; return xanVcEvalGuardEsts(nth(2, guard), e2, genv, nil, nil) }(),
		)
	} else if alTruthy(xanListAnyP(
		func(es any) any {
			return alHas(alHead(es), xanT18aPendKey())
		},
		ests,
	)) {
		return alCons(nil, "Internal verifier error: record pattern defaults without their carrier guard")
	} else if alTruthy(hasg) {
		return xanVcEvalGuardEsts(guard, ests, genv, nil, nil)
	} else {
		return alCons(true, alCons(ests, nil))
	}
}

// Run the pending defaults of every matched state.
// local
func xanT18aRunDflts(ests any, ds any, env any, genv any, acc any) any {
	if (ests == nil) {
		return alCons(true, acc)
	} else {
		es := alHead(ests)
		pend := alMapGetOr(alHead(es), xanT18aPendKey(), nil)
		return xanLetOk(
			(r(
				xanT18aRunPend(
					pend,
					ds,
					env,
					[]any{alCons(alDel(alHead(es), xanT18aPendKey()), alTail(es))},
					genv,
				),
			))(),
			func() any { if (alWrap((xanProperListLen(acc) + xanProperListLen(r))) > 128) { return alCons(nil, "Verification failed: branch limit (128) exceeded") }; return xanT18aRunDflts(alTail(ests), ds, env, genv, xanAppendFast(acc, r)) }(),
		)
	}
}

// Evaluate pending defaults `(binder . index)` in order on every state, binding each result.
// local
func xanT18aRunPend(pend any, ds any, env any, ests any, genv any) any {
	if (pend == nil) {
		return alCons(true, ests)
	} else {
		return xanLetOk(
			(r(xanT18aEvalDflt(alHead(alHead(pend)), nth(alTail(alHead(pend)), ds), env, ests, genv, nil)))(),
			xanT18aRunPend(alTail(pend), ds, env, r, genv),
		)
	}
}

// One default on every state: evaluated with the enclosing environment, bound into the arm's environment.
// local
func xanT18aEvalDflt(b any, d any, env any, ests any, genv any, acc any) any {
	if (ests == nil) {
		return alCons(true, acc)
	} else {
		es := alHead(ests)
		return xanLetOk(
			(brs(xanVcEval(d, env, alTail(es), genv, nil)))(),
			xanT18aEvalDflt(
				b,
				d,
				env,
				alTail(ests),
				genv,
				xanAppendFast(
					acc,
					xanListMap(
						func(br any) any {
							return alCons(func() any { if alEq(b, alSym("_")) { return alHead(es) }; return alPut(alHead(es), b, alCons(alAt(br, 0), alAt(br, 1))) }(), alAt(br, 2))
						},
						brs,
					),
				),
			),
		)
	}
}

// A typed match carries the `__xt18a_end` arm (its static exhaustiveness belongs to the compiler's checker).
func xanT18aTypedClsP(cls any) bool {
	return (pairp(cls) &&
		alTruthy(xanListAnyP(
			func(cl any) any {
				return (pairp(cl) && alEq(alHead(cl), alSym("__xt18a_end")))
			},
			cls,
		)))
}

// Pattern heads the audit walks as structure: record, field and type encodings.
func xanT18aPatHeadP(hd any) bool {
	return (alEq(hd, alSym("__xt18a_rec")) ||
		alEq(hd, alSym("__xt18a_f")) ||
		alEq(hd, alSym("__xt18a_ty")) ||
		alEq(hd, alSym("__xt18a_srec")) ||
		alEq(hd, alSym("__xt18a_sf")))
}

// Expression heads of the synthetic default carrier.
func xanT18aExprHeadP(hd any) bool {
	return (alEq(hd, alSym("__xt18a_dg")) || alEq(hd, alSym("__xt18a_ds")))
}

// True when every arm of a match can run on a structural record scrutinee: record, type, wildcard and
// fallthrough-marker patterns only.
func xanT18aT15ArmsP(cls any) bool {
	return xanListAllP(
		func(cl any) any {
			return alAnd(
				pairp(cl),
				func() any {
					return func() any {
						p := alHead(cl)
						return alOr(
							alEq(p, alSym("_")),
							func() any {
								return alOr(alEq(p, alSym("__xt18a_end")), func() any { return xanT18aNewPatP(p) })
							},
						)
					}()
				},
			)
		},
		cls,
	)
}

// Wave-T15 delegation for `(match r ...)` on a record value `r`: record patterns are resolved against the record's
// declared fields (accessors, presence flags, closedness) and the arms are rewritten by the Wave-T15 walker.
func xanT18aT15Match(e any, sr any, wenv any, want any) any {
	rc := alAt(wenv, 1)
	cls := xanListMap(
		func(cl any) any {
			return alCons(xanT18aT15Pat(alHead(cl), alAt(sr, 2), rc), alTail(cl))
		},
		alTail(alTail(e)),
	)
	r := xanT15RwArms(cls, wenv, want, true, nil, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT15Ok(alCons(alSym("match"), alCons(alAt(sr, 1), alAt(r, 1))), xanT15JoinKinds(alAt(r, 2)))
	}
}

// Resolve one pattern against record shape `sname` (other patterns are kept).
// local
func xanT18aT15Pat(p any, sname string, rc any) any {
	if (pairp(p) && alEq(alHead(p), alSym("__xt18a_ty"))) {
		return []any{alSym("__xt18a_ty"), alHead(alTail(p)), xanT18aT15Pat(nth(2, p), sname, rc)}
	} else if (pairp(p) && alEq(alHead(p), alSym("__xt18a_rec")) && alHas(alAt(rc, 1), sname)) {
		ri := alGet(alAt(rc, 1), sname)
		fs := alTail(alTail(p))
		listed := xanListMap(
			func(f any) any {
				return alStr(alHead(alHead(alTail(alHead(alTail(f))))))
			},
			fs,
		)
		return alCons(alSym("__xt18a_srec"), alCons([]any{
			alSym("quote"),
			[]any{
				alEq(alHead(alHead(alTail(alHead(alTail(p))))), alSym("closed")),
				alAt(ri, 1),
				xanT18aT15Unlisted(ri, alAt(ri, 2), listed, nil),
			},
		}, xanListMap(
			func(f any) any {
				return xanT18aT15Field(f, ri, rc)
			},
			fs,
		)))
	} else {
		return p
	}
}

// Presence of every declared key a pattern does not list: `t` (required, always present), `(slot accessor)` (a
// never-nil optional key) or its flag accessor.
// local
func xanT18aT15Unlisted(ri any, fs any, listed any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alTruthy(member(alAt(alHead(fs), 0), listed)) {
		return xanT18aT15Unlisted(ri, alTail(fs), listed, acc)
	} else {
		return xanT18aT15Unlisted(
			ri,
			alTail(fs),
			listed,
			alCons(func() any {
				if alTruthy(alAt(alHead(fs), 1)) {
					return true
				} else if alTruthy(xanT15NonnilTyP(alAt(alHead(fs), 2))) {
					return []any{alSym("slot"), xanT15RecOp(alAt(ri, 0), xanT15Kfield(alAt(alHead(fs), 3)))}
				} else {
					return xanT15RecOp(alAt(ri, 0), xanT15Hfield(alAt(alHead(fs), 3)))
				}
			}(), acc),
		)
	}
}

// One field: `(__xt18a_sf (quote (k mode idx value-accessor presence-accessor)) sub)`; an undeclared key has no
// accessors, a required key no presence flag, and an optional key of a never-nil type is present exactly when its
// slot is non-nil (`slot`, the Wave-T15 get-or rule); a record sub-pattern of a record-typed field is resolved too.
// local
func xanT18aT15Field(f any, ri any, rc any) any {
	spec := alHead(alTail(alHead(alTail(f))))
	k := alStr(alHead(spec))
	fd := xanT18aT15FieldOf(alAt(ri, 2), k)
	kacc := func() any { if (fd == nil) { return nil }; return xanT15RecOp(alAt(ri, 0), xanT15Kfield(alAt(fd, 3))) }()
	hacc := func() any {
		if ((fd == nil) || alTruthy(alAt(fd, 1))) {
			return nil
		} else if alTruthy(xanT15NonnilTyP(alAt(fd, 2))) {
			return alSym("slot")
		} else {
			return xanT15RecOp(alAt(ri, 0), xanT15Hfield(alAt(fd, 3)))
		}
	}()
	fty := func() any { if (fd == nil) { return nil }; return alAt(fd, 2) }()
	sub := func() any { if (symbolp(fty) && (!(fty == nil)) && alHas(alAt(rc, 1), alStr(fty))) { return xanT18aT15Pat(nth(2, f), alStr(fty), rc) }; return nth(2, f) }()
	return []any{
		alSym("__xt18a_sf"),
		[]any{alSym("quote"), []any{alHead(spec), nth(1, spec), nth(2, spec), kacc, hacc}},
		sub,
	}
}

// Declared field of a record shape by key.
// local
func xanT18aT15FieldOf(fs any, k string) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alAt(alHead(fs), 0), k) {
		return alHead(fs)
	} else {
		return xanT18aT15FieldOf(alTail(fs), k)
	}
}

// Evaluate accessor `acc` on the scrutinee through a reserved binder, reusing the struct model's facts.
// local
func xanT18aAccEnv(sv any, sk any, env any) any {
	return alPut(env, alSym("__xt18a_s"), alCons(sv, sk))
}

// One resolved field on one row `(vec env st)`: returns `(cons t (vec rows fall-states))`.
// local
func xanT18aSfieldRow(spec any, sub any, sv any, sk any, rclosed bool, row any, genv any) any {
	env := alAt(row, 0)
	st := alAt(row, 1)
	mode := nth(1, spec)
	kacc := nth(3, spec)
	hacc := nth(4, spec)
	if ((kacc == nil) && (!alTruthy(rclosed))) {
		return alCons(nil, alCat("Unmodelled record pattern: key ", alStr(alHead(spec)), " is not declared by an open record type"))
	} else if (kacc == nil) {
		return xanT18aSfieldAbsent(spec, sub, env, st, genv)
	} else if alEq(hacc, alSym("slot")) {
		return xanT18aSfieldSlot(spec, sub, sv, sk, env, st, genv)
	} else {
		return xanLetOk(
			(pr(func() any { if (hacc == nil) { return alCons(true, alCons([]any{st}, nil)) }; return xanVcEvalCond([]any{hacc, alSym("__xt18a_s")}, xanT18aAccEnv(sv, sk, env), st, genv) }()))(
				vr(xanT18aSfieldPresent(spec, sub, sv, sk, env, alHead(pr), genv, nil, nil)),
				ar(xanT18aSfieldAbsentAll(spec, sub, env, alTail(pr), genv, nil, nil)),
			),
			alCons(true, []any{xanAppendFast(alAt(vr, 0), alAt(ar, 0)), xanAppendFast(alAt(vr, 1), alAt(ar, 1))}),
		)
	}
}

// Never-nil optional field: read the slot once; its nil side is the absent key, its non-nil side the present value.
// local
func xanT18aSfieldSlot(spec any, sub any, sv any, sk any, env any, st any, genv any) any {
	return xanLetOk(
		(brs(xanVcEval([]any{nth(3, spec), alSym("__xt18a_s")}, xanT18aAccEnv(sv, sk, env), st, genv, nil)))(vs(xanT18aViewsAll(brs, genv, nil))),
		func() any {
			nils := xanT18aFilter(
				func(v any) any {
					return alEq(alAt(v, 1), alSym("null"))
				},
				vs,
			)
			vals := xanT18aFilter(
				func(v any) any {
					return (!(alEq(alAt(v, 1), alSym("null"))))
				},
				vs,
			)
			return xanLetOk(
				(pr(xanT18aSfieldViews(nth(1, spec), sub, env, vals, genv, nil, nil)))(
					ar(
						xanT18aSfieldAbsentAll(
							spec,
							sub,
							env,
							xanListMap(
								func(v any) any {
									return alAt(v, 2)
								},
								nils,
							),
							genv,
							nil,
							nil,
						),
					),
				),
				alCons(true, []any{xanAppendFast(alAt(pr, 0), alAt(ar, 0)), xanAppendFast(alAt(pr, 1), alAt(ar, 1))}),
			)
		}(),
	)
}

// Non-nil views of every read branch.
// local
func xanT18aViewsAll(brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, acc)
	} else {
		return xanLetOk(
			(vs(xanT18aNonnullViews(alHead(brs), genv)))(),
			xanT18aViewsAll(alTail(brs), genv, xanAppendFast(acc, vs)),
		)
	}
}

// Present field on every state: read the value and match (or bind) the sub-pattern.
// local
func xanT18aSfieldPresent(spec any, sub any, sv any, sk any, env any, sts any, genv any, racc any, facc any) any {
	if (sts == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		return xanLetOk(
			(brs(
				xanVcEval(
					[]any{nth(3, spec), alSym("__xt18a_s")},
					xanT18aAccEnv(sv, sk, env),
					alHead(sts),
					genv,
					nil,
				),
			))(r(xanT18aSfieldBrs(nth(1, spec), sub, env, brs, genv, nil, nil))),
			xanT18aSfieldPresent(
				spec,
				sub,
				sv,
				sk,
				env,
				alTail(sts),
				genv,
				xanAppendFast(racc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Match or bind the sub-pattern on every read value branch; a nullable slot is split on `null` first so the
// non-nil side carries the narrowed kind (exact: a nil value simply matches the sub-pattern against nil).
// local
func xanT18aSfieldBrs(mode any, sub any, env any, brs any, genv any, racc any, facc any) any {
	if (brs == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		b := alHead(brs)
		return xanLetOk(
			(vs(xanT18aNonnullViews(b, genv)))(),
			xanLetOk(
				(r(xanT18aSfieldViews(mode, sub, env, vs, genv, nil, nil)))(),
				xanT18aSfieldBrs(
					mode,
					sub,
					env,
					alTail(brs),
					genv,
					xanAppendFast(racc, alAt(r, 0)),
					xanAppendFast(facc, alAt(r, 1)),
				),
			),
		)
	}
}

// Views `(vec vid kind st)` of a read value: itself, or for a nullable kind its nil and narrowed non-nil sides.
// local
func xanT18aNonnullViews(b any, genv any) any {
	if (!(alTruthy(xanOptKindP(xanStripUtd(alAt(b, 1)))))) {
		return alCons(true, []any{b})
	} else {
		env := alPut(map[any]any{}, alSym("__xt18a_v"), alCons(alAt(b, 0), alAt(b, 1)))
		return xanLetOk(
			(cr(xanVcEvalCond([]any{alSym("null"), alSym("__xt18a_v")}, env, alAt(b, 2), genv)))(),
			func() any {
				nn := xanVcNarrowNonnullEsts(
					[]any{alSym("null"), alSym("__xt18a_v")},
					nil,
					xanVcTagEnv(env, alTail(cr), nil),
				)
				return alCons(true, xanAppendFast(
					xanListMap(
						func(s any) any {
							return []any{xanStFalseId(), alSym("null"), s}
						},
						alHead(cr),
					),
					xanListMap(
						func(es any) any {
							bk := alGet(alHead(es), alSym("__xt18a_v"))
							return []any{alHead(bk), alTail(bk), alTail(es)}
						},
						nn,
					),
				))
			}(),
		)
	}
}

// Match or bind the sub-pattern on each value view.
// local
func xanT18aSfieldViews(mode any, sub any, env any, vs any, genv any, racc any, facc any) any {
	if (vs == nil) {
		return alCons(true, []any{racc, facc})
	} else if alEq(mode, alSym("dflt")) {
		b := alHead(vs)
		return xanT18aSfieldViews(
			mode,
			sub,
			env,
			alTail(vs),
			genv,
			alCons([]any{
				func() any { if alEq(sub, alSym("_")) { return env }; return alPut(env, sub, alCons(alAt(b, 0), alAt(b, 1))) }(),
				alAt(b, 2),
			}, racc),
			facc,
		)
	} else {
		b := alHead(vs)
		return xanLetOk(
			(r(xanVcMatchArmSts(sub, alAt(b, 0), alAt(b, 1), env, []any{alAt(b, 2)}, genv, nil, nil, nil, nil)))(),
			xanT18aSfieldViews(
				mode,
				sub,
				env,
				alTail(vs),
				genv,
				xanAppendFast(
					racc,
					xanListMap(
						func(es any) any {
							return []any{alHead(es), alTail(es)}
						},
						alAt(r, 0),
					),
				),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Absent field on every state.
// local
func xanT18aSfieldAbsentAll(spec any, sub any, env any, sts any, genv any, racc any, facc any) any {
	if (sts == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		return xanLetOk(
			(r(xanT18aSfieldAbsent(spec, sub, env, alHead(sts), genv)))(),
			xanT18aSfieldAbsentAll(
				spec,
				sub,
				env,
				alTail(sts),
				genv,
				xanAppendFast(racc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Absent field on one state: a required key falls through, an optional one matches nil, a default is pending.
// local
func xanT18aSfieldAbsent(spec any, sub any, env any, st any, genv any) any {
	mode := nth(1, spec)
	if alEq(mode, alSym("req")) {
		return alCons(true, []any{nil, []any{st}})
	} else if alEq(mode, alSym("dflt")) {
		return alCons(true, []any{
			[]any{
				[]any{
					alPut(env, xanT18aPendKey(), xanAppendFast(alMapGetOr(env, xanT18aPendKey(), nil), []any{alCons(sub, nth(2, spec))})),
					st,
				},
			},
			nil,
		})
	} else {
		return xanLetOk(
			(r(xanVcMatchArmSts(sub, xanStFalseId(), alSym("null"), env, []any{st}, genv, nil, nil, nil, nil)))(),
			alCons(true, []any{
				xanListMap(
					func(es any) any {
						return []any{alHead(es), alTail(es)}
					},
					alAt(r, 0),
				),
				alAt(r, 1),
			}),
		)
	}
}

// Apply one resolved field to every row.
// local
func xanT18aSfieldRows(f any, sv any, sk any, rclosed bool, rows any, genv any, racc any, facc any) any {
	if (rows == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		return xanLetOk(
			(r(
				xanT18aSfieldRow(
					alHead(alTail(alHead(alTail(f)))),
					nth(2, f),
					sv,
					sk,
					rclosed,
					alHead(rows),
					genv,
				),
			))(),
			xanT18aSfieldRows(
				f,
				sv,
				sk,
				rclosed,
				alTail(rows),
				genv,
				xanAppendFast(racc, alAt(r, 0)),
				xanAppendFast(facc, alAt(r, 1)),
			),
		)
	}
}

// Closed pattern on a closed record: every declared key the pattern does not list must be absent.
// local
func xanT18aUnlistedRows(accs any, sv any, sk any, rows any, genv any, facc any) any {
	if ((accs == nil) || (rows == nil)) {
		return alCons(true, []any{rows, facc})
	} else if alEq(alHead(accs), true) {
		return alCons(true, []any{
			nil,
			xanAppendFast(
				facc,
				xanListMap(
					func(r any) any {
						return alAt(r, 1)
					},
					rows,
				),
			),
		})
	} else if pairp(alHead(accs)) {
		return xanLetOk(
			(r(xanT18aSlotRows(alHead(alTail(alHead(accs))), sv, sk, rows, genv, nil, nil)))(),
			xanT18aUnlistedRows(alTail(accs), sv, sk, alAt(r, 0), genv, xanAppendFast(facc, alAt(r, 1))),
		)
	} else {
		return xanLetOk(
			(r(xanT18aFlagRows(alHead(accs), sv, sk, rows, genv, nil, nil)))(),
			xanT18aUnlistedRows(alTail(accs), sv, sk, alAt(r, 0), genv, xanAppendFast(facc, alAt(r, 1))),
		)
	}
}

// Split rows on a never-nil optional slot: nil (absent) rows continue, non-nil (present) ones fall through.
// local
func xanT18aSlotRows(kacc any, sv any, sk any, rows any, genv any, racc any, facc any) any {
	if (rows == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		row := alHead(rows)
		return xanLetOk(
			(brs(
				xanVcEval(
					[]any{kacc, alSym("__xt18a_s")},
					xanT18aAccEnv(sv, sk, alAt(row, 0)),
					alAt(row, 1),
					genv,
					nil,
				),
			))(vs(xanT18aViewsAll(brs, genv, nil))),
			xanT18aSlotRows(
				kacc,
				sv,
				sk,
				alTail(rows),
				genv,
				xanAppendFast(
					racc,
					xanListMap(
						func(v any) any {
							return []any{alAt(row, 0), alAt(v, 2)}
						},
						xanT18aFilter(
							func(v any) any {
								return alEq(alAt(v, 1), alSym("null"))
							},
							vs,
						),
					),
				),
				xanAppendFast(
					facc,
					xanListMap(
						func(v any) any {
							return alAt(v, 2)
						},
						xanT18aFilter(
							func(v any) any {
								return (!(alEq(alAt(v, 1), alSym("null"))))
							},
							vs,
						),
					),
				),
			),
		)
	}
}

// Split rows on a presence flag: absent rows continue, present ones fall through.
// local
func xanT18aFlagRows(hacc any, sv any, sk any, rows any, genv any, racc any, facc any) any {
	if (rows == nil) {
		return alCons(true, []any{racc, facc})
	} else {
		row := alHead(rows)
		return xanLetOk(
			(cr(
				xanVcEvalCond(
					[]any{hacc, alSym("__xt18a_s")},
					xanT18aAccEnv(sv, sk, alAt(row, 0)),
					alAt(row, 1),
					genv,
				),
			))(),
			xanT18aFlagRows(
				hacc,
				sv,
				sk,
				alTail(rows),
				genv,
				xanAppendFast(
					racc,
					xanListMap(
						func(s any) any {
							return []any{alAt(row, 0), s}
						},
						alTail(cr),
					),
				),
				xanAppendFast(facc, alHead(cr)),
			),
		)
	}
}

// A resolved record pattern on a structural record value (validated by its typed boundary).
func xanT18aVcSrec(pat any, sv any, sk0 any, env any, st any, genv any) any {
	spec := alHead(alTail(alHead(alTail(pat))))
	pclosed := nth(0, spec)
	rclosed := nth(1, spec)
	if (!alTruthy(xanT18aRecKindP(sk0))) {
		return alCons(nil, alCat("Unmodelled record pattern on a value of kind ", alStr(sk0), " (a structural record is expected)"))
	} else if (alTruthy(pclosed) && (!alTruthy(rclosed))) {
		return alCons(nil, "Unmodelled record pattern: a closed pattern on an open record type")
	} else {
		return xanLetOk(
			(r(xanT18aSfields(alTail(alTail(pat)), sv, sk0, rclosed, []any{[]any{env, st}}, genv, nil)))(c(func() any { if alTruthy(pclosed) { return xanT18aUnlistedRows(nth(2, spec), sv, sk0, alAt(r, 0), genv, nil) }; return alCons(true, []any{alAt(r, 0), nil}) }())),
			alCons(true, []any{
				xanListMap(
					func(row any) any {
						return alCons(alAt(row, 0), alAt(row, 1))
					},
					alAt(c, 0),
				),
				xanAppendFast(alAt(r, 1), alAt(c, 1)),
			}),
		)
	}
}

// Apply the resolved fields in written order.
// local
func xanT18aSfields(fs any, sv any, sk any, rclosed bool, rows any, genv any, facc any) any {
	if ((fs == nil) || (rows == nil)) {
		return alCons(true, []any{rows, facc})
	} else {
		return xanLetOk(
			(r(xanT18aSfieldRows(alHead(fs), sv, sk, rclosed, rows, genv, nil, nil)))(),
			xanT18aSfields(alTail(fs), sv, sk, rclosed, alAt(r, 0), genv, xanAppendFast(facc, alAt(r, 1))),
		)
	}
}

