// [Alien pure view (go) | 54 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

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

// Every capability, outside any `!dyn` region: the context of top-level code, `--call`, actors and jit units.
func xaeCapsAll() int64 {
	return 767
}

// Bit marking a `!dyn` trust region, in which calls keep the `!dyn` function's capabilities.
func xaeCapsDynBit() int64 {
	return 256
}

// Mask of one capability name without its `!` (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16, `actors`=32,
// `jit`=64, `try`=128, `dyn`=256, `ffi`=512 and the composites), or -1 for a name it does not know.
func xaeCapNameMask(c string) int64 {
	if alEqual(c, "io") {
		return 1
	} else if alEqual(c, "fs-ro") {
		return 2
	} else if alEqual(c, "fs-rw") {
		return 4
	} else if alEqual(c, "fs") {
		return 6
	} else if alEqual(c, "net") {
		return 8
	} else if alEqual(c, "exec") {
		return 16
	} else if alEqual(c, "actors") {
		return 32
	} else if alEqual(c, "jit") {
		return 64
	} else if alEqual(c, "try") {
		return 128
	} else if alEqual(c, "dyn") {
		return 256
	} else if alEqual(c, "ffi") {
		return 512
	} else if alEqual(c, "io+ffi") {
		return 513
	} else if alEqual(c, "io+fs-ro") {
		return 3
	} else if alEqual(c, "io+fs-rw") {
		return 5
	} else if alEqual(c, "pure") {
		return 0
	} else {
		return -1
	}
}

// Mask of one capability-clause symbol: a capability, or -1 for an effect variable, an unknown name or a non-symbol.
func xaeCapSymMask(x any, effset any) int64 {
	if (!(symbolp(x) && (!(x == nil)) && alTruthy(xaeSymBangP(x)))) {
		return -1
	} else {
		s := stringDowncase(alStr(x))
		if alHas(effset, s) {
			return -1
		} else {
			return xaeCapNameMask(alSub(s, 1, alLen(s)))
		}
	}
}

// OR of the masks of a capability list, or -1 when any element is not a known capability.
func xaeCapListMask(xs any, effset any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if (!pairp(xs)) {
		return -1
	} else {
		m := xaeCapSymMask(alHead(xs), effset)
		if (m < 0) {
			return -1
		} else {
			return xaeCapListMask(alTail(xs), effset, (acc | m))
		}
	}
}

// True when some parameter of a parameter list carries a type annotation.
func xaeCapsTypedParamsP(ps any) bool {
	if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return true
	} else {
		return xaeCapsTypedParamsP(alTail(ps))
	}
}

// Capability mask of a capability clause (a `!cap` symbol or a list of them), or `typed`'s default when there is no
// clause: 0 (pure) for typed code, -1 (keep the caller's context) for wholly untyped code. A clause naming an effect
// variable or an unknown capability is -1.
func xaeCapsSpecMask(spec any, effset any, typed bool) int64 {
	if (spec == nil) {
		if alTruthy(typed) {
			return 0
		} else {
			return -1
		}
	} else if symbolp(spec) {
		return xaeCapSymMask(spec, effset)
	} else {
		return xaeCapListMask(spec, effset, 0)
	}
}

// Capability clause at the head of a definition tail (after any `-> RetType`), or nil.
func xaeCapsClause(after1 any) any {
	if (pairp(after1) &&
		pairp(alTail(after1)) &&
		(alTruthy(xaeSymBangP(alHead(after1))) ||
			(pairp(alHead(after1)) && alTruthy(xaeSymBangP(alHead(alHead(after1))))))) {
		return alHead(after1)
	} else {
		return nil
	}
}

// Subset of header effect variables `effset` that actually appear in capability clause list `xs`.
func xaeCapsSpecEffset(xs any, effset any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		s := stringDowncase(alStr(alHead(xs)))
		return xaeCapsSpecEffset(
			alTail(xs),
			effset,
			func() any { if alHas(effset, s) { return alPut(acc, s, true) }; return acc }(),
		)
	} else {
		return xaeCapsSpecEffset(alTail(xs), effset, acc)
	}
}

// Capability narrowing a `def` carries: its declared clause's mask, 0 (pure) for a typed or effect-polymorphic
// definition without one, -1 (keep the caller's context) for a wholly untyped definition without one (gradual code,
// which alien-eval runs without capability checks) or a clause naming an unknown capability. An effect-polymorphic
// header yields `#(concrete-mask effect-param-indices)` restricted to the effect variables actually named in `spec`.
func xaeCapsOfDef(after1 any, effset any, eps any, typed bool, params any, wcons any) any {
	spec := xaeCapsClause(after1)
	if (eps == nil) {
		return xaeCapsSpecMask(spec, map[any]any{}, typed)
	} else if (spec == nil) {
		return 0
	} else {
		conc := xaeCapsConcrete(spec, effset)
		slist := func() any { if pairp(spec) { return spec }; return []any{spec} }()
		seff := xaeCapsSpecEffset(slist, effset, map[any]any{})
		idxs := xaeCapsEffIdxs(params, seff, 0, nil)
		if (conc < 0) {
			return -1
		} else if alTruthy(xaeCapsUnboundVarP(slist, params, seff)) {
			return []any{conc, idxs, xaeT18bCapsWspec(wcons, params, seff, nil)}
		} else if (idxs == nil) {
			return conc
		} else {
			return []any{conc, idxs}
		}
	}
}

// True when a clause names an effect variable no parameter annotation mentions: one a Wave-T18 `:where` constraint
// determines from the instance's effects (`(def (f a !e :where (Store a !e)) ...)`). The call then narrows to the
// clause's concrete capabilities plus the effects of the instances the constraints select for the arguments
// (`xae-t18b-caps-wspec-ub`), never to the caller's whole context.
func xaeCapsUnboundVarP(xs any, params any, effset any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alHas(effset, stringDowncase(alStr(alHead(xs)))) &&
		(!(alTruthy(xaeCapsParamsMentionP(params, stringDowncase(alStr(alHead(xs)))))))) {
		return true
	} else {
		return xaeCapsUnboundVarP(alTail(xs), params, effset)
	}
}

// True when some parameter annotation mentions the effect variable named `v`.
func xaeCapsParamsMentionP(ps any, v string) bool {
	if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		alTruthy(xaeCapsMentionsP([]any{alHead(alTail(alHead(ps)))}, alPut(map[any]any{}, v, true)))) {
		return true
	} else {
		return xaeCapsParamsMentionP(alTail(ps), v)
	}
}

// OR of the concrete capabilities of a clause, skipping its effect variables, or -1 for an unknown capability.
func xaeCapsConcrete(spec any, effset any) int64 {
	if (spec == nil) {
		return 0
	} else if symbolp(spec) {
		if alHas(effset, stringDowncase(alStr(spec))) {
			return 0
		} else {
			return xaeCapSymMask(spec, effset)
		}
	} else {
		return xaeCapsConcreteList(spec, effset, 0)
	}
}

// Worker of `xae-caps-concrete` over a clause list.
func xaeCapsConcreteList(xs any, effset any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if (!pairp(xs)) {
		return -1
	} else if (symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alHas(effset, stringDowncase(alStr(alHead(xs))))) {
		return xaeCapsConcreteList(alTail(xs), effset, acc)
	} else {
		m := xaeCapSymMask(alHead(xs), effset)
		if (m < 0) {
			return -1
		} else {
			return xaeCapsConcreteList(alTail(xs), effset, (acc | m))
		}
	}
}

// Indices of the parameters whose annotation mentions one of the header's effect variables.
func xaeCapsEffIdxs(ps any, effset any, i int64, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		alTruthy(xaeCapsMentionsP([]any{alHead(alTail(alHead(ps)))}, effset))) {
		return xaeCapsEffIdxs(alTail(ps), effset, alWrap((i + 1)), alCons(i, acc))
	} else {
		return xaeCapsEffIdxs(alTail(ps), effset, alWrap((i + 1)), acc)
	}
}

// True when a type expression mentions a name of `effset`.
func xaeCapsMentionsP(stk any, effset any) bool {
	if (!pairp(stk)) {
		return nil
	} else if symbolp(alHead(stk)) {
		if ((!(alHead(stk) == nil)) && alHas(effset, stringDowncase(alStr(alHead(stk))))) {
			return true
		} else {
			return xaeCapsMentionsP(alTail(stk), effset)
		}
	} else if pairp(alHead(stk)) {
		return xaeCapsMentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), effset)
	} else {
		return xaeCapsMentionsP(alTail(stk), effset)
	}
}

// Effective capabilities of a context: `!fs-rw` implies `!fs-ro`, as in the compiler's `xa-cap-allowed-p` and
// `xa-air-cap-allowed-p`.
func xaeCapsEff(ctx int64) int64 {
	if ((ctx & 4) == 0) {
		return ctx
	} else {
		return (ctx | 2)
	}
}

// Context a call runs in: unchanged for a callee that does not narrow (-1) and inside a `!dyn` region (whose dynamic
// calls run with the `!dyn` function's own capabilities, the documented trust boundary), else the intersection of the
// caller's effective context with the callee's capabilities, marked as a `!dyn` region when the callee declares
// `!dyn`. A definition whose own body uses an undeclared capability is refused statically
// (`xae-t12c-chk-direct`), so a `!dyn` region only runs what reaches it through first-class values.
func xaeCapsNarrow(ctx int64, c int64) int64 {
	if (c < 0) {
		return ctx
	} else if (!((ctx & xaeCapsDynBit()) == 0)) {
		return ctx
	} else if (!((c & xaeCapsDynBit()) == 0)) {
		return ((xaeCapsEff(ctx) & c) | xaeCapsDynBit())
	} else {
		return (xaeCapsEff(ctx) & c)
	}
}

// True when a callee's capability narrowing `c` (an int, or an effect-polymorphic record) certainly keeps `ctx`.
func xaeCapsKeepsP(ctx int64, c any) bool {
	return ((!vecp(c)) && (xaeCapsNarrow(ctx, c) == ctx))
}

// Narrowing of a call: an int stays itself; an effect-polymorphic record `#(concrete idxs)` becomes its concrete
// capabilities plus the effect upper bounds of the arguments at `idxs`, or -1 when one of them is unknown.
func xaeCapsResolve(c any, argVals any, genv any) int64 {
	if (!vecp(c)) {
		return c
	} else if (alLen(c) > 2) {
		u := xaeCapsResolveIdxs(alAt(c, 1), argVals, 0, genv, alAt(c, 0))
		if (u < 0) {
			return (alAt(c, 0) | xaeT18bCapsWspecUb(alAt(c, 2), argVals, genv))
		} else {
			return (u | xaeT18bCapsWspecUb(alAt(c, 2), argVals, genv))
		}
	} else {
		return xaeCapsResolveIdxs(alAt(c, 1), argVals, 0, genv, alAt(c, 0))
	}
}

// Worker of `xae-caps-resolve` over the effect-parameter indices.
func xaeCapsResolveIdxs(idxs any, args any, i int64, genv any, acc int64) int64 {
	if (idxs == nil) {
		return acc
	} else if (!pairp(args)) {
		return -1
	} else if (i < alHead(idxs)) {
		return xaeCapsResolveIdxs(idxs, alTail(args), alWrap((i + 1)), genv, acc)
	} else {
		u := xaeCapsValUb(alHead(args), genv)
		if (u < 0) {
			return -1
		} else {
			return xaeCapsResolveIdxs(alTail(idxs), alTail(args), alWrap((i + 1)), genv, (acc | u))
		}
	}
}

// Upper bound on the capabilities calling a function value can use, or -1 when unknown: a builtin's table entry, 0
// for a constructor, a typed definition's declared capabilities, a lambda's direct effects (`xae-caps-lam-ub`).
func xaeCapsValUb(v any, genv any) int64 {
	if (!alTruthy(functionp(v))) {
		return -1
	} else {
		desc := v()
		k := alAt(desc, 0)
		if alEq(k, alSym("xae-builtin")) {
			return xaeCapsBiUb(alStr(alAt(desc, 1)))
		} else if alEq(k, alSym("xae-raw-ctor")) {
			return 0
		} else if (!(alEq(k, alSym("xae-clo")))) {
			return -1
		} else {
			c := alVecGetOr(desc, 13, -1)
			if vecp(c) {
				return -1
			} else if (c >= xaeCapsDynBit()) {
				if ((c & xaeCapsDynBit()) == 0) {
					return c
				} else {
					return -1
				}
			} else if (c >= 0) {
				return c
			} else if alEqual(alAt(desc, 5), "<lambda>") {
				return xaeCapsLamUb(desc, genv)
			} else {
				return -1
			}
		}
	}
}

// Capability mask a builtin's call needs, or -1 for `funcall` / `apply` (which run another function).
func xaeCapsBiUb(nm string) int64 {
	if (alEqual(nm, "funcall") || alEqual(nm, "apply")) {
		return -1
	} else {
		cn := xaeBiCapName(nm)
		if (cn == nil) {
			return 0
		} else {
			return xaeCapNameMask(cn)
		}
	}
}

// Upper bound on the capabilities a lambda's body uses directly, or -1 when it calls anything this scan cannot bound
// (a local or captured function, an unmodeled form) or is larger than the scan budget.
func xaeCapsLamUb(desc any, genv any) int64 {
	return xaeCapsScan(
		xaeCapsPushForms(alAt(desc, 2), xaeCapsParamNames(alAt(desc, 1), nil), nil),
		alAt(desc, 3),
		genv,
		0,
		0,
	)
}

// Lowercase-insensitive names a parameter or binder list introduces.
func xaeCapsParamNames(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if symbolp(alHead(ps)) {
		return xaeCapsParamNames(alTail(ps), alCons(alHead(ps), acc))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps)))) {
		return xaeCapsParamNames(alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaeCapsParamNames(alTail(ps), acc)
	}
}

// Pushes each form of a body as a `(form . locals)` scan item.
func xaeCapsPushForms(fs any, locals any, rem any) any {
	if (!pairp(fs)) {
		return rem
	} else {
		return xaeCapsPushForms(alTail(fs), locals, alCons(alCons(alHead(fs), locals), rem))
	}
}

// True when `h` names a local of the scan or a binding of the closure's captured environment.
func xaeCapsLocalP(h any, locals any, clenv any) bool {
	return (alTruthy(xaeMemq(h, locals)) || (!(xaeLenvFind(h, clenv) == nil)))
}

// Special forms the lambda scan reads through (their operands are expressions).
func xaeCapsPlainFormP(s string) bool {
	return (alEqual(s, "if") ||
		alEqual(s, "progn") ||
		alEqual(s, "and") ||
		alEqual(s, "or") ||
		alEqual(s, "values") ||
		alEqual(s, "with-arena") ||
		alEqual(s, "catch-return") ||
		alEqual(s, "return-val") ||
		alEqual(s, "__xa_vec_lit") ||
		alEqual(s, "future"))
}

// Worklist scan of a lambda body for `xae-caps-lam-ub` (budget 64 compound forms).
func xaeCapsScan(stk any, clenv any, genv any, n int64, acc int64) int64 {
	if (!pairp(stk)) {
		return acc
	} else if (n > 64) {
		return -1
	} else {
		e := alHead(alHead(stk))
		locals := alTail(alHead(stk))
		rem := alTail(stk)
		if (!pairp(e)) {
			return xaeCapsScan(rem, clenv, genv, n, acc)
		} else if (!(symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
			return -1
		} else if alTruthy(xaeCapsLocalP(alHead(e), locals, clenv)) {
			return -1
		} else {
			return xaeCapsScanForm(
				alHead(e),
				stringDowncase(alStr(alHead(e))),
				e,
				locals,
				rem,
				clenv,
				genv,
				n,
				acc,
			)
		}
	}
}

// One compound form of the lambda scan, by head.
func xaeCapsScanForm(h any, s string, e any, locals any, rem any, clenv any, genv any, n int64, acc int64) int64 {
	if alEqual(s, "quote") {
		return xaeCapsScan(rem, clenv, genv, alWrap((n + 1)), acc)
	} else if alTruthy(xaeCapsPlainFormP(s)) {
		return xaeCapsScan(xaeCapsPushForms(alTail(e), locals, rem), clenv, genv, alWrap((n + 1)), acc)
	} else if alEqual(s, "cond") {
		return xaeCapsScan(xaeCapsPushClauses(alTail(e), locals, rem), clenv, genv, alWrap((n + 1)), acc)
	} else if (alEqual(s, "lambda") && pairp(alTail(e))) {
		return xaeCapsScan(
			xaeCapsPushForms(
				xaeT12sBody(alTail(alTail(e))),
				xaeCapsParamNames(alHead(alTail(e)), locals),
				rem,
			),
			clenv,
			genv,
			alWrap((n + 1)),
			acc,
		)
	} else if (alEqual(s, "let") && pairp(alTail(e))) {
		l2 := xaeCapsParamNames(alHead(alTail(e)), locals)
		return xaeCapsScan(
			xaeCapsPushInits(alHead(alTail(e)), locals, xaeCapsPushForms(alTail(alTail(e)), l2, rem)),
			clenv,
			genv,
			alWrap((n + 1)),
			acc,
		)
	} else if (alEqual(s, "let*") && pairp(alTail(e))) {
		pr := xaeCapsPushLetstarInits(alHead(alTail(e)), locals, rem)
		return xaeCapsScan(
			xaeCapsPushForms(alTail(alTail(e)), alHead(pr), alTail(pr)),
			clenv,
			genv,
			alWrap((n + 1)),
			acc,
		)
	} else {
		g := alGet(xaeGenvBindings(genv), h)
		u := func() any {
			if (g == nil) {
				return -1
			} else if ((alEqual(s, "funcall") || alEqual(s, "apply")) && pairp(alTail(e))) {
				return xaeCapsCalleeUb(alHead(alTail(e)), locals, clenv, genv)
			} else {
				return xaeCapsValUbFlat(g)
			}
		}()
		if (u < 0) {
			return -1
		} else {
			return xaeCapsScan(
				xaeCapsPushForms(
					func() any { if (alEqual(s, "funcall") || alEqual(s, "apply")) { return alTail(alTail(e)) }; return alTail(e) }(),
					locals,
					rem,
				),
				clenv,
				genv,
				alWrap((n + 1)),
				(acc | u),
			)
		}
	}
}

// Upper bound of a global function value without scanning further lambdas.
func xaeCapsValUbFlat(g any) int64 {
	if (alTruthy(functionp(g)) &&
		alEq(alAt(g(), 0), alSym("xae-clo")) &&
		(vecp(alVecGetOr(g(), 13, -1)) || (alVecGetOr(g(), 13, -1) < 0))) {
		return -1
	} else {
		return xaeCapsValUb(g, nil)
	}
}

// Upper bound of the callee operand of `funcall` / `apply` in a lambda scan: a global function name, else unknown.
func xaeCapsCalleeUb(f any, locals any, clenv any, genv any) int64 {
	if (symbolp(f) && (!(f == nil)) && (!(alTruthy(xaeCapsLocalP(f, locals, clenv))))) {
		g := alGet(xaeGenvBindings(genv), f)
		if (g == nil) {
			return -1
		} else {
			return xaeCapsValUbFlat(g)
		}
	} else {
		return -1
	}
}

// Pushes the elements of every `cond` clause.
func xaeCapsPushClauses(cls any, locals any, rem any) any {
	if (!pairp(cls)) {
		return rem
	} else {
		return xaeCapsPushClauses(
			alTail(cls),
			locals,
			func() any { if pairp(alHead(cls)) { return xaeCapsPushForms(alHead(cls), locals, rem) }; return rem }(),
		)
	}
}

// Pushes every binding initializer of a `let` binding list.
func xaeCapsPushInits(bnds any, locals any, rem any) any {
	if (!pairp(bnds)) {
		return rem
	} else {
		return xaeCapsPushInits(
			alTail(bnds),
			locals,
			func() any { if (pairp(alHead(bnds)) && pairp(alTail(alHead(bnds)))) { return alCons(alCons(alHead(alTail(alHead(bnds))), locals), rem) }; return rem }(),
		)
	}
}

// Pushes `let*` binding initializers sequentially, each seeing only earlier bindings, returning `(final-locals . stk)`.
func xaeCapsPushLetstarInits(bnds any, locals any, rem any) any {
	if (!pairp(bnds)) {
		return alCons(locals, rem)
	} else {
		b := alHead(bnds)
		nrem := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(alHead(alTail(b)), locals), rem) }; return rem }()
		nl := xaeCapsParamNames([]any{b}, locals)
		return xaeCapsPushLetstarInits(alTail(bnds), nl, nrem)
	}
}

// Capability a builtin requires, mirroring `xa-op-required-cap` in src/xa_comp_traits_prepass.aln (keep in sync), or
// nil for a pure builtin.
func xaeBiCapName(nm string) any {
	if (alLen(nm) < 4) {
		return nil
	} else if (alEqual(nm, "print") ||
		alEqual(nm, "print-err") ||
		alEqual(nm, "read-line") ||
		alEqual(nm, "cli-args") ||
		alEqual(nm, "sys-argv") ||
		alEqual(nm, "sys-time-ns") ||
		alEqual(nm, "sys-wall-seconds") ||
		alEqual(nm, "write-stdout")) {
		return "io"
	} else if (alEqual(nm, "read-file") ||
		alEqual(nm, "mmap-file") ||
		alEqual(nm, "sys-stat") ||
		alEqual(nm, "sys-readdir") ||
		alEqual(nm, "sys-lstat") ||
		alEqual(nm, "sys-readlink") ||
		alEqual(nm, "sys-getcwd") ||
		alEqual(nm, "sys-random-bytes")) {
		return "fs-ro"
	} else if (alEqual(nm, "write-file") ||
		alEqual(nm, "append-file") ||
		alEqual(nm, "bytes-write-file") ||
		alEqual(nm, "sys-mkdir") ||
		alEqual(nm, "sys-rename") ||
		alEqual(nm, "sys-unlink") ||
		alEqual(nm, "xa-write-elf-raw")) {
		return "fs-rw"
	} else if (alEqual(nm, "spawn") ||
		alEqual(nm, "self") ||
		alEqual(nm, "send") ||
		alEqual(nm, "recv") ||
		alEqual(nm, "recv-timeout") ||
		alEqual(nm, "monitor") ||
		alEqual(nm, "pmap")) {
		return "actors"
	} else if (alEqual(nm, "make-pid") || alEqual(nm, "node-listen") || alEqual(nm, "node-connect")) {
		return "net"
	} else if (alEqual(nm, "sys-exec") ||
		alEqual(nm, "proc-spawn") ||
		alEqual(nm, "proc-write") ||
		alEqual(nm, "proc-read-line") ||
		alEqual(nm, "proc-wait")) {
		return "exec"
	} else if alEqual(nm, "xa-try") {
		return "try"
	} else if (alEqual(nm, "xa-jit-call") ||
		alEqual(nm, "xa-jit-sandbox") ||
		alEqual(nm, "xa-jit-sandbox-stats") ||
		alEqual(nm, "xa-jit-sandbox-isolated")) {
		return "jit"
	} else {
		return xaeBiCapName2(nm)
	}
}

// Second half of `xae-bi-cap-name`: the prefix families (`ffi-`, `fd-`, `unix-`, `uring-`, `shm-ring-`) and the
// raw-fd builtins.
func xaeBiCapName2(nm string) any {
	if alEqual(nm, "sys-fd-read-bytes") {
		return "io+fs-ro"
	} else if alEqual(nm, "sys-fd-write-bytes") {
		return "io+fs-rw"
	} else if (alEqual(nm, "sys-fd-read-ptr") ||
		alEqual(nm, "sys-fd-read-exact-ptr") ||
		alEqual(nm, "sys-fd-write-ptr")) {
		return "io+ffi"
	} else if (alTruthy(xaeStrPfxP(nm, "ffi-")) &&
		(!(alEqual(nm, "ffi-null-ptr"))) &&
		(!(alEqual(nm, "ffi-ptr-null?"))) &&
		(!(alEqual(nm, "ffi-callback")))) {
		return "ffi"
	} else if (alEqual(nm, "fd-pread") ||
		alEqual(nm, "fd-pread-u8") ||
		alEqual(nm, "fd-size") ||
		alTruthy(xaeStrPfxP(nm, "fd-mmap")) ||
		alEqual(nm, "fd-munmap")) {
		return "fs-ro"
	} else if alTruthy(xaeStrPfxP(nm, "fd-")) {
		return "fs-rw"
	} else if (alTruthy(xaeStrPfxP(nm, "unix-")) || alTruthy(xaeStrPfxP(nm, "shm-ring-"))) {
		return "net"
	} else if (alEqual(nm, "uring-batch-pwrite-sync") || alEqual(nm, "uring-ring-pwrite-sync")) {
		return "fs-rw"
	} else if alTruthy(xaeStrPfxP(nm, "uring-")) {
		return "fs-ro"
	} else {
		return nil
	}
}

// True for a raw-fd byte builtin call on a literal stdio fd (0, 1 or 2), which needs only `io`, as the compiler's
// `xa-op-call-required-cap` reads it.
func xaeBiStdioCallP(nm string, args any) bool {
	return ((alEqual(nm, "sys-fd-read-bytes") || alEqual(nm, "sys-fd-write-bytes")) &&
		pairp(args) &&
		numberp(alHead(args)) &&
		(!f64p(alHead(args))) &&
		(alHead(args) >= 0) &&
		(alHead(args) <= 2))
}

// Raises the capability error when the running function's context does not allow builtin `bname`'s capability, so
// the effect never runs; returns t otherwise. Pure builtins and an unrestricted context pass at once; `!fs-rw`
// grants `!fs-ro` (`xae-caps-eff`).
func xaeCapsCheck(bname any, args any, genv any) any {
	ctx := xaeCapsEff(xaeGenvCaps(genv))
	if (ctx == xaeCapsAll()) {
		return true
	} else {
		nm := alStr(bname)
		cn := func() any { if alTruthy(xaeBiStdioCallP(nm, args)) { return "io" }; return xaeBiCapName(nm) }()
		m := func() any { if (cn == nil) { return 0 }; return xaeCapNameMask(cn) }()
		if ((m <= 0) || ((ctx & m) == m)) {
			return true
		} else {
			return xaeRaise(alCat("Capability error: ", nm, " requires !", cn, ", which the running function does not declare (functions are pure by default; an effect", " reached through a first-class value is charged to the function that runs it)"))
		}
	}
}

// Display of a capability clause as the compiler prints it (`!dyn`, `(!actors !try)`).
func xaeT12cClauseDisp(spec any) string {
	return stringDowncase(xaeFormatSexp(spec))
}

// Raises the compiler's capability diagnostic for a definition whose own body needs capability `cn`.
func xaeT12cFail(fname string, cn string, spec any) any {
	return xaeRaise(func() any { if (spec == nil) { return alCat("Capability error in ", fname, ": requires !", cn, " (functions are pure by default; annotate !", cn, " if intended)") }; return alCat("Capability error in ", fname, ": requires !", cn, " not in ", xaeT12cClauseDisp(spec)) }())
}

// First part of capability name `cn` (`io`, or the parts of a composite such as `io+fs-rw`) that effective mask
// `m` does not grant, or nil when it grants every part.
func xaeT12cMissingPart(cn string, m int64) any {
	parts := xaeT12eCapParts(cn, 0, 0, nil)
	return xaeT12cMissingLoop(parts, m)
}

// Worker of `xae-t12c-missing-part` over `!`-prefixed part names.
func xaeT12cMissingLoop(ps any, m int64) any {
	if (!pairp(ps)) {
		return nil
	} else {
		nm := alSub(alHead(ps), 1, alLen(alHead(ps)))
		pm := xaeCapNameMask(nm)
		if ((pm >= 0) && ((m & pm) == pm)) {
			return xaeT12cMissingLoop(alTail(ps), m)
		} else {
			return nm
		}
	}
}

// Capability an unshadowed call head needs (with the stdio raw-fd rule), or nil.
func xaeT12cHeadCap(hn string, args any, shadow any, cx any) any {
	if (alHas(shadow, hn) ||
		(alMapGetOr(xaeT12sCxCounts(cx), hn, 0) > 0) ||
		alHas(xaeT12sCxSigs(cx), hn)) {
		return nil
	} else if alTruthy(xaeBiStdioCallP(hn, args)) {
		return "io"
	} else if ((alEqual(hn, "funcall") || alEqual(hn, "apply")) &&
		pairp(args) &&
		symbolp(alHead(args)) &&
		(!(alHead(args) == nil))) {
		return xaeT12cHeadCap(stringDowncase(alStr(alHead(args))), nil, shadow, cx)
	} else {
		return xaeBiCapName(hn)
	}
}

// Scope extended with every name a binder list introduces.
func xaeT12cShadowBinders(bs any, shadow any) any {
	if (!pairp(bs)) {
		return shadow
	} else if alTruthy(xaeT12sNm(alHead(bs))) {
		return xaeT12cShadowBinders(alTail(bs), alPut(shadow, xaeT12sNm(alHead(bs)), true))
	} else if pairp(alHead(bs)) {
		return xaeT12cShadowBinders(alTail(bs), xaeT12sBindAllSyms([]any{alHead(alHead(bs))}, shadow))
	} else {
		return xaeT12cShadowBinders(alTail(bs), shadow)
	}
}

// Pushes each form with scope `shadow` onto the direct-effect scan worklist.
func xaeT12cPush(fs any, shadow any, rem any) any {
	if (!pairp(fs)) {
		return rem
	} else {
		return xaeT12cPush(alTail(fs), shadow, alCons(alCons(alHead(fs), shadow), rem))
	}
}

// Pushes the bodies of `case` / `match` clauses (never `case` keys); `pat` binds each clause's pattern symbols.
func xaeT12cPushArms(cls any, shadow any, pat bool, rem any) any {
	if (!pairp(cls)) {
		return rem
	} else {
		return xaeT12cPushArms(
			alTail(cls),
			shadow,
			pat,
			func() any {
				if pairp(alHead(cls)) {
					return xaeT12cPush(
						alTail(alHead(cls)),
						func() any { if alTruthy(pat) { return xaeT12sBindAllSyms([]any{alHead(alHead(cls))}, shadow) }; return shadow }(),
						rem,
					)
				} else {
					return rem
				}
			}(),
		)
	}
}

// Worklist scan of a definition body for the capabilities it needs directly (lambda bodies and `xa-try` thunks
// included, as the compiler charges them to the enclosing definition); calls the checker `k` on each one.
func xaeT12cScan(stk any, cx any, fname string, m int64, spec any) any {
	if (!pairp(stk)) {
		return true
	} else {
		e := alHead(alHead(stk))
		sh := alTail(alHead(stk))
		rem := alTail(stk)
		hn := xaeT12sHd(e)
		if (!pairp(e)) {
			return xaeT12cScan(rem, cx, fname, m, spec)
		} else if (hn == nil) {
			return xaeT12cScan(xaeT12cPush(e, sh, rem), cx, fname, m, spec)
		} else if alHas(sh, hn) {
			return xaeT12cScan(xaeT12cPush(alTail(e), sh, rem), cx, fname, m, spec)
		} else {
			return xaeT12cScan(xaeT12cStep(hn, e, sh, rem, cx, fname, m, spec), cx, fname, m, spec)
		}
	}
}

// One form of `xae-t12c-scan`: returns the new worklist, raising on a capability the definition does not declare.
func xaeT12cStep(hn string, e any, sh any, rem any, cx any, fname string, m int64, spec any) any {
	if (alTruthy(xaeT12sOpaqueP(hn)) ||
		alTruthy(xaeT12sDefHeadP(hn)) ||
		alEqual(hn, "requires") ||
		alEqual(hn, "ensures") ||
		alEqual(hn, "decreases")) {
		return rem
	} else if (alEqual(hn, "lambda") && pairp(alTail(e))) {
		return xaeT12cPush(xaeT12sBody(alTail(alTail(e))), xaeT12cShadowBinders(alHead(alTail(e)), sh), rem)
	} else if ((alEqual(hn, "let") || alEqual(hn, "par-let")) && pairp(alTail(e))) {
		s2 := xaeT12cShadowBinders(alHead(alTail(e)), sh)
		return xaeT12cPush(alTail(alTail(e)), s2, xaeT12cPush(xaeT12cInits(alHead(alTail(e)), nil), sh, rem))
	} else if (alEqual(hn, "let*") && pairp(alTail(e))) {
		pr := xaeT12cPushLetstarInits(alHead(alTail(e)), sh, rem)
		return xaeT12cPush(alTail(alTail(e)), alHead(pr), alTail(pr))
	} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
		return alCons(alCons(nth(2, e), sh), xaeT12cPush(alTail(alTail(alTail(e))), xaeT12cShadowBinders(alHead(alTail(e)), sh), rem))
	} else if (alEqual(hn, "case") && pairp(alTail(e))) {
		return alCons(alCons(alHead(alTail(e)), sh), xaeT12cPushArms(alTail(alTail(e)), sh, nil, rem))
	} else if (alEqual(hn, "match") && pairp(alTail(e))) {
		return alCons(alCons(alHead(alTail(e)), sh), xaeT12cPushArms(alTail(alTail(e)), sh, true, rem))
	} else if alEqual(hn, "recv-match") {
		return xaeT12cPushArms(alTail(e), sh, true, rem)
	} else {
		cn := xaeT12cHeadCap(hn, alTail(e), sh, cx)
		miss := func() any { if (cn == nil) { return nil }; return xaeT12cMissingPart(cn, m) }()
		if (miss == nil) {
			return xaeT12cPush(alTail(e), sh, rem)
		} else {
			return xaeT12cFail(fname, miss, spec)
		}
	}
}

// Initializer expressions of a binding list.
func xaeT12cInits(bnds any, acc any) any {
	if (!pairp(bnds)) {
		return acc
	} else {
		return xaeT12cInits(
			alTail(bnds),
			func() any { if (pairp(alHead(bnds)) && pairp(alTail(alHead(bnds)))) { return alCons(alHead(alTail(alHead(bnds))), acc) }; return acc }(),
		)
	}
}

// Pushes `let*` initializers sequentially so each initializer sees only earlier binders, returning `(final-sh . stk)`.
func xaeT12cPushLetstarInits(bnds any, sh any, rem any) any {
	if (!pairp(bnds)) {
		return alCons(sh, rem)
	} else {
		b := alHead(bnds)
		nrem := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(alHead(alTail(b)), sh), rem) }; return rem }()
		nsh := xaeT12cShadowBinders([]any{b}, sh)
		return xaeT12cPushLetstarInits(alTail(bnds), nsh, nrem)
	}
}

// Static check of one definition's own body: a typed or capability-annotated definition that directly uses an
// effectful builtin its clause does not grant (effect variables grant nothing concrete, `!dyn` grants no
// capability, `!fs-rw` grants `!fs-ro`) is refused with the compiler's diagnostic. Wholly untyped definitions
// without a clause (gradual code), names defined more than once and clauses naming unknown capabilities are skipped.
func xaeT12cChkDef(fname string, params any, tail any, effset any, typed bool, cx any) any {
	rest := xaeT12sBody(tail)
	spec := xaeCapsClause(rest)
	conc := xaeCapsConcrete(spec, effset)
	if (((spec == nil) && (!alTruthy(typed))) ||
		(conc < 0) ||
		(alMapGetOr(xaeT12sCxCounts(cx), stringDowncase(fname), 0) > 1)) {
		return true
	} else {
		return xaeT12cScan(
			xaeT12cPush(
				func() any { if (spec == nil) { return rest }; return alTail(rest) }(),
				xaeT12cShadowBinders(params, map[any]any{}),
				nil,
			),
			cx,
			fname,
			xaeCapsEff((conc & (xaeCapsAll() ^ xaeCapsDynBit()))),
			spec,
		)
	}
}

// Static check of a concrete single-type `(impl (Trait Type) (def m ...) ...)`: each method's own body, named as
// the compiler names the lowered method (`__xat_impl_<trait>_<type>_<m>`).
func xaeT12cChkImpl(args any, cx any) any {
	hdr := func() any { if pairp(args) { return alHead(args) }; return nil }()
	if (pairp(hdr) &&
		alTruthy(xaeT12sNm(alHead(hdr))) &&
		pairp(alTail(hdr)) &&
		alTruthy(xaeT12sNm(alHead(alTail(hdr)))) &&
		(alTail(alTail(hdr)) == nil)) {
		return xaeT12cChkImplDefs(
			alTail(args),
			alCat("__xat_impl_", xaeT12sNm(alHead(hdr)), "_", xaeT12sNm(alHead(alTail(hdr))), "_"),
			cx,
		)
	} else {
		return true
	}
}

// Checks every `def` member of an impl body.
func xaeT12cChkImplDefs(ds any, pfx string, cx any) any {
	if (!pairp(ds)) {
		return true
	} else {
		d := alHead(ds)
		if (alTruthy(xaeT12sDefHeadP(xaeT12sHd(d))) &&
			pairp(alTail(d)) &&
			alTruthy(xaeT12sNm(alHead(alTail(d)))) &&
			pairp(alTail(alTail(d)))) {
			xaeT12cChkDef(
				alCat(pfx, xaeT12sNm(alHead(alTail(d)))),
				nth(2, d),
				alTail(alTail(alTail(d))),
				map[any]any{},
				true,
				cx,
			)
		} else {
			_ = true
		}
		return xaeT12cChkImplDefs(alTail(ds), pfx, cx)
	}
}

