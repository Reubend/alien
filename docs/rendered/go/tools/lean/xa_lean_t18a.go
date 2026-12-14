// [Alien pure view (go) | 87 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// A bindable name: a symbol other than nil and t.
// local
func xalT18aNameSymP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
}

// Lowercased name of a non-nil symbol, or "" for anything else.
// local
func xalT18aNm(x any) string {
	if (symbolp(x) && (!(x == nil))) {
		return stringDowncase(alStr(x))
	} else {
		return ""
	}
}

// True for one of the four reserved optional-binding form names.
func xalT18aBformP(x any) bool {
	s := xalT18aNm(x)
	return (alEqual(s, "if-some") ||
		alEqual(s, "when-some") ||
		alEqual(s, "if-match") ||
		alEqual(s, "when-match"))
}

// A bindable variable of a binding form: a name symbol that is not a keyword.
// local
func xalT18aVarP(x any) bool {
	return (alTruthy(xalT18aNameSymP(x)) && (!alTruthy(xalT15KwP(x))))
}

// Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
// local
func xalT18aFindRes(stk any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xalT18aFindRes(alTail(stk))
		} else {
			return xalT18aFindRes(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
		}
	} else if alTruthy(xalStrContainsP(xalT18aNm(alHead(stk)), "__xt18a_")) {
		return alHead(stk)
	} else {
		return xalT18aFindRes(alTail(stk))
	}
}

// Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
// local
func xalT18aPresentP(stk any) bool {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xalT18aPresentP(alTail(stk))
		} else {
			return xalT18aPresentP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
		}
	} else if alTruthy(func() any {
		s := xalT18aNm(alHead(stk))
		return alOr(
			alEqual(s, "record"),
			func() any {
				return alOr(alEqual(s, ":"), func() any { return xalT18aBformP(alHead(stk)) })
			},
		)
	}()) {
		return true
	} else {
		return xalT18aPresentP(alTail(stk))
	}
}

// Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
func xalT18aDesugar(forms any) any {
	rs := xalT18aFindRes([]any{forms})
	if (!(rs == nil)) {
		return alCons(nil, alCat("Reserved extractor name is not allowed in source: ", alStr(rs)))
	} else if (!alTruthy(xalT18aPresentP([]any{forms}))) {
		return alCons(true, xalT18aAdtPass(forms, xalT18aVariants(forms, map[any]any{})))
	} else {
		return xalLetOk(
			(fs(xalT18aDxList(forms, 0, nil)))(),
			xalT18aTyPass(
				xalT18aAdtPass(fs, xalT18aVariants(fs, map[any]any{})),
				xalT18aTyCtx(fs, map[any]any{}, map[any]any{}),
				nil,
				nil,
			),
		)
	}
}

// Rewrite every element of a list at gensym depth `d`.
// local
func xalT18aDxList(xs any, d int64, acc any) any {
	if (!pairp(xs)) {
		return alCons(true, xalAppendFast(reverse(acc), xs))
	} else {
		return xalLetOk((e(xalT18aDx(alHead(xs), d)))(), xalT18aDxList(alTail(xs), d, alCons(e, acc)))
	}
}

// Name a definition form binds, or nil.
// local
func xalT18aDefName(e any) any {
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
func xalT18aDx(e any, d int64) any {
	if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return alCons(true, e)
	} else if alEq(alHead(e), alSym("quote")) {
		return alCons(true, e)
	} else if alTruthy(xalT18aBformP(alHead(e))) {
		return xalLetOk((lo(xalT18aLowerBform(e, d)))(), xalT18aDx(lo, alWrap((d + 1))))
	} else if ((alTruthy(xalT15cDefHeadP(alHead(e))) || alEq(alHead(e), alSym("defmacro"))) &&
		alTruthy(xalT18aBformP(xalT18aDefName(e)))) {
		return alCons(nil, alCat("Cannot redefine builtin/special op '", xalT18aNm(xalT18aDefName(e)), "'"))
	} else if alEq(alHead(e), alSym("match")) {
		return xalT18aDxMatch(e, d)
	} else if (alEq(alHead(e), alSym("case")) && pairp(alTail(e))) {
		return xalLetOk(
			(k(xalT18aDx(alHead(alTail(e)), d)))(cls(xalT18aDxCase(alTail(alTail(e)), d, nil))),
			alCons(true, alCons(alSym("case"), alCons(k, cls))),
		)
	} else if alEq(alHead(e), alSym("->>")) {
		bad := xalT18aBadStep(alTail(e))
		if (bad == nil) {
			return xalT18aDxList(e, d, nil)
		} else {
			return alCons(nil, alCat("Invalid ->> step: ", formatSexp(bad)))
		}
	} else {
		return xalT18aDxList(e, d, nil)
	}
}

// `case` clauses: datums verbatim, bodies rewritten.
// local
func xalT18aDxCase(cls any, d int64, acc any) any {
	if (!pairp(cls)) {
		return alCons(true, reverse(acc))
	} else if (!(pairp(alHead(cls)) && alTruthy(xalProperListP(alHead(cls))))) {
		return xalT18aDxCase(alTail(cls), d, alCons(alHead(cls), acc))
	} else {
		return xalLetOk(
			(b(xalT18aDxList(alTail(alHead(cls)), d, nil)))(),
			xalT18aDxCase(alTail(cls), d, alCons(alCons(alHead(alHead(cls)), b), acc)),
		)
	}
}

// First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
// local
func xalT18aBadStep(steps any) any {
	if (!pairp(steps)) {
		return nil
	} else if (alTruthy(xalT18aBformP(alHead(steps))) ||
		(pairp(alHead(steps)) && alTruthy(xalT18aBformP(alHead(alHead(steps)))))) {
		return alHead(steps)
	} else {
		return xalT18aBadStep(alTail(steps))
	}
}

// Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
// local
func xalT18aGs(d int64, i int64) any {
	return alSym(alCat("__xt18a_g", alStr(d), "_", alStr(i)))
}

// Validate one binding-list entry `(x e)` or `((x T) e)`.
// local
func xalT18aBindOkP(b any) bool {
	return (pairp(b) &&
		alTruthy(xalProperListP(b)) &&
		(xalProperListLen(b) == 2) &&
		(alTruthy(xalT18aVarP(alHead(b))) ||
			(pairp(alHead(b)) &&
				alTruthy(xalProperListP(alHead(b))) &&
				(xalProperListLen(alHead(b)) == 2) &&
				alTruthy(xalT18aVarP(alHead(alHead(b)))))))
}

// Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
// local
func xalT18aParseBinds(b any, who string) any {
	msg := alCat(who, ": expected (var expr) or ((var expr) ...) with valid variable symbols")
	if (!(pairp(b) && alTruthy(xalProperListP(b)))) {
		return alCons(nil, msg)
	} else if symbolp(alHead(b)) {
		if alTruthy(xalT18aBindOkP(b)) {
			return alCons(true, []any{b})
		} else {
			return alCons(nil, msg)
		}
	} else if alTruthy(xalListAllP(
		func(x any) any {
			return xalT18aBindOkP(x)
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
func xalT18aNest(gs any, dflt any, inner any) any {
	if (gs == nil) {
		return inner
	} else {
		return []any{alSym("if"), []any{alSym("null"), alHead(gs)}, dflt, xalT18aNest(alTail(gs), dflt, inner)}
	}
}

// `let` binding each user binder (exactly as written, typed or not) to its gensym.
// local
func xalT18aUserLet(bs any, gs any, body any) any {
	return []any{alSym("let"), xalT18aZipBinds(bs, gs, nil), body}
}

// Pair binders with gensyms: `((lhs1 g1) ...)`.
// local
func xalT18aZipBinds(bs any, gs any, acc any) any {
	if ((bs == nil) || (gs == nil)) {
		return reverse(acc)
	} else {
		return xalT18aZipBinds(alTail(bs), alTail(gs), alCons([]any{alHead(alHead(bs)), alHead(gs)}, acc))
	}
}

// Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
// gensym is non-nil only when every earlier one was).
// local
func xalT18aLowerSome(bs any, then any, els any, d int64) any {
	gs := xalT18aGens(xalProperListLen(bs), d, 0, nil)
	inits := xalT18aInitsFull(bs, gs, nil, nil)
	lastG := alHead(reverse(gs))
	body := xalT18aNest(reverse(alTail(reverse(gs))), els, xalT18aUserLet(bs, gs, then))
	return []any{alSym("let*"), inits, []any{alSym("if"), []any{alSym("null"), lastG}, els, body}}
}

// Gensyms g0 .. g(n-1) at depth `d`.
// local
func xalT18aGens(n int64, d int64, i int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xalT18aGens(n, d, alWrap((i + 1)), alCons(xalT18aGs(d, i), acc))
	}
}

// Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
// local
func xalT18aInitsFull(bs any, gs any, pbs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		pgs := xalT18aTaken(gs, xalProperListLen(pbs))
		e := alHead(alTail(alHead(bs)))
		init := func() any { if (pbs == nil) { return e }; return xalT18aNest(pgs, nil, xalT18aUserLet(reverse(pbs), pgs, e)) }()
		return xalT18aInitsFull(
			alTail(bs),
			gs,
			alCons(alHead(bs), pbs),
			alCons([]any{nth(xalProperListLen(pbs), gs), init}, acc),
		)
	}
}

// First `n` elements of a list.
// local
func xalT18aTaken(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return nil
	} else {
		return alCons(alHead(xs), xalT18aTaken(alTail(xs), alWrap((n - 1))))
	}
}

// `(progn body ...)` or nil for an empty body.
// local
func xalT18aProgn(body any) any {
	if (body == nil) {
		return nil
	} else {
		return alCons(alSym("progn"), body)
	}
}

// Lower one binding form (contract section 5), with the expander's diagnostics.
// local
func xalT18aLowerBform(e any, d int64) any {
	s := xalT18aNm(alHead(e))
	n := xalProperListLen(e)
	if alEqual(s, "if-some") {
		if (n < 3) {
			return alCons(nil, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
		} else if (n > 4) {
			return alCons(nil, "if-some: expected at most 1 else expression")
		} else {
			return xalLetOk(
				(bs(xalT18aParseBinds(nth(1, e), "if-some")))(),
				alCons(true, xalT18aLowerSome(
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
			return xalLetOk(
				(bs(xalT18aParseBinds(nth(1, e), "when-some")))(),
				alCons(true, xalT18aLowerSome(bs, xalT18aProgn(alTail(alTail(e))), nil, d)),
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
				[]any{nth(1, e), xalT18aProgn(alTail(alTail(alTail(e))))},
				[]any{alSym("_"), nil},
			})
		}
	}
}

// Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
// local
func xalT18aPr(p any, ds any) any {
	return []any{true, p, ds}
}

// Failure result of the pattern rewrite.
// local
func xalT18aPbad(msg string) any {
	return []any{nil, msg, nil}
}

// The malformed-field diagnostic.
// local
func xalT18aBadField(it any) any {
	return xalT18aPbad(alCat("Match error: malformed record field pattern ", formatSexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
}

// The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
// local
func xalT18aTnilErr(it any, k string, nm string) any {
	return xalT18aPbad(alCat("Match error: record pattern pun ", formatSexp(it), " cannot bind ", nm, "; write (", k, " name)"))
}

// `t` or `nil` (also spelled as symbols), the literals that may never bind.
// local
func xalT18aTnilP(x any) bool {
	return ((x == nil) || alEq(x, true) || alEqual(xalT18aNm(x), "t") || alEqual(xalT18aNm(x), "nil"))
}

// Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
// local
func xalT18aRecItems(xs any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), nil)
	} else if alEqual(xalT18aNm(alHead(xs)), "&open") {
		if (alTail(xs) == nil) {
			return alCons(reverse(acc), true)
		} else {
			return nil
		}
	} else {
		return xalT18aRecItems(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
// local
func xalT18aParseField(it any) any {
	if (!(pairp(it) && alTruthy(xalProperListP(it)))) {
		return xalT18aBadField(it)
	} else {
		k := alHead(it)
		ks := xalT18aNm(k)
		n := xalProperListLen(it)
		opt2 := ((n >= 2) && alEqual(xalT18aNm(nth(1, it)), ":opt"))
		if (!alTruthy(xalT15KwP(k))) {
			return xalT18aPbad(alCat("Match error: record pattern key must be a keyword symbol, got ", formatSexp(k)))
		} else if (n == 1) {
			nm := alSub(ks, 1, alLen(ks))
			if (alEqual(nm, "t") || alEqual(nm, "nil")) {
				return xalT18aTnilErr(it, ks, nm)
			} else {
				return []any{true, []any{ks, alSym("req"), alSym(nm), nil}, nil}
			}
		} else if ((n == 2) && (!alTruthy(opt2))) {
			return []any{true, []any{ks, alSym("req"), nth(1, it), nil}, nil}
		} else if ((n == 3) && alTruthy(opt2)) {
			return []any{true, []any{ks, alSym("opt"), nth(2, it), nil}, nil}
		} else if ((n == 4) && alTruthy(opt2)) {
			x := nth(2, it)
			if alTruthy(xalT18aTnilP(x)) {
				return xalT18aTnilErr(it, ks, func() any { if (x == nil) { return "nil" }; return xalT18aNm(x) }())
			} else if symbolp(x) {
				return []any{true, []any{ks, alSym("dflt"), x, nth(3, it)}, nil}
			} else {
				return xalT18aPbad(alCat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"))
			}
		} else {
			return xalT18aBadField(it)
		}
	}
}

// A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
// so the model never compares an unvalidated map value against a literal directly.
// local
func xalT18aLitLower(p any) any {
	if stringp(p) {
		return []any{alSym("__xt18a_ty"), []any{alSym("quote"), alSym("str")}, p}
	} else if numberp(p) {
		return []any{
			alSym("__xt18a_ty"),
			[]any{
				alSym("quote"),
				func() any { if ((p >= -1152921504606846976) && (p <= 1152921504606846975)) { return alSym("i64") }; return alSym("int") }(),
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
func xalT18aRwFields(its any, inor bool, seen any, ds any, acc any) any {
	if (its == nil) {
		return []any{true, reverse(acc), ds}
	} else {
		fr := xalT18aParseField(alHead(its))
		if (alAt(fr, 0) == nil) {
			return fr
		} else {
			f := alAt(fr, 1)
			k := nth(0, f)
			mode := nth(1, f)
			if alHas(seen, k) {
				return xalT18aPbad(alCat("Match error: duplicate record pattern key ", k))
			} else if (alTruthy(inor) && alEq(mode, alSym("dflt"))) {
				return xalT18aPbad("Match error: record pattern defaults are not allowed inside an or pattern")
			} else if alEq(mode, alSym("dflt")) {
				enc := []any{
					alSym("__xt18a_f"),
					[]any{alSym("quote"), []any{alSym(k), alSym("dflt"), xalProperListLen(ds)}},
					nth(2, f),
				}
				return xalT18aRwFields(
					alTail(its),
					inor,
					alPut(seen, k, true),
					xalAppendFast(ds, []any{nth(3, f)}),
					alCons(enc, acc),
				)
			} else {
				sr := xalT18aRwPat(nth(2, f), inor, ds)
				if (alAt(sr, 0) == nil) {
					return sr
				} else {
					return xalT18aRwFields(
						alTail(its),
						inor,
						alPut(seen, k, true),
						alAt(sr, 2),
						alCons([]any{
							alSym("__xt18a_f"),
							[]any{alSym("quote"), []any{alSym(k), mode, 0}},
							xalT18aLitLower(alAt(sr, 1)),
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
func xalT18aRwPat(p any, inor bool, ds any) any {
	hn := func() any { if (pairp(p) && alTruthy(xalProperListP(p))) { return xalT18aNm(alHead(p)) }; return "" }()
	if alEqual(hn, "") {
		return xalT18aPr(p, ds)
	} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "__xan_float")) {
		return xalT18aPr(p, ds)
	} else if alEqual(hn, "record") {
		ir := xalT18aRecItems(alTail(p), nil)
		if (ir == nil) {
			return xalT18aPbad("Match error: &open must end a record pattern")
		} else {
			fr := xalT18aRwFields(alHead(ir), inor, map[any]any{}, ds, nil)
			if (alAt(fr, 0) == nil) {
				return fr
			} else {
				return xalT18aPr(
					alCons(alSym("__xt18a_rec"), alCons([]any{
						alSym("quote"),
						[]any{func() any { if alTruthy(alTail(ir)) { return alSym("open") }; return alSym("closed") }()},
					}, alAt(fr, 1))),
					alAt(fr, 2),
				)
			}
		}
	} else if alEqual(hn, ":") {
		if (!(xalProperListLen(p) == 3)) {
			return xalT18aPbad(alCat("Match error: type pattern expects (: pattern type), got ", formatSexp(p)))
		} else {
			sr := xalT18aRwPat(nth(1, p), inor, ds)
			if (alAt(sr, 0) == nil) {
				return sr
			} else {
				return xalT18aPr(
					[]any{alSym("__xt18a_ty"), []any{alSym("quote"), nth(2, p)}, alAt(sr, 1)},
					alAt(sr, 2),
				)
			}
		}
	} else {
		ar := xalT18aRwPatList(alTail(p), alOr(inor, func() any { return alEqual(hn, "or") }), ds, nil)
		if (alAt(ar, 0) == nil) {
			return ar
		} else {
			return xalT18aPr(alCons(alHead(p), alAt(ar, 1)), alAt(ar, 2))
		}
	}
}

// Rewrite a list of sub-patterns left to right.
// local
func xalT18aRwPatList(ps any, inor bool, ds any, acc any) any {
	if (ps == nil) {
		return []any{true, reverse(acc), ds}
	} else {
		r := xalT18aRwPat(alHead(ps), inor, ds)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT18aRwPatList(alTail(ps), inor, alAt(r, 2), alCons(alAt(r, 1), acc))
		}
	}
}

// Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
// local
func xalT18aPatSyms(p any, acc any) any {
	if (symbolp(p) && (!(p == nil))) {
		return alCons(p, acc)
	} else if (!(pairp(p) && alTruthy(xalProperListP(p)))) {
		return acc
	} else if alEq(alHead(p), alSym("quote")) {
		return acc
	} else {
		return xalT18aPatSymsList(alTail(p), acc)
	}
}

// xal-t18a-pat-syms over a list.
// local
func xalT18aPatSymsList(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xalT18aPatSymsList(alTail(ps), xalT18aPatSyms(alHead(ps), acc))
	}
}

// First symbol of an expression (outside quoted data) that is in `names`, or nil.
// local
func xalT18aMentions(stk any, names any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xalT18aMentions(alTail(stk), names)
		} else {
			return xalT18aMentions(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), names)
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(!(alEq(alHead(stk), alSym("_")))) &&
		alTruthy(member(alHead(stk), names))) {
		return alHead(stk)
	} else {
		return xalT18aMentions(alTail(stk), names)
	}
}

// True for a rewritten record or type pattern head.
func xalT18aNewPatP(p any) bool {
	return (pairp(p) && (alEq(alHead(p), alSym("__xt18a_rec")) || alEq(alHead(p), alSym("__xt18a_ty"))))
}

// Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
// rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
// local
func xalT18aDxArm(cl any, d int64) any {
	sr := xalSplitMatchClause(cl)
	if (alAt(sr, 0) == nil) {
		return []any{true, cl, nil}
	} else {
		pr := xalT18aRwPat(alAt(sr, 1), nil, nil)
		if (alAt(pr, 0) == nil) {
			return pr
		} else {
			ds := alAt(pr, 2)
			hit := xalT18aMentions([]any{ds}, xalT18aPatSyms(alAt(pr, 1), nil))
			if (!(hit == nil)) {
				return xalT18aPbad(alCat("Unmodelled record pattern default: a default names ", alStr(hit), ", a binder of its own arm (a default sees only the scope enclosing the match)"))
			} else {
				return xalT18aArmOut(alAt(pr, 1), ds, sr, d)
			}
		}
	}
}

// Rewrite the guard, body and defaults of a clause and assemble it.
// local
func xalT18aArmOut(pat any, ds any, sr any, d int64) any {
	gr := func() any { if alTruthy(alAt(sr, 2)) { return xalT18aDx(alAt(sr, 3), d) }; return alCons(true, true) }()
	br := xalT18aDxList(alAt(sr, 4), d, nil)
	dr := xalT18aDxList(ds, d, nil)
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
			xalT18aNewPatP(pat),
		}
	}
}

// Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
// runtime `Match failure` fallthrough.
// local
func xalT18aDxArms(cls any, d int64, typed bool, acc any) any {
	if (!pairp(cls)) {
		return alCons(true, reverse(func() any { if alTruthy(typed) { return alCons([]any{alSym("__xt18a_end"), nil}, acc) }; return acc }()))
	} else {
		r := xalT18aDxArm(alHead(cls), d)
		if (alAt(r, 0) == nil) {
			return alCons(nil, alAt(r, 1))
		} else {
			return xalT18aDxArms(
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
func xalT18aDxMatch(e any, d int64) any {
	if (!pairp(alTail(e))) {
		return alCons(true, e)
	} else {
		return xalLetOk(
			(s(xalT18aDx(alHead(alTail(e)), d)))(cls(xalT18aDxArms(alTail(alTail(e)), d, nil, nil))),
			alCons(true, alCons(alSym("match"), alCons(s, func() any {
				if alTruthy(xalT18aTypedClsP(cls)) {
					return xalListMap(
						func(cl any) any {
							return xalT18aLowerTop(cl)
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
func xalT18aVariants(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else if (!(pairp(alHead(forms)) && pairp(alTail(alHead(forms))))) {
		return xalT18aVariants(alTail(forms), acc)
	} else if alEqual(xalT18aNm(alHead(alHead(forms))), "module") {
		return xalT18aVariants(alTail(forms), xalT18aVariants(alTail(alTail(alHead(forms))), acc))
	} else if alEqual(xalT18aNm(alHead(alHead(forms))), "data") {
		dn := func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }()
		return xalT18aVariants(alTail(forms), xalT18aPutVariants(alTail(alTail(alHead(forms))), dn, acc))
	} else {
		return xalT18aVariants(alTail(forms), acc)
	}
}

// Record the variants of one data declaration.
// local
func xalT18aPutVariants(vs any, dn any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else if pairp(alHead(vs)) {
		return xalT18aPutVariants(alTail(vs), dn, alPut(acc, alHead(alHead(vs)), dn))
	} else if symbolp(alHead(vs)) {
		return xalT18aPutVariants(alTail(vs), dn, alPut(acc, alHead(vs), dn))
	} else {
		return xalT18aPutVariants(alTail(vs), dn, acc)
	}
}

// Data type of a top-level variant arm pattern, or nil.
// local
func xalT18aArmData(pat any, vars any) any {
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
func xalT18aAdtTypedP(cls any, vars any) bool {
	ds := xalT18aFilter(
		func(x any) any {
			return (!(x == nil))
		},
		xalT18aMap(
			func(cl any) any {
				if pairp(cl) {
					return xalT18aArmData(alHead(cl), vars)
				} else {
					return nil
				}
			},
			cls,
		),
	)
	return ((!(ds == nil)) &&
		(alTruthy(xalT18aAnyP(
				func(cl any) any {
					return (pairp(cl) && (alHead(cl) == nil))
				},
				cls,
			)) ||
			alTruthy(xalT18aAnyP(
				func(d any) any {
					return (!(alEq(d, alHead(ds))))
				},
				ds,
			))))
}

// Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
// typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
// local
func xalT18aAdtPass(e any, vars any) any {
	if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else if (alEq(alHead(e), alSym("match")) && pairp(alTail(e))) {
		cls := xalT18aMap(
			func(cl any) any {
				if pairp(cl) {
					return alCons(alHead(cl), xalT18aAdtPass(alTail(cl), vars))
				} else {
					return cl
				}
			},
			alTail(alTail(e)),
		)
		typed := alOr(xalT18aTypedClsP(cls), func() any { return xalT18aAdtTypedP(cls, vars) })
		cls2 := func() any {
			if (!alTruthy(typed)) {
				return cls
			} else if alTruthy(xalT18aTypedClsP(cls)) {
				return cls
			} else {
				return xalAppendFast(
					xalT18aMap(
						func(cl any) any {
							return xalT18aLowerTop(cl)
						},
						cls,
					),
					[]any{[]any{alSym("__xt18a_end"), nil}},
				)
			}
		}()
		return alCons(alSym("match"), alCons(xalT18aAdtPass(alHead(alTail(e)), vars), func() any {
			if alTruthy(typed) {
				return xalT18aMap(
					func(cl any) any {
						return xalT18aWrapVariant(cl, vars)
					},
					cls2,
				)
			} else {
				return cls2
			}
		}()))
	} else {
		return xalT18aMap(
			func(x any) any {
				return xalT18aAdtPass(x, vars)
			},
			e,
		)
	}
}

// A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
// local
func xalT18aWrapVariant(cl any, vars any) any {
	d := func() any { if pairp(cl) { return xalT18aArmData(alHead(cl), vars) }; return nil }()
	if (d == nil) {
		return cl
	} else {
		return alCons([]any{alSym("__xt18a_ty"), []any{alSym("quote"), d}, alHead(cl)}, alTail(cl))
	}
}

// Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
// local
func xalT18aLowerTop(cl any) any {
	if (pairp(cl) && (!(alEq(alHead(cl), alSym("__xt18a_end"))))) {
		return alCons(xalT18aLitLower(alHead(cl)), alTail(cl))
	} else {
		return cl
	}
}

// Type context of the pre-pass: `(vec aliases nominals)` over every declaration in the program (modules included):
// plain aliases map a name to its body, nominals map a struct or data name to its type-parameter count.
// local
func xalT18aTyCtx(forms any, aliases any, noms any) any {
	if (!pairp(forms)) {
		return []any{aliases, noms}
	} else if (!(pairp(alHead(forms)) && pairp(alTail(alHead(forms))))) {
		return xalT18aTyCtx(alTail(forms), aliases, noms)
	} else {
		f := alHead(forms)
		hd := xalT18aNm(alHead(f))
		nm := func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()
		np := func() any { if pairp(alHead(alTail(f))) { return xalProperListLen(alTail(alHead(alTail(f)))) }; return 0 }()
		if alEqual(hd, "module") {
			c := xalT18aTyCtx(alTail(alTail(f)), aliases, noms)
			return xalT18aTyCtx(alTail(forms), alAt(c, 0), alAt(c, 1))
		} else if (alEqual(hd, "type") && symbolp(alHead(alTail(f))) && pairp(alTail(alTail(f)))) {
			return xalT18aTyCtx(
				alTail(forms),
				alPut(aliases, xalT18aNm(alHead(alTail(f))), func() any { if alHas(aliases, xalT18aNm(alHead(alTail(f)))) { return alSym("__xt18a_dup") }; return nth(2, f) }()),
				noms,
			)
		} else if alTruthy(member(hd, []any{"struct", "defstruct", "data"})) {
			return xalT18aTyCtx(alTail(forms), aliases, alPut(noms, xalT18aNm(nm), np))
		} else {
			return xalT18aTyCtx(alTail(forms), aliases, noms)
		}
	}
}

// Builtin type names a type pattern tests directly.
// local
func xalT18aBuiltinTyP(s string) bool {
	return (!(member(
		s,
		[]any{
			"i64",
			"fixnum",
			"int",
			"integer",
			"num",
			"number",
			"f64",
			"float",
			"str",
			"string",
			"sym",
			"symbol",
			"bool",
			"boolean",
			"any",
			"val",
			"list",
			"vec",
			"vector",
			"map",
			"i64-vec",
			"i32-vec",
			"u8-vec",
			"f32-vec",
			"f64-vec",
		},
	) == nil))
}

// Expand and check a type pattern's type: `(cons t type)` over builtins, 0-arity declared nominals, quoted symbols
// and the `?` / `or` / container forms, or the fail-closed diagnostic.
// local
func xalT18aTyExp(ty any, ctx any, tps any, depth int64) any {
	s := xalT18aNm(func() any { if pairp(ty) { return alHead(ty) }; return ty }())
	if (depth > 16) {
		return alCons(nil, alCat("Match error: type pattern cannot test ", formatSexp(ty)))
	} else if (ty == nil) {
		return alCons(true, nil)
	} else if symbolp(ty) {
		if alTruthy(xalT18aBuiltinTyP(s)) {
			return alCons(true, ty)
		} else if alTruthy(member(s, []any{"fn", "function", "slice", "pid", "future", "strbuf", "pvec"})) {
			return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
		} else if alTruthy(member(ty, tps)) {
			return alCons(nil, alCat("Match error: type pattern cannot test ", formatSexp(ty)))
		} else if alHas(alAt(ctx, 1), s) {
			if (alGet(alAt(ctx, 1), s) == 0) {
				return alCons(true, ty)
			} else {
				return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
			}
		} else if alHas(alAt(ctx, 0), s) {
			return xalT18aAliasExp(ty, alGet(alAt(ctx, 0), s), ctx, tps, depth)
		} else {
			return alCons(nil, alCat("Match error: type pattern cannot test ", formatSexp(ty)))
		}
	} else if (!(pairp(ty) && alTruthy(xalProperListP(ty)))) {
		return alCons(nil, alCat("Match error: type pattern cannot test ", formatSexp(ty)))
	} else if (alEqual(s, "quote") &&
		(xalProperListLen(ty) == 2) &&
		(alEq(alHead(alTail(ty)), true) || alTruthy(xalT18aNameSymP(alHead(alTail(ty)))))) {
		return alCons(true, ty)
	} else if (alEqual(s, "?") && (xalProperListLen(ty) == 2)) {
		return xalLetOk(
			(x(xalT18aTyExp(alHead(alTail(ty)), ctx, tps, alWrap((depth + 1)))))(),
			alCons(true, []any{alSym("?"), x}),
		)
	} else if (alEqual(s, "or") && (xalProperListLen(ty) >= 3)) {
		return xalLetOk(
			(xs(xalT18aTyExpList(alTail(ty), ctx, tps, depth, nil)))(),
			alCons(true, alCons(alSym("or"), xs)),
		)
	} else if alTruthy(member(s, []any{"list", "vec", "tuple", "map"})) {
		return alCons(true, func() any { if alEqual(s, "tuple") { return alSym("vec") }; return alSym(s) }())
	} else {
		return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
	}
}

// xal-t18a-ty-exp over the members of an `or` type.
// local
func xalT18aTyExpList(tys any, ctx any, tps any, depth int64, acc any) any {
	if (tys == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(x(xalT18aTyExp(alHead(tys), ctx, tps, alWrap((depth + 1)))))(),
			xalT18aTyExpList(alTail(tys), ctx, tps, depth, alCons(x, acc)),
		)
	}
}

// Expand an alias body: a record or refined alias fails closed (a pattern tests only the runtime class, and
// alien-lean models record shapes only at typed boundaries), an ambiguous alias cannot be tested.
// local
func xalT18aAliasExp(ty any, body any, ctx any, tps any, depth int64) any {
	bh := func() any { if pairp(body) { return xalT18aNm(alHead(body)) }; return "" }()
	if alEq(body, alSym("__xt18a_dup")) {
		return alCons(nil, alCat("Match error: type pattern cannot test ", formatSexp(ty)))
	} else if (alEqual(bh, "record") || alEqual(bh, "!record")) {
		return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
	} else if (pairp(body) &&
		(xalProperListLen(body) >= 3) &&
		symbolp(alHead(alTail(body))) &&
		(!(alTruthy(member(
			bh,
			[]any{"or", "?", "list", "vec", "tuple", "map", "quote", "fn", "pid", "future", "pvec", "pair"},
		))))) {
		return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
	} else {
		r := xalT18aTyExp(body, ctx, tps, alWrap((depth + 1)))
		if alTruthy(alHead(r)) {
			return r
		} else if alTruthy(xalStrContainsP(alTail(r), "Unmodelled")) {
			return alCons(nil, alCat("Unmodelled type pattern ", formatSexp(ty)))
		} else {
			return r
		}
	}
}

// Type parameters a definition header declares (keywords such as `:where` and constraint lists excluded).
// local
func xalT18aDefTps(f any) any {
	if (pairp(alTail(f)) && pairp(alHead(alTail(f)))) {
		return xalT18aFilterSyms(alTail(alHead(alTail(f))), nil)
	} else {
		return nil
	}
}

// Plain symbols of a header tail, stopping at the first keyword.
// local
func xalT18aFilterSyms(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alTruthy(xalT15KwP(alHead(xs))) {
		return reverse(acc)
	} else if alTruthy(xalT18aNameSymP(alHead(xs))) {
		return xalT18aFilterSyms(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return xalT18aFilterSyms(alTail(xs), acc)
	}
}

// Prepend reversed list `rxs` onto `tail`, preserving improper dotted tails without tripping list guards.
// local
func xalT18aRevOnto(rxs any, tail any) any {
	if (rxs == nil) {
		return tail
	} else {
		return xalT18aRevOnto(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Rewrite every type pattern's type (inside its quote) through xal-t18a-ty-exp, tracking the enclosing type
// parameters; returns `(cons t forms)` or the first diagnostic.
// local
func xalT18aTyPass(e any, ctx any, tps any, acc any) any {
	if (!pairp(e)) {
		return alCons(true, xalT18aRevOnto(acc, e))
	} else {
		return xalLetOk(
			(x(xalT18aTyNode(alHead(e), ctx, tps)))(),
			xalT18aTyPass(alTail(e), ctx, tps, alCons(x, acc)),
		)
	}
}

// One node of xal-t18a-ty-pass.
// local
func xalT18aTyNode(e any, ctx any, tps any) any {
	if (!pairp(e)) {
		return alCons(true, e)
	} else if alEq(alHead(e), alSym("quote")) {
		return alCons(true, e)
	} else if (alEq(alHead(e), alSym("__xt18a_ty")) && (xalProperListLen(e) == 3)) {
		return xalLetOk(
			(ty(xalT18aTyExp(alHead(alTail(alHead(alTail(e)))), ctx, tps, 0)))(p(xalT18aTyNode(nth(2, e), ctx, tps))),
			alCons(true, []any{alSym("__xt18a_ty"), []any{alSym("quote"), ty}, p}),
		)
	} else if alTruthy(xalT15cDefHeadP(alHead(e))) {
		return xalT18aTyPass(e, ctx, xalAppendFast(xalT18aDefTps(e), tps), nil)
	} else {
		return xalT18aTyPass(e, ctx, tps, nil)
	}
}

// True for a pattern encoding this shard emits.
func xalT18aPatP(pat any) bool {
	return (pairp(pat) &&
		(alEq(alHead(pat), alSym("__xt18a_rec")) || alEq(alHead(pat), alSym("__xt18a_ty"))))
}

// Lean key of a record field key symbol.
// local
func xalT18aKey(k any) string {
	return alCat("(AVal.sym ", xalLeanStr(stringDowncase(alStr(k))), ")")
}

// `(aMapGet sv key)`, a field's value (nil when the key is absent).
// local
func xalT18aGet(sv string, k any) string {
	return alCat("(aMapGet ", sv, " ", xalT18aKey(k), ")")
}

// `(aMapHasB sv key)`, a field's presence.
// local
func xalT18aHas(sv string, k any) string {
	return alCat("(aMapHasB ", sv, " ", xalT18aKey(k), ")")
}

// The field specs `(k mode idx sub)` of a record pattern encoding.
// local
func xalT18aFields(pat any) any {
	return xalListMap(
		func(f any) any {
			sp := alHead(alTail(alHead(alTail(f))))
			return []any{nth(0, sp), nth(1, sp), nth(2, sp), nth(2, f)}
		},
		alTail(alTail(pat)),
	)
}

// Lean `Option Bool` test of a type pattern's runtime class (contract section 3); `i64` is aIsFix61, never `int`.
func xalT18aTyTest(ty any, sv string, vmap any, smap any) any {
	s := xalT18aNm(ty)
	if (ty == nil) {
		return alCat("(some (decide (", sv, " = AVal.nil)))")
	} else if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return alCat("(some (aTruth (aIsFix61 ", sv, ")))")
	} else if (alEqual(s, "int") || alEqual(s, "integer")) {
		return alCat("(some (aIsInt ", sv, "))")
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return alCat("(some (aIsNum ", sv, "))")
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return alCat("(some (aIsFloat ", sv, "))")
	} else if (alEqual(s, "str") || alEqual(s, "string")) {
		return alCat("(some (aIsStr ", sv, "))")
	} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
		return alCat("(some (aIsSym ", sv, "))")
	} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
		return alCat("(some (decide (", sv, " = aTrue) || decide (", sv, " = AVal.nil)))")
	} else if (alEqual(s, "any") || alEqual(s, "val")) {
		return "(some true)"
	} else if alEqual(s, "list") {
		return alCat("(some (aIsList ", sv, "))")
	} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
		return alCat("(some (aTruth (aVecP ", sv, ")))")
	} else if alEqual(s, "map") {
		return alCat("(some (aTruth (aMapP ", sv, ")))")
	} else if alTruthy(member(s, []any{"i64-vec", "i32-vec", "u8-vec", "f32-vec", "f64-vec"})) {
		return alCat("(some (aTruth (", alTail(assoc(
			s,
			[]any{
				alCons("i64-vec", "aI64VecP"),
				alCons("i32-vec", "aI32VecP"),
				alCons("u8-vec", "aU8VecP"),
				alCons("f32-vec", "aF32VecP"),
				alCons("f64-vec", "aF64VecP"),
			},
		)), " ", sv, ")))")
	} else if pairp(ty) {
		return xalT18aTyTestForm(ty, sv, vmap, smap)
	} else if ((!(smap == nil)) && alHas(smap, ty)) {
		return alCat("(some (", xalStructGuardPred(ty, alGet(smap, ty)), " ", sv, "))")
	} else if (!(xalT18aVariantTags(ty, vmap) == nil)) {
		return alCat("(some (", xalJoin(
			xalListMap(
				func(tg any) any {
					return alCat("aIsDataTag ", xalLeanStr(tg), " ", sv)
				},
				xalT18aVariantTags(ty, vmap),
			),
			" || ",
		), "))")
	} else {
		return "none"
	}
}

// Compound type tests: a quoted symbol, `(? T)` and `(or T ...)`.
// local
func xalT18aTyTestForm(ty any, sv string, vmap any, smap any) any {
	s := xalT18aNm(alHead(ty))
	if alEqual(s, "quote") {
		return alCat("(some (decide (", sv, " = ", xalEmitDatum(alHead(alTail(ty))), ")))")
	} else if alEqual(s, "?") {
		return alCat("(aPatOr (some (decide (", sv, " = AVal.nil))) ", xalT18aTyTest(alHead(alTail(ty)), sv, vmap, smap), ")")
	} else if alEqual(s, "or") {
		ts := xalListMap(
			func(x any) any {
				return xalT18aTyTest(x, sv, vmap, smap)
			},
			alTail(ty),
		)
		return xalFoldLeft("aPatOr", alTail(ts), alHead(ts))
	} else {
		return "none"
	}
}

// Data tags of every variant of data type `d` (by its declared name), or nil when `d` is not a data type.
// local
func xalT18aVariantTags(d any, vmap any) any {
	if (vmap == nil) {
		return nil
	} else {
		return xalT18aVtagsLoop(mapKeys(vmap), vmap, xalT18aNm(d), nil)
	}
}

// Loop of xal-t18a-variant-tags.
// local
func xalT18aVtagsLoop(ks any, vmap any, dn string, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		vi := alGet(vmap, alHead(ks))
		return xalT18aVtagsLoop(
			alTail(ks),
			vmap,
			dn,
			func() any { if alEqual(xalT18aNm(alAt(vi, 0)), dn) { return alCons(xalDataTag(alAt(vi, 0), alAt(vi, 1)), acc) }; return acc }(),
		)
	}
}

// Conditions of a record or type pattern, appended to the reversed accumulator like xal-aval-pat-conds.
func xalT18aPatConds(pat any, sv string, vmap any, smap any, acc any) any {
	if alEq(alHead(pat), alSym("__xt18a_ty")) {
		return xalAvalPatConds(
			nth(2, pat),
			sv,
			vmap,
			smap,
			alCons(xalT18aTyTest(alHead(alTail(alHead(alTail(pat)))), sv, vmap, smap), acc),
		)
	} else {
		fs := xalT18aFields(pat)
		acc1 := xalT18aFieldConds(fs, sv, vmap, smap, alCons(alCat("(some (aTruth (aMapP ", sv, ")))"), acc))
		if alEq(alHead(alHead(alTail(alHead(alTail(pat))))), alSym("closed")) {
			return alCons(alCat("(some (decide (aMapLenN ", sv, " = ", xalT18aCount(fs, sv), ")))"), acc1)
		} else {
			return acc1
		}
	}
}

// Field conditions in written order: presence for a required key, the sub-pattern over the value (nil when an
// optional key is absent), nothing for a defaulted field.
// local
func xalT18aFieldConds(fs any, sv string, vmap any, smap any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		k := nth(0, f)
		mode := nth(1, f)
		return xalT18aFieldConds(
			alTail(fs),
			sv,
			vmap,
			smap,
			func() any {
				if alEq(mode, alSym("dflt")) {
					return acc
				} else if alEq(mode, alSym("req")) {
					return xalAvalPatConds(
						nth(3, f),
						xalT18aGet(sv, k),
						vmap,
						smap,
						alCons(alCat("(some ", xalT18aHas(sv, k), ")"), acc),
					)
				} else {
					return xalAvalPatConds(nth(3, f), xalT18aGet(sv, k), vmap, smap, acc)
				}
			}(),
		)
	}
}

// Number of listed keys present, as a Lean Nat expression (a closed pattern requires it to equal the map's length).
// local
func xalT18aCount(fs any, sv string) string {
	if (fs == nil) {
		return "0"
	} else {
		return xalJoin(
			xalListMap(
				func(f any) any {
					return alCat("(if ", xalT18aHas(sv, alHead(f)), " then 1 else 0)")
				},
				fs,
			),
			" + ",
		)
	}
}

// Bindings of a record or type pattern: field values (a defaulted binder reads the value when present, else the
// arm's evaluated default `__xal_t18d<i>`).
func xalT18aPatBinds(pat any, sv string, vmap any, smap any, bnds any, bvs any) any {
	if alEq(alHead(pat), alSym("__xt18a_ty")) {
		return xalAvalPatBinds(nth(2, pat), sv, vmap, smap, bnds, bvs)
	} else {
		return xalT18aFieldBinds(xalT18aFields(pat), sv, vmap, smap, bnds, bvs)
	}
}

// Loop of xal-t18a-pat-binds over the fields.
// local
func xalT18aFieldBinds(fs any, sv string, vmap any, smap any, bnds any, bvs any) any {
	if (fs == nil) {
		return alCons(bnds, bvs)
	} else {
		f := alHead(fs)
		k := nth(0, f)
		sub := nth(3, f)
		if alEq(nth(1, f), alSym("dflt")) {
			return xalT18aFieldBinds(
				alTail(fs),
				sv,
				vmap,
				smap,
				func() any { if alEq(sub, alSym("_")) { return bnds }; return alCons(alCons(xalLeanVar(sub), alCat("(if ", xalT18aHas(sv, k), " then ", xalT18aGet(sv, k), " else __xal_t18d", alStr(nth(2, f)), ")")), bnds) }(),
				func() any { if alEq(sub, alSym("_")) { return bvs }; return alCons(sub, bvs) }(),
			)
		} else {
			r := xalAvalPatBinds(sub, xalT18aGet(sv, k), vmap, smap, bnds, bvs)
			return xalT18aFieldBinds(alTail(fs), sv, vmap, smap, alHead(r), alTail(r))
		}
	}
}

// Presence expressions `(idx . has-expr)` of every defaulted field of a pattern, in written depth-first order.
// local
func xalT18aDfltPresence(pat any, sv string, vmap any, smap any, acc any) any {
	if (!(pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat)))) {
		return acc
	} else if alEq(alHead(pat), alSym("__xt18a_ty")) {
		return xalT18aDfltPresence(nth(2, pat), sv, vmap, smap, acc)
	} else if alEq(alHead(pat), alSym("__xt18a_rec")) {
		return xalT18aDfltFields(xalT18aFields(pat), sv, vmap, smap, acc)
	} else if alEq(alHead(pat), alSym("quote")) {
		return acc
	} else if (alEq(alHead(pat), alSym("cons")) && (xalProperListLen(pat) == 3)) {
		return xalT18aDfltPresence(
			nth(2, pat),
			alCat("(aCdr ", sv, ")"),
			vmap,
			smap,
			xalT18aDfltPresence(nth(1, pat), alCat("(aCar ", sv, ")"), vmap, smap, acc),
		)
	} else if alEq(alHead(pat), alSym("list")) {
		return xalT18aDfltPresence(xalDesugarListPat(alTail(pat)), sv, vmap, smap, acc)
	} else if alEq(alHead(pat), alSym("vec")) {
		return xalT18aDfltVec(alTail(pat), sv, 0, vmap, smap, acc)
	} else if (((!(vmap == nil)) && alHas(vmap, alHead(pat))) ||
		((!(smap == nil)) && alHas(smap, alHead(pat)))) {
		return xalT18aDfltVec(alTail(pat), sv, 1, vmap, smap, acc)
	} else {
		return acc
	}
}

// xal-t18a-dflt-presence over vector, struct and variant slots.
// local
func xalT18aDfltVec(ps any, sv string, i int64, vmap any, smap any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xalT18aDfltVec(
			alTail(ps),
			sv,
			alWrap((i + 1)),
			vmap,
			smap,
			xalT18aDfltPresence(
				alHead(ps),
				alCat("(aVecRef ", sv, " (AVal.int ", alStr(i), "))"),
				vmap,
				smap,
				acc,
			),
		)
	}
}

// xal-t18a-dflt-presence over record fields (a nested record's defaults follow its parent field's).
// local
func xalT18aDfltFields(fs any, sv string, vmap any, smap any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		return xalT18aDfltFields(
			alTail(fs),
			sv,
			vmap,
			smap,
			func() any { if alEq(nth(1, f), alSym("dflt")) { return xalAppendFast(acc, []any{alCons(nth(2, f), xalT18aHas(sv, nth(0, f)))}) }; return xalT18aDfltPresence(nth(3, f), xalT18aGet(sv, nth(0, f)), vmap, smap, acc) }(),
		)
	}
}

// Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
func xalT18aDgP(g any) bool {
	return (pairp(g) &&
		alEq(alHead(g), alSym("__xt18a_dg")) &&
		pairp(alTail(g)) &&
		pairp(alHead(alTail(g))) &&
		alEq(alHead(alHead(alTail(g))), alSym("__xt18a_ds")))
}

// Clauses this shard emits itself: the typed-match fallthrough marker and arms carrying defaults.
func xalT18aClauseP(sr any) bool {
	return (alEq(alAt(sr, 1), alSym("__xt18a_end")) ||
		(alTruthy(alAt(sr, 2)) && alTruthy(xalT18aDgP(alAt(sr, 3)))))
}

// A typed match carries the `__xt18a_end` arm.
func xalT18aTypedClsP(cls any) bool {
	if (!pairp(cls)) {
		return nil
	} else if (pairp(alHead(cls)) && alEq(alHead(alHead(cls)), alSym("__xt18a_end"))) {
		return true
	} else {
		return xalT18aTypedClsP(alTail(cls))
	}
}

// Prepare a T18a default-carrying match arm as `(cons cond-str-or-nil arm-body)` without recursing on REST.
func xalT18aPrepClause(sr any, nf any, intVars any, tenv any, bvars any) any {
	pat := alAt(sr, 1)
	guard := alAt(sr, 3)
	ds := alTail(alHead(alTail(guard)))
	g := nth(2, guard)
	body := func() any { if (alAt(sr, 4) == nil) { return []any{nil} }; return alAt(sr, 4) }()
	vmap := xalTenvVmap(tenv)
	smap := xalTenvSmap(tenv)
	conds := reverse(xalAvalPatConds(pat, "__xal_m", vmap, smap, nil))
	bres := xalAvalPatBinds(pat, "__xal_m", vmap, smap, nil, nil)
	newBvs := xalAppendFast(alTail(bres), bvars)
	iv2 := xalRemoveSyms(alTail(bres), intVars)
	raw := xalEmitProgn(body, nf, iv2, tenv, newBvs)
	inner := func() any { if alEq(g, true) { return raw }; return alCat("(if aTruth ", xalEmitExpr(g, nf, iv2, tenv, newBvs), " then ", raw, " else __xal_fall ())") }()
	arm := xalT18aWrapDflts(
		xalT18aDfltPresence(pat, "__xal_m", vmap, smap, nil),
		ds,
		xalAvalWrapBindsRev(alHead(bres), inner),
		nf,
		intVars,
		tenv,
		bvars,
	)
	return alCons(func() any { if (conds == nil) { return nil }; return xalAvalJoinPatConds(conds) }(), arm)
}

// Emit a shard clause: the fallthrough marker yields `AVal.err "Match failure"`; an arm with defaults tests its
// pattern, then evaluates each absent default in written order in the scope enclosing the match (an `AVal.err`
// default is the arm's result, never a fallthrough), then binds, then runs the real guard and the body.
func xalT18aEmitClause(sr any, rest any, nf any, intVars any, tenv any, bvars any, isAdt any) any {
	if alEq(alAt(sr, 1), alSym("__xt18a_end")) {
		return "(AVal.err \"Match failure\")"
	} else {
		pr := xalT18aPrepClause(sr, nf, intVars, tenv, bvars)
		cstr := alHead(pr)
		arm := alTail(pr)
		nextStr := xalEmitMatchClauses(rest, nf, intVars, tenv, bvars, isAdt)
		return alCat("(let __xal_fall := fun (_ : Unit) => ", nextStr, "; ", func() any { if (cstr == nil) { return arm }; return xalMatchPatTestAs(cstr, arm, nextStr, "__xal_fall ()") }(), ")")
	}
}

// Wrap an arm in its defaults, first default outermost: `__xal_t18d<i>` is nil when the key is present (the default
// is never evaluated) and the default's value otherwise; an `AVal.err` default is returned as the arm's result.
// local
func xalT18aWrapDflts(pres any, ds any, inner string, nf any, intVars any, tenv any, bvars any) string {
	if (pres == nil) {
		return inner
	} else {
		p := alHead(pres)
		v := alCat("__xal_t18d", alStr(alHead(p)))
		return alCat("(let ", v, " := (if ", alTail(p), " then AVal.nil else ", xalEmitExpr(nth(alHead(p), ds), nf, intVars, tenv, bvars), "); ", "if aIsErr ", v, " then ", v, " else ", xalT18aWrapDflts(alTail(pres), ds, inner, nf, intVars, tenv, bvars), ")")
	}
}

// Expression heads of the synthetic default carrier (the purity audit walks their arguments as expressions).
func xalT18aExprHeadP(hd any) bool {
	return (alEq(hd, alSym("__xt18a_dg")) || alEq(hd, alSym("__xt18a_ds")))
}

// Keep the elements satisfying `pred`.
// local
func xalT18aFilter(pred any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return alCons(alHead(xs), xalT18aFilter(pred, alTail(xs)))
	} else {
		return xalT18aFilter(pred, alTail(xs))
	}
}

// True when some element satisfies `pred`.
// local
func xalT18aAnyP(pred any, xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return true
	} else {
		return xalT18aAnyP(pred, alTail(xs))
	}
}

// Untyped map (the pre-pass walks arbitrary source data).
// local
func xalT18aMap(f any, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(f(alHead(xs)), xalT18aMap(f, alTail(xs)))
	}
}

