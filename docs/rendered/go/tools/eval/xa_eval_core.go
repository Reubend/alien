// [Alien pure view (go) | 216 fns, 0 structs | 6 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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
func alApply(fn any, args any) any { _ = args; return fn }
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alReturnVal(v any) any { panic(v) }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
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

// List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names).
type XaeStrList = []string

// List of symbols (builtin names, parameter lists, symbol key lists).
type XaeSymList = []AlSym

// Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets).
type XaeStrSet = map[string]bool

// String-to-string lookup table (module privacy maps).
type XaeStrMap = map[string]string

// String-to-integer lookup table (module type-arity maps, macro gensym ownership maps).
type XaeStrIntMap = map[string]int64

// Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry).
type XaeSymMap = map[AlSym]any

// Pair of strings (module prefix and local name).
type XaeStrPair = struct{ Head string; Tail string }

// Lexical environment association list mapping bound symbols to runtime values.
type XaeLenv = []struct{ Head AlSym; Tail any }

// Token stream or iterative formatter work stack of tagged items (tag-code . payload).
type XaeTaggedList = []struct{ Head int64; Tail any }

// Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk.
type XaeCallable = func() []any

// Result pair from high-level try helpers: (ok-bool . value-or-error-msg).
type XaeTryRes = struct{ Head bool; Tail any }

// Polymorphic predicate function type used by higher-order list helpers.
type XaePred[A any] = func(A) bool

// Unforgeable marker tagging normal return values inside catch-return envelopes.
func xaeOkSentinel() any {
	return nil
}

// Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return.
func xaeRetSentinel() any {
	return nil
}

// Unforgeable marker tagging raised runtime errors across catch-return boundaries.
func xaeErrSentinel() any {
	return nil
}

// Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists.
func xaeMvSentinel() any {
	return nil
}

// Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards.
func xaeLamRetTag() any {
	return nil
}

// Unforgeable vector-slot-0 marker identifying interpreted future thunks.
func xaeFutureSentinel() any {
	return nil
}

// Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors.
func xaeRawStructTag() any {
	return nil
}

// Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors.
func xaeNanMapTag() any {
	return nil
}

// Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance.
func xaeMakeRawStruct(rkind AlSym, inner []any) []any {
	return []any{xaeRawStructTag, rkind, inner}
}

// Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors.
func xaeRawStructP(v any) bool {
	return (vecp(v) && (alLen(v) == 3) && alEq(alAt(v, 0), xaeRawStructTag))
}

// Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper.
func xaeRawStructRkind(v []any) AlSym {
	return alAt(v, 1)
}

// Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper.
func xaeRawStructInner(v []any) []any {
	return alAt(v, 2)
}

// Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN.
func xaeMakeNanMap(base map[any]any, nans []any) []any {
	return []any{xaeNanMapTag, base, nans}
}

// Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors.
func xaeNanMapP(v any) bool {
	return (vecp(v) && (alLen(v) == 3) && alEq(alAt(v, 0), xaeNanMapTag))
}

// Returns the non-NaN host map inside a wrapped nan-map.
func xaeNanMapBase(v []any) map[any]any {
	return alAt(v, 1)
}

// Returns the (key . val) list of NaN-key entries inside a wrapped nan-map.
func xaeNanMapEntries(v []any) []any {
	return alAt(v, 2)
}

// Recognizes any user map value (native host map or wrapped nan-map).
func xaeMapp(v any) bool {
	return (mapp(v) || alTruthy(xaeNanMapP(v)))
}

// Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps).
func xaeVecp(v any) bool {
	return (vecp(v) && (!alTruthy(xaeNanMapP(v))))
}

// Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps).
func xaePlainVecP(v any) bool {
	return (vecp(v) && (!alTruthy(xaeRawStructP(v))) && (!alTruthy(xaeNanMapP(v))))
}

// Returns the total entry count of a native host map or wrapped nan-map.
func xaeMapLenVal(m any) int64 {
	if alTruthy(xaeNanMapP(m)) {
		return alWrap((alLen(xaeNanMapBase(m)) + alLen(xaeNanMapEntries(m))))
	} else {
		return alLen(m)
	}
}

// Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec.
func xaeVecUnwrap(v []any) []any {
	if alTruthy(xaeRawStructP(v)) {
		return alAt(v, 2)
	} else {
		return v
	}
}

// Unwinds evaluation to the enclosing evaluator boundary with an error envelope.
func xaeRaise(msg string) any {
	alReturnVal(alCons(xaeErrSentinel, msg))
}

// Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
// exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
func xaeRaiseNonl(msg string) any {
	alReturnVal(alCons(xaeErrSentinel, []any{alSym("nonl"), msg}))
}

// Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper.
func xaeErrText(m any) any {
	if vecp(m) {
		return alAt(m, 1)
	} else {
		return m
	}
}

// Recognizes packed multi-value envelopes produced by (values ...) with 2+ results.
func xaeMvp(v any) bool {
	return (pairp(v) && alEq(alHead(v), xaeMvSentinel))
}

// Truncates a multi-value envelope to its primary (first) value for single-value contexts.
func xaeSingle(v any) any {
	if (pairp(v) && alEq(alHead(v), xaeMvSentinel)) {
		return alListHeadOr(alTail(v), nil)
	} else {
		return v
	}
}

// Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check).
func xaeFix61p(n any) any {
	return fixnump(n)
}

// Inline single-value extraction macro avoiding function-call overhead on non-pair values.
// macro
func xaeSingleM(v any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("_v#"), alUnquote(v))), alList(alSym("if"), alList(alSym("and"), alList(alSym("pairp"), alSym("_v#")), alList(alSym("eq"), alList(alSym("car"), alSym("_v#")), alSym("xae-mv-sentinel"))), alList(alSym("list-head-or"), alList(alSym("cdr"), alSym("_v#")), nil), alSym("_v#"))))
}

// Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression.
// macro
func xaeDepthLimitM(d any, genv any) any {
	return alQuasiquote(alList(alSym("and"), alList(alSym("fx>="), alUnquote(d), 2500), alList(alSym("or"), alList(alSym("fx>="), alUnquote(d), 12000), alList(alSym("at"), alUnquote(genv), 4))))
}

// Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range.
func xaeToFix61(n any) any {
	if alTruthy(xaeFix61p(n)) {
		return n
	} else {
		m := alMod(n, 2305843009213693952)
		if (m >= 1152921504606846976) {
			return (m - 2305843009213693952)
		} else {
			return m
		}
	}
}

// Interpreted closures and builtins are represented as native 0-arg pure closures
// returning a descriptor vector, so native functionp/vecp/pairp/mapp/pidp/eq/equal
// all behave with 100% exact parity without tag collisions or escaping effects.
// True when tail expression `e` cannot perform a tail call to a user closure (assuming hot builtins are unshadowed).
// local
func xaeExprNoTcP(e any) bool {
	if (!pairp(e)) {
		return true
	} else if (!symbolp(alHead(e))) {
		return nil
	} else {
		__xar_case_k := alHead(e)
		switch __xar_case_k {
		case alSym("+"), alSym("-"), alSym("*"), alSym("="), alSym("<"), alSym(">"), alSym("<="), alSym(">="), alSym("fx+"), alSym("fx-"), alSym("fx*"), alSym("fx="), alSym("fx<"), alSym("fx>"), alSym("fx<="), alSym("fx>="), alSym("f64+"), alSym("f64-"), alSym("cons"), alSym("car"), alSym("cdr"), alSym("cadr"), alSym("cddr"), alSym("list"), alSym("null"), alSym("not"), alSym("eq"), alSym("equal"), alSym("numberp"), alSym("symbolp"), alSym("pairp"), alSym("stringp"), alSym("quote"):
			return true
		case alSym("if"):
			return (pairp(alTail(e)) &&
				pairp(alTail(alTail(e))) &&
				alTruthy(xaeExprNoTcP(alHead(alTail(alTail(e))))) &&
				((alTail(alTail(alTail(e))) == nil) ||
					(pairp(alTail(alTail(alTail(e)))) &&
						(alTail(alTail(alTail(alTail(e)))) == nil) &&
						alTruthy(xaeExprNoTcP(alHead(alTail(alTail(alTail(e)))))))))
		default:
			return nil
		}
	}
}

// True when the last expression of implicit progn `body` cannot tail-call a user closure.
// local
func xaeBodyNoTcP(body any) bool {
	if (!pairp(body)) {
		return true
	} else if (alTail(body) == nil) {
		return xaeExprNoTcP(alHead(body))
	} else {
		return xaeBodyNoTcP(alTail(body))
	}
}

// Precomputes closure dispatch bitmask: bit0=has-contracts, bit1=has-ptypes, bit2=has-ret-type,
// bit4=is-variadic, bit6=has-length-guards, bit7=body-no-tail-call (bit3=typed-lambda, bit5=shadows-hot-bi).
func xaeCloFlags(reqs any, ens any, decs any, ptypes any, rt any, restIdx int64) int64 {
	f0 := func() any { if ((!(reqs == nil)) || (!(ens == nil)) || (!(decs == nil))) { return 1 }; return 0 }()
	f1 := func() any { if (!(ptypes == nil)) { return (f0 | 2) }; return f0 }()
	hasRt := ((!(rt == nil)) &&
		(alEqual(rt, "any") || alEqual(rt, "bool") || (!alTruthy(xaePtTrivialP(rt)))))
	f2 := func() any { if alTruthy(hasRt) { return (f1 | 4) }; return f1 }()
	f3 := func() any { if (restIdx >= 0) { return (f2 | 16) }; return f2 }()
	if (((!(ptypes == nil)) || alTruthy(hasRt)) &&
		(alTruthy(xaeT21SigHasLinP(ptypes, rt)) ||
			alTruthy(xaeT12AnyLenvarP(ptypes)) ||
			alTruthy(xaeT12LenvarPtP(rt)))) {
		return (f3 | 64)
	} else {
		return f3
	}
}

// Checks whether any symbol in a parameter or variable list shadows a hot builtin eligible for direct dispatch.
// local
func xaeAnyHotBiP(xs any) bool {
	if pairp(xs) {
		if (symbolp(alHead(xs)) && alTruthy(xaeHotBiP(alHead(xs)))) {
			return true
		} else {
			return xaeAnyHotBiP(alTail(xs))
		}
	} else if symbolp(xs) {
		return xaeHotBiP(xs)
	} else {
		return nil
	}
}

// Checks whether any lexical binding prefix between `nlenv` and `stop` shadows a hot builtin.
// local
func xaeLenvHasHotBiP(nlenv any, stop any) bool {
	if ((nlenv == nil) || alEq(nlenv, stop)) {
		return nil
	} else if (symbolp(alHead(alHead(nlenv))) && alTruthy(xaeHotBiP(alHead(alHead(nlenv))))) {
		return true
	} else {
		return xaeLenvHasHotBiP(alTail(nlenv), stop)
	}
}

// Marks `genv` slot 16 (`hot-redef`) when `sym` shadows a hot builtin so fast dispatch falls back cleanly.
// local
func xaeGenvMarkHotIf(sym AlSym, genv []any) []any {
	if ((xaeGenvHotRedef(genv) == 0) && alTruthy(xaeHotBiP(sym))) {
		return alNarrow[[]any](alPut(genv, 16, 1))
	} else {
		return genv
	}
}

// Builds an interpreted closure carrying contracts, type guards, and optional &rest index in a uniform 14-slot vector
// whose last slot is the declared capability mask the call narrows the capability context to (-1: no narrowing).
func xaeMakeCloTrc(params any, body any, lenv XaeLenv, genv []any, name any, reqs any, ens any, decs any, ptypes any, rt any, restIdx int64, caps any) XaeCallable {
	f0 := xaeCloFlags(reqs, ens, decs, ptypes, rt, restIdx)
	f1 := func() any { if (alTruthy(xaeAnyHotBiP(params)) || alTruthy(xaeLenvHasHotBiP(lenv, nil))) { return (f0 | 32) }; return f0 }()
	f2 := func() any { if ((!((f1 & 4) == 0)) && alTruthy(xaeBodyNoTcP(body))) { return (f1 | 128) }; return f1 }()
	desc := []any{
		alSym("xae-clo"),
		params,
		body,
		lenv,
		genv,
		name,
		reqs,
		ens,
		decs,
		ptypes,
		rt,
		f2,
		restIdx,
		caps,
	}
	return func() any {
		return desc
	}
}

// Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers).
func xaeMakeCloTr(params any, body any, lenv XaeLenv, genv []any, name any, reqs any, ens any, decs any, ptypes any, rt any, restIdx int64) XaeCallable {
	return xaeMakeCloTrc(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, restIdx, -1)
}

// Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards.
func xaeMakeCloT(params any, body any, lenv XaeLenv, genv []any, name any, reqs any, ens any, decs any, ptypes any, rt any) XaeCallable {
	return xaeMakeCloTr(params, body, lenv, genv, name, reqs, ens, decs, ptypes, rt, -1)
}

// Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
// code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
// keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
func xaeMakeLamClo(params any, body any, lenv XaeLenv, genv []any, ptypes any, rt any, restIdx int64) XaeCallable {
	f0 := xaeCloFlags(nil, nil, nil, ptypes, rt, restIdx)
	f1 := func() any { if (ptypes == nil) { return f0 }; return (f0 | 8) }()
	f2 := func() any { if (alTruthy(xaeAnyHotBiP(params)) || alTruthy(xaeLenvHasHotBiP(lenv, nil))) { return (f1 | 32) }; return f1 }()
	desc := []any{
		alSym("xae-clo"),
		params,
		body,
		lenv,
		genv,
		"<lambda>",
		nil,
		nil,
		nil,
		ptypes,
		rt,
		f2,
		restIdx,
		-1,
	}
	return func() any {
		return desc
	}
}

// Builds an interpreted closure with requires, ensures, and decreases contracts (no runtime type guards).
func xaeMakeCloCd(params any, body any, lenv XaeLenv, genv []any, name any, reqs any, ens any, decs any) XaeCallable {
	return xaeMakeCloT(params, body, lenv, genv, name, reqs, ens, decs, nil, nil)
}

// Builds an interpreted closure with requires/ensures contracts and no decreases or type guards.
func xaeMakeCloC(params any, body any, lenv XaeLenv, genv []any, name any, reqs any, ens any) XaeCallable {
	return xaeMakeCloCd(params, body, lenv, genv, name, reqs, ens, nil)
}

// Builds a plain interpreted closure with no contracts or runtime type annotations.
func xaeMakeClo(params any, body any, lenv XaeLenv, genv []any, name any) XaeCallable {
	return xaeMakeCloC(params, body, lenv, genv, name, nil, nil)
}

// Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity.
func xaeMakeBuiltin(bname AlSym) XaeCallable {
	desc := []any{alSym("xae-builtin"), bname}
	return func() any {
		return desc
	}
}

// Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
// `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
func xaeMakeRawCtor(params any, tag AlSym, rkind AlSym, ptypes any, genv []any, name any, reqs any) XaeCallable {
	desc := []any{alSym("xae-raw-ctor"), params, tag, rkind, ptypes, genv, name, reqs}
	return func() any {
		return desc
	}
}

// Wraps a thunk closure and memoization id in a future descriptor closure.
func xaeMakeFutureId(fid int64, val any) XaeCallable {
	desc := []any{xaeFutureSentinel, val, fid}
	return func() any {
		return desc
	}
}

// Wraps a restored or uncached thunk in a future descriptor closure with id -1.
func xaeMakeFuture(val any) XaeCallable {
	return xaeMakeFutureId(-1, val)
}

// Recognizes interpreted future objects without misclassifying ordinary closures.
func xaeFuturep(v any) bool {
	return (alTruthy(functionp(v)) &&
		alTruthy(func() any {
			desc := v()
			return (vecp(desc) && (alLen(desc) >= 2) && alEq(alAt(desc, 0), xaeFutureSentinel))
		}()))
}

// genv slots: bindings, node, peers, crashed, child, structs, stash, env-id, depth, contracts,
// pending return guards, future cache, barrier, try-depth, nest-try, arena-depth, hot-redef, map mode, capability context.
// Reads the global symbol-to-value binding map from evaluator state.
// local
func xaeGenvBindings(genv []any) XaeSymMap {
	return alAt(genv, 0)
}

// Reads the local distributed-actor node descriptor from evaluator state.
func xaeGenvNode(genv []any) any {
	return alAt(genv, 1)
}

// Reads the map of connected remote actor peer nodes from evaluator state.
func xaeGenvPeers(genv []any) map[any]any {
	return alAt(genv, 2)
}

// Reads the set of child actor pids that reported internal crash tags.
func xaeGenvCrashed(genv []any) map[any]any {
	return alAt(genv, 3)
}

// Returns whether this evaluator instance runs inside a spawned child actor thread.
func xaeGenvIsChild(genv []any) bool {
	return alAt(genv, 4)
}

// Reads the struct/ADT descriptor and type-declaration registry from evaluator state.
func xaeGenvStructs(genv []any) XaeSymMap {
	return alAt(genv, 5)
}

// Reads the selective-receive mailbox stash of unmatched actor messages.
func xaeGenvStash(genv []any) []any {
	return alAt(genv, 6)
}

// Reads the unique environment identity used to detect cross-environment closure calls.
func xaeGenvId(genv []any) any {
	return alAt(genv, 7)
}

// Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden.
func xaeGenvPureP(genv []any) bool {
	gid := xaeGenvId(genv)
	return (pairp(gid) && alEq(alHead(gid), alSym("pure-env")))
}

// Reads the current non-tail evaluation nesting depth for recursion-limit enforcement.
// local
func xaeGenvDepth(genv []any) int64 {
	return alAt(genv, 8)
}

// Reads whether --check-contracts runtime contract checking is enabled.
func xaeGenvCtr(genv []any) bool {
	return alAt(genv, 9)
}

// Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls.
func xaeGenvChk(genv []any) any {
	return alAt(genv, 10)
}

// Reads the (next-id . results-map) future memoization cache from evaluator state.
func xaeGenvFcache(genv []any) any {
	return alAt(genv, 11)
}

// 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body)
func xaeGenvBarrier(genv []any) bool {
	return alAt(genv, 12)
}

// Reads the current xa-try nesting depth from evaluator state (0 outside xa-try).
func xaeGenvTryDepth(genv []any) int64 {
	return alAt(genv, 13)
}

// Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable).
func xaeGenvNestTry(genv []any) int64 {
	return alAt(genv, 14)
}

// Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity).
func xaeGenvArenaDepth(genv []any) int64 {
	return alAt(genv, 15)
}

// Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths.
// local
func xaeGenvHotRedef(genv []any) int64 {
	return alAt(genv, 16)
}

// Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations.
// local
func xaeGenvPlainMapsP(genv []any) bool {
	return alEq(alAt(genv, 17), alSym("plain-maps"))
}

// Returns updated evaluator state with a replaced global binding map.
func xaeGenvWithBindings(genv []any, nb XaeSymMap) []any {
	return alNarrow[[]any](alPut(genv, 0, nb))
}

// Returns updated evaluator state with a replaced local distributed node descriptor.
func xaeGenvWithNode(genv []any, nn any) []any {
	return alNarrow[[]any](alPut(genv, 1, nn))
}

// Returns updated evaluator state with a replaced remote actor peer table.
func xaeGenvWithPeers(genv []any, np map[any]any) []any {
	return alNarrow[[]any](alPut(genv, 2, np))
}

// Returns updated evaluator state with a replaced crashed-child pid set.
func xaeGenvWithCrashed(genv []any, nc map[any]any) []any {
	return alNarrow[[]any](alPut(genv, 3, nc))
}

// Returns updated evaluator state with a replaced struct/ADT metadata registry.
func xaeGenvWithStructs(genv []any, ns XaeSymMap) []any {
	return alNarrow[[]any](alPut(genv, 5, ns))
}

// Returns updated evaluator state with a replaced selective-receive message stash.
func xaeGenvWithStash(genv []any, nst []any) []any {
	return alNarrow[[]any](alPut(genv, 6, nst))
}

// Returns updated evaluator state with a replaced non-tail recursion depth counter.
func xaeGenvWithDepth(genv []any, nd int64) []any {
	return alNarrow[[]any](alPut(genv, 8, nd))
}

// Returns updated evaluator state with contract-checking mode toggled.
func xaeGenvWithCtr(genv []any, nc bool) []any {
	return alNarrow[[]any](alPut(genv, 9, nc))
}

// Returns updated evaluator state with a replaced pending typed-return check frame.
func xaeGenvWithChk(genv []any, nck any) []any {
	return alNarrow[[]any](alPut(genv, 10, nck))
}

// Returns updated evaluator state with a replaced future memoization cache.
func xaeGenvWithFcache(genv []any, nfc any) []any {
	return alNarrow[[]any](alPut(genv, 11, nfc))
}

// Returns updated evaluator state with the parallel-task catch-return barrier flag updated.
func xaeGenvWithBarrier(genv []any, nb bool) []any {
	return alNarrow[[]any](alPut(genv, 12, nb))
}

// Returns updated evaluator state with a replaced xa-try nesting depth.
func xaeGenvWithTryDepth(genv []any, td int64) []any {
	return alNarrow[[]any](alPut(genv, 13, td))
}

// Returns updated evaluator state with a replaced native xa-try nestability cache flag.
func xaeGenvWithNestTry(genv []any, nt int64) []any {
	return alNarrow[[]any](alPut(genv, 14, nt))
}

// Returns updated evaluator state with the active with-arena nesting depth updated.
func xaeGenvWithArenaDepth(genv []any, nad int64) []any {
	return alNarrow[[]any](alPut(genv, 15, nad))
}

// Reads the running function's capability context (slot 18) without `vec-get-or` overhead.
func xaeGenvCaps(genv []any) int64 {
	if (alLen(genv) > 18) {
		return alAt(genv, 18)
	} else {
		return 767
	}
}

// Returns updated evaluator state with a replaced capability context.
func xaeGenvWithCaps(genv []any, c int64) []any {
	return alNarrow[[]any](alPut(genv, 18, c))
}

// Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames).
func xaeLenvFind[K any, V any](sym K, lenv []struct{ Head K; Tail V }) any {
	if (lenv == nil) {
		return nil
	} else {
		e0 := alHead(lenv)
		r1 := alTail(lenv)
		if alEq(alHead(e0), sym) {
			return e0
		} else if (r1 == nil) {
			return nil
		} else {
			e1 := alHead(r1)
			r2 := alTail(r1)
			if alEq(alHead(e1), sym) {
				return e1
			} else if (r2 == nil) {
				return nil
			} else {
				e2 := alHead(r2)
				r3 := alTail(r2)
				if alEq(alHead(e2), sym) {
					return e2
				} else if (r3 == nil) {
					return nil
				} else {
					e3 := alHead(r3)
					if alEq(alHead(e3), sym) {
						return e3
					} else {
						return xaeLenvFind(sym, alTail(r3))
					}
				}
			}
		}
	}
}

// Private missing-binding marker keeps bound nil distinct from an absent global.
func xaeUnboundSentinel() any {
	return nil
}

// Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
// impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
// internal dispatcher binding must not make a first-class trait method work here but not when compiled.
// local
func xaeChkNotTraitValue(sym AlSym, v any) any {
	if alEq(alAt(v(), 0), alSym("xae-trait-disp")) {
		return xaeRaise(alCat("Unbound variable: ", alStr(sym)))
	} else {
		return v
	}
}

// Resolves lexical and global bindings before falling back to the unbound t/nil constants and to the
// `<fn>__xat_<type>` specialization names the monomorphizer's naming contract publishes.
// local
func xaeEnvLookup(sym AlSym, lenv XaeLenv, genv []any) any {
	ent := xaeLenvFind(sym, lenv)
	if alTruthy(ent) {
		return alTail(ent)
	} else {
		v := alMapGetOr(xaeGenvBindings(genv), sym, xaeUnboundSentinel)
		if (!(alEq(v, xaeUnboundSentinel))) {
			return v
		} else if alEq(sym, true) {
			return true
		} else if alEq(sym, alSym("nil")) {
			return nil
		} else {
			spec := xaeXatSpecLookup(sym, genv)
			if (spec == nil) {
				return xaeRaise(alCat("Unbound symbol: ", alStr(sym)))
			} else {
				return spec
			}
		}
	}
}

// Returns t iff sym is one of the hot pure builtins eligible for unshadowed direct dispatch in xae-eval-special-d.
func xaeHotBiP(sym AlSym) bool {
	__xar_case_k := sym
	switch __xar_case_k {
	case alSym("="), alSym("-"), alSym("+"), alSym("*"), alSym("mod"), alSym("<"), alSym(">"), alSym("<="), alSym(">="), alSym("cons"), alSym("car"), alSym("cdr"), alSym("cadr"), alSym("cddr"), alSym("nth"), alSym("list"), alSym("apply"), alSym("funcall"), alSym("null"), alSym("not"), alSym("eq"), alSym("equal"), alSym("numberp"), alSym("symbolp"), alSym("pairp"), alSym("stringp"), alSym("map-get"), alSym("get"), alSym("map-put"), alSym("fx+"), alSym("fx-"), alSym("fx*"), alSym("fx="), alSym("fx<"), alSym("fx>"), alSym("fx<="), alSym("fx>="), alSym("f64+"), alSym("f64-"), alSym("byte"):
		return true
	default:
		return nil
	}
}

// Inserts or overwrites a top-level symbol binding in the threaded global environment, invalidating hot-builtin fast paths if needed.
func xaeEnvDefineGlobal(sym AlSym, val any, genv []any) []any {
	g1 := xaeGenvWithBindings(genv, alPut(xaeGenvBindings(genv), sym, val))
	if ((xaeGenvHotRedef(g1) == 0) && alTruthy(xaeHotBiP(sym))) {
		return alNarrow[[]any](alPut(g1, 16, 1))
	} else {
		return g1
	}
}

// Tests whether every element of a proper list satisfies a predicate (tail-recursive).
func xaeListAllP[A any](pred XaePred[A], xs []A) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xaeListAllP(pred, alTail(xs))
	} else {
		return nil
	}
}

// Tests whether any element of a proper list satisfies a predicate (tail-recursive).
func xaeListAnyP[A any](pred XaePred[A], xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return true
	} else {
		return xaeListAnyP(pred, alTail(xs))
	}
}

// Maps a function over a proper list using an accumulator (tail-recursive).
func xaeListMapAcc[A any, B any](f func(A) B, xs []A, acc []B) []B {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeListMapAcc(f, alTail(xs), alCons(f(alHead(xs)), acc))
	}
}

// Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails.
func xaeProperListLenLoop(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xaeProperListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Verifies a value is a proper list and returns its length, raising a formatted error otherwise.
func xaeCheckProperList(xs any, who string) int64 {
	n := xaeProperListLenLoop(xs, 0)
	if (n < 0) {
		return xaeRaise(alCat(who, ": expected proper list, got ", xaeFormatSexp(xs)))
	} else {
		return n
	}
}

// Maps a runtime value to the compiler-parity type name used in error diagnostics.
func xaeTypeName(v any) string {
	if (v == nil) {
		return "nil"
	} else if numberp(v) {
		return "integer"
	} else if pairp(v) {
		return "pair"
	} else if stringp(v) {
		return "string"
	} else if symbolp(v) {
		return "symbol"
	} else if alTruthy(xaeFuturep(v)) {
		return "object"
	} else if alTruthy(functionp(v)) {
		return "function"
	} else if f64p(v) {
		return "f64"
	} else if alTruthy(xaeNanMapP(v)) {
		return "map"
	} else if alTruthy(xaeRawStructP(v)) {
		return "struct"
	} else if vecp(v) {
		return "vec"
	} else if mapp(v) {
		return "map"
	} else if alTruthy(slicep(v)) {
		return "slice"
	} else if alTruthy(pidp(v)) {
		return "pid"
	} else if i64Vecp(v) {
		return "i64-vec"
	} else if f64Vecp(v) {
		return "f64-vec"
	} else if f32Vecp(v) {
		return "f32-vec"
	} else if i32Vecp(v) {
		return "i32-vec"
	} else if u8Vecp(v) {
		return "u8-vec"
	} else if alTruthy(strbufp(v)) {
		return "strbuf"
	} else {
		return "object"
	}
}

// Normalizes anonymous lambda/future/empty names to "function" for arity mismatch messages.
func xaeArityDisplayName(fnName any) string {
	if ((fnName == nil) ||
		alEqual(fnName, "") ||
		alEqual(fnName, "<lambda>") ||
		alEqual(fnName, "<future>")) {
		return "function"
	} else {
		return fnName
	}
}

// Raises an exact-arity mismatch error matching the compiled runtime's diagnostic format.
func xaeRaiseArity(fnName any, expected int64, got int64) any {
	return xaeRaise(alCat("Arity mismatch: ", xaeArityDisplayName(fnName), " expects ", alStr(expected), func() any { if (expected == 1) { return " argument, got " }; return " arguments, got " }(), alStr(got)))
}

// Raises a minimum-arity mismatch error for variadic callables like funcall and apply.
func xaeRaiseArityMin(fnName any, minN int64, got int64) any {
	return xaeRaise(alCat("Arity mismatch: ", xaeArityDisplayName(fnName), " expects at least ", alStr(minN), func() any { if (minN == 1) { return " argument, got " }; return " arguments, got " }(), alStr(got)))
}

// Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail.
func xaeLenGtP(xs any, lim int64) bool {
	if (lim <= 0) {
		return pairp(xs)
	} else if pairp(xs) {
		return xaeLenGtP(alTail(xs), alWrap((lim - 1)))
	} else {
		return nil
	}
}

// Enforces zero-argument arity for nullary builtins.
func xaeArity0(args any, name any) any {
	if (args == nil) {
		return nil
	} else {
		return xaeRaiseArity("function", 0, xaeProperListLenLoop(args, 0))
	}
}

// Enforces unary arity and extracts the single argument for 1-arg builtins.
func xaeArity1(args any, name any) any {
	if (pairp(args) && (alTail(args) == nil)) {
		return alHead(args)
	} else {
		return xaeRaiseArity("function", 1, xaeProperListLenLoop(args, 0))
	}
}

// Enforces binary arity for 2-arg builtins.
func xaeArity2(args any, name any) any {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		return args
	} else {
		return xaeRaiseArity("function", 2, xaeProperListLenLoop(args, 0))
	}
}

// Enforces ternary arity for 3-arg builtins.
func xaeArity3(args any, name any) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(alTail(alTail(alTail(args))) == nil)) {
		return args
	} else {
		return xaeRaiseArity("function", 3, xaeProperListLenLoop(args, 0))
	}
}

// Enforces 4-argument arity for 4-arg builtins.
func xaeArity4(args any, name any) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		pairp(alTail(alTail(alTail(args)))) &&
		(alTail(alTail(alTail(alTail(args)))) == nil)) {
		return args
	} else {
		return xaeRaiseArity("function", 4, xaeProperListLenLoop(args, 0))
	}
}

// Validates that a builtin argument is an integer (fixnum or BigInt).
func xaeExpectInt(v any, name any) any {
	if numberp(v) {
		return v
	} else {
		return xaeRaise("Expected integer")
	}
}

// Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity.
func xaeExpectIdx(v any, name any) any {
	if (numberp(v) && alTruthy(xaeFix61p(v))) {
		return v
	} else {
		return xaeRaise("Expected integer")
	}
}

// Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds.
func xaeExpectCidx(v any, name any) any {
	if (numberp(v) && alTruthy(xaeFix61p(v))) {
		return v
	} else {
		return xaeRaise("Index out of bounds")
	}
}

// Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error.
func xaeExpectI64(v any, name any) any {
	if alTruthy(xaeFix64p(v)) {
		return v
	} else if numberp(v) {
		return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
	} else {
		return xaeRaise(alCat("Type error: expected i64, got ", xaeTypeName(v)))
	}
}

// Validates that a builtin argument is a string.
func xaeExpectStr(v any, name any) any {
	if stringp(v) {
		return v
	} else {
		return xaeRaise("Expected string")
	}
}

// Validates that an argument is a vector, matching compiled runtime error messages per caller builtin.
func xaeExpectVec(v any, name any) any {
	if alTruthy(xaeVecp(v)) {
		return v
	} else if (alEqual(name, "vec-ref") || alEqual(name, "vec-set")) {
		return xaeRaise(alCat(name, " expects vec, got ", xaeTypeName(v)))
	} else if alEqual(name, "vec-len") {
		return xaeRaise("Index out of bounds")
	} else if alEqual(name, "pmap-vec") {
		return xaeRaise("Runtime type error")
	} else {
		return xaeRaise("Expected vector")
	}
}

// Validates that a builtin argument is a map.
func xaeExpectMap(v any, name any) any {
	if alTruthy(xaeMapp(v)) {
		return v
	} else {
		return xaeRaise("Expected map")
	}
}

// Validates that a builtin argument is an actor pid.
func xaeExpectPid(v any, name any) any {
	if alTruthy(pidp(v)) {
		return v
	} else {
		return xaeRaise("Expected pid")
	}
}

// Validates that a builtin argument is a byte slice.
func xaeExpectSlice(v any, name any) any {
	if alTruthy(slicep(v)) {
		return v
	} else {
		return xaeRaise("Expected slice")
	}
}

// Validates that an argument is numeric (f64 or integer) with caller-specific type error parity.
func xaeExpectF64num(v any, name any) any {
	if (f64p(v) || numberp(v)) {
		return v
	} else if (alEqual(name, "f64-vec-from-list") || alEqual(name, "f64-vec-set")) {
		return xaeRaise(alCat("expected an f64 value, got ", xaeTypeName(v)))
	} else {
		return xaeRaise("Expected integer")
	}
}

// Validates that a proper list contains only strings.
func xaeCheckStrList(xs any, who any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		xaeExpectStr(alHead(xs), who)
		return xaeCheckStrList(alTail(xs), who)
	} else {
		return xaeRaise(alCat(who, " expects proper list of strings"))
	}
}

// Validates string elements for >1030-arg string-append calls with compiler-parity diagnostics.
func xaeCheckStrListLong(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if stringp(alHead(xs)) {
			return xaeCheckStrListLong(alTail(xs))
		} else {
			return xaeRaise(alCat("string-append expects strings, got ", xaeTypeName(alHead(xs))))
		}
	} else {
		return xaeRaise("Expected string")
	}
}

// Validates that a proper list contains only symbols (used by export and macro forms).
func xaeCheckSymList(xs any, who any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if symbolp(alHead(xs)) {
			return xaeCheckSymList(alTail(xs), who)
		} else {
			return xaeRaise(alCat(who, " expects symbol, got ", xaeFormatSexp(alHead(xs))))
		}
	} else {
		return xaeRaise(alCat(who, " expects proper list of symbols"))
	}
}

// Maps escapable ASCII control/quote/backslash byte codes to their Lisp string-literal escapes.
func xaeEscChar(cc int64, ch string) string {
	__xar_case_k := cc
	switch __xar_case_k {
	case 92:
		return "\\\\"
	case 34:
		return "\\\""
	case 10:
		return "\\n"
	case 9:
		return "\\t"
	case 13:
		return "\\r"
	default:
		return ch
	}
}

// Tail-recursively scans string bytes and wraps the escaped text in double quotes.
func xaeEscLoop(s string, idx int64, lim int64, acc XaeStrList) string {
	if (idx >= lim) {
		return bytesConcat(reverse(alCons("\"", acc)))
	} else {
		cc := alAt(s, idx)
		rep := func() any { if ((cc == 92) || (cc == 34) || (cc == 10) || (cc == 9) || (cc == 13)) { return xaeEscChar(cc, "") }; return stringRef(s, idx) }()
		return xaeEscLoop(s, alWrap((idx + 1)), lim, alCons(rep, acc))
	}
}

// Formats a string as a double-quoted Lisp literal with standard backslash escapes.
func xaeEscapeStr(s string) string {
	return xaeEscLoop(s, 0, alLen(s), []any{"\""})
}

// Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax.
func xaeIsQuoteForm(v any) bool {
	return (pairp(v) && alEq(alHead(v), alSym("quote")) && pairp(alTail(v)) && (alTail(alTail(v)) == nil))
}

// Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr).
func xaeCollectList(cur any, acc []any) struct{ Head []any; Tail any } {
	if pairp(cur) {
		return xaeCollectList(alTail(cur), alCons(alHead(cur), acc))
	} else {
		return struct{ Head []any; Tail any }{Head: acc, Tail: cur}
	}
}

// Pushes reversed list elements separated by spaces onto the iterative formatter work stack.
func xaePushRevElems(relems []any, stk XaeTaggedList) XaeTaggedList {
	if (relems == nil) {
		return stk
	} else {
		s1 := alCons(alCons(1, alHead(relems)), stk)
		nxt := alTail(relems)
		if (nxt == nil) {
			return s1
		} else {
			return xaePushRevElems(nxt, alCons(alCons(0, " "), s1))
		}
	}
}

// Pushes vector elements in index order separated by spaces onto the iterative formatter stack.
func xaePushVecElems(v []any, idx int64, stk XaeTaggedList) XaeTaggedList {
	if (idx < 0) {
		return stk
	} else {
		s1 := alCons(alCons(1, alAt(v, idx)), stk)
		if (idx == 0) {
			return s1
		} else {
			return xaePushVecElems(v, alWrap((idx - 1)), alCons(alCons(0, " "), s1))
		}
	}
}

// Stack-driven iterative S-expression serializer matching native format-sexp plus #<fn>/#<future>.
func xaeFmtLoop(stk XaeTaggedList, out XaeStrList) string {
	if (stk == nil) {
		return bytesConcat(reverse(out))
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		tag := alHead(top)
		item := alTail(top)
		if (tag == 0) {
			return xaeFmtLoop(rem, alCons(item, out))
		} else if (item == nil) {
			return xaeFmtLoop(rem, alCons("nil", out))
		} else if symbolp(item) {
			return xaeFmtLoop(rem, alCons(xaStdSymRepr(alStr(item)), out))
		} else if numberp(item) {
			return xaeFmtLoop(rem, alCons(alStr(item), out))
		} else if stringp(item) {
			return xaeFmtLoop(rem, alCons(xaeEscapeStr(item), out))
		} else if alTruthy(xaeNanMapP(item)) {
			return xaeFmtLoop(rem, alCons(alCat("#<map:", alStr(xaeMapLenVal(item)), ">"), out))
		} else if alTruthy(xaeRawStructP(item)) {
			iv := xaeRawStructInner(item)
			n := alLen(iv)
			s1 := alCons(alCons(0, ")"), rem)
			s2 := xaePushVecElems(iv, alWrap((n - 1)), s1)
			return xaeFmtLoop(s2, alCons("#(", out))
		} else if vecp(item) {
			n := alLen(item)
			s1 := alCons(alCons(0, ")"), rem)
			s2 := xaePushVecElems(item, alWrap((n - 1)), s1)
			return xaeFmtLoop(s2, alCons("#(", out))
		} else if mapp(item) {
			return xaeFmtLoop(rem, alCons(alCat("#<map:", alStr(alLen(item)), ">"), out))
		} else if alTruthy(pidp(item)) {
			return xaeFmtLoop(rem, alCons(formatSexp(item), out))
		} else if f64p(item) {
			return xaeFmtLoop(rem, alCons(alStr(item), out))
		} else if (i64Vecp(item) || f64Vecp(item) || f32Vecp(item) || i32Vecp(item) || u8Vecp(item)) {
			return xaeFmtLoop(rem, alCons(formatSexp(item), out))
		} else if alTruthy(slicep(item)) {
			return xaeFmtLoop(rem, alCons(xaeEscapeStr(alStr(item)), out))
		} else if alTruthy(functionp(item)) {
			return xaeFmtLoop(
				rem,
				alCons(func() any { if alTruthy(xaeFuturep(item)) { return "#<future>" }; return "#<fn>" }(), out),
			)
		} else if pairp(item) {
			if alTruthy(xaeIsQuoteForm(item)) {
				return xaeFmtLoop(alCons(alCons(1, alHead(alTail(item))), rem), alCons("'", out))
			} else {
				col := xaeCollectList(item, nil)
				relems := alHead(col)
				tail := alTail(col)
				s1 := alCons(alCons(0, ")"), rem)
				s2 := func() any { if (tail == nil) { return s1 }; return alCons(alCons(0, " . "), alCons(alCons(1, tail), s1)) }()
				s3 := xaePushRevElems(relems, s2)
				return xaeFmtLoop(s3, alCons("(", out))
			}
		} else {
			return xaeFmtLoop(rem, alCons("#<obj>", out))
		}
	}
}

// Formats any Alien runtime value into its canonical S-expression string representation.
func xaeFormatSexp(val any) string {
	return xaeFmtLoop([]any{alCons(1, val)}, nil)
}

// Tail-recursively builds an indentation string using 8-space chunks to minimize consing.
func xaeSpacesLoop(n int64, acc XaeStrList) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else if (n >= 8) {
		return xaeSpacesLoop(alWrap((n - 8)), alCons("        ", acc))
	} else {
		return xaeSpacesLoop(alWrap((n - 1)), alCons(" ", acc))
	}
}

// Returns a string of n ASCII spaces for pretty-printer indentation.
func xaeSpaces(n int64) string {
	return xaeSpacesLoop(n, nil)
}

// Formats a list of values with xae-format-sexp joined by a fixed separator string.
func xaeFmtListSep(xs []any, sep string, acc XaeStrList) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := xaeFormatSexp(alHead(xs))
		nxt := alTail(xs)
		if (nxt == nil) {
			return bytesConcat(reverse(alCons(s, acc)))
		} else {
			return xaeFmtListSep(nxt, sep, alCons(sep, alCons(s, acc)))
		}
	}
}

// Formats each sub-form with xae-format-pretty prefixed by a newline-plus-indent pad.
func xaeFmtPrettyItems(xs []any, ind int64, pad string, acc XaeStrList) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := alCat(pad, xaeFormatPretty(alHead(xs), ind))
		return xaeFmtPrettyItems(alTail(xs), ind, pad, alCons(s, acc))
	}
}

// 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program.
func xaeFormatPretty(val any, ind int64) string {
	if (pairp(val) &&
		(alEq(alHead(val), alSym("defun")) ||
			alEq(alHead(val), alSym("defun-local")) ||
			alEq(alHead(val), alSym("def")) ||
			alEq(alHead(val), alSym("def-")))) {
		n := xaeProperListLenLoop(val, 0)
		if (n >= 4) {
			kw := alStr(alHead(val))
			nm := xaeFormatSexp(nth(1, val))
			ps := nth(2, val)
			pstr := xaeFormatSexp(ps)
			body := alTail(alTail(alTail(val)))
			hdr := alCat("(", kw, " ", nm, " ", pstr)
			flat := alCat(hdr, " ", xaeFmtListSep(body, " ", nil), ")")
			if (alWrap((alLen(flat) + ind)) <= 88) {
				return flat
			} else {
				nind := alWrap((ind + 2))
				pad := alCat("\n", xaeSpaces(nind))
				return alCat(hdr, xaeFmtPrettyItems(body, nind, pad, nil), ")")
			}
		} else {
			return xaeFormatSexp(val)
		}
	} else {
		flat := xaeFormatSexp(val)
		if ((alWrap((alLen(flat) + ind)) <= 88) || (!pairp(val))) {
			return flat
		} else {
			n := xaeProperListLenLoop(val, 0)
			if (n < 0) {
				return flat
			} else {
				hd := alHead(val)
				nind := alWrap((ind + 2))
				pad := alCat("\n", xaeSpaces(nind))
				if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) && (n >= 3) && pairp(nth(1, val))) {
					kw := alStr(hd)
					bnds := nth(1, val)
					bindind := alWrap((ind + func() any { if alEq(hd, alSym("let")) { return 6 }; return 10 }()))
					bpad := alCat("\n", xaeSpaces(bindind))
					firstB := xaeFormatPretty(alHead(bnds), bindind)
					restB := xaeFmtPrettyItems(alTail(bnds), bindind, bpad, nil)
					body := alTail(alTail(val))
					return alCat("(", kw, " (", firstB, restB, ")", xaeFmtPrettyItems(body, nind, pad, nil), ")")
				} else if (alEq(hd, alSym("if")) && ((n == 3) || (n == 4))) {
					tst := xaeFormatPretty(nth(1, val), alWrap((ind + 4)))
					thn := xaeFormatPretty(nth(2, val), nind)
					if (n == 4) {
						return alCat("(if ", tst, pad, thn, pad, xaeFormatPretty(nth(3, val), nind), ")")
					} else {
						return alCat("(if ", tst, pad, thn, ")")
					}
				} else if (alEq(hd, alSym("progn")) && (n >= 2)) {
					return alCat("(progn", xaeFmtPrettyItems(alTail(val), nind, pad, nil), ")")
				} else {
					return flat
				}
			}
		}
	}
}

// Formats top-level forms separated by blank lines with a single trailing newline.
func xaeFormatProgramLoop(forms []any, acc XaeStrList) string {
	if (forms == nil) {
		return bytesConcat(reverse(alCons("\n", acc)))
	} else {
		s := xaeFormatPretty(alHead(forms), 0)
		nxt := alTail(forms)
		if (nxt == nil) {
			return xaeFormatProgramLoop(nxt, alCons(s, acc))
		} else {
			return xaeFormatProgramLoop(nxt, alCons("\n\n", alCons(s, acc)))
		}
	}
}

// Pretty-prints a proper list of forms as a complete Alien source file; any other value raises "Expected pair" like
// compiled code.
func xaeFormatProgram(forms any) string {
	if (xaeProperListLenLoop(forms, 0) < 0) {
		return xaeRaise("Expected pair")
	} else if (forms == nil) {
		return ""
	} else {
		return xaeFormatProgramLoop(forms, nil)
	}
}

// Finds the terminating newline of a comment without allocating a substring.
// local
func xaeSkipComment(s string, idx int64, n int64) int64 {
	end := bytesFindByte(s, idx, 10)
	if (end < 0) {
		return n
	} else {
		return end
	}
}

// Translates backslash escape characters inside string and |symbol| literals.
func xaeUnescChar(cc int64, ch string) string {
	__xar_case_k := cc
	switch __xar_case_k {
	case 110:
		return "\n"
	case 116:
		return "\t"
	case 114:
		return "\r"
	case 34:
		return "\""
	case 92:
		return "\\"
	default:
		return ch
	}
}

// Scans a quoted string or |...| escaped symbol until its matching terminator, raising on EOF.
func xaeScanStr(s string, idx int64, n int64, segStart int64, acc XaeStrList, term int64) struct{ Head int64; Tail string } {
	if (idx >= n) {
		return xaeRaise(func() any { if (term == 34) { return "Unterminated string literal" }; return "Unterminated |symbol|" }())
	} else {
		cc := alAt(s, idx)
		if (cc == term) {
			acc2 := func() any { if (idx > segStart) { return alCons(alSub(s, segStart, idx), acc) }; return acc }()
			return struct{ Head int64; Tail string }{Head: alWrap((idx + 1)), Tail: bytesConcat(reverse(acc2))}
		} else if ((cc == 92) && (alWrap((idx + 1)) < n)) {
			acc2 := func() any { if (idx > segStart) { return alCons(alSub(s, segStart, idx), acc) }; return acc }()
			ncc := alAt(s, alWrap((idx + 1)))
			rep := func() any { if ((ncc == 110) || (ncc == 116) || (ncc == 114) || (ncc == 34) || (ncc == 92)) { return xaeUnescChar(ncc, "") }; return stringRef(s, alWrap((idx + 1))) }()
			return xaeScanStr(s, alWrap((idx + 2)), n, alWrap((idx + 2)), alCons(rep, acc2), term)
		} else {
			return xaeScanStr(s, alWrap((idx + 1)), n, segStart, acc, term)
		}
	}
}

// Token kinds: 1=LPAREN, 2=RPAREN, 3=QUOTE, 4=STR, 5=ATOM, 6=HASH_LPAREN, 7=QUASIQUOTE, 8=UNQUOTE, 9=UNQUOTE_SPLICING, 10=|SYMBOL|
// Lexes complete input in reverse order so lexical errors still take precedence over structural errors.
// local
func xaeTokLoop(s string, start int64, n int64, acc XaeTaggedList) XaeTaggedList {
	idx := bytesSkipWs(s, start)
	if (idx >= n) {
		return acc
	} else {
		cc := alAt(s, idx)
		next := alWrap((idx + 1))
		__xar_case_k := cc
		switch __xar_case_k {
		case 59:
			return xaeTokLoop(s, xaeSkipComment(s, next, n), n, acc)
		case 35:
			if ((next < n) && (alAt(s, next) == 40)) {
				return xaeTokLoop(s, alWrap((next + 1)), n, alCons([]any{6}, acc))
			} else {
				return xaeTokAtom(s, idx, next, n, acc)
			}
		case 40:
			return xaeTokLoop(s, next, n, alCons([]any{1}, acc))
		case 41:
			return xaeTokLoop(s, next, n, alCons([]any{2}, acc))
		case 39:
			return xaeTokLoop(s, next, n, alCons([]any{3}, acc))
		case 96:
			return xaeTokLoop(s, next, n, alCons([]any{7}, acc))
		case 44:
			if ((next < n) && (alAt(s, next) == 64)) {
				return xaeTokLoop(s, alWrap((next + 1)), n, alCons([]any{9}, acc))
			} else {
				return xaeTokLoop(s, next, n, alCons([]any{8}, acc))
			}
		case 34:
			res := xaeScanStr(s, next, n, next, nil, 34)
			return xaeTokLoop(s, alHead(res), n, alCons(alCons(4, alTail(res)), acc))
		case 124:
			res := xaeScanStr(s, next, n, next, nil, 124)
			return xaeTokLoop(s, alHead(res), n, alCons(alCons(10, alTail(res)), acc))
		default:
			return xaeTokAtom(s, idx, next, n, acc)
		}
	}
}

// Scans the remaining bytes of a bare atom with the runtime reader's delimiter set.
// local
func xaeTokAtom(s string, idx int64, next int64, n int64, acc XaeTaggedList) XaeTaggedList {
	end := bytesScanAtom(s, next)
	return xaeTokLoop(s, end, n, alCons(alCons(5, alSub(s, idx, end)), acc))
}

// Checks whether every byte in a string slice is an ASCII decimal digit.
func xaeAllDigits(s string, idx int64, n int64) bool {
	if (idx >= n) {
		return true
	} else {
		cc := alAt(s, idx)
		if ((cc < 48) || (cc > 57)) {
			return nil
		} else {
			return xaeAllDigits(s, alWrap((idx + 1)), n)
		}
	}
}

// Recognizes optional-minus decimal integer literals for exact Fixnum/BigInt parsing.
func xaeIsIntStr(s string) bool {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		c0 := alAt(s, 0)
		if ((c0 == 45) && (n > 1)) {
			return xaeAllDigits(s, 1, n)
		} else {
			return xaeAllDigits(s, 0, n)
		}
	}
}

// f64 literal token: [+-]? D+ ( "." D+ )? ( [eE] [+-]? D+ )? with a fraction or an exponent (1.5 -0.5 1e5 1.0e+22);
// "1." ".5" "1e" "e5" "1.2.3" "0x1f" "a.b" stay symbols. Same grammar as the runtime reader / xa-std-fl-lit-p.
// Advances past a run of ASCII decimal digits while matching the f64 literal grammar.
func xaeFlDigits(s string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaeFlDigits(s, (i + 1), n)
		} else {
			return i
		}
	}
}

// Parses an optional [eE][+-]?D+ float exponent suffix, returning -1 if the exponent has no digits.
func xaeFlExpEnd(s string, i int64, n int64) int64 {
	if ((i < n) && (alEqual(alAt(s, i), 101) || alEqual(alAt(s, i), 69))) {
		j := func() any { if (((i + 1) < n) && (alEqual(alAt(s, (i + 1)), 45) || alEqual(alAt(s, (i + 1)), 43))) { return (i + 2) }; return (i + 1) }()
		k := xaeFlDigits(s, j, n)
		if alEqual(k, j) {
			return -1
		} else {
			return k
		}
	} else {
		return i
	}
}

// Validates the runtime f64 literal grammar so invalid forms like 1. or .5 remain symbols.
func xaeFlLitP(s string) bool {
	n := alLen(s)
	c0 := func() any { if (n > 0) { return alAt(s, 0) }; return 0 }()
	i1 := func() any { if (alEqual(c0, 45) || alEqual(c0, 43)) { return 1 }; return 0 }()
	e1 := xaeFlDigits(s, i1, n)
	if alEqual(e1, i1) {
		return nil
	} else {
		dot := ((e1 < n) && alEqual(alAt(s, e1), 46))
		e2 := func() any { if alTruthy(dot) { return xaeFlDigits(s, (e1 + 1), n) }; return e1 }()
		if (alTruthy(dot) && alEqual(e2, (e1 + 1))) {
			return nil
		} else {
			e3 := xaeFlExpEnd(s, e2, n)
			return (alEqual(e3, n) && (alTruthy(dot) || (e3 > e2)))
		}
	}
}

// Classifies numbers only when the first byte can start one, without lowercasing ordinary symbols.
// local
func xaeParseAtom(s string) any {
	n := alLen(s)
	cc := func() any { if (n > 0) { return alAt(s, 0) }; return 0 }()
	if ((n == 1) && ((cc == 116) || (cc == 84))) {
		return true
	} else if ((n == 3) && ((cc == 110) || (cc == 78)) && alEqual(stringDowncase(s), "nil")) {
		return nil
	} else if ((cc == 45) || (cc == 43) || ((cc >= 48) && (cc <= 57))) {
		if alTruthy(xaeIsIntStr(s)) {
			return alInt(s)
		} else if alTruthy(xaeFlLitP(s)) {
			return f64_2(s)
		} else {
			return alSym(s)
		}
	} else if ((n == 1) && (cc == 46)) {
		return xaeDotMarker()
	} else {
		return alSym(s)
	}
}

// Applies stacked prefix reader macros (', `, ,, ,@) around a parsed datum from innermost outward.
func xaeWrapQuotes(val any, qs []int64) any {
	if (qs == nil) {
		return val
	} else {
		q := alHead(qs)
		if (q == 7) {
			return xaeWrapQuotes([]any{alSym("quasiquote"), val}, alTail(qs))
		} else if (q == 8) {
			return xaeWrapQuotes([]any{alSym("unquote"), val}, alTail(qs))
		} else if (q == 9) {
			return xaeWrapQuotes([]any{alSym("unquote-splicing"), val}, alTail(qs))
		} else {
			return xaeWrapQuotes([]any{alSym("quote"), val}, alTail(qs))
		}
	}
}

// A bare unescaped "." token is the dotted-pair marker (an f64 NaN: no token can produce one); the quoted tokens |.| and
// (quote .) are ordinary symbols. A marker that is not the penultimate item of a list turns back into the symbol '.
func xaeDotMarker() float64 {
	return (f64_2(0) / f64_2(0))
}

// Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token.
func xaeDotP(x any) bool {
	return (f64p(x) && (!(x == x)))
}

// Converts a non-structural dotted-pair sentinel back into the ordinary symbol '.
func xaeUndot(x any) any {
	if alTruthy(xaeDotP(x)) {
		return alSym(".")
	} else {
		return x
	}
}

// Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols.
func xaeFixDots(ritems []any, acc []any) []any {
	if (ritems == nil) {
		return acc
	} else {
		return xaeFixDots(alTail(ritems), alCons(xaeUndot(alHead(ritems)), acc))
	}
}

// Reverses elements before a penultimate dot onto the dotted tail cdr.
func xaeBuildDottedRev(ritems []any, acc any) any {
	if (ritems == nil) {
		return acc
	} else {
		return xaeBuildDottedRev(alTail(ritems), alCons(xaeUndot(alHead(ritems)), acc))
	}
}

// Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b).
func xaeHasDotPenult(ritems []any) bool {
	return (pairp(ritems) &&
		pairp(alTail(ritems)) &&
		pairp(alTail(alTail(ritems))) &&
		alTruthy(xaeDotP(alHead(alTail(ritems)))))
}

// Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals.
func xaeCloseFrame(fkind int64, ritems []any) any {
	if (fkind == 2) {
		if alTruthy(xaeHasDotPenult(ritems)) {
			return xaeRaise("Dotted pair syntax not allowed inside vector literal")
		} else {
			return alApply(vec, xaeFixDots(ritems, nil))
		}
	} else if alTruthy(xaeHasDotPenult(ritems)) {
		return xaeBuildDottedRev(alTail(alTail(ritems)), xaeUndot(alHead(ritems)))
	} else {
		return xaeFixDots(ritems, nil)
	}
}

// Wraps a completed datum in any pending prefix quotes and appends it to the active parser frame.
// local
func xaeParseAttach(val any, stk [][]any, kstk []int64, qstk [][]int64, toks XaeTaggedList) []any {
	qs := alHead(qstk)
	if (qs == nil) {
		return xaeParseLoop(toks, alCons(alCons(val, alHead(stk)), alTail(stk)), kstk, qstk)
	} else {
		w := xaeWrapQuotes(xaeUndot(val), qs)
		return xaeParseLoop(toks, alCons(alCons(w, alHead(stk)), alTail(stk)), kstk, alCons(nil, alTail(qstk)))
	}
}

// kstk kinds: 0=TOP, 1=LIST, 2=VEC
// Iterative shift-reduce S-expression parser enforcing balanced frames, quotes, and dotted-pair rules.
// local
func xaeParseLoop(toks XaeTaggedList, stk [][]any, kstk []int64, qstk [][]int64) []any {
	if (toks == nil) {
		if (pairp(alTail(stk)) || (!(alHead(qstk) == nil))) {
			return xaeRaise("Unclosed '(' or '#(' or dangling quote")
		} else {
			return xaeFixDots(alHead(stk), nil)
		}
	} else {
		tok := alHead(toks)
		rem := alTail(toks)
		kind := alHead(tok)
		val := alTail(tok)
		__xar_case_k := kind
		switch __xar_case_k {
		case 3:
			return xaeParseLoop(rem, stk, kstk, alCons(alCons(3, alHead(qstk)), alTail(qstk)))
		case 7:
			return xaeParseLoop(rem, stk, kstk, alCons(alCons(7, alHead(qstk)), alTail(qstk)))
		case 8:
			return xaeParseLoop(rem, stk, kstk, alCons(alCons(8, alHead(qstk)), alTail(qstk)))
		case 9:
			return xaeParseLoop(rem, stk, kstk, alCons(alCons(9, alHead(qstk)), alTail(qstk)))
		case 1:
			return xaeParseLoop(rem, alCons(nil, stk), alCons(1, kstk), alCons(nil, qstk))
		case 6:
			return xaeParseLoop(rem, alCons(nil, stk), alCons(2, kstk), alCons(nil, qstk))
		case 2:
			if (alTail(stk) == nil) {
				return xaeRaise("Unexpected ')'")
			} else if (!(alHead(qstk) == nil)) {
				return xaeRaise("Dangling quote before ')'")
			} else {
				closed := xaeCloseFrame(alHead(kstk), alHead(stk))
				return xaeParseAttach(closed, alTail(stk), alTail(kstk), alTail(qstk), rem)
			}
		case 4:
			return xaeParseAttach(val, stk, kstk, qstk, rem)
		case 10:
			return xaeParseAttach(alSym(val), stk, kstk, qstk, rem)
		default:
			return xaeParseAttach(xaeParseAtom(val), stk, kstk, qstk, rem)
		}
	}
}

// Interns string and BigInt literals for eq parity while restoring the reversed tokens to source order.
// local
func xaeInternToks(toks XaeTaggedList, m map[any]any, acc XaeTaggedList) XaeTaggedList {
	if (toks == nil) {
		return acc
	} else {
		tok := alHead(toks)
		kind := alHead(tok)
		val := alTail(tok)
		if (kind == 4) {
			hit := alGet(m, val)
			if (hit == nil) {
				return xaeInternToks(alTail(toks), alPut(m, val, val), alCons(tok, acc))
			} else {
				return xaeInternToks(alTail(toks), m, alCons(alCons(4, hit), acc))
			}
		} else if ((kind == 5) && (alLen(val) >= 19) && alTruthy(xaeIsIntStr(val))) {
			key := []any{alSym("big"), val}
			hit := alGet(m, key)
			n := func() any { if (hit == nil) { return alInt(val) }; return hit }()
			return xaeInternToks(
				alTail(toks),
				func() any { if (hit == nil) { return alPut(m, key, n) }; return m }(),
				alCons(alCons(4, n), acc),
			)
		} else {
			return xaeInternToks(alTail(toks), m, alCons(tok, acc))
		}
	}
}

// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
func xaeSkipShebang(s string, n int64) int64 {
	if ((n >= 2) && (alAt(s, 0) == 35) && (alAt(s, 1) == 33)) {
		nl := xaeSkipComment(s, 2, n)
		if (nl < n) {
			return alWrap((nl + 1))
		} else {
			return n
		}
	} else {
		return 0
	}
}

// Pushes vector elements onto a worklist stack for the O(1)-stack interning scan.
// local
func xaeInternPushVecRaw(v []any, i int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaeInternPushVecRaw(v, alWrap((i - 1)), alCons(alAt(v, i), stk))
	}
}

// O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning.
// local
func xaeInternNeedP(stk any) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if stringp(x) {
			return true
		} else if pairp(x) {
			return xaeInternNeedP(alCons(alHead(x), alCons(alTail(x), rest)))
		} else if (numberp(x) && (!alTruthy(xaeFix61p(x)))) {
			return true
		} else if vecp(x) {
			return xaeInternNeedP(xaeInternPushVecRaw(x, alWrap((alLen(x) - 1)), rest))
		} else {
			return xaeInternNeedP(rest)
		}
	}
}

// Counts cons cells along the spine of a possibly improper list (O(1) stack).
// local
func xaeInternListLen(x any, n int64) int64 {
	if pairp(x) {
		return xaeInternListLen(alTail(x), alWrap((n + 1)))
	} else {
		return n
	}
}

// Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack).
// local
func xaeInternListTail(x any) any {
	if pairp(x) {
		return xaeInternListTail(alTail(x))
	} else {
		return x
	}
}

// Collects the spine elements of a possibly improper list in reverse order (O(1) stack).
// local
func xaeInternRevSpine(x any, acc any) any {
	if pairp(x) {
		return xaeInternRevSpine(alTail(x), alCons(alHead(x), acc))
	} else {
		return acc
	}
}

// Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order.
// local
func xaeInternPushRev(rxs any, stk any) any {
	if (rxs == nil) {
		return stk
	} else {
		return xaeInternPushRev(alTail(rxs), alCons(alCons(0, alHead(rxs)), stk))
	}
}

// Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order.
// local
func xaeInternPushVec(v []any, i int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaeInternPushVec(v, alWrap((i - 1)), alCons(alCons(0, alAt(v, i)), stk))
	}
}

// Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`.
// local
func xaeInternPopN(n int64, vals any, acc any) any {
	if (n <= 0) {
		return alCons(acc, vals)
	} else {
		return xaeInternPopN(alWrap((n - 1)), alTail(vals), alCons(alHead(vals), acc))
	}
}

// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write).
// local
func xaeInternSameP(a any, b any) bool {
	if alEq(a, b) {
		return true
	} else if (pairp(a) && pairp(b) && alEq(alHead(a), alHead(b))) {
		return xaeInternSameP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq` (O(1) stack).
// local
func xaeInternVecSameP(xs any, v []any, i int64) bool {
	if (xs == nil) {
		return true
	} else {
		return (alEq(alHead(xs), alAt(v, i)) && alTruthy(xaeInternVecSameP(alTail(xs), v, alWrap((i + 1)))))
	}
}

// O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing.
// local
func xaeInternLoop(stk any, vals any, m map[any]any) (any, any) {
	if (stk == nil) {
		return alHead(vals), m
	} else {
		fr := alHead(stk)
		kind := alHead(fr)
		x := alTail(fr)
		rest := alTail(stk)
		if (kind == 0) {
			if (stringp(x) || (numberp(x) && (!alTruthy(xaeFix61p(x))))) {
				hit := alMapGetOr(m, x, nil)
				if (hit == nil) {
					return xaeInternLoop(rest, alCons(x, vals), alPut(m, x, x))
				} else {
					return xaeInternLoop(rest, alCons(hit, vals), m)
				}
			} else if pairp(x) {
				n := xaeInternListLen(x, 0)
				tl := xaeInternListTail(x)
				rxs := xaeInternRevSpine(x, nil)
				st1 := func() any { if (tl == nil) { return alCons(alCons(1, alCons(n, x)), rest) }; return alCons(alCons(0, tl), alCons(alCons(2, alCons(n, x)), rest)) }()
				return xaeInternLoop(xaeInternPushRev(rxs, st1), vals, m)
			} else if vecp(x) {
				n := alLen(x)
				return xaeInternLoop(
					xaeInternPushVec(x, alWrap((n - 1)), alCons(alCons(3, alCons(n, x)), rest)),
					vals,
					m,
				)
			} else {
				return xaeInternLoop(rest, alCons(x, vals), m)
			}
		} else if (kind == 1) {
			pr := xaeInternPopN(alHead(x), vals, nil)
			return xaeInternLoop(
				rest,
				alCons(func() any { if alTruthy(xaeInternSameP(alHead(pr), alTail(x))) { return alTail(x) }; return alHead(pr) }(), alTail(pr)),
				m,
			)
		} else if (kind == 2) {
			pr := xaeInternPopN(alHead(x), alTail(vals), alHead(vals))
			return xaeInternLoop(
				rest,
				alCons(func() any { if alTruthy(xaeInternSameP(alHead(pr), alTail(x))) { return alTail(x) }; return alHead(pr) }(), alTail(pr)),
				m,
			)
		} else {
			pr := xaeInternPopN(alHead(x), vals, nil)
			return xaeInternLoop(
				rest,
				alCons(func() any { if alTruthy(xaeInternVecSameP(alHead(pr), alTail(x), 0)) { return alTail(x) }; return alApply(vec, alHead(pr)) }(), alTail(pr)),
				m,
			)
		}
	}
}

// Interns string and BigInt literals across a parsed AST in source order for eq parity in O(1) call stack.
// local
func xaeInternAst(x any, m map[any]any) (any, any) {
	if alTruthy(xaeInternNeedP([]any{x})) {
		return xaeInternLoop([]any{alCons(0, x)}, nil, m)
	} else {
		return x, m
	}
}

// Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity.
func xaeParseLisp(src string) []any {
	r := tryParseLisp(src)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return xaeRaise(alAt(r, 1))
	} else {
		forms := alAt(r, 1)
		if ((alLen(src) < 19) && (bytesFindByte(src, 0, 34) < 0)) {
			return forms
		} else {
			res, _ := xaeInternAst(forms, map[any]any{})
			return res
		}
	}
}

// Looks up key k by pointer identity (eq) in an association list, returning the matching pair or nil.
func xaeAssq(k any, xs []any) any {
	if (xs == nil) {
		return nil
	} else if alEq(k, alHead(alHead(xs))) {
		return alHead(xs)
	} else {
		return xaeAssq(k, alTail(xs))
	}
}

// Mixes one word into a running FNV-style hash, masked back into non-negative fixnum range.
// local
func xaeHmix(h int64, x int64) int64 {
	return (alWrap(((h | x) * 1099511628211)) & 1152921504606846975)
}

// Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
// Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
// local
func xaeShapeCode(x any) int64 {
	if (x == nil) {
		return 1
	} else if f64p(x) {
		return 2
	} else if numberp(x) {
		if alTruthy(xaeFix61p(x)) {
			return (3 | alWrap(alShl((x & 1048575), 4)))
		} else {
			return 3
		}
	} else if stringp(x) {
		return (4 | alWrap(alShl((alLen(x) & 1048575), 4)))
	} else if symbolp(x) {
		return 5
	} else if pairp(x) {
		return 6
	} else if vecp(x) {
		return (7 | alWrap(alShl((alLen(x) & 1048575), 4)))
	} else if mapp(x) {
		return (8 | alWrap(alShl((alLen(x) & 1048575), 4)))
	} else {
		return 9
	}
}

// Hashes a node from its own shape plus one nested level of child shapes, in constant time, so that
// structurally distinct DAG nodes land in distinct buckets however many nodes were visited before them.
// local
func xaeNodeHash(x any) int64 {
	if pairp(x) {
		a := alHead(x)
		d := alTail(x)
		return xaeHmix(
			xaeHmix(xaeHmix(6, xaeShapeCode(a)), xaeShapeCode(d)),
			xaeHmix(
				func() any { if pairp(a) { return xaeShapeCode(alHead(a)) }; return 0 }(),
				func() any { if pairp(d) { return xaeShapeCode(alHead(d)) }; return 0 }(),
			),
		)
	} else if vecp(x) {
		n := alLen(x)
		return xaeHmix(
			xaeHmix(7, n),
			xaeHmix(
				func() any { if (n > 0) { return xaeShapeCode(alAt(x, 0)) }; return 0 }(),
				func() any { if (n > 1) { return xaeShapeCode(alAt(x, 1)) }; return 0 }(),
			),
		)
	} else if mapp(x) {
		return xaeHmix(8, alLen(x))
	} else {
		return xaeHmix(9, xaeShapeCode(x))
	}
}

// Fresh eq-identity table: a host map from O(1) node hashes to (count . entries) buckets. Replaces the old
// flat 1024-entry seen/memo lists whose hard cap made DAGs behind >1024 earlier nodes blow up exponentially.
func xaeEqtNew() map[any]any {
	return map[any]any{}
}

// Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes.
func xaeEqtHas(tab map[any]any, x any) bool {
	b := alMapGetOr(tab, xaeNodeHash(x), nil)
	return ((!(b == nil)) && alTruthy(xaeMemq(x, alTail(b))))
}

// Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
// so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
func xaeEqtAdd(tab map[any]any, x any) map[any]any {
	h := xaeNodeHash(x)
	b := alMapGetOr(tab, h, nil)
	if (b == nil) {
		return alNarrow[map[any]any](alPut(tab, h, alCons(1, []any{x})))
	} else if (alHead(b) >= 64) {
		return tab
	} else {
		return alNarrow[map[any]any](alPut(tab, h, alCons(alWrap((alHead(b) + 1)), alCons(x, alTail(b)))))
	}
}

// Looks up the memoized (node . value) entry for x by pointer identity in an eq-identity memo table, or nil.
func xaeEqtGet(tab map[any]any, x any) any {
	b := alMapGetOr(tab, xaeNodeHash(x), nil)
	if (b == nil) {
		return nil
	} else {
		return xaeAssq(x, alTail(b))
	}
}

// Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64.
func xaeEqtPut(tab map[any]any, x any, v any) map[any]any {
	h := xaeNodeHash(x)
	b := alMapGetOr(tab, h, nil)
	if (b == nil) {
		return alNarrow[map[any]any](alPut(tab, h, alCons(1, []any{alCons(x, v)})))
	} else if (alHead(b) >= 64) {
		return tab
	} else {
		return alNarrow[map[any]any](alPut(tab, h, alCons(alWrap((alHead(b) + 1)), alCons(alCons(x, v), alTail(b)))))
	}
}

// Pushes vector elements onto an iterative work stack.
func xaePushVecWork[A any](v []A, idx int64, stk []A) []A {
	if (idx < 0) {
		return stk
	} else {
		return xaePushVecWork(v, alWrap((idx - 1)), alCons(alAt(v, idx), stk))
	}
}

// Pushes map keys and values onto an iterative work stack.
func xaePushMapWork[K any, V any](m map[K]V, ks []K, stk []any) []any {
	if (ks == nil) {
		return stk
	} else {
		k0 := alHead(ks)
		return xaePushMapWork(m, alTail(ks), alCons(k0, alCons(m[k0], stk)))
	}
}

// Pushes keys and values from a (key . val) entry list onto an iterative work stack.
func xaePushEntriesWork(entries []any, stk []any) []any {
	if (entries == nil) {
		return stk
	} else {
		e := alHead(entries)
		return xaePushEntriesWork(alTail(entries), alCons(alHead(e), alCons(alTail(e), stk)))
	}
}

// Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table).
func xaePureLoop(stk []any, seen map[any]any) bool {
	if (stk == nil) {
		return true
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		if ((item == nil) ||
			numberp(item) ||
			stringp(item) ||
			symbolp(item) ||
			alTruthy(pidp(item)) ||
			f64p(item) ||
			alTruthy(slicep(item)) ||
			i64Vecp(item) ||
			f64Vecp(item) ||
			f32Vecp(item) ||
			i32Vecp(item) ||
			u8Vecp(item)) {
			return xaePureLoop(rem, seen)
		} else if alTruthy(xaeFuturep(item)) {
			return nil
		} else if (pairp(item) || vecp(item) || mapp(item)) {
			if alTruthy(xaeEqtHas(seen, item)) {
				return xaePureLoop(rem, seen)
			} else {
				ns := xaeEqtAdd(seen, item)
				if pairp(item) {
					return xaePureLoop(alCons(alHead(item), alCons(alTail(item), rem)), ns)
				} else if alTruthy(xaeRawStructP(item)) {
					return xaePureLoop(alCons(xaeRawStructInner(item), rem), ns)
				} else if alTruthy(xaeNanMapP(item)) {
					base := xaeNanMapBase(item)
					s1 := xaePushEntriesWork(xaeNanMapEntries(item), rem)
					s2 := xaePushMapWork(base, mapKeys(base), s1)
					return xaePureLoop(s2, ns)
				} else if vecp(item) {
					return xaePureLoop(xaePushVecWork(item, alWrap((alLen(item) - 1)), rem), ns)
				} else {
					return xaePureLoop(xaePushMapWork(item, mapKeys(item), rem), ns)
				}
			}
		} else {
			return nil
		}
	}
}

// Returns true iff a value and all nested containers are pure immutable values safe to send across actors.
func xaeIsPureP(val any) bool {
	return xaePureLoop([]any{val}, xaeEqtNew())
}

// Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure.
func xaeCheckPure(val any, who string) any {
	if alTruthy(xaeIsPureP(val)) {
		return val
	} else {
		return xaeRaise(alCat(who, ": value is not pure immutable: ", xaeFormatSexp(val)))
	}
}

// Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table).
func xaeWireNeedsPackLoop(stk []any, seen map[any]any) bool {
	if (stk == nil) {
		return nil
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		if (alTruthy(xaeRawStructP(item)) || alTruthy(xaeNanMapP(item))) {
			return true
		} else if (pairp(item) || vecp(item) || mapp(item)) {
			if alTruthy(xaeEqtHas(seen, item)) {
				return xaeWireNeedsPackLoop(rem, seen)
			} else {
				ns := xaeEqtAdd(seen, item)
				if vecp(item) {
					return xaeWireNeedsPackLoop(xaePushVecWork(item, alWrap((alLen(item) - 1)), rem), ns)
				} else if pairp(item) {
					return xaeWireNeedsPackLoop(alCons(alHead(item), alCons(alTail(item), rem)), ns)
				} else {
					return xaeWireNeedsPackLoop(xaePushMapWork(item, mapKeys(item), rem), ns)
				}
			}
		} else {
			return xaeWireNeedsPackLoop(rem, seen)
		}
	}
}

// Checks whether an actor payload needs DAG wire packing (raw-structs, nan-maps, or top-level wire marker collision).
func xaeWireNeedsPackP(val any) bool {
	return ((vecp(val) && (alLen(val) == 3) && alEq(alAt(val, 0), alSym("__xae_wire_dag"))) ||
		alTruthy(xaeWireNeedsPackLoop([]any{val}, xaeEqtNew())))
}

// Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack.
func xaeWpTake(n int64, out []any, acc []any) (any, any) {
	if (n <= 0) {
		return acc, out
	} else {
		return xaeWpTake(alWrap((n - 1)), alTail(out), alCons(alHead(out), acc))
	}
}

// Splits the first n slots off a child-order slot list, returning both halves in order.
func xaeWpSplit(n int64, xs []any, acc []any) (any, any) {
	if ((n <= 0) || (xs == nil)) {
		return reverse(acc), xs
	} else {
		return xaeWpSplit(alWrap((n - 1)), alTail(xs), alCons(alHead(xs), acc))
	}
}

// Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs.
func xaeWpPairSlots(sls []any, acc []any) []any {
	if ((sls == nil) || (alTail(sls) == nil)) {
		return reverse(acc)
	} else {
		return xaeWpPairSlots(alTail(alTail(sls)), alCons(alCons(alHead(sls), alHead(alTail(sls))), acc))
	}
}

// Pushes visit frames for vector elements so element 0 is processed first.
func xaeWpPushVec(v []any, i int64, stk []any) []any {
	if (i < 0) {
		return stk
	} else {
		return xaeWpPushVec(v, alWrap((i - 1)), alCons(alCons(alSym("v"), alAt(v, i)), stk))
	}
}

// Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order.
func xaeWpPushMap(m map[any]any, rks []any, stk []any) []any {
	if (rks == nil) {
		return stk
	} else {
		k := alHead(rks)
		return xaeWpPushMap(
			m,
			alTail(rks),
			alCons(alCons(alSym("v"), k), alCons(alCons(alSym("v"), alGet(m, k)), stk)),
		)
	}
}

// Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order.
func xaeWpPushEntries(rents []any, stk []any) []any {
	if (rents == nil) {
		return stk
	} else {
		e := alHead(rents)
		return xaeWpPushEntries(
			alTail(rents),
			alCons(alCons(alSym("v"), alHead(e)), alCons(alCons(alSym("v"), alTail(e)), stk)),
		)
	}
}

// Assembles one completed post-order pack frame's wire node from its children's slots on the output stack.
func xaeWpBuild(f []any, out []any) any {
	k := alAt(f, 0)
	if alEq(k, alSym("ep")) {
		sls, rest := xaeWpTake(2, out, nil)
		return alValues([]any{1, alHead(sls), alHead(alTail(sls))}, rest)
	} else if alEq(k, alSym("ev")) {
		sls, rest := xaeWpTake(alAt(f, 2), out, nil)
		return alValues([]any{2, sls}, rest)
	} else if alEq(k, alSym("em")) {
		sls, rest := xaeWpTake(alWrap((alAt(f, 2) * 2)), out, nil)
		return alValues([]any{3, xaeWpPairSlots(sls, nil)}, rest)
	} else {
		sls, rest := xaeWpTake(alWrap((alWrap((alAt(f, 2) + alAt(f, 3))) * 2)), out, nil)
		bsl, nsl := xaeWpSplit(alWrap((alAt(f, 2) * 2)), sls, nil)
		return alValues([]any{4, xaeWpPairSlots(bsl, nil), xaeWpPairSlots(nsl, nil)}, rest)
	}
}

// Drives DAG wire packing from an explicit heap work stack of (v . value) visit frames and #(tag value ...)
// post-order emit frames, so 50k-element lists pack with O(1) host call stack instead of recursing on cdr.
func xaeWirePackLoop(stk []any, out []any, memo map[any]any, nodes []any, nid int64) (any, any, any, any) {
	if (stk == nil) {
		return alHead(out), memo, nodes, nid
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		if pairp(f) {
			val := alTail(f)
			contp := (pairp(val) || vecp(val) || mapp(val))
			hit := func() any { if alTruthy(contp) { return xaeEqtGet(memo, val) }; return nil }()
			if (!alTruthy(contp)) {
				return xaeWirePackLoop(rem, alCons(alCons(0, val), out), memo, nodes, nid)
			} else if (!(hit == nil)) {
				return xaeWirePackLoop(rem, alCons(alCons(1, alTail(hit)), out), memo, nodes, nid)
			} else if alTruthy(xaeRawStructP(val)) {
				return xaeWirePackLoop(
					rem,
					alCons(alCons(1, nid), out),
					xaeEqtPut(memo, val, nid),
					alCons([]any{0, xaeRawStructRkind(val), xaeRawStructInner(val)}, nodes),
					alWrap((nid + 1)),
				)
			} else if alTruthy(xaeNanMapP(val)) {
				base := xaeNanMapBase(val)
				bks := mapKeys(base)
				ents := xaeNanMapEntries(val)
				s1 := xaeWpPushEntries(reverse(ents), alCons([]any{alSym("en"), val, alLen(bks), alLen(ents)}, rem))
				s2 := xaeWpPushMap(base, reverse(bks), s1)
				return xaeWirePackLoop(s2, out, memo, nodes, nid)
			} else if vecp(val) {
				return xaeWirePackLoop(
					xaeWpPushVec(val, alWrap((alLen(val) - 1)), alCons([]any{alSym("ev"), val, alLen(val)}, rem)),
					out,
					memo,
					nodes,
					nid,
				)
			} else if pairp(val) {
				return xaeWirePackLoop(
					alCons(alCons(alSym("v"), alHead(val)), alCons(alCons(alSym("v"), alTail(val)), alCons([]any{alSym("ep"), val}, rem))),
					out,
					memo,
					nodes,
					nid,
				)
			} else {
				ks := mapKeys(val)
				return xaeWirePackLoop(
					xaeWpPushMap(val, reverse(ks), alCons([]any{alSym("em"), val, alLen(ks)}, rem)),
					out,
					memo,
					nodes,
					nid,
				)
			}
		} else {
			nd, rest := xaeWpBuild(f, out)
			return xaeWirePackLoop(
				rem,
				alCons(alCons(1, nid), rest),
				xaeEqtPut(memo, alAt(f, 1), nid),
				alCons(nd, nodes),
				alWrap((nid + 1)),
			)
		}
	}
}

// Encodes a value into a post-order DAG node table, sharing eq-identical containers so deep DAGs stay O(N) on the wire.
func xaeWirePackGo(val any, memo map[any]any, nodes []any, nid int64) any {
	return xaeWirePackLoop([]any{alCons(alSym("v"), val)}, nil, memo, nodes, nid)
}

// Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent.
func xaeWirePack(val any) any {
	if alTruthy(xaeWireNeedsPackP(val)) {
		rootSl, _, nodes, _ := xaeWirePackGo(val, xaeEqtNew(), nil, 0)
		return []any{alSym("__xae_wire_dag"), rootSl, alApply(vec, reverse(nodes))}
	} else {
		return val
	}
}

// Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table.
func xaeDagResolve(sl any, tbl map[any]any) any {
	if (alHead(sl) == 0) {
		return alTail(sl)
	} else {
		return alGet(tbl, alTail(sl))
	}
}

// Resolves a list of DAG wire slots into a proper list of unpacked element values.
func xaeDagResolveList(sls []any, tbl map[any]any, acc []any) []any {
	if (sls == nil) {
		return reverse(acc)
	} else {
		return xaeDagResolveList(alTail(sls), tbl, alCons(xaeDagResolve(alHead(sls), tbl), acc))
	}
}

// Resolves a list of (k-slot . v-slot) pairs into a native host map.
func xaeDagResolveMap(kvs []any, tbl map[any]any, acc map[any]any) map[any]any {
	if (kvs == nil) {
		return acc
	} else {
		kv := alHead(kvs)
		return xaeDagResolveMap(
			alTail(kvs),
			tbl,
			alPut(acc, xaeDagResolve(alHead(kv), tbl), xaeDagResolve(alTail(kv), tbl)),
		)
	}
}

// Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map.
func xaeDagResolveEntries(kvs []any, tbl map[any]any, acc []any) []any {
	if (kvs == nil) {
		return reverse(acc)
	} else {
		kv := alHead(kvs)
		return xaeDagResolveEntries(
			alTail(kvs),
			tbl,
			alCons(alCons(xaeDagResolve(alHead(kv), tbl), xaeDagResolve(alTail(kv), tbl)), acc),
		)
	}
}

// Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion.
func xaeWireUnpackDagLoop(nodes []any, i int64, n int64, tbl map[any]any) map[any]any {
	if (i >= n) {
		return tbl
	} else {
		nd := alAt(nodes, i)
		tag := alAt(nd, 0)
		v := func() any {
			if (tag == 0) {
				return xaeMakeRawStruct(alAt(nd, 1), alAt(nd, 2))
			} else if (tag == 1) {
				return alCons(xaeDagResolve(alAt(nd, 1), tbl), xaeDagResolve(alAt(nd, 2), tbl))
			} else if (tag == 2) {
				return alApply(vec, xaeDagResolveList(alAt(nd, 1), tbl, nil))
			} else if (tag == 3) {
				return xaeDagResolveMap(alAt(nd, 1), tbl, map[any]any{})
			} else {
				return xaeMakeNanMap(
					xaeDagResolveMap(alAt(nd, 1), tbl, map[any]any{}),
					xaeDagResolveEntries(alAt(nd, 2), tbl, nil),
				)
			}
		}()
		return xaeWireUnpackDagLoop(nodes, alWrap((i + 1)), n, alPut(tbl, i, v))
	}
}

// Decodes a wire-packed DAG payload back into live evaluator values with an O(1) root check when unpacked.
func xaeWireUnpack(val any) any {
	if (vecp(val) &&
		(alLen(val) == 3) &&
		alEq(alAt(val, 0), alSym("__xae_wire_dag")) &&
		vecp(alAt(val, 2))) {
		nodes := alAt(val, 2)
		tbl := xaeWireUnpackDagLoop(nodes, 0, alLen(nodes), map[any]any{})
		return xaeDagResolve(alAt(val, 1), tbl)
	} else {
		return val
	}
}

// Extracts the numeric node id from a formatted #<pid node.local> value.
func xaePidNodeId(pid AlPid[any]) int64 {
	s := formatSexp(pid)
	dot := stringFind(s, ".", 6)
	return alInt(alSub(s, 6, dot))
}

// Extracts the numeric local actor id from a formatted #<pid node.local> value.
func xaePidLocalId(pid AlPid[any]) int64 {
	s := formatSexp(pid)
	dot := stringFind(s, ".", 6)
	n := alLen(s)
	return alInt(alSub(s, alWrap((dot + 1)), alWrap((n - 1))))
}

// Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn.
func xaeSnapClo(desc []any, sub XaeLenv) []any {
	rt0 := alVecGetOr(desc, 10, nil)
	rtWire := func() any { if alTruthy(xaeLamPtP(rt0)) { return alCons(alSym("__xae_wire_lamrt"), alTail(rt0)) }; return rt0 }()
	isLam := (!((alVecGetOr(desc, 11, 0) & 8) == 0))
	return []any{
		alSym("sc"),
		alAt(desc, 1),
		alAt(desc, 2),
		sub,
		alAt(desc, 5),
		alAt(desc, 6),
		alAt(desc, 7),
		alVecGetOr(desc, 9, nil),
		rtWire,
		isLam,
		alVecGetOr(desc, 12, -1),
		alVecGetOr(desc, 13, -1),
	}
}

// Snapshots pure values, builtins, futures, and closures (up to bounded depth) from a lexical env for child actors.
func xaeSnapLenv(lenv XaeLenv, depth int64, acc XaeLenv) XaeLenv {
	if (lenv == nil) {
		return reverse(acc)
	} else {
		ent := alHead(lenv)
		sym := alHead(ent)
		v := alTail(ent)
		if alTruthy(xaeFuturep(v)) {
			if (depth > 0) {
				tdesc := (alAt(v(), 1))()
				sub := xaeSnapLenv(alAt(tdesc, 3), alWrap((depth - 1)), nil)
				return xaeSnapLenv(
					alTail(lenv),
					depth,
					alCons(alCons(sym, []any{alSym("sfut"), xaeSnapClo(tdesc, sub)}), acc),
				)
			} else {
				return xaeSnapLenv(alTail(lenv), depth, acc)
			}
		} else if alTruthy(xaeIsPureP(v)) {
			return xaeSnapLenv(alTail(lenv), depth, alCons(alCons(sym, []any{alSym("sv"), xaeWirePack(v)}), acc))
		} else if alTruthy(functionp(v)) {
			desc := v()
			if alEq(alAt(desc, 0), alSym("xae-builtin")) {
				return xaeSnapLenv(alTail(lenv), depth, alCons(alCons(sym, []any{alSym("sb"), alAt(desc, 1)}), acc))
			} else if alEq(alAt(desc, 0), alSym("xae-raw-ctor")) {
				return xaeSnapLenv(
					alTail(lenv),
					depth,
					alCons(alCons(sym, []any{
						alSym("sraw"),
						alAt(desc, 1),
						alAt(desc, 2),
						alAt(desc, 3),
						alAt(desc, 4),
						alAt(desc, 6),
						alAt(desc, 7),
					}), acc),
				)
			} else if alEq(alAt(desc, 0), alSym("xae-trait-disp")) {
				return xaeSnapLenv(
					alTail(lenv),
					depth,
					alCons(alCons(sym, []any{alSym("stdisp"), alAt(desc, 1), alAt(desc, 2), alAt(desc, 3), alAt(desc, 4)}), acc),
				)
			} else if (alEq(alAt(desc, 0), alSym("xae-clo")) && (depth > 0)) {
				sub := xaeSnapLenv(alAt(desc, 3), alWrap((depth - 1)), nil)
				return xaeSnapLenv(alTail(lenv), depth, alCons(alCons(sym, xaeSnapClo(desc, sub)), acc))
			} else {
				return xaeSnapLenv(alTail(lenv), depth, acc)
			}
		} else {
			return xaeSnapLenv(alTail(lenv), depth, acc)
		}
	}
}

// Serializes a top-level builtin or closure value into a sendable snapshot vector for actor spawn.
func xaeSnapFn(fn XaeCallable) []any {
	desc := fn()
	if alEq(alAt(desc, 0), alSym("xae-builtin")) {
		return []any{alSym("sb"), alAt(desc, 1)}
	} else if alEq(alAt(desc, 0), alSym("xae-raw-ctor")) {
		return []any{
			alSym("sraw"),
			alAt(desc, 1),
			alAt(desc, 2),
			alAt(desc, 3),
			alAt(desc, 4),
			alAt(desc, 6),
			alAt(desc, 7),
		}
	} else if alEq(alAt(desc, 0), alSym("xae-trait-disp")) {
		return []any{alSym("stdisp"), alAt(desc, 1), alAt(desc, 2), alAt(desc, 3), alAt(desc, 4)}
	} else {
		return xaeSnapClo(desc, xaeSnapLenv(alAt(desc, 3), 4, nil))
	}
}

// Serializes non-default global bindings into pure snapshot entries transferable across OS-thread actors.
func xaeSnapGenvLoop(m XaeSymMap, ks XaeSymList, acc XaeSymMap) XaeSymMap {
	if (ks == nil) {
		return acc
	} else {
		sym := alHead(ks)
		v := alGet(m, sym)
		if alTruthy(functionp(v)) {
			desc := v()
			if alEq(alAt(desc, 0), xaeFutureSentinel) {
				return xaeSnapGenvLoop(m, alTail(ks), alPut(acc, sym, []any{alSym("sfut"), xaeSnapFn(alAt(desc, 1))}))
			} else if alEq(alAt(desc, 0), alSym("xae-builtin")) {
				if alEq(alAt(desc, 1), sym) {
					return xaeSnapGenvLoop(m, alTail(ks), acc)
				} else {
					return xaeSnapGenvLoop(m, alTail(ks), alPut(acc, sym, []any{alSym("sb"), alAt(desc, 1)}))
				}
			} else if alEq(alAt(desc, 0), alSym("xae-raw-ctor")) {
				return xaeSnapGenvLoop(
					m,
					alTail(ks),
					alPut(acc, sym, []any{
						alSym("sraw"),
						alAt(desc, 1),
						alAt(desc, 2),
						alAt(desc, 3),
						alAt(desc, 4),
						alAt(desc, 6),
						alAt(desc, 7),
					}),
				)
			} else if alEq(alAt(desc, 0), alSym("xae-trait-disp")) {
				return xaeSnapGenvLoop(
					m,
					alTail(ks),
					alPut(acc, sym, []any{alSym("stdisp"), alAt(desc, 1), alAt(desc, 2), alAt(desc, 3), alAt(desc, 4)}),
				)
			} else {
				sub := xaeSnapLenv(alAt(desc, 3), 4, nil)
				return xaeSnapGenvLoop(m, alTail(ks), alPut(acc, sym, xaeSnapClo(desc, sub)))
			}
		} else if alTruthy(xaeIsPureP(v)) {
			return xaeSnapGenvLoop(m, alTail(ks), alPut(acc, sym, []any{alSym("sv"), xaeWirePack(v)}))
		} else {
			return xaeSnapGenvLoop(m, alTail(ks), acc)
		}
	}
}

// Bundles global bindings, node/peer state, struct metadata, and contract mode for spawning a child actor.
func xaeSnapGenv(genv []any) []any {
	m := xaeGenvBindings(genv)
	return []any{
		xaeSnapGenvLoop(m, mapKeys(m), map[any]any{}),
		xaeGenvNode(genv),
		xaeGenvPeers(genv),
		xaeGenvStructs(genv),
		xaeGenvCtr(genv),
		xaeGenvCaps(genv),
	}
}

// Reconstructs a live lexical environment from a spawned actor's serialized closure snapshot.
func xaeRestoreLenv(entries XaeLenv, genv []any, acc XaeLenv) XaeLenv {
	if (entries == nil) {
		return reverse(acc)
	} else {
		ent := alHead(entries)
		sym := alHead(ent)
		val := xaeRestoreVal(alTail(ent), genv)
		return xaeRestoreLenv(alTail(entries), genv, alCons(alCons(sym, val), acc))
	}
}

// Materializes a serialized pure value, builtin, future, or closure snapshot inside a child actor's genv.
func xaeRestoreVal(sval []any, genv []any) any {
	tag := alAt(sval, 0)
	if alEq(tag, alSym("sv")) {
		return xaeWireUnpack(alAt(sval, 1))
	} else if alEq(tag, alSym("sfut")) {
		return xaeMakeFuture(xaeRestoreVal(alAt(sval, 1), genv))
	} else if alEq(tag, alSym("sb")) {
		return alGet(xaeGenvBindings(genv), alAt(sval, 1))
	} else if alEq(tag, alSym("sraw")) {
		return xaeMakeRawCtor(
			alAt(sval, 1),
			alAt(sval, 2),
			alAt(sval, 3),
			alAt(sval, 4),
			genv,
			alAt(sval, 5),
			alVecGetOr(sval, 6, nil),
		)
	} else if alEq(tag, alSym("stdisp")) {
		return xaeMakeTraitDisp(alAt(sval, 1), alAt(sval, 2), alAt(sval, 3), alAt(sval, 4))
	} else {
		rlenv := xaeRestoreLenv(alAt(sval, 3), genv, nil)
		reqs := alVecGetOr(sval, 5, nil)
		ens := alVecGetOr(sval, 6, nil)
		ptypes := alVecGetOr(sval, 7, nil)
		rtWire := alVecGetOr(sval, 8, nil)
		rt := func() any { if (pairp(rtWire) && alEq(alHead(rtWire), alSym("__xae_wire_lamrt"))) { return alCons(xaeLamRetTag, alTail(rtWire)) }; return rtWire }()
		isLam := alVecGetOr(sval, 9, nil)
		restIdx := alVecGetOr(sval, 10, -1)
		if alTruthy(isLam) {
			return xaeMakeLamClo(alAt(sval, 1), alAt(sval, 2), rlenv, genv, ptypes, rt, restIdx)
		} else {
			return xaeMakeCloTrc(
				alAt(sval, 1),
				alAt(sval, 2),
				rlenv,
				genv,
				alAt(sval, 4),
				reqs,
				ens,
				nil,
				ptypes,
				rt,
				restIdx,
				alVecGetOr(sval, 11, -1),
			)
		}
	}
}

// Populates a newly spawned child actor's global environment from the parent's binding snapshot.
func xaeRestoreGenvLoop(snapMap XaeSymMap, ks XaeSymList, genv []any) []any {
	if (ks == nil) {
		return genv
	} else {
		sym := alHead(ks)
		val := xaeRestoreVal(alGet(snapMap, sym), genv)
		ng := xaeEnvDefineGlobal(sym, val, genv)
		return xaeRestoreGenvLoop(snapMap, alTail(ks), ng)
	}
}

// Top-level zero-capture entry point invoked by native OS-thread (spawn ...)
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeActorEntry(fnSnap any, args any, genvSnap any, spawnerPid any) any {
	cg0 := xaeMakeEnvEx(true)
	cg1 := xaeGenvWithNode(cg0, alAt(genvSnap, 1))
	cg2 := xaeGenvWithPeers(cg1, alAt(genvSnap, 2))
	cg3 := xaeGenvWithStructs(cg2, alAt(genvSnap, 3))
	cg4 := xaeGenvWithCaps(xaeGenvWithCtr(cg3, alAt(genvSnap, 4)), alVecGetOr(genvSnap, 5, xaeCapsAll()))
	smap := alAt(genvSnap, 0)
	cgenv := xaeRestoreGenvLoop(smap, mapKeys(smap), cg4)
	fn := xaeRestoreVal(fnSnap, cgenv)
	uargs := xaeWireUnpack(args)
	res := alCatchReturn(func() any {
		v, _ := xaeApplyTail(fn, uargs, cgenv)
		return alCons(xaeOkSentinel, v)
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		_ = nil
	} else {
		panic("actor-crash")
	}
	return nil
}

// Blocking mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
// !caps: !actors
func xaeRecvRawBlocking(genv any) (any, any) {
	return xaeWireUnpack(recv()), genv
}

// Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
// !caps: !actors
func xaeRecvRawTimeout(ms any, genv any) (any, any) {
	r := recvTimeout(ms)
	return func() any { if (r == nil) { return nil }; return alCons(alHead(r), xaeWireUnpack(alTail(r))) }(), genv
}

// Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match.
// !caps: (!io !actors)
func xaeRecvMboxUntil(deadline any, genv any) any {
	if (deadline < 0) {
		return alValues(alCons(alSym("ok"), xaeWireUnpack(recv())), genv)
	} else if (deadline == 0) {
		r := recvTimeout(0)
		return alValues(func() any { if (r == nil) { return nil }; return alCons(alHead(r), xaeWireUnpack(alTail(r))) }(), genv)
	} else {
		rem := (deadline - sysTimeNs())
		if (rem <= 0) {
			return alValues(nil, genv)
		} else {
			wms0 := alDiv(rem, 1000000)
			wms := func() any { if (wms0 <= 0) { return 1 }; return wms0 }()
			hit := recvTimeout(wms)
			if (hit == nil) {
				return xaeRecvMboxUntil(deadline, genv)
			} else {
				return alValues(alCons(alHead(hit), xaeWireUnpack(alTail(hit))), genv)
			}
		}
	}
}

// Serves (recv) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps since a raw struct may arrive.
// !caps: !actors
func xaeRecvLoop(genv any) any {
	return xaeRecvRawBlocking(func() any { if alEq(alAt(genv, 17), alSym("plain-maps")) { return alPut(genv, 17, nil) }; return genv }())
}

// Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages.
// !caps: !actors
func xaeRecvTimeoutLoop(ms any, genv any) any {
	return xaeRecvRawTimeout(
		ms,
		func() any { if alEq(alAt(genv, 17), alSym("plain-maps")) { return alPut(genv, 17, nil) }; return genv }(),
	)
}

