// [Alien pure view (go) | 69 fns, 0 structs | 1 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// True when stypes `st` declares at least one newtype, so the module needs erasure.
func xaNteNeededP(st any) any {
	return ((!(st == nil)) && (!(xaSbGetVal(" ?nt", st) == nil)))
}

// Erased base code of newtype `n`, following its resolved raw base (`any` when unknown).
func xaNteNameCode(n any, st any) any {
	rep := xaNtRep(n, st)
	if (rep == nil) {
		return 0
	} else {
		return xaNteCode(xaNormTypeIn(alHead(rep), st, true, nil, true), st)
	}
}

// Nullable form of an erased code, mirroring `xa-norm-opt-type-in`.
func xaNteOpt(c any) any {
	if (alEqual(c, 0) || alEqual(c, "bool") || alEqual(c, "list")) {
		return c
	} else if alEqual(c, 1) {
		return "opt:i64"
	} else if (stringp(c) && alTruthy(xaTypIsOptP(c))) {
		return c
	} else if stringp(c) {
		return alCat("opt:", c)
	} else {
		return c
	}
}

// Erases one code: nominal strings, their nullable strings and every member of compound descriptors.
func xaNteCode(c any, st any) any {
	if alTruthy(xaNtCodeP(c)) {
		return xaNteNameCode(xaNtCodeName(c), st)
	} else if (stringp(c) && (alLen(c) > 7) && alTruthy(stringEqAt(c, 0, "opt:nt:"))) {
		return xaNteOpt(alHead(xaNteCodes([]any{alSub(c, 4, alLen(c))}, st, nil)))
	} else if (pairp(c) && (alEq(alHead(c), alSym("or")) || alEq(alHead(c), alSym("or-inf")))) {
		return xaNteUnion(alHead(c), xaNteCodes(alTail(c), st, nil))
	} else if (pairp(c) && alEq(alHead(c), alSym("opt"))) {
		return alCons(alSym("opt"), alHead(xaNteCodes([]any{alTail(c)}, st, nil)))
	} else if pairp(c) {
		return xaNteCodes(c, st, nil)
	} else {
		return c
	}
}

// Erases each code of a list, keeping an improper tail.
func xaNteCodes(xs any, st any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xaNteCode(xs, st))
	} else {
		return xaNteCodes(alTail(xs), st, alCons(xaNteCode(alHead(xs), st), acc))
	}
}

// Re-normalizes an erased union: duplicates merge, an `any` member widens to `any`, one member stands alone.
func xaNteUnion(hd any, ms any) any {
	u := xaNteDedupe(ms, nil)
	if (!(member(0, u) == nil)) {
		return 0
	} else if (u == nil) {
		return 0
	} else if (alTail(u) == nil) {
		return alHead(u)
	} else {
		return alCons(hd, u)
	}
}

// Members of `ms` without duplicates, in first-occurrence order.
func xaNteDedupe(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if alTruthy(member(alHead(ms), acc)) {
		return xaNteDedupe(alTail(ms), acc)
	} else {
		return xaNteDedupe(alTail(ms), alCons(alHead(ms), acc))
	}
}

// Erases the codes of every function-type entry `(params . ret)` of a table.
func xaNteFtab(ft any, st any) any {
	if (ft == nil) {
		return ft
	} else {
		return xaNteFtabLoop(mapKeys(ft), ft, st)
	}
}

// Loop of `xa-nte-ftab` over the table's keys.
func xaNteFtabLoop(ks any, ft any, st any) any {
	if (ks == nil) {
		return ft
	} else {
		e := alGet(ft, alHead(ks))
		return xaNteFtabLoop(
			alTail(ks),
			func() any { if pairp(e) { return alPut(ft, alHead(ks), xaNteCode(e, st)) }; return ft }(),
			st,
		)
	}
}

// Erases the struct and ADT field codes of stypes (`struct:<n>`, `data:<n>`) and marks the module erased.
func xaNteSt0(st any) any {
	return xaSbPut(" ?nt_erased", true, xaNteSt0Loop(mapKeys(st), st, st))
}

// Loop of `xa-nte-st0`; codes are read through the unerased table `st0`.
func xaNteSt0Loop(ks any, st any, st0 any) any {
	if (ks == nil) {
		return st
	} else {
		k := alHead(ks)
		return xaNteSt0Loop(
			alTail(ks),
			func() any { if (stringp(k) && (alTruthy(stringEqAt(k, 0, "struct:")) || alTruthy(stringEqAt(k, 0, "data:")))) { return alPut(st, k, xaNteCode(alGet(st, k), st0)) }; return st }(),
			st0,
		)
	}
}

// Newtype names recorded in stypes.
func xaNteNames(st any) any {
	ns := xaSbGetVal(" ?nt_names", st)
	if pairp(ns) {
		return ns
	} else {
		return nil
	}
}

// Adds the four helpers of newtype `n` to helper map `hm` as `name -> (kind n code raw)`.
func xaNteAddHelpers(n any, st any, hm any) any {
	m := xaSbGetVal(alCat(" ?ntmeta:", n), st)
	rep := xaNtRep(n, st)
	fld := nth(4, m)
	code := xaNteNameCode(n, st)
	raw := alHead(rep)
	mp := xaSplitModPrefix(n)
	h1 := alPut(hm, alCat(alHead(mp), alCat("make-", alTail(mp))), []any{alSym("mk"), n, code, raw})
	h2 := alPut(h1, alCat(n, alCat("-", fld)), []any{alSym("acc"), n, code, raw})
	h3 := alPut(h2, alCat(n, alCat("-with-", fld)), []any{alSym("with"), n, code, raw})
	if alTruthy(nth(2, rep)) {
		return h3
	} else {
		return alPut(h3, alCat(n, "-p"), []any{alSym("pred"), n, code, raw})
	}
}

// Helper map of every newtype in stypes.
func xaNteHelpers(ns any, st any, hm any) any {
	if (ns == nil) {
		return hm
	} else {
		return xaNteHelpers(alTail(ns), st, xaNteAddHelpers(alHead(ns), st, hm))
	}
}

// Adds the names a binding list or parameter list binds.
func xaNteBindNames(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else if (symbolp(bs) && (!(bs == nil))) {
		return alPut(acc, stringDowncase(alStr(bs)), true)
	} else if (pairp(bs) == nil) {
		return acc
	} else if (symbolp(alHead(bs)) && (!(alHead(bs) == nil))) {
		return xaNteBindNames(alTail(bs), alPut(acc, stringDowncase(alStr(alHead(bs))), true))
	} else if (pairp(alHead(bs)) && symbolp(alHead(alHead(bs))) && (!(alHead(alHead(bs)) == nil))) {
		return xaNteBindNames(alTail(bs), alPut(acc, stringDowncase(alStr(alHead(alHead(bs)))), true))
	} else {
		return xaNteBindNames(alTail(bs), acc)
	}
}

// True when expression `e` (already erased) statically has base kind `code` in context `cx`
// (`(hm ft st pcodes lenv notc)`): literals, typed parameters, guard forms, known builtin and user results.
func xaNteKnownP(e any, code any, cx any) any {
	return (alEqual(code, 0) || alEqual(xaNteKindOf(e, cx), code))
}

// Statically known base kind of an erased expression, or nil: fixnum, f64 and string literals (a BigInt literal
// is not a fixnum), variables of the kind environment, guard forms, and known builtin and user results.
func xaNteKindOf(e any, cx any) any {
	if f64p(e) {
		return "f64"
	} else if numberp(e) {
		if alTruthy(xaFixnumFits(e)) {
			return 1
		} else {
			return nil
		}
	} else if stringp(e) {
		return "str"
	} else if (symbolp(e) && (!(e == nil))) {
		return xaSbGetVal(stringDowncase(alStr(e)), nth(4, cx))
	} else if (pairp(e) == nil) {
		return nil
	} else if (symbolp(alHead(e)) == nil) {
		return nil
	} else if (alEqual(alStr(alHead(e)), "quote") &&
		pairp(alTail(e)) &&
		(numberp(nth(1, e)) || f64p(nth(1, e)) || stringp(nth(1, e)))) {
		return xaNteKindOf(nth(1, e), cx)
	} else if alEqual(alStr(alHead(e)), "quote") {
		return nil
	} else {
		return xaNteCallKind(stringDowncase(alStr(alHead(e))), e, cx)
	}
}

// Call arm of `xa-nte-kind-of`: a guard identity, a user function or builtin result code.
func xaNteCallKind(hn any, e any, cx any) any {
	fe := xaSbGetVal(hn, nth(1, cx))
	if alEqual(hn, "__xa_ntguard") {
		return nth(1, e)
	} else if alTruthy(xaSbHasP(hn, nth(6, cx))) {
		return nil
	} else if pairp(fe) {
		if alEqual(alTail(fe), 0) {
			return nil
		} else {
			return alTail(fe)
		}
	} else if (!(xaSbGetVal(hn, nth(0, cx)) == nil)) {
		return nil
	} else {
		bt := xaTypBuiltinRet(xaBiName(hn), xaListLen(alTail(e)))
		if (alEqual(bt, 0) || pairp(bt)) {
			return nil
		} else {
			return bt
		}
	}
}

// Guard identity for an erased helper operand: the operand itself when its kind is known, else a let-bound
// representation test raising the AIR entry-guard error.
func xaNteGuardExpr(e any, code any, raw any, cx any) any {
	if alTruthy(xaNteKnownP(e, code, cx)) {
		return e
	} else {
		g := alSym("__xa_ntg")
		return []any{
			alSym("__xa_ntguard"),
			code,
			[]any{
				alSym("let"),
				[]any{[]any{g, e}},
				[]any{
					alSym("if"),
					xaNtRepTest(g, raw, nth(2, cx)),
					g,
					[]any{alSym("__xa_b_error"), "Runtime type error\n"},
				},
			},
		}
	}
}

// Rewrites one helper call (exact arity) into its guard identity, or nil to keep the call.
func xaNteCall(h any, args any, cx any) any {
	kind := nth(0, h)
	code := nth(2, h)
	raw := nth(3, h)
	n := xaListLen(args)
	if (alEq(kind, alSym("mk")) && alEqual(n, 1)) {
		return xaNteGuardExpr(alHead(args), code, raw, cx)
	} else if (alEq(kind, alSym("acc")) && alEqual(n, 1)) {
		return xaNteGuardExpr(alHead(args), code, raw, cx)
	} else if (alEq(kind, alSym("with")) && alEqual(n, 2)) {
		u := xaNteGuardExpr(alHead(args), code, raw, cx)
		v := xaNteGuardExpr(nth(1, args), code, raw, cx)
		if (symbolp(u) || numberp(u) || stringp(u)) {
			return v
		} else {
			return []any{alSym("let"), []any{[]any{alSym("__xa_ntu0"), u}}, v}
		}
	} else if (alEq(kind, alSym("pred")) && alEqual(n, 1)) {
		a := alHead(args)
		if (symbolp(a) && (!(a == nil))) {
			return xaNtRepTest(a, raw, nth(2, cx))
		} else {
			return []any{
				alSym("let"),
				[]any{[]any{alSym("__xa_ntg"), a}},
				xaNtRepTest(alSym("__xa_ntg"), raw, nth(2, cx)),
			}
		}
	} else {
		return nil
	}
}

// Erases one expression: casts vanish, unshadowed helper calls become guard identities, quoted data, vector literals,
// and `case` datum keys are kept verbatim, and `cond` clauses are erased element by element.
func xaNteExpr(e any, cx any) any {
	if (pairp(e) == nil) {
		return e
	} else if (symbolp(alHead(e)) == nil) {
		return xaNteList(e, cx, nil)
	} else if (alHead(e) == nil) {
		return xaNteList(e, cx, nil)
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return e
		} else if (alTruthy(xaNtCastHeadP(hn)) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			return xaNteExpr(nth(2, e), cx)
		} else if (alEqual(hn, "case") && pairp(alTail(e))) {
			return alCons(alHead(e), alCons(alHead(xaNteList([]any{nth(1, e)}, cx, nil)), xaNteCaseCls(alTail(alTail(e)), cx, nil)))
		} else if alEqual(hn, "cond") {
			return alCons(alHead(e), xaNteCondCls(alTail(e), cx, nil))
		} else if (alEqual(hn, "let") && pairp(alTail(e)) && alTruthy(xaAsmProperListP(nth(1, e)))) {
			return xaNteLet(e, cx)
		} else if (alEqual(hn, "let*") && pairp(alTail(e)) && alTruthy(xaAsmProperListP(nth(1, e)))) {
			r := xaNteLetstarBinds(nth(1, e), cx, nil)
			return alCons(alHead(e), alCons(alHead(r), xaNteList(alTail(alTail(e)), alTail(r), nil)))
		} else if (alTruthy(xaStrIn(hn, "lambda", "fn-lambda")) && pairp(alTail(e))) {
			return alCons(alHead(e), alCons(nth(1, e), xaNteList(alTail(alTail(e)), xaNteCxForget(cx, nth(1, e)), nil)))
		} else if (alTruthy(xaStrIn(hn, "mv-let", "bind", "multiple-value-bind")) &&
			pairp(alTail(e)) &&
			pairp(alTail(alTail(e)))) {
			return alCons(alHead(e), alCons(nth(1, e), alCons(alHead(xaNteList([]any{nth(2, e)}, cx, nil)), xaNteList(alTail(alTail(alTail(e))), xaNteCxForget(cx, nth(1, e)), nil))))
		} else {
			h := xaSbGetVal(hn, nth(0, cx))
			args := xaNteList(alTail(e), cx, nil)
			r := func() any { if (pairp(h) && (xaSbHasP(hn, nth(6, cx)) == nil)) { return xaNteCall(h, args, cx) }; return nil }()
			if (r == nil) {
				return alCons(alHead(e), args)
			} else {
				return r
			}
		}
	}
}

// Erases `case` clause bodies while keeping each clause's datum key head verbatim.
func xaNteCaseCls(cls any, cx any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaRevPrepend(acc, cls)
	} else if (pairp(alHead(cls)) && alTruthy(xaAsmProperListP(alHead(cls)))) {
		return xaNteCaseCls(
			alTail(cls),
			cx,
			alCons(alCons(alHead(alHead(cls)), xaNteList(alTail(alHead(cls)), cx, nil)), acc),
		)
	} else {
		return xaNteCaseCls(alTail(cls), cx, alCons(alHead(cls), acc))
	}
}

// Erases each test and body expression of `cond` clauses without treating the clause pair as a call.
func xaNteCondCls(cls any, cx any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaRevPrepend(acc, cls)
	} else if (pairp(alHead(cls)) && alTruthy(xaAsmProperListP(alHead(cls)))) {
		return xaNteCondCls(alTail(cls), cx, alCons(xaNteList(alHead(cls), cx, nil), acc))
	} else {
		return xaNteCondCls(alTail(cls), cx, alCons(alHead(cls), acc))
	}
}

// Context `cx` with the names a binder list binds removed from the kind environment and added to lexical shadows.
func xaNteCxForget(cx any, bs any) any {
	env := xaNteForgetEnv(mapKeys(xaNteBindNames(bs, map[any]any{})), nth(4, cx))
	shad := xaNteBindNames(bs, nth(6, cx))
	return []any{nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), env, nth(5, cx), shad}
}

// Removes every name of `ns` from kind environment `env`.
func xaNteForgetEnv(ns any, env any) any {
	if ((ns == nil) || (env == nil)) {
		return env
	} else {
		return xaNteForgetEnv(alTail(ns), alDel(env, alHead(ns)))
	}
}

// Erases `let*` bindings in order, each initializer seeing the kinds and shadows of earlier binders; returns
// `(bindings . cx)` with the body context.
func xaNteLetstarBinds(bs any, cx any, acc any) any {
	if (pairp(bs) == nil) {
		return alCons(xaRevPrepend(acc, bs), cx)
	} else if (pairp(alHead(bs)) && alTruthy(xaAsmProperListP(alHead(bs)))) {
		b := alCons(alHead(alHead(bs)), xaNteList(alTail(alHead(bs)), cx, nil))
		nenv := xaNteLetEnv([]any{b}, nth(4, cx), cx)
		nshad := xaNteBindNames([]any{b}, nth(6, cx))
		return xaNteLetstarBinds(alTail(bs), xaNteCxEnvShad(cx, nenv, nshad), alCons(b, acc))
	} else {
		return xaNteLetstarBinds(alTail(bs), cx, alCons(alHead(bs), acc))
	}
}

// Context `cx` with updated kind environment `env` and lexical shadow set `shad`.
func xaNteCxEnvShad(cx any, env any, shad any) any {
	return []any{nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), env, nth(5, cx), shad}
}

// Erases a `let`, recording each binder's known base kind and lexical shadow for the body.
func xaNteLet(e any, cx any) any {
	bs := xaNteLetBinds(nth(1, e), cx, nil)
	lenv := xaNteLetEnv(bs, nth(4, cx), cx)
	shad := xaNteBindNames(bs, nth(6, cx))
	cx2 := []any{nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), lenv, nth(5, cx), shad}
	return alCons(alHead(e), alCons(bs, xaNteList(alTail(alTail(e)), cx2, nil)))
}

// Erased binding list of a `let`.
func xaNteLetBinds(bs any, cx any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(bs)) && alTruthy(xaAsmProperListP(alHead(bs)))) {
		return xaNteLetBinds(
			alTail(bs),
			cx,
			alCons(alCons(alHead(alHead(bs)), xaNteList(alTail(alHead(bs)), cx, nil)), acc),
		)
	} else {
		return xaNteLetBinds(alTail(bs), cx, alCons(alHead(bs), acc))
	}
}

// Kind environment after a `let`: rebound names are forgotten, then two-element bindings whose erased initializer
// has a statically known base kind (literal, guard, typed result) are recorded.
func xaNteLetEnv(bs any, env any, cx any) any {
	if (bs == nil) {
		return env
	} else if (pairp(alHead(bs)) && symbolp(alHead(alHead(bs))) && (!(alHead(alHead(bs)) == nil))) {
		nm := stringDowncase(alStr(alHead(alHead(bs))))
		init := func() any { if (pairp(alTail(alHead(bs))) && (alTail(alTail(alHead(bs))) == nil)) { return nth(1, alHead(bs)) }; return nil }()
		k0 := func() any { if (pairp(alTail(alHead(bs))) && (alTail(alTail(alHead(bs))) == nil)) { return xaNteKindOf(init, cx) }; return nil }()
		k := func() any { if alEqual(k0, 0) { return nil }; return k0 }()
		return xaNteLetEnv(
			alTail(bs),
			func() any { if (k == nil) { return func() any { if (env == nil) { return env }; return alDel(env, nm) }() }; return alPut(func() any { if (env == nil) { return map[any]any{} }; return env }(), nm, k) }(),
			cx,
		)
	} else {
		return xaNteLetEnv(alTail(bs), env, cx)
	}
}

// Erases each element of a list, keeping an improper tail.
func xaNteList(xs any, cx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaNteList(alTail(xs), cx, alCons(xaNteExpr(alHead(xs), cx), acc))
	}
}

// Parameter kind environment `name -> erased code` of one function from its parameter list and erased codes.
func xaNteParamEnv(ps any, codes any, acc any) any {
	if ((pairp(ps) == nil) || (pairp(codes) == nil)) {
		return acc
	} else {
		p := alHead(ps)
		nm := func() any {
			if (symbolp(p) && (!(p == nil))) {
				return stringDowncase(alStr(p))
			} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
				return stringDowncase(alStr(alHead(p)))
			} else {
				return nil
			}
		}()
		return xaNteParamEnv(
			alTail(ps),
			alTail(codes),
			func() any { if ((nm == nil) || alEqual(alHead(codes), 0)) { return acc }; return alPut(acc, nm, alHead(codes)) }(),
		)
	}
}

// Erases the bodies of every function in `names` (the record's slot 3 holds its body forms).
func xaNteFuns(names any, funs any, hm any, ft any, st any, notc any) any {
	if (names == nil) {
		return funs
	} else {
		frec := xaSbGetVal(alHead(names), funs)
		if ((pairp(frec) == nil) || (pairp(alTail(alTail(alTail(frec)))) == nil)) {
			return xaNteFuns(alTail(names), funs, hm, ft, st, notc)
		} else {
			fe := xaSbGetVal(alHead(names), ft)
			penv := xaNteParamEnv(
				nth(2, frec),
				func() any { if pairp(fe) { return alHead(fe) }; return nil }(),
				map[any]any{},
			)
			shad := xaNteBindNames(nth(2, frec), map[any]any{})
			cx := []any{hm, ft, st, nil, penv, notc, shad}
			nbody := xaNteList(nth(3, frec), cx, nil)
			nrec := alCons(nth(0, frec), alCons(nth(1, frec), alCons(nth(2, frec), alCons(nbody, alTail(alTail(alTail(alTail(frec))))))))
			return xaNteFuns(alTail(names), alPut(funs, alHead(names), nrec), hm, ft, st, notc)
		}
	}
}

// Replaces the `__xa_ntguard` markers the rewriting left with their plain guard expressions.
func xaNteUnmark(e any) any {
	if (pairp(e) == nil) {
		return e
	} else if (symbolp(alHead(e)) && alEqual(alStr(alHead(e)), "quote")) {
		return e
	} else if (symbolp(alHead(e)) && alEqual(alStr(alHead(e)), "__xa_ntguard")) {
		return xaNteUnmark(nth(2, e))
	} else {
		return xaNteUnmarkList(e, nil)
	}
}

// List loop of `xa-nte-unmark`.
func xaNteUnmarkList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaNteUnmarkList(alTail(xs), alCons(xaNteUnmark(alHead(xs)), acc))
	}
}

// Erases a module whose stypes declare newtypes: tables, fixed-parameter codes, function bodies and top-level
// forms; sets ` ?nt_erased`. `ft` and `st` are the tables to erase and store.
func xaNteCmodWith(mod any, ft any, st any) any {
	hm := xaNteHelpers(xaNteNames(st), st, map[any]any{})
	notc := (!(xaNthSafe(6, xaCmodCflags(mod)) == nil))
	keep := alAnd(xaCmodContractsP(mod), func() any { return true })
	hm2 := func() any { if alTruthy(keep) { return xaNteDropRefined(hm, st) }; return hm }()
	ft1 := xaNteFtab(ft, st)
	funs := xaNteFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), hm2, ft1, st, notc)
	tops := xaCmodXcmtops(mod)
	ntops := func() any { if (tops == nil) { return tops }; return xaNteList(tops, []any{hm2, ft1, st, nil, map[any]any{}, notc, map[any]any{}}, nil) }()
	pfx := xaCmodXcmobjpfx(mod)
	ord := func() any { if (stringp(pfx) && (alLen(pfx) > 0)) { return xaCmodXcmfunord(mod) }; return xaNteLiveOrd(xaCmodXcmfunord(mod), funs, hm2, ntops, xaCmodXcmexports(mod)) }()
	v := alTail(alTail(alTail(mod)))
	fix := xaCmodXcmfixparams(mod)
	mod1 := xaCmodWithV(
		mod,
		alPut(alPut(alPut(alPut(v, 0, funs), 1, ord), 4, ntops), 17, func() any { if (fix == nil) { return fix }; return xaNteCode(fix, st) }()),
	)
	return xaCmodSetTyptbl(mod1, []any{ft1, xaNteSt0(st)})
}

// Adds every symbol name occurring in the forms of proper list `cur` (quoted data skipped) to set `acc`, keeping
// the pending list tails on `stk` so a nested list costs one cons instead of one per element.
func xaNteSyms(cur any, stk any, acc any) any {
	if (!pairp(cur)) {
		if (stk == nil) {
			return acc
		} else {
			return xaNteSyms(alHead(stk), alTail(stk), acc)
		}
	} else {
		e := alHead(cur)
		if (symbolp(e) && (!(e == nil))) {
			return xaNteSyms(alTail(cur), stk, alPut(acc, stringDowncase(alStr(e)), true))
		} else if (pairp(e) == nil) {
			return xaNteSyms(alTail(cur), stk, acc)
		} else if (symbolp(alHead(e)) && alEqual(alStr(alHead(e)), "quote")) {
			return xaNteSyms(alTail(cur), stk, acc)
		} else if alTruthy(xaAsmProperListP(e)) {
			return xaNteSyms(
				e,
				func() any { if (alTail(cur) == nil) { return stk }; return alCons(alTail(cur), stk) }(),
				acc,
			)
		} else {
			return xaNteSyms(alTail(cur), stk, acc)
		}
	}
}

// Symbols referenced by the bodies of the non-helper functions of `names`.
func xaNteRefSyms(names any, funs any, hm any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		frec := xaSbGetVal(alHead(names), funs)
		return xaNteRefSyms(
			alTail(names),
			funs,
			hm,
			func() any { if (alTruthy(xaSbHasP(alHead(names), hm)) || (pairp(frec) == nil)) { return acc }; return xaNteSyms([]any{nth(3, frec)}, nil, acc) }(),
		)
	}
}

// Function order without the erased helpers nothing references any more (exported helpers stay), so an erased
// program carries no dead wrapper functions.
func xaNteLiveOrd(names any, funs any, hm any, tops any, exps any) any {
	refs := xaNteRefSyms(names, funs, hm, xaNteSyms([]any{tops}, nil, map[any]any{}))
	return xaNteLiveOrdLoop(names, hm, refs, exps, nil)
}

// Filter loop of `xa-nte-live-ord`.
func xaNteLiveOrdLoop(names any, hm any, refs any, exps any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if (alTruthy(xaSbHasP(alHead(names), hm)) &&
		(xaSbHasP(alHead(names), refs) == nil) &&
		(member(alHead(names), exps) == nil)) {
		return xaNteLiveOrdLoop(alTail(names), hm, refs, exps, acc)
	} else {
		return xaNteLiveOrdLoop(alTail(names), hm, refs, exps, alCons(alHead(names), acc))
	}
}

// Drops the helpers of refined newtypes from the rewrite map, so under `--check-contracts` they stay calls.
func xaNteDropRefined(hm any, st any) any {
	return xaNteDropRefinedLoop(mapKeys(hm), hm, st)
}

// Loop of `xa-nte-drop-refined`.
func xaNteDropRefinedLoop(ks any, hm any, st any) any {
	if (ks == nil) {
		return hm
	} else {
		h := alGet(hm, alHead(ks))
		m := xaSbGetVal(alCat(" ?ntmeta:", nth(1, h)), st)
		return xaNteDropRefinedLoop(
			alTail(ks),
			func() any { if (pairp(m) && (!(nth(5, m) == nil)) && (!(alEq(nth(0, h), alSym("pred"))))) { return alDel(hm, alHead(ks)) }; return hm }(),
			st,
		)
	}
}

// Erases `mod` once (idempotent through ` ?nt_erased`); a module without newtypes is returned unchanged.
func xaNteCmod(mod any) any {
	tt := xaCmodTyptbl(mod)
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((xaNteNeededP(st) == nil) || alTruthy(xaSbHasP(" ?nt_erased", st))) {
		return mod
	} else {
		return xaNteFinish(xaNteCmodWith(mod, alHead(tt), st))
	}
}

// Removes the internal guard markers from the erased module's function bodies and top-level forms.
func xaNteFinish(mod any) any {
	funs := xaNteFinishFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod))
	tops := xaCmodXcmtops(mod)
	v := alTail(alTail(alTail(mod)))
	return xaCmodWithV(
		mod,
		alPut(alPut(v, 0, funs), 4, func() any { if (tops == nil) { return tops }; return xaNteUnmarkList(tops, nil) }()),
	)
}

// Loop of `xa-nte-finish` over function records.
func xaNteFinishFuns(names any, funs any) any {
	if (names == nil) {
		return funs
	} else {
		frec := xaSbGetVal(alHead(names), funs)
		return xaNteFinishFuns(
			alTail(names),
			func() any { if (pairp(frec) && pairp(alTail(alTail(alTail(frec))))) { return alPut(funs, alHead(names), alCons(nth(0, frec), alCons(nth(1, frec), alCons(nth(2, frec), alCons(xaNteUnmarkList(nth(3, frec), nil), alTail(alTail(alTail(alTail(frec))))))))) }; return funs }(),
		)
	}
}

// True when a code tree still holds a nominal code.
func xaNteCodeLeftP(c any) any {
	return xaNtCodeHasNtP(c)
}

// First function-type entry of `ks` that still holds a nominal code, or nil.
func xaNteFtLeft(ks any, ft any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaNteCodeLeftP(alGet(ft, alHead(ks)))) {
		return alHead(ks)
	} else {
		return xaNteFtLeft(alTail(ks), ft)
	}
}

// True when a form of proper list `cur` still holds a cast (quoted data skipped); pending list tails wait on `stk`,
// so the walk conses once per nested list and converts each head symbol to a string once.
func xaNteCastLeftP(cur any, stk any) any {
	if (!pairp(cur)) {
		if (stk == nil) {
			return nil
		} else {
			return xaNteCastLeftP(alHead(stk), alTail(stk))
		}
	} else if (pairp(alHead(cur)) == nil) {
		return xaNteCastLeftP(alTail(cur), stk)
	} else {
		e := alHead(cur)
		hs := func() any { if (symbolp(alHead(e)) && (!(alHead(e) == nil))) { return alStr(alHead(e)) }; return nil }()
		if alEqual(hs, "quote") {
			return xaNteCastLeftP(alTail(cur), stk)
		} else if (alTruthy(hs) && alTruthy(xaNtCastHeadP(hs))) {
			return true
		} else if alTruthy(xaAsmProperListP(e)) {
			return xaNteCastLeftP(
				e,
				func() any { if (alTail(cur) == nil) { return stk }; return alCons(alTail(cur), stk) }(),
			)
		} else {
			return xaNteCastLeftP(alTail(cur), stk)
		}
	}
}

// First function of `names` whose body still holds a cast, or nil.
func xaNteFnCastLeft(names any, funs any) any {
	if (names == nil) {
		return nil
	} else if alTruthy(func() any {
		frec := xaSbGetVal(alHead(names), funs)
		return alAnd(pairp(frec), func() any { return xaNteCastLeftP([]any{nth(3, frec)}, nil) })
	}()) {
		return alHead(names)
	} else {
		return xaNteFnCastLeft(alTail(names), funs)
	}
}

// Fails the build when a module with newtypes reaches a representation consumer unerased, or when any nominal
// code or cast survived erasure.
func xaNteAssertDone(mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if (xaNteNeededP(st) == nil) {
		return mod
	} else if (xaSbHasP(" ?nt_erased", st) == nil) {
		panic("Internal error: newtype erasure did not run")
	} else {
		fl := func() any { if (ft == nil) { return nil }; return xaNteFtLeft(mapKeys(ft), ft) }()
		cl := xaNteFnCastLeft(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod))
		if (!(fl == nil)) {
			panic(alCat("Internal error: newtype code nt:", alCat(fl, " survived erasure")))
		} else if (!(cl == nil)) {
			panic(alCat("Internal error: newtype code nt:", alCat(cl, " survived erasure")))
		} else {
			return mod
		}
	}
}

// Shared frontend tail: with no newtype, today's `-O2` precheck, transforms and type pass byte for byte; with one,
// nominal checks and erasure first, then a rebuilt `-O2` table, the `-O2` steps on the erased module and the
// final type pass. Returns `(module . deferred-check)` like `xa-air-prep-cmod-tail`.
// !caps: (!jit !try)
func xaNteStage(mod1c any, mres0 any, o2 any, preDone any, deferGtyp any) any {
	tt := xaCmodTyptbl(mod1c)
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if (xaNteNeededP(st) == nil) {
		mod1pre := func() any { if alTruthy(o2) { return xaO2PrecheckModWith(mod1c, mres0) }; return mod1c }()
		mod1t0 := func() any { if alTruthy(o2) { return nth(0, xaO2TransformModMresOpts(mod1pre, mres0, preDone)) }; return mod1pre }()
		mod1t := func() any { if alEq(o2, alSym("size")) { return xaCmodSetO2(mod1t0, alCons(alSym("size"), alTail(xaCmodXcmo2(mod1t0)))) }; return mod1t0 }()
		return xaInferTypesModCore(mod1t, (!alTruthy(preDone)), true, deferGtyp)
	} else {
		notc := (!(xaNthSafe(6, xaCmodCflags(mod1c)) == nil))
		mode := func() any { if alTruthy(notc) { return xaNteCmod(mod1c) }; return alHead(xaInferTypesModCore(mod1c, (!alTruthy(preDone)), nil, nil)) }()
		_d := xaNteAssertDone(mode)
		mres1 := func() any { if alTruthy(o2) { return xaO2MresBuild(xaCmodXcmfunord(mode), xaCmodXcmfuns(mode), nil) }; return nil }()
		mod1pre := func() any { if alTruthy(o2) { return xaO2PrecheckModWith(mode, mres1) }; return mode }()
		mod1t0 := func() any { if alTruthy(o2) { return nth(0, xaO2TransformModMresOpts(mod1pre, mres1, true)) }; return mod1pre }()
		mod1t := func() any { if alEq(o2, alSym("size")) { return xaCmodSetO2(mod1t0, alCons(alSym("size"), alTail(xaCmodXcmo2(mod1t0)))) }; return mod1t0 }()
		tr := xaInferTypesModCore(mod1t, nil, true, nil)
		return alCons(xaNteAssertDone(alHead(tr)), alTail(tr))
	}
}

// Validates a seven-element `(__xa_newtype_meta name ntparams tparams base field preds)` record.
func xaNteValidMetaP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaAsmProperListP(m),
				func() any {
					return alAnd(
						alEqual(xaListLen(m), 7),
						func() any {
							return alAnd(
								xaNteLcNameP(nth(1, m)),
								func() any {
									return alAnd(
										numberp(nth(2, m)),
										func() any {
											return alAnd(
												(nth(2, m) >= 0),
												func() any {
													return alAnd(
														xaAsmProperListP(nth(3, m)),
														func() any {
															return alAnd(
																alEqual(xaListLen(nth(3, m)), nth(2, m)),
																func() any {
																	return alAnd(
																		xaNteLcNamesP(nth(3, m)),
																		func() any {
																			return alAnd(
																				alOr(
																					symbolp(nth(4, m)),
																					func() any {
																						return alAnd(
																							pairp(nth(4, m)),
																							func() any {
																								return alAnd(xaAsmProperListP(nth(4, m)), func() any { return symbolp(alHead(nth(4, m))) })
																							},
																						)
																					},
																				),
																				func() any {
																					return alAnd(
																						(!(nth(4, m) == nil)),
																						func() any {
																							return alAnd(
																								xaNteCleanP([]any{nth(4, m)}),
																								func() any {
																									return alAnd(
																										xaNteLcNameP(nth(5, m)),
																										func() any {
																											return alAnd(xaAsmProperListP(nth(6, m)), func() any { return xaNteCleanP([]any{nth(6, m)}) })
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

// True for a non-empty lowercase name string.
func xaNteLcNameP(s any) any {
	return (stringp(s) && (alLen(s) > 0) && alEqual(stringDowncase(s), s))
}

// True when every element is a non-empty lowercase name string.
func xaNteLcNamesP(xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaNteLcNameP(alHead(xs))) {
		return xaNteLcNamesP(alTail(xs))
	} else {
		return nil
	}
}

// True when a published form tree holds no internal `__xa_` symbol and no non-data atom.
func xaNteCleanP(stk any) any {
	if (stk == nil) {
		return true
	} else if pairp(alHead(stk)) {
		return xaNteCleanP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(stringEqAt(stringDowncase(alStr(alHead(stk))), 0, "__xa_"))) {
		return nil
	} else if ((alHead(stk) == nil) || symbolp(alHead(stk)) || numberp(alHead(stk)) || stringp(alHead(stk))) {
		return xaNteCleanP(alTail(stk))
	} else {
		return nil
	}
}

// Lowercased newtype names of the records among `metas` (raw meta forms).
func xaNteMetaNames(metas any, acc any) any {
	if (pairp(metas) == nil) {
		return acc
	} else if alTruthy(xaNtMetaFormP(alHead(metas))) {
		return xaNteMetaNames(alTail(metas), alCons(nth(1, alHead(metas)), acc))
	} else {
		return xaNteMetaNames(alTail(metas), acc)
	}
}

// Lowercased symbol name with one leading `!` (unique) or `&` (borrow) sigil stripped, matching the linker's
// `xal-t21a-strip-sigil`, so `&Buf` and `!Buf` mention newtype `buf`.
func xaNteStripSigil(s any) any {
	if ((alLen(s) > 1) && (alEqual(alSub(s, 0, 1), "!") || alEqual(alSub(s, 0, 1), "&"))) {
		return alSub(s, 1, alLen(s))
	} else {
		return s
	}
}

// True when a form tree mentions one of the newtype names `ns` as a symbol, bare or behind a `!` / `&` sigil (quoted
// data included: signature stubs carry types only).
func xaNteMentionsP(stk any, ns any) any {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(member(xaNteStripSigil(stringDowncase(alStr(alHead(stk)))), ns))) {
		return true
	} else if pairp(alHead(stk)) {
		return xaNteMentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), ns)
	} else {
		return xaNteMentionsP(alTail(stk), ns)
	}
}

// True when an interface needs the `(__xa_xif_feat "t21")` marker: it publishes a newtype record or a signature
// that mentions a newtype (local or imported).
func xaNteIfaceT21P(pubMetas any, defs any, ns any) any {
	return alOr(
		(!(xaNteMetaNames(pubMetas, nil) == nil)),
		func() any {
			return alAnd((!(ns == nil)), func() any { return xaNteMentionsP([]any{defs, pubMetas}, ns) })
		},
	)
}

// True when one interface item is a Wave-T21 record: a newtype record, or a signature mentioning a newtype of `ns`.
func xaNteItemT21P(it any, ns any) any {
	if alTruthy(xaXifItemKindP(it, "xif-meta")) {
		return alOr(
			xaNtMetaFormP(nth(1, it)),
			func() any {
				return alAnd(
					(!(ns == nil)),
					func() any {
						return alAnd(pairp(nth(1, it)), func() any { return xaNteMentionsP([]any{alTail(nth(1, it))}, ns) })
					},
				)
			},
		)
	} else if alTruthy(xaXifItemKindP(it, "xif-sig")) {
		return alAnd((!(ns == nil)), func() any { return xaNteMentionsP([]any{nth(3, it)}, ns) })
	} else {
		return nil
	}
}

// Newtype names published by the newtype records among interface items.
func xaNteItemNames(items any, acc any) any {
	if (pairp(items) == nil) {
		return acc
	} else if (alTruthy(xaXifItemKindP(alHead(items), "xif-meta")) &&
		alTruthy(xaNtMetaFormP(nth(1, alHead(items))))) {
		return xaNteItemNames(alTail(items), alCons(nth(1, nth(1, alHead(items))), acc))
	} else {
		return xaNteItemNames(alTail(items), acc)
	}
}

// Group check over interface items: a Wave-T21 record outside any producer group, or inside a group whose
// `(xif-unit <idx> <t21-p>)` boundary says nil, is rejected. Returns the items with the boundaries dropped.
func xaNteChkGroups(items any, ns any, cur any, ok any, acc any) any {
	if (pairp(items) == nil) {
		return reverse(acc)
	} else if alTruthy(xaXifItemKindP(alHead(items), "xif-unit")) {
		b := alHead(items)
		return xaNteChkGroups(
			alTail(items),
			ns,
			func() any { if pairp(alTail(b)) { return nth(1, b) }; return "?" }(),
			(pairp(alTail(b)) && pairp(alTail(alTail(b))) && (!(nth(2, b) == nil))),
			acc,
		)
	} else if ((ok == nil) && alTruthy(xaNteItemT21P(alHead(items), ns))) {
		panic(alCat("cross-unit interface of ", alCat(func() any { if numberp(cur) { return alStr(cur) }; return alStr(cur) }(), " uses Wave-T21 records without the t21 marker")))
	} else {
		return xaNteChkGroups(alTail(items), ns, cur, ok, alCons(alHead(items), acc))
	}
}

// True when interface items carry at least one producer boundary.
func xaNteHasUnitsP(items any) any {
	if (pairp(items) == nil) {
		return nil
	} else if alTruthy(xaXifItemKindP(alHead(items), "xif-unit")) {
		return true
	} else {
		return xaNteHasUnitsP(alTail(items))
	}
}

// Validates and flattens linker-provided interface items: without boundaries a list must hold no Wave-T21 record
// unless it carries the t21 marker of a direct (single-producer) import; with boundaries every group is checked.
func xaNteItems(items any) any {
	ns := xaNteItemNames(items, nil)
	if alTruthy(xaNteHasUnitsP(items)) {
		return xaNteChkGroups(items, ns, "?", nil, nil)
	} else if (ns == nil) {
		return items
	} else if alTruthy(xaNteHasT21MarkerP(items)) {
		return items
	} else {
		return xaNteChkGroups(items, ns, "?", nil, nil)
	}
}

// True when interface items include the `(__xa_xif_feat "t21")` marker.
func xaNteHasT21MarkerP(items any) any {
	if (pairp(items) == nil) {
		return nil
	} else if (alTruthy(xaXifItemKindP(alHead(items), "xif-meta")) &&
		pairp(nth(1, alHead(items))) &&
		symbolp(alHead(nth(1, alHead(items)))) &&
		alEqual(alStr(alHead(nth(1, alHead(items)))), "__xa_xif_feat") &&
		alEqual(alTail(nth(1, alHead(items))), []any{"t21"})) {
		return true
	} else {
		return xaNteHasT21MarkerP(alTail(items))
	}
}

// User spelling of a published signature: internal `(__xa_ntu N B)` prints as the bare affine `N` and
// `(__xa_ntb N B)` as `&N`, so XIF1 text never carries internal heads.
func xaNteUserSpell(e any) any {
	if (pairp(e) == nil) {
		return e
	} else if alTruthy(xaNtNtuP(e)) {
		return nth(1, e)
	} else if alTruthy(xaNtNtbP(e)) {
		r := nth(1, e)
		if pairp(r) {
			return alCons(alSym(alCat("&", alStr(alHead(r)))), alTail(r))
		} else {
			return alSym(alCat("&", alStr(r)))
		}
	} else {
		return xaNteSpellList(e, nil)
	}
}

// List loop of `xa-nte-user-spell`, keeping an improper tail.
func xaNteSpellList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaNteSpellList(alTail(xs), alCons(xaNteUserSpell(alHead(xs)), acc))
	}
}

// Ownership reconstruction for imported signatures: every `(xif-sig name arity stub)` stub has its `!N`, `&N` and
// bare affine `N` types rewritten from the imported newtype records before slot extraction (no-op without one).
func xaNteRwItems(items any, ifm any) any {
	if (xaNteMetaNames(ifm, nil) == nil) {
		return items
	} else {
		return xaNteRwItemsLoop(items, xaNtCollectBases(ifm, map[any]any{}), nil)
	}
}

// Loop of `xa-nte-rw-items`.
func xaNteRwItemsLoop(items any, tbl any, acc any) any {
	if (pairp(items) == nil) {
		return reverse(acc)
	} else if (alTruthy(xaXifItemKindP(alHead(items), "xif-sig")) &&
		pairp(alTail(alTail(alTail(alHead(items)))))) {
		it := alHead(items)
		return xaNteRwItemsLoop(
			alTail(items),
			tbl,
			alCons([]any{alHead(it), nth(1, it), nth(2, it), xaNtRwExpr(nth(3, it), tbl)}, acc),
		)
	} else {
		return xaNteRwItemsLoop(alTail(items), tbl, alCons(alHead(items), acc))
	}
}

