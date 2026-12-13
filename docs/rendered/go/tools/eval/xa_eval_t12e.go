// [Alien pure view (go) | 108 fns, 0 structs | 6 effectful]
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
func alValues(xs ...any) []any { return xs }

// Capability names a definite effect clause may carry (`!dyn` admits every effect, so it is never definite).
func xaeT12eCapNameP(s any) bool {
	return (stringp(s) &&
		(alEqual(s, "!io") ||
			alEqual(s, "!fs-ro") ||
			alEqual(s, "!fs-rw") ||
			alEqual(s, "!fs") ||
			alEqual(s, "!net") ||
			alEqual(s, "!exec") ||
			alEqual(s, "!actors") ||
			alEqual(s, "!jit") ||
			alEqual(s, "!try") ||
			alEqual(s, "!ffi")))
}

// True when every element of a proper list is a capability name.
func xaeT12eAllCapsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT12eCapNameP(xaeT12sNm(alHead(xs)))) {
		return xaeT12eAllCapsP(alTail(xs))
	} else {
		return nil
	}
}

// Lowercase capability names of a capability list.
func xaeT12eCapNames(xs any, acc any) any {
	if (!pairp(xs)) {
		return xaeT12sUniq(reverse(acc), nil)
	} else {
		return xaeT12eCapNames(alTail(xs), alCons(xaeT12sNm(alHead(xs)), acc))
	}
}

// Definite effect set of an effect clause or effect type argument: `!pure` is the empty set (nil), a capability
// or a non-empty capability list is its names; an effect variable, `!dyn`, `()` or anything else is `unk`.
func xaeT12eEffOf(x any) any {
	nm := xaeT12sNm(x)
	if alEqual(nm, "!pure") {
		return nil
	} else if alTruthy(xaeT12eCapNameP(nm)) {
		return []any{nm}
	} else if (pairp(x) && alTruthy(xaeProperListP(x)) && alTruthy(xaeT12eAllCapsP(x))) {
		return xaeT12eCapNames(x, nil)
	} else {
		return alSym("unk")
	}
}

// Union of two effect name lists.
func xaeT12eUnion(a any, b any) any {
	return xaeT12sUniq(append(a, b), nil)
}

// Compiler-style display of an effect set: `()` when empty, the single name, or a parenthesized list.
func xaeT12eEffDisp(effs any) string {
	if (effs == nil) {
		return "()"
	} else if (alTail(effs) == nil) {
		return alHead(effs)
	} else {
		return alCat("(", xaeT12eJoin(effs, ""), ")")
	}
}

// Space-separated join of effect names.
func xaeT12eJoin(xs any, acc string) string {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaeT12eJoin(
			alTail(xs),
			func() any { if alEqual(acc, "") { return alHead(xs) }; return alCat(acc, " ", alHead(xs)) }(),
		)
	}
}

// Key under which the audit stores its struct table in its private copy of the declaration map.
func xaeT12eSkey() any {
	return alSym("__xa_t12s_structs")
}

// Struct table entry #(params fields) of a lowercase struct name, or nil (params are lowercase strings, `!e` kept).
func xaeT12eStruct(nm any, smap any) any {
	tbl := alGet(smap, xaeT12eSkey())
	if (tbl == nil) {
		return nil
	} else {
		return alGet(tbl, nm)
	}
}

// Field type expressions of a struct form's field list, or `bad` when a field is not a plain `(name T ...)` spec.
func xaeT12eFieldTys(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (pairp(fs) &&
		pairp(alHead(fs)) &&
		alTruthy(xaeT12sNm(alHead(alHead(fs)))) &&
		pairp(alTail(alHead(fs))) &&
		alTruthy(xaeProperListP(alHead(fs)))) {
		return xaeT12eFieldTys(alTail(fs), alCons(alHead(alTail(alHead(fs))), acc))
	} else {
		return alSym("bad")
	}
}

// Lowercase names of a struct header's parameters.
func xaeT12eHdrParams(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xaeT12eHdrParams(alTail(ps), alCons(xaeT12sNm(alHead(ps)), acc))
	}
}

// Records one `struct` / `defstruct` form in the struct table; a malformed one, or a name declared twice, is
// recorded as `bad` so no check relies on it.
func xaeT12eAddStruct(f any, acc any) any {
	hdr := alHead(alTail(f))
	nm := func() any { if pairp(hdr) { return xaeT12sNm(alHead(hdr)) }; return xaeT12sNm(hdr) }()
	ps := func() any { if pairp(hdr) { return xaeT12eHdrParams(alTail(hdr), nil) }; return nil }()
	fs := xaeT12eFieldTys(alTail(alTail(f)), nil)
	if (nm == nil) {
		return acc
	} else if (alHas(acc, nm) || alEq(fs, alSym("bad")) || (!alTruthy(xaeProperListP(f)))) {
		return alPut(acc, nm, alSym("bad"))
	} else {
		return alPut(acc, nm, []any{ps, fs})
	}
}

// Collects every top-level struct declaration (inside `progn`, `module` and `__xa_mod_top` wrappers).
func xaeT12eCollectStructs(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := xaeT12sHd(f)
		if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeProperListP(f))) {
			return xaeT12eCollectStructs(alTail(forms), xaeT12eCollectStructs(alTail(f), acc))
		} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
			return xaeT12eCollectStructs(alTail(forms), xaeT12eCollectStructs([]any{nth(2, f)}, acc))
		} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) && pairp(alTail(f))) {
			return xaeT12eCollectStructs(alTail(forms), xaeT12eAddStruct(f, acc))
		} else {
			return xaeT12eCollectStructs(alTail(forms), acc)
		}
	}
}

// The one effect parameter of a struct whose header declares exactly that (`(struct (Router !e) ...)`), or nil.
func xaeT12eSoleEffParam(st any) any {
	if (vecp(st) &&
		pairp(alAt(st, 0)) &&
		(alTail(alAt(st, 0)) == nil) &&
		stringp(alHead(alAt(st, 0))) &&
		(alLen(alHead(alAt(st, 0))) > 1) &&
		(alAt(alHead(alAt(st, 0)), 0) == 33)) {
		return alHead(alAt(st, 0))
	} else {
		return nil
	}
}

// Static type of an annotation the T12 table does not cover: `(S E)` on a struct whose only parameter is an effect
// parameter, with a definite effect argument, is `#(nom s effs)`; a `fn` type with a definite effect clause is
// `#(fnref effs)`; anything else is unknown.
func xaeT12eAppSty(et any, hd string, smap any, tpset any) any {
	n := xaeProperListLenLoop(alTail(et), 0)
	if alHas(tpset, hd) {
		return nil
	} else if ((alEqual(hd, "fn") || alEqual(hd, "function")) && (n == 3)) {
		ef := xaeT12eEffOf(nth(3, et))
		if alEq(ef, alSym("unk")) {
			return nil
		} else {
			return []any{alSym("fnref"), ef}
		}
	} else if ((n == 1) && (!(xaeT12eSoleEffParam(xaeT12eStruct(hd, smap)) == nil))) {
		ef := xaeT12eEffOf(alHead(alTail(et)))
		if alEq(ef, alSym("unk")) {
			return nil
		} else {
			return []any{alSym("nom"), hd, ef}
		}
	} else {
		return nil
	}
}

// Display of a nominal effect type, `(router !io)`.
func xaeT12eNomDisp(s any) string {
	return alCat("(", alAt(s, 1), " ", xaeT12eEffDisp(alAt(s, 2)), ")")
}

// Lower bound on the effects a reference to top-level function `nm` carries (nil when none is known).
func xaeT12eFnEffs(nm string, cx any) any {
	return alMapGetOr(xaeT12sCxEffmap(cx), nm, nil)
}

// Static type of a free symbol naming a top-level function with a known non-empty effect, or nil.
func xaeT12eSymSty(nm string, cx any) any {
	ef := xaeT12eFnEffs(nm, cx)
	if (ef == nil) {
		return nil
	} else {
		return []any{alSym("fnref"), ef}
	}
}

// Static type of a `lambda` literal whose body definitely performs an effect, or nil.
func xaeT12eLambdaSty(args any, env any, cx any) any {
	if (!pairp(args)) {
		return nil
	} else {
		ef := xaeT12eScan(
			xaeT12ePushAll(xaeT12sBody(alTail(args)), xaeT12sBindParams(alHead(args), env, cx), nil),
			cx,
			nil,
		)
		if (ef == nil) {
			return nil
		} else {
			return []any{alSym("fnref"), ef}
		}
	}
}

// Effects one constructor argument lends the struct's effect parameter `ep` through field type `fty`: a `fn`
// field whose effect clause is `ep` takes the argument's function effects, a `(S2 ep)` field its nominal effects.
func xaeT12eFieldEffs(fty any, ep string, s any) any {
	if (!(pairp(fty) && alTruthy(xaeProperListP(fty)))) {
		return nil
	} else if ((alEqual(xaeT12sHd(fty), "fn") || alEqual(xaeT12sHd(fty), "function")) &&
		(xaeProperListLenLoop(fty, 0) == 4) &&
		alEqual(xaeT12sNm(nth(3, fty)), ep) &&
		alEq(xaeT12sTag(s), alSym("fnref"))) {
		return alAt(s, 1)
	} else if ((xaeProperListLenLoop(fty, 0) == 2) &&
		alEqual(xaeT12sNm(alHead(alTail(fty))), ep) &&
		alEq(xaeT12sTag(s), alSym("nom")) &&
		alEqual(xaeT12sHd(fty), alAt(s, 1))) {
		return alAt(s, 2)
	} else {
		return nil
	}
}

// Union of the effects every constructor argument lends the effect parameter, a lower bound on the instance's.
func xaeT12eCtorEffs(ftys any, args any, ep string, env any, cx any, acc any) any {
	if ((!pairp(ftys)) || (!pairp(args))) {
		return acc
	} else {
		return xaeT12eCtorEffs(
			alTail(ftys),
			alTail(args),
			ep,
			env,
			cx,
			xaeT12eUnion(acc, xaeT12eFieldEffs(alHead(ftys), ep, xaeT12sSty(alHead(args), env, cx))),
		)
	}
}

// Static type of `(make-S a ...)` for a struct whose only parameter is an effect parameter: `#(nom s effs)` with
// the effects its arguments lend that parameter (a lower bound), or nil for any other call.
func xaeT12eCtorSty(hn string, args any, env any, cx any) any {
	if (!((alLen(hn) > 5) && alEqual(alSub(hn, 0, 5), "make-"))) {
		return nil
	} else {
		sn := alSub(hn, 5, alLen(hn))
		st := xaeT12eStruct(sn, xaeT12sCxSmap(cx))
		ep := xaeT12eSoleEffParam(st)
		if ((ep == nil) ||
			(alMapGetOr(xaeT12sCxCounts(cx), hn, 0) > 0) ||
			(!(xaeProperListLenLoop(args, 0) == xaeProperListLenLoop(alAt(st, 1), 0)))) {
			return nil
		} else {
			return []any{alSym("nom"), sn, xaeT12eCtorEffs(alAt(st, 1), args, ep, env, cx, nil)}
		}
	}
}

// Nominal element type shared by every element of a container literal, effects unioned, or nil when an element
// is not a nominal effect type of the same struct.
func xaeT12eNomsJoin(xs any, env any, cx any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		s := xaeT12sSty(alHead(xs), env, cx)
		if (!(alEq(xaeT12sTag(s), alSym("nom")))) {
			return nil
		} else if (acc == nil) {
			return xaeT12eNomsJoin(alTail(xs), env, cx, s)
		} else if alEqual(alAt(s, 1), alAt(acc, 1)) {
			return xaeT12eNomsJoin(
				alTail(xs),
				env,
				cx,
				[]any{alSym("nom"), alAt(s, 1), xaeT12eUnion(alAt(acc, 2), alAt(s, 2))},
			)
		} else {
			return nil
		}
	}
}

// Static type of a `(vec e ...)` / `(list e ...)` literal of nominal effect values: `#(vlit nom n)` or `#(llit nom)`
// (flow checks only: `car` of a heterogeneous list keeps its first element's type, never this join).
func xaeT12eLitSty(hn string, args any, env any, cx any) any {
	j := func() any { if pairp(args) { return xaeT12eNomsJoin(args, env, cx, nil) }; return nil }()
	if (j == nil) {
		return nil
	} else if alEqual(hn, "vec") {
		return []any{alSym("vlit"), j, xaeProperListLenLoop(args, 0)}
	} else {
		return []any{alSym("llit"), j}
	}
}

// Effects every call of a builtin performs, from the capability table the runtime check uses (`xae-bi-cap-name`,
// mirroring the compiler's `xa-op-required-cap`): `!io`, `!fs-rw`, ... or the parts of a composite such as `io+fs-ro`.
func xaeT12eBiEffs(hn string) any {
	cn := xaeBiCapName(hn)
	if (cn == nil) {
		return nil
	} else {
		return xaeT12eCapParts(cn, 0, 0, nil)
	}
}

// Splits a capability name on `+` into `!`-prefixed effect names.
func xaeT12eCapParts(cn string, start int64, i int64, acc any) any {
	if (i >= alLen(cn)) {
		return reverse(alCons(alCat("!", alSub(cn, start, i)), acc))
	} else if (alAt(cn, i) == 43) {
		return xaeT12eCapParts(
			cn,
			alWrap((i + 1)),
			alWrap((i + 1)),
			alCons(alCat("!", alSub(cn, start, i)), acc),
		)
	} else {
		return xaeT12eCapParts(cn, start, alWrap((i + 1)), acc)
	}
}

// Pushes every expression of a body onto the effect-scan worklist under scope `env`.
func xaeT12ePushAll(xs any, env any, rem any) any {
	if (!pairp(xs)) {
		return rem
	} else {
		return xaeT12ePushAll(alTail(xs), env, alCons(alCons(alHead(xs), env), rem))
	}
}

// Scope with every symbol of a binder list or pattern bound as an unknown local (over-shadowing only hides calls).
func xaeT12eShadow(x any, env any) any {
	return xaeT12sBindAllSyms([]any{x}, env)
}

// Scope with the name of every `let` binding bound as an unknown local.
func xaeT12eShadowBnds(bnds any, env any) any {
	if (!pairp(bnds)) {
		return env
	} else {
		nm := xaeT12sBndName(alHead(bnds))
		return xaeT12eShadowBnds(
			alTail(bnds),
			func() any { if (nm == nil) { return env }; return alPut(env, nm, nil) }(),
		)
	}
}

// Pushes every `let` binding initializer onto the effect-scan worklist under scope `env`.
func xaeT12ePushInits(bnds any, env any, rem any) any {
	if (!pairp(bnds)) {
		return rem
	} else {
		return xaeT12ePushInits(
			alTail(bnds),
			env,
			func() any { if (pairp(alHead(bnds)) && pairp(alTail(alHead(bnds)))) { return alCons(alCons(alHead(alTail(alHead(bnds))), env), rem) }; return rem }(),
		)
	}
}

// Pushes the bodies of `case` clauses (never their unevaluated keys) onto the effect-scan worklist.
func xaeT12ePushArms(cls any, env any, rem any) any {
	if (!pairp(cls)) {
		return rem
	} else {
		return xaeT12ePushArms(
			alTail(cls),
			env,
			func() any { if pairp(alHead(cls)) { return xaeT12ePushAll(alTail(alHead(cls)), env, rem) }; return rem }(),
		)
	}
}

// Effects the head call of one form performs itself: an unshadowed effectful builtin, a top-level function with a
// known effect, or `funcall` / `apply` of a local whose declared `fn` type carries one.
func xaeT12eHeadEffs(hn string, args any, env any, cx any) any {
	if alHas(env, hn) {
		return nil
	} else if alTruthy(xaeT12sBiP(hn, env, cx)) {
		if ((alEqual(hn, "funcall") || alEqual(hn, "apply")) && pairp(args) && symbolp(alHead(args))) {
			s := xaeT12sSty(alHead(args), env, cx)
			if alEq(xaeT12sTag(s), alSym("fnref")) {
				return alAt(s, 1)
			} else {
				return nil
			}
		} else {
			return xaeT12eBiEffs(hn)
		}
	} else {
		return xaeT12eFnEffs(hn, cx)
	}
}

// Worklist scan collecting a lower bound on the effects evaluating the queued `(expr . scope)` items performs.
// Bodies of `lambda`s an expression merely creates are latent and skipped, except a `lambda` applied directly by
// `funcall`; quoted data, `case` keys, nested definitions and pattern-binding forms are skipped too.
func xaeT12eScan(stk any, cx any, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		e := alHead(alHead(stk))
		env := alTail(alHead(stk))
		rem := alTail(stk)
		hn := xaeT12sHd(e)
		if (!pairp(e)) {
			return xaeT12eScan(rem, cx, acc)
		} else if (hn == nil) {
			return xaeT12eScan(xaeT12ePushAll(e, env, rem), cx, acc)
		} else if alHas(env, hn) {
			return xaeT12eScan(xaeT12ePushAll(alTail(e), env, rem), cx, acc)
		} else if (alTruthy(xaeT12sOpaqueP(hn)) ||
			alTruthy(xaeT12sDefHeadP(hn)) ||
			alEqual(hn, "lambda") ||
			alEqual(hn, "match") ||
			alEqual(hn, "recv-match")) {
			return xaeT12eScan(rem, cx, acc)
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(alTail(e))) {
			env2 := xaeT12eShadowBnds(alHead(alTail(e)), env)
			return xaeT12eScan(
				xaeT12ePushInits(
					alHead(alTail(e)),
					func() any { if alEqual(hn, "let*") { return env2 }; return env }(),
					xaeT12ePushAll(alTail(alTail(e)), env2, rem),
				),
				cx,
				acc,
			)
		} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			return xaeT12eScan(
				alCons(alCons(nth(2, e), env), xaeT12ePushAll(alTail(alTail(alTail(e))), xaeT12eShadow(alHead(alTail(e)), env), rem)),
				cx,
				acc,
			)
		} else if (alEqual(hn, "let") ||
			alEqual(hn, "let*") ||
			alEqual(hn, "par-let") ||
			alEqual(hn, "bind") ||
			alEqual(hn, "mv-let")) {
			return xaeT12eScan(rem, cx, acc)
		} else if alEqual(hn, "case") {
			return xaeT12eScan(
				func() any { if pairp(alTail(e)) { return alCons(alCons(alHead(alTail(e)), env), xaeT12ePushArms(alTail(alTail(e)), env, rem)) }; return rem }(),
				cx,
				acc,
			)
		} else if (alEqual(hn, "funcall") &&
			alTruthy(xaeT12sBiP(hn, env, cx)) &&
			pairp(alTail(e)) &&
			alEqual(xaeT12sHd(alHead(alTail(e))), "lambda") &&
			pairp(alTail(alHead(alTail(e))))) {
			return xaeT12eScan(
				xaeT12ePushAll(
					xaeT12sBody(alTail(alTail(alHead(alTail(e))))),
					xaeT12sBindParams(alHead(alTail(alHead(alTail(e)))), env, cx),
					xaeT12ePushAll(alTail(alTail(e)), env, rem),
				),
				cx,
				acc,
			)
		} else {
			return xaeT12eScan(
				xaeT12ePushAll(alTail(e), env, rem),
				cx,
				xaeT12eUnion(acc, xaeT12eHeadEffs(hn, alTail(e), env, cx)),
			)
		}
	}
}

// Top-level definitions in program order (inside `progn`, `module` and `__xa_mod_top` wrappers).
func xaeT12eTopDefs(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := xaeT12sHd(f)
		if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeProperListP(f))) {
			return xaeT12eTopDefs(alTail(forms), xaeT12eTopDefs(alTail(f), acc))
		} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
			return xaeT12eTopDefs(alTail(forms), xaeT12eTopDefs([]any{nth(2, f)}, acc))
		} else if (alTruthy(xaeT12sDefHeadP(hn)) && (!(xaeT12sDefName(f) == nil))) {
			return xaeT12eTopDefs(alTail(forms), alCons(f, acc))
		} else {
			return xaeT12eTopDefs(alTail(forms), acc)
		}
	}
}

// Effects one top-level definition's body definitely performs, under the current effect table; nil for a name
// defined more than once or a header with effect parameters (its effect depends on the call).
func xaeT12eDefEffs(f any, cx any) any {
	hinfo := xaeParseFnHdr(alHead(alTail(f)))
	nm := xaeT12sDefName(f)
	if ((alMapGetOr(xaeT12sCxCounts(cx), nm, 0) > 1) || (!(alAt(hinfo, 3) == nil))) {
		return nil
	} else {
		cx2 := []any{
			alStr(alAt(hinfo, 0)),
			alAt(hinfo, 2),
			xaeT12sCxSigs(cx),
			xaeT12sCxSmap(cx),
			xaeT12sCxCounts(cx),
			xaeT12sCxEffmap(cx),
		}
		return xaeT12eScan(
			xaeT12ePushAll(
				xaeT12sBody(alTail(alTail(alTail(f)))),
				xaeT12sBindParams(nth(2, f), map[any]any{}, cx2),
				nil,
			),
			cx2,
			nil,
		)
	}
}

// One round over the top-level definitions: returns (values effmap changed).
func xaeT12eEffsRound(defs any, cx any, effmap any, changed bool) (any, any) {
	if (!pairp(defs)) {
		return effmap, changed
	} else {
		cx1 := []any{nil, map[any]any{}, xaeT12sCxSigs(cx), xaeT12sCxSmap(cx), xaeT12sCxCounts(cx), effmap}
		nm := xaeT12sDefName(alHead(defs))
		old := alMapGetOr(effmap, nm, nil)
		new_2 := xaeT12eUnion(old, xaeT12eDefEffs(alHead(defs), cx1))
		if (xaeProperListLenLoop(new_2, 0) == xaeProperListLenLoop(old, 0)) {
			return xaeT12eEffsRound(alTail(defs), cx, effmap, changed)
		} else {
			return xaeT12eEffsRound(alTail(defs), cx, alPut(effmap, nm, new_2), true)
		}
	}
}

// Least fixpoint of the per-definition effect lower bounds across the call graph (bounded rounds; stopping early
// only leaves effects out, which never refuses a program).
func xaeT12eEffmap(defs any, cx any, effmap any, rounds int64) any {
	if (rounds <= 0) {
		return effmap
	} else {
		m2, changed := xaeT12eEffsRound(defs, cx, effmap, nil)
		if alTruthy(changed) {
			return xaeT12eEffmap(defs, cx, m2, alWrap((rounds - 1)))
		} else {
			return m2
		}
	}
}

// True when an annotation makes a definite POSITIVE effect claim that the compiler's `xa-gtyp-eff-claim-p` also
// sees: a definite effect argument of a declared struct, a `fn` type with a definite effect clause (or a claiming
// result), a builtin container, nullable or handle wrapping one, or a declared struct whose fields claim one.
func xaeT12eClaimP(te any, tps any, cx any, depth int64) bool {
	et := xaeT12sResolve(te, xaeT12sCxSmap(cx), tps, 32)
	if ((depth <= 0) || (et == nil)) {
		return nil
	} else if symbolp(et) {
		if alHas(tps, xaeT12sNm(et)) {
			return nil
		} else {
			return xaeT12eStructClaimP(xaeT12sNm(et), cx, depth)
		}
	} else if (!(pairp(et) && alTruthy(xaeProperListP(et)) && alTruthy(xaeT12sNm(alHead(et))))) {
		return nil
	} else if alHas(tps, xaeT12sHd(et)) {
		return nil
	} else {
		return xaeT12eClaimAppP(et, xaeT12sHd(et), tps, cx, depth)
	}
}

// `xae-t12e-claim-p` for a type constructor application.
func xaeT12eClaimAppP(et any, hd string, tps any, cx any, depth int64) bool {
	n := xaeProperListLenLoop(alTail(et), 0)
	if (alEqual(hd, "fn") || alEqual(hd, "function")) {
		if (n == 3) {
			return ((!(alEq(xaeT12eEffOf(nth(3, et)), alSym("unk")))) ||
				alTruthy(xaeT12eClaimP(nth(2, et), tps, cx, alWrap((depth - 1)))))
		} else if (n == 2) {
			return xaeT12eClaimP(nth(2, et), tps, cx, alWrap((depth - 1)))
		} else {
			return nil
		}
	} else if (alEqual(hd, "vec") ||
		alEqual(hd, "list") ||
		alEqual(hd, "pvec") ||
		alEqual(hd, "?") ||
		alEqual(hd, "pid")) {
		return ((n >= 1) && alTruthy(xaeT12eClaimP(alHead(alTail(et)), tps, cx, alWrap((depth - 1)))))
	} else if alEqual(hd, "map") {
		return ((n == 2) && alTruthy(xaeT12eClaimP(nth(2, et), tps, cx, alWrap((depth - 1)))))
	} else if vecp(xaeT12eStruct(hd, xaeT12sCxSmap(cx))) {
		return (alTruthy(xaeT12ePosEffArgP(hd, alTail(et), 0, xaeT12sCxSmap(cx))) ||
			alTruthy(xaeT12eStructClaimP(hd, cx, depth)))
	} else {
		return nil
	}
}

// True when some definite effect argument (`!pure`, a capability or a capability list) of `(S a0 a1 ...)` sits at a
// parameter of struct `S` that occurs in a positive position of its fields: an effect parameter used only where the
// holder supplies values (a callback's parameter) makes no positive claim, as in the compiler's variance rule.
func xaeT12ePosEffArgP(sn string, args any, idx int64, smap any) bool {
	if (!pairp(args)) {
		return nil
	} else if ((symbolp(alHead(args)) || pairp(alHead(args))) &&
		(!(alEq(xaeT12eEffOf(alHead(args)), alSym("unk")))) &&
		alTruthy(alHead(xaeT12eParamPol(sn, idx, smap, 6)))) {
		return true
	} else {
		return xaeT12ePosEffArgP(sn, alTail(args), alWrap((idx + 1)), smap)
	}
}

// Polarity of parameter `idx` of declared struct `sn` across its field types, as `(positive-p . negative-p)`: a field
// reads positively, a function type's parameters flip, its result and effect keep the polarity, builtin containers
// keep it, a nested declared struct applies its own parameter's polarity, and any other type constructor is not
// looked into (no occurrence). Depth-bounded; an unknown struct or index is `(nil . nil)`.
func xaeT12eParamPol(sn string, idx int64, smap any, depth int64) any {
	st := xaeT12eStruct(sn, smap)
	if ((depth <= 0) || (!vecp(st)) || (idx >= xaeProperListLenLoop(alAt(st, 0), 0))) {
		return alCons(nil, nil)
	} else {
		return xaeT12eOcc(
			xaeT12ePushPol(alAt(st, 1), true, nil),
			nth(idx, alAt(st, 0)),
			smap,
			depth,
			alCons(nil, nil),
		)
	}
}

// Pushes each type of a list onto the polarity worklist with polarity `pol`.
func xaeT12ePushPol(xs any, pol bool, rem any) any {
	if (!pairp(xs)) {
		return rem
	} else {
		return xaeT12ePushPol(alTail(xs), pol, alCons(alCons(alHead(xs), pol), rem))
	}
}

// Pushes the arguments of a nested declared struct application, each with the polarity its parameter has there.
func xaeT12ePushNested(sn string, args any, idx int64, pol bool, smap any, depth int64, rem any) any {
	if (!pairp(args)) {
		return rem
	} else {
		pp := xaeT12eParamPol(sn, idx, smap, alWrap((depth - 1)))
		r1 := func() any { if alTruthy(alHead(pp)) { return alCons(alCons(alHead(args), pol), rem) }; return rem }()
		r2 := func() any { if alTruthy(alTail(pp)) { return alCons(alCons(alHead(args), (!alTruthy(pol))), r1) }; return r1 }()
		return xaeT12ePushNested(sn, alTail(args), alWrap((idx + 1)), pol, smap, depth, r2)
	}
}

// Worklist of `(type . positive-p)` items accumulating whether parameter `target` occurs positively / negatively.
func xaeT12eOcc(stk any, target any, smap any, depth int64, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		ty := alHead(alHead(stk))
		pol := alTail(alHead(stk))
		rem := alTail(stk)
		hd := xaeT12sHd(ty)
		if symbolp(ty) {
			return xaeT12eOcc(
				rem,
				target,
				smap,
				depth,
				func() any { if alEqual(xaeT12sNm(ty), target) { return func() any { if alTruthy(pol) { return alCons(true, alTail(acc)) }; return alCons(alHead(acc), true) }() }; return acc }(),
			)
		} else if (!(pairp(ty) && alTruthy(xaeProperListP(ty)))) {
			return xaeT12eOcc(rem, target, smap, depth, acc)
		} else if (hd == nil) {
			return xaeT12eOcc(xaeT12ePushPol(ty, pol, rem), target, smap, depth, acc)
		} else if (alEqual(hd, "fn") || alEqual(hd, "function")) {
			return xaeT12eOcc(
				xaeT12ePushPol(
					func() any { if pairp(alTail(ty)) { return alTail(alTail(ty)) }; return nil }(),
					pol,
					xaeT12ePushPol(
						func() any { if pairp(alTail(ty)) { return alHead(alTail(ty)) }; return nil }(),
						(!alTruthy(pol)),
						rem,
					),
				),
				target,
				smap,
				depth,
				acc,
			)
		} else if (alEqual(hd, "vec") ||
			alEqual(hd, "list") ||
			alEqual(hd, "pvec") ||
			alEqual(hd, "?") ||
			alEqual(hd, "map") ||
			alEqual(hd, "or")) {
			return xaeT12eOcc(xaeT12ePushPol(alTail(ty), pol, rem), target, smap, depth, acc)
		} else if vecp(xaeT12eStruct(hd, smap)) {
			return xaeT12eOcc(
				xaeT12ePushNested(hd, alTail(ty), 0, pol, smap, depth, rem),
				target,
				smap,
				depth,
				acc,
			)
		} else {
			return xaeT12eOcc(rem, target, smap, depth, acc)
		}
	}
}

// True when a declared struct's own field types make a definite positive claim (its own parameters claim nothing).
func xaeT12eStructClaimP(nm any, cx any, depth int64) bool {
	st := func() any { if (nm == nil) { return nil }; return xaeT12eStruct(nm, xaeT12sCxSmap(cx)) }()
	return (vecp(st) &&
		alTruthy(xaeT12eFieldsClaimP(
			alAt(st, 1),
			xaeT12eTpset(alAt(st, 0), map[any]any{}),
			cx,
			alWrap((depth - 1)),
		)))
}

// Set of a struct header's parameter names.
func xaeT12eTpset(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		return xaeT12eTpset(
			alTail(ps),
			func() any { if (alHead(ps) == nil) { return acc }; return alPut(acc, alHead(ps), true) }(),
		)
	}
}

// True when some field type makes a definite positive claim.
func xaeT12eFieldsClaimP(ftys any, tps any, cx any, depth int64) bool {
	if (!pairp(ftys)) {
		return nil
	} else if alTruthy(xaeT12eClaimP(alHead(ftys), tps, cx, depth)) {
		return true
	} else {
		return xaeT12eFieldsClaimP(alTail(ftys), tps, cx, depth)
	}
}

// True when nominal source `s` (`#(nom n effs)`) with a non-empty effect lower bound meets a target that resolves
// to the same struct applied to `!pure`.
func xaeT12eNomPureBadP(te any, tps any, s any, cx any) bool {
	et := xaeT12sResolve(te, xaeT12sCxSmap(cx), tps, 32)
	return (alEq(xaeT12sTag(s), alSym("nom")) &&
		(!(alAt(s, 2) == nil)) &&
		pairp(et) &&
		alTruthy(xaeProperListP(et)) &&
		(xaeProperListLenLoop(et, 0) == 2) &&
		alEqual(xaeT12sHd(et), alAt(s, 1)) &&
		(!(alHas(tps, alAt(s, 1)))) &&
		(xaeT12eEffOf(alHead(alTail(et))) == nil) &&
		(!(alEq(xaeT12eEffOf(alHead(alTail(et))), alSym("unk")))) &&
		alTruthy(alHead(xaeT12eParamPol(alAt(s, 1), 0, xaeT12sCxSmap(cx), 6))))
}

// Element type of a resolved `(vec T ...)` / `(list T)` target with head `hd`, or nil.
func xaeT12eElemOf(te any, tps any, cx any, hd string) any {
	et := xaeT12sResolve(te, xaeT12sCxSmap(cx), tps, 32)
	if (pairp(et) &&
		alTruthy(xaeProperListP(et)) &&
		alEqual(xaeT12sHd(et), hd) &&
		pairp(alTail(et)) &&
		(alEqual(hd, "vec") || (alTail(alTail(et)) == nil))) {
		return alHead(alTail(et))
	} else {
		return nil
	}
}

// Element type of a source container type: a vector or list literal's join, or a declared container's element.
func xaeT12eSrcElem(s any) any {
	tg := xaeT12sTag(s)
	if (alEq(tg, alSym("vlit")) || alEq(tg, alSym("llit")) || alEq(tg, alSym("lst"))) {
		return alAt(s, 1)
	} else if (alEq(tg, alSym("bare")) && (alLen(s) > 3)) {
		return alAt(s, 3)
	} else if (alEq(tg, alSym("vn")) && (alLen(s) > 4)) {
		return alAt(s, 4)
	} else {
		return nil
	}
}

// Display of a source type for an effect-flow diagnostic, `(vec (router !io))` style.
func xaeT12eSrcDisp(s any) string {
	tg := xaeT12sTag(s)
	if alEq(tg, alSym("nom")) {
		return xaeT12eNomDisp(s)
	} else if alEq(tg, alSym("vlit")) {
		return alCat("(vec ", xaeT12eNomDisp(alAt(s, 1)), ")")
	} else if (alEq(tg, alSym("llit")) || alEq(tg, alSym("lst"))) {
		return alCat("(list ", xaeT12eSrcDisp(alAt(s, 1)), ")")
	} else if alEq(tg, alSym("any")) {
		return "any"
	} else {
		return xaeT12sDisp(s)
	}
}

// True when a source value carrying a definite effect cannot flow into the target: a nominal effect value, or a
// vector / list whose nominal elements carry one, against the same struct applied to `!pure`.
func xaeT12eEffSrcBadP(te any, tps any, s any, cx any) bool {
	tg := xaeT12sTag(s)
	if alEq(tg, alSym("nom")) {
		return xaeT12eNomPureBadP(te, tps, s, cx)
	} else if (alEq(tg, alSym("vlit")) || alEq(tg, alSym("bare")) || alEq(tg, alSym("vn"))) {
		el := xaeT12eElemOf(te, tps, cx, "vec")
		return ((!(el == nil)) && alTruthy(xaeT12eNomPureBadP(el, tps, xaeT12eSrcElem(s), cx)))
	} else if (alEq(tg, alSym("llit")) || alEq(tg, alSym("lst"))) {
		el := xaeT12eElemOf(te, tps, cx, "list")
		return ((!(el == nil)) && alTruthy(xaeT12eNomPureBadP(el, tps, xaeT12eSrcElem(s), cx)))
	} else {
		return nil
	}
}

// Display of a target annotation: call-site length and type parameters print as `_`, and a bare declared struct
// prints as `struct:<name>`, as in the compiler's diagnostics.
func xaeT12eTgtDisp(te any, tps any, cx any, call bool) string {
	et := xaeT12sResolve(te, xaeT12sCxSmap(cx), tps, 32)
	if (symbolp(et) &&
		(!(alHas(tps, xaeT12sNm(et)))) &&
		vecp(xaeT12eStruct(xaeT12sNm(et), xaeT12sCxSmap(cx)))) {
		return alCat("struct:", xaeT12sNm(et))
	} else if (et == nil) {
		return xaeT12sFmt(te)
	} else if alTruthy(call) {
		return xaeT12sFmt(xaeT12sSubst(et, xaeT12eUnderMap(mapKeys(tps), map[any]any{})))
	} else {
		return xaeT12sFmt(et)
	}
}

// Maps each type parameter name to the `_` placeholder.
func xaeT12eUnderMap(ks any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		return xaeT12eUnderMap(alTail(ks), alPut(acc, alHead(ks), alSym("_")))
	}
}

// Error text when source type `s` cannot flow into target annotation `te` for an effect reason, else nil: a value
// with a definite effect against a `!pure` claim, or a definitely-`any` value against any definite positive claim.
func xaeT12eFlowBad(te any, tps any, s any, cx any, call bool) any {
	if ((te == nil) || (s == nil)) {
		return nil
	} else if alEq(xaeT12sTag(s), alSym("any")) {
		if alTruthy(xaeT12eClaimP(te, tps, cx, 8)) {
			return alCat("expected ", xaeT12eTgtDisp(te, tps, cx, call), ", got any")
		} else {
			return nil
		}
	} else if alTruthy(xaeT12eEffSrcBadP(te, tps, s, cx)) {
		return alCat("expected ", xaeT12eTgtDisp(te, tps, cx, call), ", got ", xaeT12eSrcDisp(s))
	} else {
		return nil
	}
}

// Definite effect set of a target that resolves to a `fn` type with a definite effect clause (nil for `!pure`),
// or `unk` for every other target.
func xaeT12eFnEff(te any, tps any, cx any) any {
	et := xaeT12sResolve(te, xaeT12sCxSmap(cx), tps, 32)
	if (pairp(et) &&
		alTruthy(xaeProperListP(et)) &&
		(alEqual(xaeT12sHd(et), "fn") || alEqual(xaeT12sHd(et), "function")) &&
		(xaeProperListLenLoop(et, 0) == 4)) {
		return xaeT12eEffOf(nth(3, et))
	} else {
		return alSym("unk")
	}
}

// Checks one call argument of static type `s` against parameter annotation `te`. A `fn` parameter with a definite
// effect clause refuses a definitely-`any` value, and a pure one also a function with a definite effect, with the
// compiler's capability diagnostics; every other target goes through `xae-t12e-flow-bad`.
func xaeT12eChkArg(callee string, te any, tps any, s any, cx any) any {
	fe := func() any { if (te == nil) { return alSym("unk") }; return xaeT12eFnEff(te, tps, cx) }()
	if (te == nil) {
		return true
	} else if alEq(fe, alSym("unk")) {
		bad := xaeT12eFlowBad(te, tps, s, cx, true)
		if (bad == nil) {
			return true
		} else {
			return xaeT12sFail(cx, alCat("argument to ", callee, " ", bad))
		}
	} else if alEq(xaeT12sTag(s), alSym("any")) {
		return xaeRaise(alCat("Capability error in ", xaeT12sCxFn(cx), ": polymorphic or dynamic effect argument to ", callee, " exceeds expected ", xaeT12eEffDisp(fe)))
	} else if ((fe == nil) && alEq(xaeT12sTag(s), alSym("fnref")) && (!(alAt(s, 1) == nil))) {
		return xaeRaise(alCat("Capability error in ", xaeT12sCxFn(cx), ": argument to ", callee, " has effect ", xaeT12eEffDisp(alAt(s, 1)), " exceeding expected ()"))
	} else {
		return true
	}
}

// Constructor signatures for structs without parameters: `make-<s>` takes the declared field types in order
// (a generic struct's fields mention its parameters, so its constructor is not checked this way).
func xaeT12eCtorSigs(ks any, smap any, counts any, sigs any) any {
	if (!pairp(ks)) {
		return sigs
	} else {
		st := xaeT12eStruct(alHead(ks), smap)
		cn := alCat("make-", alHead(ks))
		return xaeT12eCtorSigs(
			alTail(ks),
			smap,
			counts,
			func() any {
				if (vecp(st) && (alAt(st, 0) == nil) && (!(alHas(sigs, cn))) && (alMapGetOr(counts, cn, 0) == 0)) {
					return alPut(sigs, cn, []any{
						map[any]any{},
						xaeT12sParamStys(xaeT12ePseudoParams(alAt(st, 1), nil), smap, map[any]any{}, nil),
						nil,
						xaeProperListLenLoop(alAt(st, 1), 0),
						alAt(st, 1),
					})
				} else {
					return sigs
				}
			}(),
		)
	}
}

// Field types as `(f T)` pseudo parameter specs, for `xae-t12s-param-stys`.
func xaeT12ePseudoParams(ftys any, acc any) any {
	if (!pairp(ftys)) {
		return reverse(acc)
	} else {
		return xaeT12ePseudoParams(alTail(ftys), alCons([]any{alSym("f"), alHead(ftys)}, acc))
	}
}

// Raw parameter annotations and type-parameter set of a callee form whose signature is certain: an unshadowed
// top-level definition (or generated constructor) name, or a `lambda` literal with a positional parameter list.
func xaeT12eCalleePtes(f any, env any, cx any) any {
	if symbolp(f) {
		nm := xaeT12sNm(f)
		sig := func() any { if ((nm == nil) || alHas(env, nm)) { return nil }; return alGet(xaeT12sCxSigs(cx), nm) }()
		if vecp(sig) {
			return alCons(alAt(sig, 4), alAt(sig, 0))
		} else {
			return nil
		}
	} else if (alEqual(xaeT12sHd(f), "lambda") &&
		(!(alHas(env, "lambda"))) &&
		pairp(alTail(f)) &&
		(!alTruthy(xaeT12sVariadicP(alHead(alTail(f)))))) {
		return alCons(xaeT12RawParamTys(alHead(alTail(f)), nil), xaeT12sCxTps(cx))
	} else {
		return nil
	}
}

// Checks each argument against the matching parameter annotation for the effect-claim rules only.
func xaeT12eChkEach(callee string, ptes any, tps any, args any, env any, cx any) any {
	if ((!pairp(ptes)) || (!pairp(args))) {
		return true
	} else {
		xaeT12eChkArg(callee, alHead(ptes), tps, xaeT12sSty(alHead(args), env, cx), cx)
		return xaeT12eChkEach(callee, alTail(ptes), tps, alTail(args), env, cx)
	}
}

// Checks `(funcall f a ...)` of a callee with a certain signature against its parameters' effect claims, reporting
// the compiler's `argument to funcall` / `argument to apply` diagnostics.
func xaeT12eChkFuncall(callee string, f any, args any, env any, cx any) any {
	pr := xaeT12eCalleePtes(f, env, cx)
	if ((pr == nil) || (!(xaeProperListLenLoop(alHead(pr), 0) == xaeProperListLenLoop(args, 0)))) {
		return true
	} else {
		return xaeT12eChkEach(callee, alHead(pr), alTail(pr), args, env, cx)
	}
}

// Checks `(apply f a ... (list b ...))` whose spread argument is a literal list, as the call it spreads into.
func xaeT12eChkApply(f any, rest any, env any, cx any) any {
	lst := xaeT12sLast(rest)
	if (alEqual(xaeT12sHd(lst), "list") && (!(alHas(env, "list"))) && alTruthy(xaeProperListP(lst))) {
		return xaeT12eChkFuncall("apply", f, append(xaeT12eButlast(rest, nil), alTail(lst)), env, cx)
	} else {
		return true
	}
}

// All but the last element of a non-empty proper list.
func xaeT12eButlast(xs any, acc any) any {
	if (!pairp(alTail(xs))) {
		return reverse(acc)
	} else {
		return xaeT12eButlast(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Validates type annotations inside any 3-element `(x T pred)` inline predicate of a `lambda` parameter list.
func xaeT12eValidateLamPreds(ps any, smap any, tpset any, effset any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil)) {
			xaeValidateExprTypes(nth(2, p), smap, tpset, effset)
		} else {
			_ = true
		}
		return xaeT12eValidateLamPreds(alTail(ps), smap, tpset, effset)
	}
}

// Splits a `lambda` `-> rawret` annotation into `(base-ret . pred-over-__xa_lrr-or-nil)`, mirroring `xa-ref-lam-ret-pred`.
func xaeT12eSplitLamRet(rawret any, smap any, tpset any) any {
	ps := xaeT12PredsFor(rawret, smap, tpset, alSym("__xa_lrr"))
	if pairp(ps) {
		return alCons(func() any { if alTruthy(xaeT12RefineP(rawret, smap, tpset)) { return alHead(rawret) }; return rawret }(), xaeT12Conj(ps))
	} else if (pairp(rawret) &&
		alTruthy(xaeProperListP(rawret)) &&
		(xaeProperListLenLoop(rawret, 0) == 2) &&
		(!(alHead(rawret) == nil)) &&
		alTruthy(xaeT12RetPredFormP(alHead(alTail(rawret)), smap, tpset))) {
		ps2 := xaeT12PredsFor(alHead(rawret), smap, tpset, alSym("__xa_lrr"))
		if (ps2 == nil) {
			return alCons(rawret, nil)
		} else {
			p2 := xaeT12RebindPred(alHead(alTail(rawret)), "result", alSym("__xa_lrr"))
			return alCons(func() any { if alTruthy(xaeT12RefineP(alHead(rawret), smap, tpset)) { return alHead(alHead(rawret)) }; return alHead(rawret) }(), xaeT12Conj(append(ps2, []any{p2})))
		}
	} else {
		return alCons(rawret, nil)
	}
}

// Builds always-on entry guard forms for every refined parameter `(x T)` or `(x T pred)` of a `lambda`.
// local
func xaeT12eLamParamGuards(ps any, smap any, tpset any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if alTruthy(xaeRestMarkerP(p)) {
			return reverse(acc)
		} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
			nm := alHead(p)
			tps := xaeT12PredsFor(alHead(alTail(p)), smap, tpset, nm)
			preds := func() any { if (pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil)) { return append(tps, []any{nth(2, p)}) }; return tps }()
			g := func() any {
				if (preds == nil) {
					return nil
				} else {
					return []any{
						alSym("if"),
						xaeT12Conj(preds),
						nil,
						[]any{
							alSym("__xa_b_error"),
							alCat("Type error: lambda parameter ", alStr(nm), " failed refinement check"),
						},
					}
				}
			}()
			return xaeT12eLamParamGuards(
				alTail(ps),
				smap,
				tpset,
				func() any { if (g == nil) { return acc }; return alCons(g, acc) }(),
			)
		} else {
			return xaeT12eLamParamGuards(alTail(ps), smap, tpset, acc)
		}
	}
}

// Wraps a `lambda` body with its always-on parameter and return refinement checks, mirroring `xa-ref-rw-lam`.
func xaeT12eWrapLamBody(ps any, retPred any, body any, smap any, tpset any) any {
	gs := xaeT12eLamParamGuards(ps, smap, tpset, nil)
	body1 := func() any {
		if (retPred == nil) {
			return body
		} else {
			bexpr := func() any { if (pairp(body) && (alTail(body) == nil)) { return alHead(body) }; return alCons(alSym("progn"), body) }()
			return []any{
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xa_lrr"), bexpr}},
					[]any{
						alSym("if"),
						retPred,
						alSym("__xa_lrr"),
						[]any{alSym("__xa_b_error"), "Type error: lambda return failed refinement check"},
					},
				},
			}
		}
	}()
	if (gs == nil) {
		return body1
	} else {
		return append(gs, body1)
	}
}

// Splits a container type into `#(kind key-type elem-type)` (`kind` in `'list`, `'vec`, `'pvec`, `'map`, `'uniq`), or nil.
func xaeT12eCtrParts(u any, smap any) any {
	if (!(pairp(u) && alTruthy(xaeProperListP(u)) && symbolp(alHead(u)) && (!(alHead(u) == nil)))) {
		return nil
	} else {
		h := stringDowncase(alStr(alHead(u)))
		n := xaeProperListLenLoop(u, 0)
		if (!(xaeLookupTdeclArity(h, smap) == nil)) {
			return nil
		} else if ((n == 2) && alEqual(h, "list")) {
			return []any{alSym("list"), nil, alHead(alTail(u))}
		} else if ((n == 2) && (alEqual(h, "vec") || alEqual(h, "vector"))) {
			return []any{alSym("vec"), nil, alHead(alTail(u))}
		} else if ((n == 2) && alEqual(h, "pvec")) {
			return []any{alSym("pvec"), nil, alHead(alTail(u))}
		} else if ((n == 3) && (alEqual(h, "vec") || alEqual(h, "vector")) && alTruthy(xaeT12LenIdxP(nth(2, u)))) {
			return []any{alSym("vec"), nil, alHead(alTail(u))}
		} else if ((n == 3) && alEqual(h, "map")) {
			return []any{alSym("map"), alHead(alTail(u)), nth(2, u)}
		} else if ((n == 2) && alEqual(h, "!vec")) {
			return []any{alSym("uniq"), nil, alHead(alTail(u))}
		} else if ((n == 3) && alEqual(h, "!vec") && alTruthy(xaeT12LenIdxP(nth(2, u)))) {
			return []any{alSym("uniq"), nil, alHead(alTail(u))}
		} else if ((n == 3) && alEqual(h, "!map")) {
			return []any{alSym("uniq"), alHead(alTail(u)), nth(2, u)}
		} else {
			return nil
		}
	}
}

// Cycle-safe wrapper around `xae-t12-preds-for` for container elements, keeping visited alias names in `seen`.
// local
func xaeT12eElPreds(texpr any, smap any, tpset any, to_2 any, seen any) any {
	if alTruthy(xaeT12OptTypeP(texpr)) {
		inner := xaeT12eElPreds(alHead(alTail(texpr)), smap, tpset, to_2, seen)
		if (inner == nil) {
			return nil
		} else {
			return []any{[]any{alSym("if"), []any{alSym("null"), to_2}, true, xaeT12Conj(inner)}}
		}
	} else if (symbolp(texpr) && (!(texpr == nil)) && alHas(seen, stringDowncase(alStr(texpr)))) {
		return nil
	} else {
		r := xaeT12RefineOf(texpr, smap, tpset)
		if (!(r == nil)) {
			return xaeT12LvlPreds(alTail(r), alHead(r), to_2, nil)
		} else {
			rnm := xaeT12RecalName(texpr, smap, tpset)
			if ((!(alEqual(rnm, ""))) && alHas(seen, rnm)) {
				return nil
			} else if (!(xaeT15RecRefinePreds(texpr, smap, tpset, to_2) == nil)) {
				return xaeT15RecRefinePreds(texpr, smap, tpset, to_2)
			} else {
				return xaeT12eCtrPredsFor(texpr, smap, tpset, to_2, seen)
			}
		}
	}
}

// Builds the `__xae_b_ref_all` predicate list for a container type or container-alias name bound to `to`, or nil.
func xaeT12eCtrPredsFor(texpr any, smap any, tpset any, to_2 any, seen any) any {
	if (symbolp(texpr) && (!(texpr == nil)) && (!alTruthy(xaeSymBangP(texpr)))) {
		nm := stringDowncase(alStr(texpr))
		if (alHas(tpset, nm) || alHas(seen, nm)) {
			return nil
		} else {
			arec := xaeLookupAlias(nm, smap)
			if ((arec == nil) || (!(alAt(arec, 0) == nil))) {
				return nil
			} else {
				rhs := alAt(arec, 1)
				if alTruthy(xaeT12OptTypeP(rhs)) {
					inner := xaeT12eCtrPredsFor(alHead(alTail(rhs)), smap, tpset, to_2, alPut(seen, nm, true))
					if (inner == nil) {
						return nil
					} else {
						return []any{[]any{alSym("if"), []any{alSym("null"), to_2}, true, xaeT12Conj(inner)}}
					}
				} else {
					return xaeT12eCtrPredsFor(rhs, smap, tpset, to_2, alPut(seen, nm, true))
				}
			}
		}
	} else if alTruthy(xaeT12OptTypeP(texpr)) {
		inner := xaeT12eCtrPredsFor(alHead(alTail(texpr)), smap, tpset, to_2, seen)
		if (inner == nil) {
			return nil
		} else {
			return []any{[]any{alSym("if"), []any{alSym("null"), to_2}, true, xaeT12Conj(inner)}}
		}
	} else {
		parts := xaeT12eCtrParts(texpr, smap)
		if (parts == nil) {
			return nil
		} else {
			kind := alAt(parts, 0)
			kt := alAt(parts, 1)
			vt := alAt(parts, 2)
			kps := func() any { if (kt == nil) { return nil }; return xaeT12eElPreds(kt, smap, tpset, alSym("__xa_re"), seen) }()
			vps := func() any { if (vt == nil) { return nil }; return xaeT12eElPreds(vt, smap, tpset, alSym("__xa_re"), seen) }()
			if alEq(kind, alSym("uniq")) {
				if (pairp(kps) || pairp(vps)) {
					return xaeRaise("Type error: refined element type in a unique container is not supported; use (vec T) / (map K V)")
				} else {
					return nil
				}
			} else if ((kps == nil) && (vps == nil)) {
				return nil
			} else {
				return []any{
					[]any{
						alSym("__xae_b_ref_all"),
						[]any{alSym("quote"), kind},
						to_2,
						func() any { if (kps == nil) { return nil }; return []any{alSym("lambda"), []any{alSym("__xa_re")}, xaeT12Conj(kps)} }(),
						func() any { if (vps == nil) { return nil }; return []any{alSym("lambda"), []any{alSym("__xa_re")}, xaeT12Conj(vps)} }(),
					},
				}
			}
		}
	}
}

// Tail-recursive list element refinement loop for internal `__xae_b_ref_all`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12eAllListD(xs any, vf any, genv any, d int64) (any, any) {
	if (!pairp(xs)) {
		return true, genv
	} else {
		r, ng := xaeApplyTailD(vf, []any{alHead(xs)}, genv, d)
		if alTruthy(xaeSingle(r)) {
			return xaeT12eAllListD(alTail(xs), vf, ng, d)
		} else {
			return nil, ng
		}
	}
}

// Tail-recursive vector element refinement loop for internal `__xae_b_ref_all`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12eAllVecD(v any, vf any, i int64, n int64, genv any, d int64) (any, any) {
	if (i >= n) {
		return true, genv
	} else {
		r, ng := xaeApplyTailD(vf, []any{alAt(v, i)}, genv, d)
		if alTruthy(xaeSingle(r)) {
			return xaeT12eAllVecD(v, vf, alWrap((i + 1)), n, ng, d)
		} else {
			return nil, ng
		}
	}
}

// Tail-recursive persistent-vector element refinement loop using unshadowable `xa-pvec-ref`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12eAllPvecD(v any, vf any, i int64, n int64, genv any, d int64) (any, any) {
	if (i >= n) {
		return true, genv
	} else {
		r, ng := xaeApplyTailD(vf, []any{xaPvecRef(v, i)}, genv, d)
		if alTruthy(xaeSingle(r)) {
			return xaeT12eAllPvecD(v, vf, alWrap((i + 1)), n, ng, d)
		} else {
			return nil, ng
		}
	}
}

// Tail-recursive map key/value refinement loop for internal `__xae_b_ref_all`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12eAllMapD(m any, ks any, kf any, vf any, genv any, d int64) (any, any) {
	if (!pairp(ks)) {
		return true, genv
	} else {
		k := alHead(ks)
		kok, ng1 := func() any { if (kf == nil) { return alValues(true, genv) }; return xaeApplyTailD(kf, []any{k}, genv, d) }()
		if (!alTruthy(xaeSingle(kok))) {
			return nil, ng1
		} else {
			vok, ng2 := func() any { if (vf == nil) { return alValues(true, ng1) }; return xaeApplyTailD(vf, []any{alGet(m, k)}, ng1, d) }()
			if (!alTruthy(xaeSingle(vok))) {
				return nil, ng2
			} else {
				return xaeT12eAllMapD(m, alTail(ks), kf, vf, ng2, d)
			}
		}
	}
}

// Tail-recursive `(key . val)` pair refinement loop for wrapped nan-map entries.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12eAllPairsD(ps any, kf any, vf any, genv any, d int64) (any, any) {
	if (!pairp(ps)) {
		return true, genv
	} else {
		p := alHead(ps)
		kok, ng1 := func() any { if (kf == nil) { return alValues(true, genv) }; return xaeApplyTailD(kf, []any{alHead(p)}, genv, d) }()
		if (!alTruthy(xaeSingle(kok))) {
			return nil, ng1
		} else {
			vok, ng2 := func() any { if (vf == nil) { return alValues(true, ng1) }; return xaeApplyTailD(vf, []any{alTail(p)}, ng1, d) }()
			if (!alTruthy(xaeSingle(vok))) {
				return nil, ng2
			} else {
				return xaeT12eAllPairsD(alTail(ps), kf, vf, ng2, d)
			}
		}
	}
}

// Evaluates internal `(__xae_b_ref_all kind container key-fn val-fn)` shadow-proof element checks.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12eEvalRefAllD(args any, lenv any, genv any, d int64) any {
	vals, ng := xaeEvalArgsD(args, lenv, genv, d)
	kind := alHead(vals)
	ctr := alHead(alTail(vals))
	kf := nth(2, vals)
	vf := nth(3, vals)
	if alEq(kind, alSym("list")) {
		return xaeT12eAllListD(ctr, vf, ng, d)
	} else if alEq(kind, alSym("vec")) {
		if alTruthy(xaeVecp(ctr)) {
			u := xaeVecUnwrap(ctr)
			return xaeT12eAllVecD(u, vf, 0, alLen(u), ng, d)
		} else {
			return alValues(true, ng)
		}
	} else if alEq(kind, alSym("pvec")) {
		if alTruthy(xaPvecOkP(ctr)) {
			return xaeT12eAllPvecD(ctr, vf, 0, xaPvecLen(ctr), ng, d)
		} else {
			return alValues(true, ng)
		}
	} else if alEq(kind, alSym("map")) {
		if alTruthy(xaeNanMapP(ctr)) {
			bm := xaeNanMapBase(ctr)
			bok, ng1 := xaeT12eAllMapD(bm, mapKeys(bm), kf, vf, ng, d)
			if alTruthy(bok) {
				return xaeT12eAllPairsD(xaeNanMapEntries(ctr), kf, vf, ng1, d)
			} else {
				return alValues(nil, ng1)
			}
		} else if alTruthy(xaeMapp(ctr)) {
			return xaeT12eAllMapD(ctr, mapKeys(ctr), kf, vf, ng, d)
		} else {
			return alValues(true, ng)
		}
	} else {
		return alValues(true, ng)
	}
}

// Resolves a declared binder type (peeling `?` and following container-alias chains) to `#(kind kt vt)` or nil.
// local
func xaeT12eWrParts(rawt any, smap any, tpset any, depth int64) any {
	if ((rawt == nil) || (depth > 16)) {
		return nil
	} else {
		u := xaeT12UnwrapOpt(rawt)
		if (symbolp(u) && (!(u == nil)) && (!(alHas(tpset, stringDowncase(alStr(u)))))) {
			arec := xaeLookupAlias(stringDowncase(alStr(u)), smap)
			if ((!(arec == nil)) && (alAt(arec, 0) == nil)) {
				return xaeT12eWrParts(alAt(arec, 1), smap, tpset, alWrap((depth + 1)))
			} else {
				return nil
			}
		} else {
			return xaeT12eCtrParts(u, smap)
		}
	}
}

// Peels `(progn ... last)` wrappers off a write receiver expression so `(vec-set (progn xs) 0 v)` stays tracked.
// local
func xaeT12eWrRecv(c any) any {
	if (pairp(c) &&
		symbolp(alHead(c)) &&
		(!(alHead(c) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(c))), "progn") &&
		pairp(alTail(c)) &&
		alTruthy(xaeProperListP(c))) {
		return xaeT12eWrRecv(alHead(reverse(c)))
	} else {
		return c
	}
}

// Extends write-check scope `env` with a parameter or `bind` variable list.
// local
func xaeT12eWrEnvParams(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
			return xaeT12eWrEnvParams(alTail(ps), alPut(env, stringDowncase(alStr(alHead(p))), alHead(alTail(p))))
		} else if (symbolp(p) && (!(p == nil))) {
			return xaeT12eWrEnvParams(alTail(ps), alPut(env, stringDowncase(alStr(p)), alSym("shadow")))
		} else {
			return xaeT12eWrEnvParams(alTail(ps), env)
		}
	}
}

// Extends write-check scope `env` with one `let`/`let*` binding `(lhs init)`, propagating untyped aliases of tracked vars.
// local
func xaeT12eWrEnvLet1(b any, oenv any, env any) any {
	if (!(pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil))) {
		return env
	} else {
		lhs := alHead(b)
		if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil)) && pairp(alTail(lhs))) {
			return alPut(env, stringDowncase(alStr(alHead(lhs))), alHead(alTail(lhs)))
		} else if (symbolp(lhs) && (!(lhs == nil))) {
			rc := xaeT12eWrRecv(alHead(alTail(b)))
			ty := func() any { if (symbolp(rc) && (!(rc == nil))) { return alMapGetOr(oenv, stringDowncase(alStr(rc)), nil) }; return nil }()
			return alPut(env, stringDowncase(alStr(lhs)), func() any { if ((ty == nil) || alEq(ty, alSym("shadow"))) { return alSym("shadow") }; return ty }())
		} else {
			return env
		}
	}
}

// Wraps a written element or merged map expression in a runtime refinement check under `--check-contracts`.
// local
func xaeT12eWrWrap(expr any, etype any, smap any, tpset any, hs string, rc any, mid string) any {
	ps := func() any { if (etype == nil) { return nil }; return xaeT12PredsFor(etype, smap, tpset, alSym("__xa_rv")) }()
	if (ps == nil) {
		return expr
	} else {
		return []any{
			alSym("let"),
			[]any{[]any{alSym("__xa_rv"), expr}},
			[]any{
				alSym("if"),
				xaeT12Conj(ps),
				alSym("__xa_rv"),
				[]any{
					alSym("__xa_b_error"),
					alCat("Contract violation: ", hs, " ", mid, " ", alStr(rc), " failed refinement check"),
				},
			},
		}
	}
}

// Rewrites a direct container write node (`vec-set`, `put`, `map-put`, `pvec-set`, `pvec-push`, `map-merge`).
// local
func xaeT12eWrFixDirect(node any, env any, smap any, tpset any) any {
	hs := func() any { if (pairp(node) && symbolp(alHead(node)) && (!(alHead(node) == nil))) { return stringDowncase(alStr(alHead(node))) }; return "" }()
	isWr := (alEqual(hs, "vec-set") ||
		alEqual(hs, "put") ||
		alEqual(hs, "map-put") ||
		alEqual(hs, "pvec-set") ||
		alEqual(hs, "pvec-push") ||
		alEqual(hs, "map-merge"))
	n := func() any { if alTruthy(isWr) { return xaeProperListLenLoop(node, 0) }; return 0 }()
	c := func() any { if (n > 2) { return alHead(alTail(node)) }; return nil }()
	rc := xaeT12eWrRecv(c)
	ty := func() any { if (alTruthy(isWr) && symbolp(rc) && (!(rc == nil)) && (!(alHas(env, hs)))) { return alMapGetOr(env, stringDowncase(alStr(rc)), nil) }; return nil }()
	parts := func() any { if ((ty == nil) || alEq(ty, alSym("shadow"))) { return nil }; return xaeT12eWrParts(ty, smap, tpset, 0) }()
	kind := func() any { if (parts == nil) { return nil }; return alAt(parts, 0) }()
	if ((n == 4) && alEq(kind, alSym("vec")) && (alEqual(hs, "vec-set") || alEqual(hs, "put"))) {
		return []any{
			alHead(node),
			c,
			nth(2, node),
			xaeT12eWrWrap(nth(3, node), alAt(parts, 2), smap, tpset, hs, rc, "element written into"),
		}
	} else if ((n == 4) && alEq(kind, alSym("map")) && (alEqual(hs, "put") || alEqual(hs, "map-put"))) {
		return []any{
			alHead(node),
			c,
			xaeT12eWrWrap(nth(2, node), alAt(parts, 1), smap, tpset, hs, rc, "element written into"),
			xaeT12eWrWrap(nth(3, node), alAt(parts, 2), smap, tpset, hs, rc, "element written into"),
		}
	} else if ((n == 4) && alEq(kind, alSym("pvec")) && alEqual(hs, "pvec-set")) {
		return []any{
			alHead(node),
			c,
			nth(2, node),
			xaeT12eWrWrap(nth(3, node), alAt(parts, 2), smap, tpset, hs, rc, "element written into"),
		}
	} else if ((n == 3) && alEq(kind, alSym("pvec")) && alEqual(hs, "pvec-push")) {
		return []any{
			alHead(node),
			c,
			xaeT12eWrWrap(nth(2, node), alAt(parts, 2), smap, tpset, hs, rc, "element written into"),
		}
	} else if ((n == 3) && alEq(kind, alSym("map")) && alEqual(hs, "map-merge")) {
		return []any{
			alHead(node),
			c,
			xaeT12eWrWrap(
				nth(2, node),
				[]any{alSym("map"), alAt(parts, 1), alAt(parts, 2)},
				smap,
				tpset,
				hs,
				rc,
				"entries merged into",
			),
		}
	} else {
		return node
	}
}

// Rewrites a rebuilt call node (direct or via unshadowed `funcall`) when it writes into a refined container binder.
// local
func xaeT12eWrFix(node any, env any, smap any, tpset any) any {
	hs := func() any { if (pairp(node) && symbolp(alHead(node)) && (!(alHead(node) == nil))) { return stringDowncase(alStr(alHead(node))) }; return "" }()
	if (alEqual(hs, "funcall") &&
		pairp(alTail(node)) &&
		symbolp(alHead(alTail(node))) &&
		(!(alHead(alTail(node)) == nil)) &&
		(!(alHas(env, "funcall")))) {
		return alCons(alHead(node), xaeT12eWrFixDirect(alTail(node), env, smap, tpset))
	} else {
		return xaeT12eWrFixDirect(node, env, smap, tpset)
	}
}

// Shadows every variable symbol of a pattern in write-check scope `env`.
// Extracts the keyword name `:k` of a record pattern key symbol, or nil.
// local
func xaeT12eKwName(x any) any {
	if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		s := alStr(x)
		if ((alLen(s) >= 2) && (alAt(s, 0) == 58)) {
			return s
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping keys and defaults.
func xaeT12ePatRecItems(its any, stk any) any {
	if (!pairp(its)) {
		return stk
	} else {
		it := alHead(its)
		if (!(pairp(it) && alTruthy(xaeProperListP(it)))) {
			return xaeT12ePatRecItems(alTail(its), stk)
		} else {
			n := xaeProperListLenLoop(it, 0)
			if ((n == 1) && alTruthy(xaeT12eKwName(alHead(it)))) {
				kw := xaeT12eKwName(alHead(it))
				return xaeT12ePatRecItems(alTail(its), alCons(alSym(alSub(kw, 1, alLen(kw))), stk))
			} else if (n == 2) {
				return xaeT12ePatRecItems(alTail(its), alCons(nth(1, it), stk))
			} else if ((n == 3) || (n == 4)) {
				return xaeT12ePatRecItems(alTail(its), alCons(nth(2, it), stk))
			} else {
				return xaeT12ePatRecItems(alTail(its), stk)
			}
		}
	}
}

// Collects record default expressions `("D" expr)` and type pattern annotations `("T" texpr)` from a pattern stack.
// local
func xaeT12ePatSlotsL(stk any, acc any) any {
	if (!pairp(stk)) {
		return reverse(acc)
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if (!(pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && alTruthy(xaeProperListP(p)))) {
			return xaeT12ePatSlotsL(rem, acc)
		} else {
			hs := stringDowncase(alStr(alHead(p)))
			if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
				return xaeT12ePatSlotsL(rem, acc)
			} else if (alEqual(hs, ":") && (xaeProperListLenLoop(p, 0) == 3)) {
				return xaeT12ePatSlotsL(alCons(nth(1, p), rem), alCons([]any{"T", nth(2, p)}, acc))
			} else if alEqual(hs, "record") {
				return xaeT12ePatSlotsRec(alTail(p), rem, acc)
			} else {
				return xaeT12ePatSlotsL(xaeT12PushElems(alTail(p), rem), acc)
			}
		}
	}
}

// Steps through `(record ...)` items collecting default expressions and pushing nested sub-patterns for `xae-t12e-pat-slots-l`.
// local
func xaeT12ePatSlotsRec(its any, rem any, acc any) any {
	if (!pairp(its)) {
		return xaeT12ePatSlotsL(rem, acc)
	} else {
		it := alHead(its)
		if (!(pairp(it) && alTruthy(xaeProperListP(it)))) {
			return xaeT12ePatSlotsRec(alTail(its), rem, acc)
		} else {
			n := xaeProperListLenLoop(it, 0)
			if (n == 4) {
				return xaeT12ePatSlotsRec(alTail(its), rem, alCons([]any{"D", nth(3, it)}, acc))
			} else if (n == 3) {
				return xaeT12ePatSlotsRec(alTail(its), alCons(nth(2, it), rem), acc)
			} else if (n == 2) {
				return xaeT12ePatSlotsRec(alTail(its), alCons(nth(1, it), rem), acc)
			} else {
				return xaeT12ePatSlotsRec(alTail(its), rem, acc)
			}
		}
	}
}

// Pushes record default expressions and inline type-pattern specs of `pat` onto the free-variable scan worklist under `sc`.
func xaeT12eFvPushPatCode(pat any, sc any, smap any, stk any) any {
	return xaeT12eFvPushSlots(xaeT12ePatSlotsL([]any{pat}, nil), sc, smap, stk)
}

// Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-fv-push-pat-code`.
// local
func xaeT12eFvPushSlots(slots any, sc any, smap any, stk any) any {
	if (!pairp(slots)) {
		return stk
	} else {
		s := alHead(slots)
		return xaeT12eFvPushSlots(
			alTail(slots),
			sc,
			smap,
			func() any {
				if alEqual(alHead(s), "D") {
					return alCons(alCons(nth(1, s), sc), stk)
				} else if alEqual(alHead(s), "T") {
					return xaeT12FvPushSpec(nth(1, s), sc, smap, stk)
				} else {
					return stk
				}
			}(),
		)
	}
}

// Pushes record default expressions and inline type-pattern specs of `pat` onto the hygiene scan worklist under `env`.
func xaeT12eScPushPatCode(pat any, env any, smap any, stk any) any {
	return xaeT12eScPushSlots(xaeT12ePatSlotsL([]any{pat}, nil), env, smap, stk)
}

// Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-sc-push-pat-code`.
// local
func xaeT12eScPushSlots(slots any, env any, smap any, stk any) any {
	if (!pairp(slots)) {
		return stk
	} else {
		s := alHead(slots)
		return xaeT12eScPushSlots(
			alTail(slots),
			env,
			smap,
			func() any {
				if alEqual(alHead(s), "D") {
					return alCons(alCons(nth(1, s), env), stk)
				} else if alEqual(alHead(s), "T") {
					return xaeT12ScPushSpec(nth(1, s), env, stk, smap)
				} else {
					return stk
				}
			}(),
		)
	}
}

// Shadows every variable bound by a pattern (handling `record` puns/sub-patterns and `(: pat T)` without shadowing defaults).
// local
func xaeT12eWrShadowPat(pat any, env any) any {
	return xaeT12eWrShadowStk([]any{pat}, env)
}

// Explicit-stack worker for `xae-t12e-wr-shadow-pat`.
// local
func xaeT12eWrShadowStk(stk any, env any) any {
	if (!pairp(stk)) {
		return env
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		hs := func() any { if (symbolp(alHead(p)) && (!(alHead(p) == nil))) { return stringDowncase(alStr(alHead(p))) }; return "" }()
		if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
			return xaeT12eWrShadowStk(alTail(stk), env)
		} else if alEqual(hs, "record") {
			return xaeT12eWrShadowStk(xaeT12ePatRecItems(alTail(p), alTail(stk)), env)
		} else if (alEqual(hs, ":") && alTruthy(xaeProperListP(p)) && (xaeProperListLenLoop(p, 0) == 3)) {
			return xaeT12eWrShadowStk(alCons(nth(1, p), alTail(stk)), env)
		} else {
			return xaeT12eWrShadowStk(alCons(alHead(p), alCons(alTail(p), alTail(stk))), env)
		}
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		return xaeT12eWrShadowStk(alTail(stk), alPut(env, stringDowncase(alStr(alHead(stk))), alSym("shadow")))
	} else {
		return xaeT12eWrShadowStk(alTail(stk), env)
	}
}

// Rewrites record default expressions inside a pattern under outer scope `env`.
// local
func xaeT12eWrPat(pat any, env any, smap any, tpset any) any {
	if (!(pairp(pat) && symbolp(alHead(pat)) && (!(alHead(pat) == nil)) && alTruthy(xaeProperListP(pat)))) {
		return pat
	} else {
		hs := stringDowncase(alStr(alHead(pat)))
		if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
			return pat
		} else if alEqual(hs, "record") {
			return alCons(alHead(pat), xaeT12eWrPatRec(alTail(pat), env, smap, tpset, nil))
		} else if (alEqual(hs, ":") && (xaeProperListLenLoop(pat, 0) == 3)) {
			return []any{alHead(pat), xaeT12eWrPat(nth(1, pat), env, smap, tpset), nth(2, pat)}
		} else {
			return alCons(alHead(pat), xaeT12eWrPatList(alTail(pat), env, smap, tpset, nil))
		}
	}
}

// Rewrites sub-patterns of a compound pattern for `xae-t12e-wr-pat`.
// local
func xaeT12eWrPatList(ps any, env any, smap any, tpset any, acc any) any {
	if (!pairp(ps)) {
		return xaeRevOnto(acc, ps)
	} else {
		return xaeT12eWrPatList(
			alTail(ps),
			env,
			smap,
			tpset,
			alCons(xaeT12eWrPat(alHead(ps), env, smap, tpset), acc),
		)
	}
}

// Rewrites record field items inside a pattern, applying write-checks to `(:k :opt b dflt)` default expressions.
// local
func xaeT12eWrPatRec(its any, env any, smap any, tpset any, acc any) any {
	if (!pairp(its)) {
		return xaeRevOnto(acc, its)
	} else {
		it := alHead(its)
		if (!(pairp(it) && alTruthy(xaeProperListP(it)))) {
			return xaeT12eWrPatRec(alTail(its), env, smap, tpset, alCons(it, acc))
		} else {
			n := xaeProperListLenLoop(it, 0)
			nit := func() any {
				if (n == 4) {
					return []any{nth(0, it), nth(1, it), nth(2, it), xaeT12eWrExpr(nth(3, it), env, smap, tpset)}
				} else if (n == 3) {
					return []any{nth(0, it), nth(1, it), xaeT12eWrPat(nth(2, it), env, smap, tpset)}
				} else if (n == 2) {
					return []any{nth(0, it), xaeT12eWrPat(nth(1, it), env, smap, tpset)}
				} else {
					return it
				}
			}()
			return xaeT12eWrPatRec(alTail(its), env, smap, tpset, alCons(nit, acc))
		}
	}
}

// Rewrites a list of expressions for element write checks under `env`.
// local
func xaeT12eWrExprs(xs any, env any, smap any, tpset any, acc any) any {
	if (!pairp(xs)) {
		return xaeRevOnto(acc, xs)
	} else {
		return xaeT12eWrExprs(
			alTail(xs),
			env,
			smap,
			tpset,
			alCons(xaeT12eWrExpr(alHead(xs), env, smap, tpset), acc),
		)
	}
}

// Rewrites parallel `let`/`par-let` bindings under outer `oenv` and returns `(nbnds . body-env)`.
// local
func xaeT12eWrLetBnds(bs any, oenv any, cur any, smap any, tpset any, acc any) any {
	if (!pairp(bs)) {
		return alCons(reverse(acc), cur)
	} else {
		b := alHead(bs)
		nb := func() any { if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) { return []any{alHead(b), xaeT12eWrExpr(alHead(alTail(b)), oenv, smap, tpset)} }; return b }()
		return xaeT12eWrLetBnds(alTail(bs), oenv, xaeT12eWrEnvLet1(b, oenv, cur), smap, tpset, alCons(nb, acc))
	}
}

// Rewrites sequential `let*` bindings and returns `(nbnds . body-env)`.
// local
func xaeT12eWrLetstarBnds(bs any, env any, smap any, tpset any, acc any) any {
	if (!pairp(bs)) {
		return alCons(reverse(acc), env)
	} else {
		b := alHead(bs)
		nb := func() any { if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) { return []any{alHead(b), xaeT12eWrExpr(alHead(alTail(b)), env, smap, tpset)} }; return b }()
		return xaeT12eWrLetstarBnds(alTail(bs), xaeT12eWrEnvLet1(b, env, env), smap, tpset, alCons(nb, acc))
	}
}

// Rewrites `cond` clauses (each clause is an expression sequence, never a call form).
// local
func xaeT12eWrCond(cls any, env any, smap any, tpset any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		return xaeT12eWrCond(
			alTail(cls),
			env,
			smap,
			tpset,
			alCons(func() any { if pairp(cl) { return xaeT12eWrExprs(cl, env, smap, tpset, nil) }; return cl }(), acc),
		)
	}
}

// Rewrites `case`/`match`/`recv-match` clauses, rewriting record pattern defaults and shadowing pattern vars when `pat-p`.
// local
func xaeT12eWrCls(cls any, env any, patP bool, smap any, tpset any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			npat := func() any { if alTruthy(patP) { return xaeT12eWrPat(alHead(cl), env, smap, tpset) }; return alHead(cl) }()
			cenv := func() any { if alTruthy(patP) { return xaeT12eWrShadowPat(alHead(cl), env) }; return env }()
			return xaeT12eWrCls(
				alTail(cls),
				env,
				patP,
				smap,
				tpset,
				alCons(alCons(npat, xaeT12eWrExprs(alTail(cl), cenv, smap, tpset, nil)), acc),
			)
		} else {
			return xaeT12eWrCls(alTail(cls), env, patP, smap, tpset, alCons(cl, acc))
		}
	}
}

// Rewrites one expression inserting element write checks for refined container binders under `--check-contracts`.
// local
func xaeT12eWrExpr(e any, env any, smap any, tpset any) any {
	if (!(pairp(e) && alTruthy(xaeProperListP(e)))) {
		return e
	} else {
		hd := alHead(e)
		args := alTail(e)
		hs := func() any { if (symbolp(alHead(e)) && (!(alHead(e) == nil))) { return stringDowncase(alStr(alHead(e))) }; return "" }()
		if (alEqual(hs, "quote") || alEqual(hs, "quasiquote") || alEqual(hs, "__xa_vec_lit")) {
			return e
		} else if ((alEqual(hs, "let") || alEqual(hs, "par-let")) && pairp(args) && pairp(alTail(args))) {
			r := xaeT12eWrLetBnds(alHead(args), env, env, smap, tpset, nil)
			return alCons(hd, alCons(alHead(r), xaeT12eWrExprs(alTail(args), alTail(r), smap, tpset, nil)))
		} else if (alEqual(hs, "let*") && pairp(args) && pairp(alTail(args))) {
			r := xaeT12eWrLetstarBnds(alHead(args), env, smap, tpset, nil)
			return alCons(hd, alCons(alHead(r), xaeT12eWrExprs(alTail(args), alTail(r), smap, tpset, nil)))
		} else if (alEqual(hs, "lambda") && pairp(args) && pairp(alTail(args))) {
			benv := xaeT12eWrEnvParams(alHead(args), env)
			rest := alTail(args)
			hasRet := xaeReturnArrowP(rest)
			if alTruthy(hasRet) {
				return alCons(hd, alCons(alHead(args), alCons(alHead(rest), alCons(alHead(alTail(rest)), xaeT12eWrExprs(alTail(alTail(rest)), benv, smap, tpset, nil)))))
			} else {
				return alCons(hd, alCons(alHead(args), xaeT12eWrExprs(rest, benv, smap, tpset, nil)))
			}
		} else if ((alEqual(hs, "bind") || alEqual(hs, "mv-let")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args)))) {
			benv := xaeT12eWrEnvParams(alHead(args), env)
			return alCons(hd, alCons(alHead(args), alCons(xaeT12eWrExpr(alHead(alTail(args)), env, smap, tpset), xaeT12eWrExprs(alTail(alTail(args)), benv, smap, tpset, nil))))
		} else if alEqual(hs, "cond") {
			return alCons(hd, xaeT12eWrCond(args, env, smap, tpset, nil))
		} else if ((alEqual(hs, "match") || alEqual(hs, "case")) && pairp(args)) {
			return alCons(hd, alCons(xaeT12eWrExpr(alHead(args), env, smap, tpset), xaeT12eWrCls(alTail(args), env, alEqual(hs, "match"), smap, tpset, nil)))
		} else if alEqual(hs, "recv-match") {
			return alCons(hd, xaeT12eWrCls(args, env, true, smap, tpset, nil))
		} else if ((alEqual(hs, "if-some") || alEqual(hs, "when-some")) && pairp(args) && pairp(alTail(args))) {
			bnds := alHead(args)
			if (pairp(bnds) && symbolp(alHead(bnds)) && pairp(alTail(bnds)) && (alTail(alTail(bnds)) == nil)) {
				ne := xaeT12eWrExpr(alHead(alTail(bnds)), env, smap, tpset)
				benv := xaeT12eWrEnvLet1(bnds, env, env)
				if alEqual(hs, "if-some") {
					if pairp(alTail(alTail(args))) {
						return []any{
							hd,
							[]any{alHead(bnds), ne},
							xaeT12eWrExpr(alHead(alTail(args)), benv, smap, tpset),
							xaeT12eWrExpr(nth(2, args), env, smap, tpset),
						}
					} else {
						return []any{hd, []any{alHead(bnds), ne}, xaeT12eWrExpr(alHead(alTail(args)), benv, smap, tpset)}
					}
				} else {
					return alCons(hd, alCons([]any{alHead(bnds), ne}, xaeT12eWrExprs(alTail(args), benv, smap, tpset, nil)))
				}
			} else {
				r := xaeT12eWrLetstarBnds(bnds, env, smap, tpset, nil)
				if alEqual(hs, "if-some") {
					if pairp(alTail(alTail(args))) {
						return []any{
							hd,
							alHead(r),
							xaeT12eWrExpr(alHead(alTail(args)), alTail(r), smap, tpset),
							xaeT12eWrExpr(nth(2, args), env, smap, tpset),
						}
					} else {
						return []any{hd, alHead(r), xaeT12eWrExpr(alHead(alTail(args)), alTail(r), smap, tpset)}
					}
				} else {
					return alCons(hd, alCons(alHead(r), xaeT12eWrExprs(alTail(args), alTail(r), smap, tpset, nil)))
				}
			}
		} else if ((alEqual(hs, "if-match") || alEqual(hs, "when-match")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args)))) {
			npat := xaeT12eWrPat(alHead(args), env, smap, tpset)
			benv := xaeT12eWrShadowPat(alHead(args), env)
			ne := xaeT12eWrExpr(alHead(alTail(args)), env, smap, tpset)
			if alEqual(hs, "if-match") {
				if pairp(alTail(alTail(alTail(args)))) {
					return []any{
						hd,
						npat,
						ne,
						xaeT12eWrExpr(nth(2, args), benv, smap, tpset),
						xaeT12eWrExpr(nth(3, args), env, smap, tpset),
					}
				} else {
					return []any{hd, npat, ne, xaeT12eWrExpr(nth(2, args), benv, smap, tpset)}
				}
			} else {
				return alCons(hd, alCons(npat, alCons(ne, xaeT12eWrExprs(alTail(alTail(args)), benv, smap, tpset, nil))))
			}
		} else {
			return xaeT12eWrFix(xaeT12eWrExprs(e, env, smap, tpset, nil), env, smap, tpset)
		}
	}
}

// Rewrites the body of a `def`/`def-`/`defun`/`defun-local` form while preserving signature, caps, and contracts.
// local
func xaeT12eWrDef(f any, smap any) any {
	if ((!pairp(alTail(f))) || (!pairp(alTail(alTail(f)))) || (!pairp(alTail(alTail(alTail(f)))))) {
		return f
	} else {
		hinfo := xaeParseFnHdr(alHead(alTail(f)))
		tpset := alAt(hinfo, 2)
		ps := nth(2, f)
		env0 := xaeT12eWrEnvParams(ps, map[any]any{})
		after := alTail(alTail(alTail(f)))
		hasRet := xaeReturnArrowP(after)
		after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		hasCap := alAnd(
			pairp(after1),
			func() any {
				return alAnd(pairp(alTail(after1)), func() any { return xaeTraitCapFormP(alHead(after1)) })
			},
		)
		after2 := func() any { if alTruthy(hasCap) { return alTail(after1) }; return after1 }()
		ctrs, body := xaeT12eWrSplitCtrs(after2, nil)
		nbody := xaeT12eWrExprs(body, env0, smap, tpset, nil)
		t1 := append(ctrs, nbody)
		t2 := func() any { if alTruthy(hasCap) { return alCons(alHead(after1), t1) }; return t1 }()
		t3 := func() any { if alTruthy(hasRet) { return alCons(alHead(after), alCons(alHead(alTail(after)), t2)) }; return t2 }()
		return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps, t3)))
	}
}

// Splits leading `requires`/`ensures`/`decreases` clauses from a definition body, leaving at least one body form.
// local
func xaeT12eWrSplitCtrs(xs any, acc any) (any, any) {
	if (pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		(!(alHead(alHead(xs)) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(xs))))
			return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
		}())) {
		return xaeT12eWrSplitCtrs(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return reverse(acc), xs
	}
}

// Rewrites method definitions inside an `impl` block.
// local
func xaeT12eWrImplItems(xs any, smap any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		return xaeT12eWrImplItems(
			alTail(xs),
			smap,
			alCons(func() any { if (pairp(it) && alTruthy(xaeImplDefHeadP(alHead(it)))) { return xaeT12eWrDef(it, smap) }; return it }(), acc),
		)
	}
}

// Rewrites one top-level form to enforce element write checks on refined containers under `--check-contracts`.
// local
func xaeT12eWrTop(f any, smap any) any {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		return f
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if alEqual(h, "progn") {
			return alCons(alHead(f), xaeT12eWrProgram(alTail(f), smap))
		} else if (alEqual(h, "__xa_mod_top") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
			return []any{alHead(f), alHead(alTail(f)), xaeT12eWrTop(nth(2, f), smap)}
		} else if alTruthy(xaeImplDefHeadP(alHead(f))) {
			return xaeT12eWrDef(f, smap)
		} else if alEqual(h, "impl") {
			return alCons(alHead(f), xaeT12eWrImplItems(alTail(f), smap, nil))
		} else if (alEqual(h, "struct") ||
			alEqual(h, "defstruct") ||
			alEqual(h, "data") ||
			alEqual(h, "type") ||
			alEqual(h, "trait") ||
			alEqual(h, "export") ||
			alEqual(h, "extern-c") ||
			alEqual(h, "export-c") ||
			alEqual(h, "defmacro")) {
			return f
		} else {
			return xaeT12eWrExpr(f, map[any]any{}, smap, map[any]any{})
		}
	}
}

// Rewrites every top-level form of an expanded program with element write checks (called only under `--check-contracts`).
func xaeT12eWrProgram(forms any, smap any) any {
	if (!pairp(forms)) {
		return nil
	} else {
		return alCons(xaeT12eWrTop(alHead(forms), smap), xaeT12eWrProgram(alTail(forms), smap))
	}
}

