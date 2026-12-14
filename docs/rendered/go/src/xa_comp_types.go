// [Alien pure view (go) | 189 fns, 0 structs | 0 effectful]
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

// Builds a list of `n` `0` (`any`) gradual-type tags.
func xaTypMkZeros(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaTypMkZeros((n - 1), alCons(0, acc))
	}
}

// Returns the tail (result-producing) expression of a `progn`/`let`/clause body list.
func xaTypLastExpr(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaTypLastExpr(alTail(xs))
	}
}

// Lattice join of two gradual types: ignores unreachable `"__err__"` branches and widens mismatches to `0` (`any`).
func xaTypJoin2(acc any, val any) any {
	if alEqual(val, "__err__") {
		return acc
	} else if alEqual(val, 0) {
		return 0
	} else if (acc == nil) {
		return val
	} else if alEqual(acc, val) {
		return acc
	} else if ((alEqual(acc, 1) && alEqual(val, "i64b")) || (alEqual(acc, "i64b") && alEqual(val, 1))) {
		return 1
	} else if ((alEqual(acc, "i64b") && alEqual(val, "int")) || (alEqual(acc, "int") && alEqual(val, "i64b"))) {
		return "int"
	} else {
		return 0
	}
}

// Tests whether a mono-pass descriptor is one of the numeric scalars (`1` is `i64`, `"i64b"` is signed 64-bit literal).
func xaTypNumBaseMonoP(d any) any {
	return (alEqual(d, 1) ||
		alEqual(d, "i64b") ||
		alEqual(d, "int") ||
		alEqual(d, "num") ||
		alEqual(d, "f64"))
}

// Mono-pass result type of a 2-argument `+`/`-`/`*`/`/`: keeps the legacy `f64 x f64 -> f64` and
// `otherwise gradual` rules untouched, and adds the exact lattice once an `int` or `num` operand appears
// (`i64 x int -> int`, `int x f64 -> num`, `num x anything-numeric -> num`), so an inexact result never
// reaches an `i64`, `int` or `f64` slot unchecked.
func xaTypNumResMono(a any, b any) any {
	if (alEqual(a, "f64") && alEqual(b, "f64")) {
		return "f64"
	} else if (alAnd(xaTypNumBaseMonoP(a), func() any { return xaTypNumBaseMonoP(b) }) == nil) {
		return 0
	} else if ((xaStrIn(a, "int", "num") == nil) && (xaStrIn(b, "int", "num") == nil)) {
		return 0
	} else if ((alEqual(a, 1) || alEqual(a, "i64b") || alEqual(a, "int")) &&
		(alEqual(b, 1) || alEqual(b, "i64b") || alEqual(b, "int"))) {
		return "int"
	} else {
		return "num"
	}
}

// Mono descriptor of an integer literal in Pass A: a 61-bit fixnum is `i64` (`1`); a BigInt inside the signed
// 64-bit range stays gradual (`0`) in Pass A so Pass B (`xa-gtyp-int-lit-type` -> `"i64b"`) enforces flow-sensitive
// `(? i64)` narrowing, strict-mode non-numeric rejections, and nominal newtype isolation; anything wider is `int`.
func xaTypIntLitType(x any) any {
	if alTruthy(xaFixnumFits(x)) {
		return 1
	} else if ((x >= -9223372036854775808) && (x <= 9223372036854775807)) {
		return 0
	} else {
		return "int"
	}
}

// Mono-pass type of a `quote` literal: `nil`/`t`/`f64`/number/string/symbol/vec map to their scalar type, a pair
// literal is `"pair"` (or `"vec"` when it is a `__xa_vec_lit` wrapper), and anything unexpected stays gradual (`0`).
func xaTypQuoteType(qv any) any {
	if (qv == nil) {
		return 0
	} else if alEq(qv, true) {
		return "bool"
	} else if f64p(qv) {
		return "f64"
	} else if numberp(qv) {
		return xaTypIntLitType(qv)
	} else if stringp(qv) {
		return "str"
	} else if symbolp(qv) {
		return xaSymMk(alStr(qv))
	} else if pairp(qv) {
		if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_vec_lit")) {
			return "vec"
		} else {
			return "pair"
		}
	} else if vecp(qv) {
		return "vec"
	} else {
		return 0
	}
}

// Queues short-circuit operands that must have the selected truth value.
func xaTypF64PushTests(tests any, truth any, stk any) any {
	if pairp(tests) {
		return xaTypF64PushTests(alTail(tests), truth, alCons(alCons(alHead(tests), truth), stk))
	} else {
		return stk
	}
}

// Names the scalar type a 1-argument numeric predicate proves about its argument, or `nil` for every other
// builtin: `f64p` proves `f64`, `integerp` proves the exact `int`, and `fixnump` proves the 61-bit `i64`.
func xaTypScalarPredTarget(name any) any {
	if alEqual(name, "f64p") {
		return "f64"
	} else if alEqual(name, "integerp") {
		return "int"
	} else if alEqual(name, "fixnump") {
		return "i64"
	} else {
		return nil
	}
}

// Collects `(local . proved-scalar-type)` facts from unshadowed `f64p` / `integerp` / `fixnump` calls along a test path.
func xaTypF64TestVars(stk any, env any, funs any, mset any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		test := alHead(alHead(stk))
		truth := alTail(alHead(stk))
		rem := alTail(stk)
		if (pairp(test) && symbolp(alHead(test))) {
			hn := alStr(alHead(test))
			c0 := func() any { if (alLen(hn) > 0) { return alAt(hn, 0) }; return 0 }()
			args := alTail(test)
			if ((alTruthy(truth) && (c0 == 97) && alEqual(hn, "and")) ||
				((truth == nil) && (c0 == 111) && alEqual(hn, "or"))) {
				return xaTypF64TestVars(xaTypF64PushTests(args, truth, rem), env, funs, mset, acc)
			} else if (((c0 == 101) || (c0 == 95)) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				(alTail(alTail(args)) == nil)) {
				eqf := xaSymMonoEqFact(hn, args, env, funs, mset, truth)
				return xaTypF64TestVars(
					rem,
					env,
					funs,
					mset,
					func() any { if (eqf == nil) { return acc }; return alCons(eqf, acc) }(),
				)
			} else if (pairp(args) &&
				(alTail(args) == nil) &&
				((c0 == 110) || (c0 == 102) || (c0 == 105) || (c0 == 95))) {
				isAl := alAnd((c0 == 95), func() any { return xaBiAliasP(hn) })
				name := func() any { if alTruthy(isAl) { return xaBiName(hn) }; return hn }()
				isnot := alEqual(name, "not")
				tgt := func() any { if symbolp(alHead(args)) { return xaTypScalarPredFact(name, truth) }; return nil }()
				if (!(alTruthy(isnot) || alTruthy(tgt))) {
					return xaTypF64TestVars(rem, env, funs, mset, acc)
				} else if ((!alTruthy(isAl)) && (alTruthy(xaSbHasP(hn, env)) || alTruthy(xaSbHasP(hn, funs)))) {
					return xaTypF64TestVars(rem, env, funs, mset, acc)
				} else if alTruthy(isnot) {
					return xaTypF64TestVars(alCons(alCons(alHead(args), (truth == nil)), rem), env, funs, mset, acc)
				} else {
					vn := alStr(alHead(args))
					return xaTypF64TestVars(
						rem,
						env,
						funs,
						mset,
						func() any { if (alTruthy(xaSbHasP(vn, env)) && (xaSbHasP(vn, mset) == nil)) { return alCons(alCons(vn, tgt), acc) }; return acc }(),
					)
				}
			} else {
				return xaTypF64TestVars(rem, env, funs, mset, acc)
			}
		} else {
			return xaTypF64TestVars(rem, env, funs, mset, acc)
		}
	}
}

// Refined mono descriptor a local of current type `tp` takes once a scalar predicate proving `tgt` holds,
// or `'dead` when no value of `tp` can satisfy the predicate (making the branch unreachable). `fixnump` and
// `integerp` accept every exact-integer, `num` or gradual type, nullable or not, keeping `i64` (also from `opt:i64`).
// A compound `(or ...)` / `(opt ...)` descriptor is refined, never killed: `(or int str)` under `integerp`
// narrows to its integer member exactly as `(or f64 str)` under `f64p` narrows to `f64`. A newtype is read through
// its erased base (`xa-typ-pred-refine-nt`).
func xaTypPredRefineOne(tp any, tgt any) any {
	if (alTruthy(xaSymLitP(tgt)) || (pairp(tgt) && alEq(alHead(tgt), alSym("sym-not")))) {
		return xaSymMonoRefine(tp, tgt)
	} else if alTruthy(xaNtCodeP(tp)) {
		return xaTypPredRefineNt(tp, tgt)
	} else if (alTruthy(xaTypIsOptP(tp)) && alTruthy(xaNtCodeP(xaTypOptInner(tp)))) {
		return xaTypPredRefineNt(xaTypOptInner(tp), tgt)
	} else if alEqual(tgt, "f64") {
		if (alEqual(tp, 1) ||
			(stringp(tp) &&
				(!(alTruthy(xaStrIn(tp, "f64", "opt:f64", "float", "any", "__err__", "num", "opt:num")))))) {
			return alSym("dead")
		} else {
			return "f64"
		}
	} else if alEqual(tgt, "int") {
		if (alEqual(tp, 1) || alEqual(tp, "opt:i64")) {
			return 1
		} else if ((tp == nil) || alEqual(tp, 0)) {
			return "int"
		} else if (stringp(tp) == nil) {
			return "int"
		} else if alTruthy(xaStrIn(tp, "int", "num", "opt:int", "opt:num", "any", "__err__")) {
			return "int"
		} else {
			return alSym("dead")
		}
	} else {
		if (alEqual(tp, 1) || alEqual(tp, "opt:i64")) {
			return 1
		} else if ((tp == nil) || alEqual(tp, 0)) {
			return 1
		} else if (stringp(tp) == nil) {
			return 1
		} else if alTruthy(xaStrIn(tp, "int", "num", "opt:int", "opt:num", "any", "__err__")) {
			return 1
		} else {
			return alSym("dead")
		}
	}
}

// Refined mono descriptor of a newtype local (nominal code `c`, a nullable one without its `opt:`) once a scalar
// predicate proving `tgt` holds: the newtype is erased to its base, so `(fixnump uid)` holds for every `UserId`. It
// stays itself (never the bare scalar, which would drop its identity) when its representation class
// (`xa-nt-code-cls`: `f` for `f64`, `i` for `i64`, `o` for any other base) may pass the test, and the path is dead
// only when the class cannot.
func xaTypPredRefineNt(c any, tgt any) any {
	cls := xaNtCodeCls(c)
	if alEqual(cls, "o") {
		return c
	} else if alEqual(tgt, "f64") {
		if alEqual(cls, "f") {
			return c
		} else {
			return alSym("dead")
		}
	} else {
		if alEqual(cls, "i") {
			return c
		} else {
			return alSym("dead")
		}
	}
}

// Refines immutable locals through `(local . proved-type)` facts and returns nil when one of them makes the
// path unreachable.
func xaTypF64Refine(vars any, env any) any {
	if (vars == nil) {
		return alCons(true, env)
	} else {
		vn := alHead(alHead(vars))
		tgt := alTail(alHead(vars))
		nt := xaTypPredRefineFact(xaSbGetVal(vn, env), tgt)
		if alEq(nt, alSym("dead")) {
			return nil
		} else {
			return xaTypF64Refine(alTail(vars), xaAvlPut(vn, nt, env))
		}
	}
}

// Extracts `(vnm . struct-name)` from a `match`-generated boxed or raw struct predicate expression, or `nil`.
func xaStructMatchTestPair(test any) any {
	if (pairp(test) &&
		symbolp(alHead(test)) &&
		(alEqual(alStr(alHead(test)), "__xa_raw_f64_struct_p") ||
			alEqual(alStr(alHead(test)), "__xa_raw_i64_struct_p")) &&
		alEqual(xaListLen(alTail(test)), 3) &&
		symbolp(nth(1, test))) {
		qtag := nth(3, test)
		if (pairp(qtag) &&
			alEqual(alHead(qtag), alSym("quote")) &&
			pairp(alTail(qtag)) &&
			symbolp(nth(1, qtag))) {
			qs := alStr(nth(1, qtag))
			if ((alLen(qs) >= 10) && alEqual(alSub(qs, 0, 9), "__struct_")) {
				return alCons(alStr(nth(1, test)), alSub(qs, 9, alLen(qs)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (pairp(test) &&
		symbolp(alHead(test)) &&
		alEqual(alStr(alHead(test)), "and") &&
		alEqual(xaListLen(alTail(test)), 2)) {
		p1 := nth(1, test)
		p2 := nth(2, test)
		if (pairp(p1) &&
			symbolp(alHead(p1)) &&
			(alEqual(alStr(alHead(p1)), "__xa_plain_vec_p") || alEqual(alStr(alHead(p1)), "__xa_b_vecp")) &&
			alEqual(xaListLen(alTail(p1)), 1) &&
			symbolp(nth(1, p1)) &&
			pairp(p2) &&
			symbolp(alHead(p2)) &&
			alEqual(alStr(alHead(p2)), "and") &&
			alEqual(xaListLen(alTail(p2)), 2)) {
			p2b := nth(2, p2)
			if (pairp(p2b) &&
				symbolp(alHead(p2b)) &&
				alEqual(alStr(alHead(p2b)), "__xa_b_eq") &&
				alEqual(xaListLen(alTail(p2b)), 2)) {
				qtag := nth(2, p2b)
				if (pairp(qtag) &&
					alEqual(alHead(qtag), alSym("quote")) &&
					pairp(alTail(qtag)) &&
					symbolp(nth(1, qtag))) {
					qs := alStr(nth(1, qtag))
					if ((alLen(qs) >= 10) && alEqual(alSub(qs, 0, 9), "__struct_")) {
						return alCons(alStr(nth(1, p1)), alSub(qs, 9, alLen(qs)))
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tests whether a `match`-generated struct predicate is statically guaranteed true in mono env `env`.
func xaTypStructMatchAlwaysTrueP(test any, env any, state any) any {
	pr := xaStructMatchTestPair(test)
	if (pr == nil) {
		return nil
	} else {
		vnm := alHead(pr)
		sn := alTail(pr)
		hit := func() any { if alTruthy(xaSbHasP(vnm, nth(3, state))) { return nil }; return xaAvlGet(vnm, env) }()
		return ((!(hit == nil)) && alEqual(alTail(hit), alCat("struct:", sn)))
	}
}

// Applies float facts to the selected branch of a test, pruning unreachable `else` branches of `match` struct checks.
func xaTypF64TestEnv(test any, truth any, env any, state any) any {
	if ((truth == nil) && alTruthy(xaTypStructMatchAlwaysTrueP(test, env, state))) {
		return nil
	} else {
		return xaTypF64Refine(
			xaTypF64TestVars([]any{alCons(test, truth)}, env, nth(5, state), nth(3, state), nil),
			env,
		)
	}
}

// Looks up a variable's gradual type in the local type environment, defaulting to `0` (`any`).
func xaTypEnvGet(nm any, env any) any {
	hit := xaAvlGet(nm, env)
	if (hit == nil) {
		return 0
	} else {
		return alTail(hit)
	}
}

// Binds formal parameters to their declared gradual types in the local type environment (shadowing extras to `0`).
func xaTypEnvBindParams(params any, ptypes any, env any) any {
	if (params == nil) {
		return env
	} else if (ptypes == nil) {
		return xaTypEnvShadow(params, env)
	} else {
		return xaTypEnvBindParams(
			alTail(params),
			alTail(ptypes),
			xaAvlPut(alStr(alHead(params)), alHead(ptypes), env),
		)
	}
}

// Refines dynamic locals through held-`f64p` facts as `xa-gtyp-f64p-kind` classifies them, returning nil only when
// one makes the path unreachable; every other numeric fact is left to `xa-gtyp-narrow-pred-num`.
func xaGtypF64Refine(vars any, env any, subst any) any {
	if (vars == nil) {
		return alCons(true, env)
	} else {
		vn := alHead(alHead(vars))
		k := func() any { if alEqual(alTail(alHead(vars)), "f64") { return xaGtypF64pKind(xaSbGetVal(vn, alHead(env)), subst) }; return alSym("keep") }()
		if alEq(k, alSym("dead")) {
			return nil
		} else if alEq(k, alSym("f64")) {
			return xaGtypF64Refine(alTail(vars), xaGtypEnvPut(vn, "f64", env), subst)
		} else {
			return xaGtypF64Refine(alTail(vars), env, subst)
		}
	}
}

// Tests whether a `match`-generated boxed or raw struct predicate is statically guaranteed true because `v` already holds non-nullable `struct:<name>`.
func xaGtypStructMatchAlwaysTrueP(test any, env any, state any, subst any) any {
	pr := xaStructMatchTestPair(test)
	if (pr == nil) {
		return nil
	} else {
		vnm := alHead(pr)
		sn := alTail(pr)
		hit := func() any { if alTruthy(xaSbHasP(vnm, alVecRef(state, 4))) { return nil }; return xaAvlGet(vnm, alHead(env)) }()
		cur := func() any { if (hit == nil) { return nil }; return xaGtypDeref(alTail(hit), subst) }()
		return (alEqual(cur, alCat("struct:", sn)) ||
			(pairp(cur) && alEqual(alHead(cur), "g") && alEqual(nth(1, cur), sn)))
	}
}

// Applies float facts after resolving any substitutions already established by the test, and prunes
// unreachable `else` branches of `match`-generated struct checks when the scrutinee already has that struct type.
func xaGtypF64TestEnv(test any, truth any, env any, state any, subst any) any {
	if ((truth == nil) && alTruthy(xaGtypStructMatchAlwaysTrueP(test, env, state, subst))) {
		return nil
	} else {
		return xaGtypF64Refine(
			xaTypF64TestVars(
				[]any{alCons(test, truth)},
				alHead(env),
				alVecRef(state, 1),
				alVecRef(state, 4),
				nil,
			),
			env,
			subst,
		)
	}
}

// Shadows a list of newly bound variable names (bare or typed pairs) to `0` (`any`) in the gradual type environment.
func xaTypEnvShadow(syms any, env any) any {
	if (syms == nil) {
		return env
	} else {
		nm := xaChkBinderName(alHead(syms))
		return xaTypEnvShadow(
			alTail(syms),
			func() any { if (nm == nil) { return env }; return xaAvlPut(alStr(nm), 0, env) }(),
		)
	}
}

// Explicit-stack scan collecting `__xa_setq`-mutated variable names so the type inferencer widens them to `0` (`any`).
func xaTypScanMsetLoop(stk any, mset any) any {
	if (stk == nil) {
		return mset
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (pairp(expr) == nil) {
			return xaTypScanMsetLoop(rem, mset)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaTypScanMsetLoop(xaRevPrepend(expr, rem), mset)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaTypScanMsetLoop(rem, mset)
				} else if alEqual(hn, "__xa_setq") {
					nmset := func() any { if (pairp(args) && symbolp(alHead(args))) { return xaAvlPut(alStr(alHead(args)), true, mset) }; return mset }()
					return xaTypScanMsetLoop(
						func() any { if pairp(alTail(args)) { return alCons(nth(1, args), rem) }; return rem }(),
						nmset,
					)
				} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
					return xaTypScanMsetLoop(xaRevPrepend(alTail(args), xaPushMcRhss(alHead(args), rem)), mset)
				} else if alEqual(hn, "mv-let") {
					return xaTypScanMsetLoop(xaRevPrepend(alTail(args), rem), mset)
				} else if alEqual(hn, "lambda") {
					return xaTypScanMsetLoop(xaRevPrepend(nth(4, xaParseLambdaHdr(args)), rem), mset)
				} else if alEqual(hn, "case") {
					return xaTypScanMsetLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)), mset)
				} else if alEqual(hn, "cond") {
					return xaTypScanMsetLoop(xaLeafCondPush(args, rem), mset)
				} else {
					return xaTypScanMsetLoop(xaRevPrepend(args, rem), mset)
				}
			}
		}
	}
}

// Recognizes a `cond` catch-all that codegen also treats as unconditional: `t` unless a local `t` is in scope, or
// `else`/`otherwise` unless bound as a local or a module function (the `xa-air-l-kw-free-p` rule).
func xaTypCondCatchAllP(test any, lex any, funs any) any {
	if ((test == nil) || (symbolp(test) == nil)) {
		return nil
	} else if alEqual(test, true) {
		return (xaAvlGet("t", lex) == nil)
	} else {
		nm := alStr(test)
		return ((alEqual(nm, "else") || alEqual(nm, "otherwise")) &&
			(xaAvlGet(nm, lex) == nil) &&
			(xaSbHasP(nm, funs) == nil))
	}
}

// Tests whether a mono gradual type never holds `nil` at runtime (fixnum, `f64`, string, symbol, slice, pid, packed
// vector, `vec`, `pvec`, `map`, `pair`, function, future, tuple or struct/ADT); `any`, `bool`, `list` and `opt:*` may.
func xaTypNeverNilP(tp any) any {
	if alEqual(tp, 1) {
		return true
	} else if alTruthy(xaNormOrDescP(tp)) {
		return xaTypNeverNilAllP(alTail(tp))
	} else if (stringp(tp) == nil) {
		return nil
	} else if (alTruthy(xaTypIsStructP(tp)) ||
		alTruthy(xaTypIsTupP(tp)) ||
		alTruthy(xaTypIsVecnP(tp)) ||
		alTruthy(xaSymLitP(tp))) {
		return true
	} else {
		return xaStrIn(
			tp,
			"f64",
			"str",
			"sym",
			"slice",
			"strbuf",
			"ext-bytes",
			"mut-bytes",
			"pid",
			"vec",
			"pvec",
			"map",
			"pair",
			"fn",
			"future",
			"i64-vec",
			"f64-vec",
			"f32-vec",
			"i32-vec",
			"u8-vec",
		)
	}
}

// Tests whether every member of a closed-union descriptor never holds `nil` at runtime.
func xaTypNeverNilAllP(ms any) any {
	if (ms == nil) {
		return true
	} else if alTruthy(xaTypNeverNilP(alHead(ms))) {
		return xaTypNeverNilAllP(alTail(ms))
	} else {
		return nil
	}
}

// Recognizes a `cond` test naming an unmutated local whose mono type never holds `nil`, so the clause always runs;
// with `defer` (checking only) an `opt:*` local also qualifies under `?has_gen`, as `xa-gtyp-check-mod` then checks
// its flow-narrowed fallthrough precisely.
func xaTypCondLocalNeverNilP(test any, env any, state any, defer_ any) any {
	if ((test == nil) || (symbolp(test) == nil)) {
		return nil
	} else {
		nm := alStr(test)
		hit := xaAvlGet(nm, env)
		stypes := nth(2, state)
		return alAnd(
			(!(hit == nil)),
			func() any {
				return alAnd(
					(xaSbHasP(nm, nth(3, state)) == nil),
					func() any {
						return alOr(
							xaTypNeverNilP(alTail(hit)),
							func() any {
								return alAnd(
									defer_,
									func() any {
										return alAnd(
											xaTypIsOptP(alTail(hit)),
											func() any {
												return alAnd((!(stypes == nil)), func() any { return xaSbHasP(" ?has_gen", stypes) })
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
}

// Collects reachable `cond` arm tails when no path can fall through the last clause: a catch-all ends the scan, while
// a never-`nil` local test (`exh`) closes the fallthrough and later arms still join.
func xaTypCondExprs(cls any, env any, state any, acc any, exh any) any {
	if (cls == nil) {
		if alTruthy(exh) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			test := alHead(cl)
			branch := xaTypF64TestEnv(test, true, env, state)
			next := xaTypF64TestEnv(test, nil, env, state)
			nacc := func() any { if alTruthy(branch) { return alCons(alCons(xaTypLastExpr(alTail(cl)), alTail(branch)), acc) }; return acc }()
			if ((next == nil) || alTruthy(xaTypCondCatchAllP(test, env, nth(5, state)))) {
				return reverse(nacc)
			} else {
				return xaTypCondExprs(
					alTail(cls),
					alTail(next),
					state,
					nacc,
					alOr(exh, func() any { return xaTypCondLocalNeverNilP(test, env, state, nil) }),
				)
			}
		}
	}
}

// Extracts tail expressions of all `case` branches when an `else`/`t` default arm is present.
func xaTypCaseExprs(cls any, hasdef any, acc any) any {
	if (cls == nil) {
		if alTruthy(hasdef) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			isdef := alOr(hasdef, func() any { return xaCaseIsDefHeadP(alHead(cl)) })
			return xaTypCaseExprs(alTail(cls), isdef, alCons(xaTypLastExpr(alTail(cl)), acc))
		}
	}
}

// Looks up a struct's 1-based field type directly in the `stypes` table, defaulting to `0`.
func xaTypStField(sname any, idx any, stypes any) any {
	if (stypes == nil) {
		return 0
	} else {
		rec := xaSbGetVal(sname, stypes)
		if (rec == nil) {
			return 0
		} else if ((idx < 1) || (idx > alHead(rec))) {
			return 0
		} else {
			return nth((idx - 1), alTail(rec))
		}
	}
}

// Checks whether `(quote __struct_<name>)` names a declared struct matching `hn`'s layout (`vec` vs raw f64/i64),
// returning `(list st ftypes)` or `nil`.
func xaTypVecStructSpec(hn any, args any, stypes any) any {
	if (pairp(args) &&
		pairp(alHead(args)) &&
		symbolp(alHead(alHead(args))) &&
		alEqual(alStr(alHead(alHead(args))), "quote") &&
		pairp(alTail(alHead(args))) &&
		(alTail(alTail(alHead(args))) == nil) &&
		symbolp(nth(1, alHead(args)))) {
		qs := stringDowncase(alStr(nth(1, alHead(args))))
		if alEqual(qs, "__pvec") {
			if (alEqual(hn, "vec") && alEqual(xaListLen(args), 5)) {
				return []any{"pvec", []any{0, 0, 0, 0}}
			} else {
				return nil
			}
		} else if ((alLen(qs) >= 10) && alEqual(alSub(qs, 0, 9), "__struct_")) {
			st := alCat("struct:", alSub(qs, 9, alLen(qs)))
			rec := xaSbGetVal(st, stypes)
			if ((!(rec == nil)) && (alHead(rec) >= 0) && alEqual(xaListLen(alTail(args)), alHead(rec))) {
				ftypes := alTail(rec)
				isgen := xaTypStypesGenericP(st, stypes)
				israwf64 := alAnd((isgen == nil), func() any { return xaTypAllF64FieldsP(ftypes) })
				israwi64 := alAnd(
					(israwf64 == nil),
					func() any {
						return alAnd((isgen == nil), func() any { return xaTypAllI64FieldsP(ftypes) })
					},
				)
				repok := func() any {
					if alEqual(hn, "vec") {
						return ((israwf64 == nil) && (israwi64 == nil))
					} else if alEqual(hn, "__xa_raw_f64_struct") {
						return israwf64
					} else {
						return israwi64
					}
				}()
				if alTruthy(repok) {
					return []any{st, ftypes}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Checks whether `(vec <tagk> ...)` names a declared ADT variant with matching arity, returning `(list dstr ftypes)` or `nil`.
func xaTypVecAdtSpec(hn any, args any, stypes any) any {
	if (alEqual(hn, "vec") && pairp(args) && numberp(alHead(args))) {
		tagk := alHead(args)
		dstr := xaSbGetVal(alCat("datatag:", alStr(tagk)), stypes)
		if (dstr == nil) {
			return nil
		} else {
			tname := alSub(dstr, 7, alLen(dstr))
			dhit := xaSbGetVal(alCat("data:", tname), stypes)
			if (dhit == nil) {
				return nil
			} else {
				base := alHead(dhit)
				vmeta := nth(1, dhit)
				idx := (tagk - base)
				if ((idx >= 0) && (idx < xaListLen(vmeta))) {
					ftypes := nth(3, nth(idx, vmeta))
					if alEqual(xaListLen(alTail(args)), xaListLen(ftypes)) {
						return []any{dstr, ftypes}
					} else {
						return nil
					}
				} else {
					return nil
				}
			}
		}
	} else {
		return nil
	}
}

// Gives the generated nullary constructor's singleton literal its declared ADT type without retyping user literals.
func xaTypNullaryAdtLiteral(args any, fn any, stypes any) any {
	if (pairp(args) && (alTail(args) == nil) && numberp(alHead(args)) && (!f64p(alHead(args)))) {
		tag := alHead(args)
		spec := xaTypVecAdtSpec("vec", args, stypes)
		if (spec == nil) {
			return nil
		} else {
			ty := alHead(spec)
			rec := xaSbGetVal(alCat("data:", alSub(ty, 7, alLen(ty))), stypes)
			variant := nth((tag - alHead(rec)), nth(1, rec))
			if alEqual(fn, alStr(alHead(variant))) {
				return ty
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Advances explicit-stack field-type validation for a candidate struct/ADT `(vec tag ...)` constructor call.
func xaTypVecChkStep(st any, fb any, es any, fts any, env any, kstk any, state any) any {
	if (es == nil) {
		return xaTypCont(st, kstk, state)
	} else {
		ft := alHead(fts)
		if ((ft == nil) || alEqual(ft, 0) || alEqual(ft, "bool")) {
			return xaTypVecChkStep(st, fb, alTail(es), alTail(fts), env, kstk, state)
		} else {
			return xaTypEval(
				alHead(es),
				env,
				alCons([]any{12, st, fb, alTail(es), alTail(fts), env, ft}, kstk),
				state,
			)
		}
	}
}

// Types `(vec tag ...)` and raw struct constructors as `"struct:<name>"` or `"pvec"` only when arity, layout,
// and every element statically fit the declared fields; otherwise falls back to `"vec"` (or `0` for raw ops).
func xaTypEvalVec(hn any, args any, env any, kstk any, state any) any {
	stypes := nth(2, state)
	fb := func() any { if alEqual(hn, "vec") { return "vec" }; return 0 }()
	sp0 := xaTypVecStructSpec(hn, args, stypes)
	sp := func() any { if (!(sp0 == nil)) { return sp0 }; return xaTypVecAdtSpec(hn, args, stypes) }()
	if (sp == nil) {
		return xaTypCont(fb, kstk, state)
	} else {
		return xaTypVecChkStep(nth(0, sp), fb, alTail(args), nth(1, sp), env, kstk, state)
	}
}

// Looks up a struct or ADT record in `stypes`, normalizing bare names with the `"struct:"` prefix.
func xaTypStypesRec(sname any, stypes any) any {
	if (stypes == nil) {
		return nil
	} else {
		hit := xaSbGetVal(sname, stypes)
		if (!(hit == nil)) {
			return hit
		} else if ((alLen(sname) >= 7) && alEqual(alSub(sname, 0, 7), "struct:")) {
			return nil
		} else {
			return xaSbGetVal(alCat("struct:", stringDowncase(sname)), stypes)
		}
	}
}

// Infers the result type of `vec-set`/`put` on a struct: preserves `"struct:<name>"` only if the updated
// slot's value matches; an ADT target always widens to `"vec"` (its variant, hence field types, is unknown).
func xaTypVecsetStruct(hn any, val any, args any, env any, rem any, state any) any {
	rec := xaTypStypesRec(val, nth(2, state))
	_seal := func() any { if (rec == nil) { return true }; return xaRefVecsetSeal(hn, xaRefTypeNm(val)) }()
	if (rec == nil) {
		return xaTypCont(val, rem, state)
	} else if (alHead(rec) < 0) {
		return xaTypCont("vec", rem, state)
	} else {
		nf := alHead(rec)
		ftypes := alTail(rec)
		isgen := xaTypStypesGenericP(val, nth(2, state))
		israwf64 := alAnd(
			(isgen == nil),
			func() any {
				return alAnd(
					(nf >= 1),
					func() any {
						return alAnd((nf <= 6), func() any { return xaTypAllF64FieldsP(ftypes) })
					},
				)
			},
		)
		israwi64 := func() any {
			if alTruthy(israwf64) {
				return nil
			} else {
				return alAnd(
					(isgen == nil),
					func() any {
						return alAnd(
							(nf >= 1),
							func() any {
								return alAnd((nf <= 6), func() any { return xaTypAllI64FieldsP(ftypes) })
							},
						)
					},
				)
			}
		}()
		if (alEqual(xaListLen(args), 3) &&
			numberp(nth(1, args)) &&
			(nth(1, args) >= 1) &&
			(nth(1, args) <= nf)) {
			exp := func() any {
				if alTruthy(israwf64) {
					return "f64"
				} else if alTruthy(israwi64) {
					return 1
				} else {
					return nth((nth(1, args) - 1), ftypes)
				}
			}()
			if ((exp == nil) || alEqual(exp, 0)) {
				return xaTypCont(val, rem, state)
			} else {
				return xaTypEval(nth(2, args), env, alCons([]any{13, val, exp}, rem), state)
			}
		} else {
			return xaTypCont("vec", rem, state)
		}
	}
}

// Detects whether a function body is a single `__xa_raw_i64_ref` accessor (which may return arbitrary i64,
// not guaranteed 61-bit fixnum).
func xaTypBodyIsRawI64RefP(body any) any {
	if (pairp(body) && (alTail(body) == nil)) {
		e := alHead(body)
		return (pairp(e) && symbolp(alHead(e)) && alEqual(alStr(alHead(e)), "__xa_raw_i64_ref"))
	} else {
		return nil
	}
}

// Detects whether a function body is a raw-i64 struct constructor or single-field `vec-set` updater.
func xaTypBodyIsRawI64CtorP(body any) any {
	if (pairp(body) && (alTail(body) == nil)) {
		e := alHead(body)
		if (pairp(e) && symbolp(alHead(e))) {
			hn := alStr(alHead(e))
			if alEqual(hn, "__xa_raw_i64_struct") {
				return true
			} else if alEqual(hn, "vec-set") {
				return (alEqual(xaListLen(alTail(e)), 3) &&
					symbolp(nth(1, e)) &&
					numberp(nth(2, e)) &&
					symbolp(nth(3, e)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verifies that `fname` was originally a pre-`-O2` generated raw-i64 field accessor (not a user wrapper expanded by `-O2`).
func xaTypStypesHasRi64RefP(fname any, body any, stypes any) any {
	if (xaTypBodyIsRawI64RefP(body) == nil) {
		return nil
	} else if ((!(stypes == nil)) && alTruthy(xaSbHasP(" ?ri64_tracked", stypes))) {
		return (!(xaSbGetVal(alCat(" ?ri64ref:", fname), stypes) == nil))
	} else {
		return true
	}
}

// Verifies that `fname` was originally a pre-`-O2` generated raw-i64 constructor/updater (not a user wrapper expanded by `-O2`).
func xaTypStypesHasRi64CtorP(fname any, body any, stypes any) any {
	if (xaTypBodyIsRawI64CtorP(body) == nil) {
		return nil
	} else if ((!(stypes == nil)) && alTruthy(xaSbHasP(" ?ri64_tracked", stypes))) {
		return (!(xaSbGetVal(alCat(" ?ri64ctor:", fname), stypes) == nil))
	} else {
		return true
	}
}

// Checks whether a function name is a genuine raw-i64 struct field accessor via `xa-typ-stypes-has-ri64-ref-p`.
func xaTypFnIsRawI64P(hn any, funs any, stypes any) any {
	frec := xaSbGetVal(hn, funs)
	if (frec == nil) {
		return nil
	} else {
		return xaTypStypesHasRi64RefP(hn, nth(3, frec), stypes)
	}
}

// Returns a struct field's gradual type. Under sound/inference modes (`(nth 4 state)` non-nil), only
// unforgeable raw-f64 structs guarantee their field type (`"f64"`); boxed and raw-i64 structs widen to `0`.
func xaTypStFieldFor(sname any, idx any, state any) any {
	ft := xaTypStField(sname, idx, nth(2, state))
	if (nth(4, state) == nil) {
		return ft
	} else {
		rec := xaTypStypesRec(sname, nth(2, state))
		if ((!(rec == nil)) &&
			(xaTypStypesGenericP(sname, nth(2, state)) == nil) &&
			(alHead(rec) >= 1) &&
			(alHead(rec) <= 6) &&
			alTruthy(xaTypAllF64FieldsP(alTail(rec))) &&
			alEqual(ft, "f64")) {
			return "f64"
		} else {
			return 0
		}
	}
}

// Looks up a callee's gradual return type (widening raw-i64 accessors in infer/sound mode and treating
// direct self-calls as `"__err__"` bottom in return-inference mode).
func xaTypEvalFnRet(hn any, kstk any, state any) any {
	fhit := xaSbGetVal(hn, nth(1, state))
	rt := func() any { if (fhit == nil) { return 0 }; return alTail(fhit) }()
	if (!(alEqual(rt, 0))) {
		if ((!(nth(4, state) == nil)) &&
			alEqual(rt, 1) &&
			alTruthy(xaTypFnIsRawI64P(hn, nth(5, state), nth(2, state)))) {
			return xaTypCont(0, kstk, state)
		} else {
			return xaTypCont(rt, kstk, state)
		}
	} else if (alEq(nth(4, state), true) && alEqual(hn, alHead(state))) {
		return xaTypCont("__err__", kstk, state)
	} else {
		return xaTypCont(0, kstk, state)
	}
}

// Type-inference call dispatcher handling internal parallel ops, shadowing locals, struct/ADT constructors,
// `vec-ref`/`at`/`put`, and builtins.
func xaTypEvalCall(hn0 any, args any, env any, kstk any, state any) any {
	if (alEqual(hn0, "__xa_par_vec") || alEqual(hn0, "__xa_par_run")) {
		return xaTypCont("vec", kstk, state)
	} else if alEqual(hn0, "__xa_par_ref") {
		return xaTypCont(0, kstk, state)
	} else if alEqual(hn0, "__xa_future") {
		return xaTypCont("future", kstk, state)
	} else if alTruthy(xaNtCastHeadP(hn0)) {
		return xaTypCont(xaNtCastCode(args, nth(2, state), alHead(state)), kstk, state)
	} else if (!(xaSbHasP(hn0, env) == nil)) {
		return xaTypCont(0, kstk, state)
	} else if alTruthy(xaSbHasP(hn0, nth(5, state))) {
		fhit := xaSbGetVal(hn0, nth(1, state))
		rt := func() any { if (fhit == nil) { return 0 }; return alTail(fhit) }()
		if (alEqual(rt, 0) &&
			(nth(4, state) == nil) &&
			alTruthy(xaPubStdNameP(hn0)) &&
			(xaSbGetVal(alCat(" ?user_std:", hn0), nth(2, state)) == nil)) {
			bt := xaTypBuiltinRet(hn0, xaListLen(args))
			if (!(alEqual(bt, 0))) {
				return xaTypCont(bt, kstk, state)
			} else {
				return xaTypEvalFnRet(hn0, kstk, state)
			}
		} else {
			return xaTypEvalFnRet(hn0, kstk, state)
		}
	} else {
		hn := xaBiName(hn0)
		argc := xaListLen(args)
		if (alEqual(hn, "error") || alEqual(hn, "__xa_contract_fail")) {
			return xaTypCont("__err__", kstk, state)
		} else if alEqual(hn, "not") {
			return xaTypCont("bool", kstk, state)
		} else if alEqual(hn, "cons") {
			return xaTypCont(func() any { if alEqual(argc, 2) { return "pair" }; return 0 }(), kstk, state)
		} else if alEqual(hn, "list") {
			return xaTypCont(func() any { if (argc > 0) { return "list" }; return 0 }(), kstk, state)
		} else if (alEqual(hn, "vec") || alEqual(hn, "__xa_raw_f64_struct") || alEqual(hn, "__xa_raw_i64_struct")) {
			return xaTypEvalVec(hn, args, env, kstk, state)
		} else if alEqual(hn, "__xa_raw_f64_ref") {
			return xaTypCont("f64", kstk, state)
		} else if alEqual(hn, "__xa_raw_i64_ref") {
			return xaTypCont(0, kstk, state)
		} else if (alEqual(hn, "__xa_plain_vec_p") ||
			alEqual(hn, "__xa_raw_f64_struct_p") ||
			alEqual(hn, "__xa_raw_i64_struct_p")) {
			return xaTypCont("bool", kstk, state)
		} else if alEqual(hn, "vec-set") {
			if (argc >= 1) {
				return xaTypEval(alHead(args), env, alCons([]any{5, args, env}, kstk), state)
			} else {
				return xaTypCont("vec", kstk, state)
			}
		} else if alEqual(hn, "vec-ref") {
			if (alEqual(argc, 2) && numberp(nth(1, args)) && (nth(1, args) >= 1)) {
				return xaTypEval(alHead(args), env, alCons([]any{4, nth(1, args)}, kstk), state)
			} else {
				return xaTypCont(0, kstk, state)
			}
		} else if (alEqual(hn, "at") && alEqual(argc, 2)) {
			return xaTypEval(alHead(args), env, alCons([]any{6, nth(1, args)}, kstk), state)
		} else if (alEqual(hn, "put") && alEqual(argc, 3)) {
			return xaTypEval(alHead(args), env, alCons([]any{7, args, env}, kstk), state)
		} else if (alTruthy(xaStrIn(hn, "get", "map-get")) &&
			alEqual(argc, 2) &&
			alTruthy(xaRecKwLitP(nth(1, args)))) {
			return xaTypEval(alHead(args), env, alCons([]any{15, alStr(nth(1, nth(1, args)))}, kstk), state)
		} else if (alEqual(hn, "int") && alEqual(argc, 1)) {
			return xaTypEval(alHead(args), env, alCons([]any{8}, kstk), state)
		} else if (alEqual(hn, "mod") && alEqual(argc, 2)) {
			return xaTypEval(nth(1, args), env, alCons([]any{8}, kstk), state)
		} else if (alEqual(argc, 2) &&
			(alEqual(hn, "+") || alEqual(hn, "-") || alEqual(hn, "*") || alEqual(hn, "/"))) {
			return xaTypEval(alHead(args), env, alCons([]any{9, nth(1, args), env}, kstk), state)
		} else if alTruthy(xaVluBiP(hn, argc)) {
			return xaTypEval(
				alHead(args),
				env,
				alCons([]any{
					16,
					func() any { if (alEqual(hn, "vec-append") && alEqual(argc, 2)) { return nth(1, args) }; return nil }(),
					env,
				}, kstk),
				state,
			)
		} else {
			bt := xaTypBuiltinRet(hn, argc)
			if (!(alEqual(bt, 0))) {
				return xaTypCont(bt, kstk, state)
			} else {
				return xaTypEvalFnRet(hn0, kstk, state)
			}
		}
	}
}

// Lowercase numeric-tower name the `(quote <T>)` tag of a typed `let`/`let*` binder declares, or nil for every
// other tag. Only `int` and `num` are read here, and only when the module declares no struct or ADT shadowing
// that name: they are the two annotations the generic pass reads back wider than a literal initializer's own
// `i64` or `f64`, so Pass A must honour them or the two passes disagree about the binding's type.
func xaTypAnnNumName(tag any, state any) any {
	if (pairp(tag) &&
		symbolp(alHead(tag)) &&
		alEqual(alStr(alHead(tag)), "quote") &&
		pairp(alTail(tag)) &&
		(alTail(alTail(tag)) == nil) &&
		symbolp(nth(1, tag)) &&
		(!(nth(1, tag) == nil))) {
		s := stringDowncase(alStr(nth(1, tag)))
		if (!(xaTypStypesRec(s, nth(2, state)) == nil)) {
			return nil
		} else if alEqual(s, "int") {
			return "int"
		} else if (alEqual(s, "num") || alEqual(s, "number")) {
			return "num"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Widens a typed binder's initializer type to the `int` or `num` the binder declares, leaving every other
// inferred type exactly as it was: `(let (((x int) 5)) x)` infers `int`, not the literal's `i64`.
func xaTypAnnWiden(d any, val any) any {
	if alEqual(d, "int") {
		if (alEqual(val, 1) || alEqual(val, "i64b") || alEqual(val, "int")) {
			return "int"
		} else {
			return val
		}
	} else if alEqual(d, "num") {
		if (alEqual(val, 1) ||
			(stringp(val) && alTruthy(xaStrIn(val, "i64b", "int", "num", "f64", "float")))) {
			return "num"
		} else {
			return val
		}
	} else {
		return val
	}
}

// Type-inference step for `let`/`let*`, threading inferred initializer types into the body environment.
func xaTypEvalLet(isstar any, args any, env any, kstk any, state any) any {
	bnds := alHead(args)
	body := alTail(args)
	if (body == nil) {
		return xaTypCont(0, kstk, state)
	} else {
		lastb := xaTypLastExpr(body)
		if (bnds == nil) {
			return xaTypEval(lastb, env, kstk, state)
		} else {
			b0 := alHead(bnds)
			v0 := alStr(xaMacBndVar(b0))
			fr := func() any { if alTruthy(isstar) { return []any{2, v0, alTail(bnds), lastb, env} }; return []any{1, v0, alTail(bnds), lastb, env, env} }()
			return xaTypEval(nth(1, b0), env, alCons(fr, kstk), state)
		}
	}
}

// Legacy-pass view of a Wave-T18 pattern marker: a typed match chain (`__xa_mexh`) and a field default
// (`__xa_mdflt`) are typed as their wrapped code; every binder, probe and narrowing marker is unknown (0), since
// only the generic checker models narrowed pattern types.
func xaTypEvalMtyMarker(args any, env any, kstk any, state any) any {
	if alTruthy(xaMtyLegacyInnerP(args)) {
		return xaTypEval(nth(1, args), env, kstk, state)
	} else {
		return xaTypCont(0, kstk, state)
	}
}

// Legacy-pass view of an ADT `match` field-read marker (see `xa-gtyp-mfld-spec`): the accessor call `(acc v)`
// whose type the binder takes when `v` is statically the variant's monomorphic ADT (ignoring lexical shadowing of
// `acc`, since runtime projection lowers directly to `__xa_b_vec-ref`), else nil.
func xaTypMfldCall(args any, env any) any {
	spec := xaGtypMfldSpec(args)
	rhs := func() any { if (spec == nil) { return nil }; return nth(1, args) }()
	vs := func() any { if (pairp(rhs) && pairp(alTail(rhs)) && symbolp(nth(1, rhs)) && (!(nth(1, rhs) == nil))) { return nth(1, rhs) }; return nil }()
	vh := func() any { if (vs == nil) { return nil }; return xaAvlGet(alStr(vs), env) }()
	if ((!(vh == nil)) && alEqual(alTail(vh), alCat("struct:", nth(1, spec)))) {
		return []any{alHead(spec), vs}
	} else {
		return nil
	}
}

// Legacy type of a generic ADT `match` field binder from the marker's instantiated raw-type hint (see
// `xa-mac-mfld-hint`), when the matched value is statically that ADT and the accessor is unshadowed; else nil.
func xaTypMfldHint(args any, env any, state any) any {
	spec := xaGtypMfldSpec(args)
	call := func() any { if (pairp(spec) && pairp(alTail(alTail(spec)))) { return xaTypMfldCall(args, env) }; return nil }()
	ty := func() any { if (call == nil) { return 0 }; return xaNormTypeIn(nth(2, spec), nth(2, state), true, nil, true) }()
	if alEqual(ty, 0) {
		return nil
	} else {
		return ty
	}
}

// Core explicit-stack gradual type inferencer computing the static type of an expression under `env` and `state`.
func xaTypEval(expr any, env any, kstk any, state any) any {
	if (expr == nil) {
		return xaTypCont("nil", kstk, state)
	} else if f64p(expr) {
		return xaTypCont("f64", kstk, state)
	} else if numberp(expr) {
		return xaTypCont(xaTypIntLitType(expr), kstk, state)
	} else if stringp(expr) {
		return xaTypCont("str", kstk, state)
	} else if symbolp(expr) {
		nm := alStr(expr)
		hit := xaAvlGet(nm, env)
		if ((hit == nil) == nil) {
			return xaTypCont(alTail(hit), kstk, state)
		} else if alEqual(nm, "t") {
			return xaTypCont("bool", kstk, state)
		} else {
			return xaTypCont(0, kstk, state)
		}
	} else if (pairp(expr) == nil) {
		return xaTypCont(0, kstk, state)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaTypCont(0, kstk, state)
		} else {
			hn := alStr(hd)
			if alEqual(hn, "quote") {
				return xaTypCont(xaTypQuoteType(alHead(args)), kstk, state)
			} else if alEqual(hn, "__xa_vec_lit") {
				return xaTypCont(
					alOr(xaTypNullaryAdtLiteral(args, nth(0, state), nth(2, state)), func() any { return "vec" }),
					kstk,
					state,
				)
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
				if (args == nil) {
					return xaTypCont(0, kstk, state)
				} else {
					return xaTypEval(xaTypLastExpr(args), env, kstk, state)
				}
			} else if alEqual(hn, "__xa_uniq") {
				if alTruthy(xaMtyMarkerSpec(args)) {
					return xaTypEvalMtyMarker(args, env, kstk, state)
				} else if alTruthy(xaTrdynMspec(args)) {
					return xaTypCont(0, kstk, state)
				} else if alTruthy(xaTypMfldHint(args, env, state)) {
					return xaTypCont(xaTypMfldHint(args, env, state), kstk, state)
				} else if alTruthy(xaTypMfldCall(args, env)) {
					return xaTypEvalFnRet(alStr(alHead(xaTypMfldCall(args, env))), kstk, state)
				} else if (pairp(alTail(args)) && pairp(alTail(alTail(args))) && alTruthy(xaCcCopyTagP(nth(2, args)))) {
					return xaTypEval(nth(1, nth(2, args)), env, kstk, state)
				} else if pairp(alTail(args)) {
					d := func() any { if pairp(alTail(alTail(args))) { return xaTypAnnNumName(nth(2, args), state) }; return nil }()
					return xaTypEval(
						nth(1, args),
						env,
						func() any { if (d == nil) { return kstk }; return alCons([]any{14, d}, kstk) }(),
						state,
					)
				} else {
					return xaTypCont(0, kstk, state)
				}
			} else if alEqual(hn, "let") {
				return xaTypEvalLet(nil, args, env, kstk, state)
			} else if alEqual(hn, "let*") {
				return xaTypEvalLet(true, args, env, kstk, state)
			} else if alEqual(hn, "mv-let") {
				body := alTail(alTail(args))
				if (body == nil) {
					return xaTypCont(0, kstk, state)
				} else {
					return xaTypEval(xaTypLastExpr(body), xaTypEnvShadow(alHead(args), env), kstk, state)
				}
			} else if alEqual(hn, "lambda") {
				return xaTypCont("fn", kstk, state)
			} else if alEqual(hn, "__xa_setq") {
				if pairp(alTail(args)) {
					return xaTypEval(nth(1, args), env, kstk, state)
				} else {
					return xaTypCont(0, kstk, state)
				}
			} else if alEqual(hn, "if") {
				if alEqual(xaListLen(args), 3) {
					yes := xaTypF64TestEnv(alHead(args), true, env, state)
					no := xaTypF64TestEnv(alHead(args), nil, env, state)
					if (yes == nil) {
						if alTruthy(no) {
							return xaTypEval(nth(2, args), alTail(no), kstk, state)
						} else {
							return xaTypCont("__err__", kstk, state)
						}
					} else if (no == nil) {
						return xaTypEval(nth(1, args), alTail(yes), kstk, state)
					} else {
						return xaTypEval(
							nth(1, args),
							alTail(yes),
							alCons([]any{0, nil, []any{nth(2, args)}, alTail(no)}, kstk),
							state,
						)
					}
				} else {
					return xaTypCont(0, kstk, state)
				}
			} else if alEqual(hn, "cond") {
				es := xaTypCondExprs(args, env, state, nil, nil)
				if (es == nil) {
					return xaTypCont(0, kstk, state)
				} else {
					return xaTypEval(
						alHead(alHead(es)),
						alTail(alHead(es)),
						alCons([]any{11, nil, alTail(es)}, kstk),
						state,
					)
				}
			} else if alEqual(hn, "case") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaTypCont(0, kstk, state)
				} else {
					es := xaTypCaseExprs(alTail(args), nil, nil)
					if (es == nil) {
						return xaTypCont(0, kstk, state)
					} else {
						return xaTypEval(alHead(es), env, alCons([]any{0, nil, alTail(es), env}, kstk), state)
					}
				}
			} else if alEqual(hn, "and") {
				if (args == nil) {
					return xaTypCont("bool", kstk, state)
				} else {
					return xaTypEval(xaTypLastExpr(args), env, alCons([]any{3}, kstk), state)
				}
			} else if alEqual(hn, "or") {
				if (args == nil) {
					return xaTypCont(0, kstk, state)
				} else {
					return xaTypEval(alHead(args), env, alCons([]any{0, nil, alTail(args), env}, kstk), state)
				}
			} else if (alEqual(hn, "__xa_while") || alEqual(hn, "catch-return") || alEqual(hn, "return-val")) {
				return xaTypCont(0, kstk, state)
			} else if alEqual(hn, "values") {
				if (args == nil) {
					return xaTypCont("nil", kstk, state)
				} else {
					return xaTypCont(0, kstk, state)
				}
			} else {
				return xaTypEvalCall(hn, args, env, kstk, state)
			}
		}
	}
}

// Continuation machine for `xa-typ-eval` handling branch joins, `let`/`let*` bindings, struct
// indexing/updates, `int`, and `+`/`-`/`*`/`/` f64 propagation.
func xaTypCont(val any, kstk any, state any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			nacc := xaTypJoin2(nth(1, fr), val)
			todo := nth(2, fr)
			if alEqual(nacc, 0) {
				return xaTypCont(0, rem, state)
			} else if (todo == nil) {
				return xaTypCont(func() any { if (nacc == nil) { return 0 }; return nacc }(), rem, state)
			} else {
				return xaTypEval(
					alHead(todo),
					nth(3, fr),
					alCons([]any{0, nacc, alTail(todo), nth(3, fr)}, rem),
					state,
				)
			}
		} else if alEqual(kind, 11) {
			joined := xaTypJoin2(nth(1, fr), val)
			todo := nth(2, fr)
			if (alEqual(joined, 0) || (todo == nil)) {
				return xaTypCont(joined, rem, state)
			} else {
				return xaTypEval(
					alHead(alHead(todo)),
					alTail(alHead(todo)),
					alCons([]any{11, joined, alTail(todo)}, rem),
					state,
				)
			}
		} else if alEqual(kind, 1) {
			vn := nth(1, fr)
			btodo := nth(2, fr)
			lastb := nth(3, fr)
			oenv := nth(4, fr)
			cenv := nth(5, fr)
			btyp := func() any { if (alEqual(val, "__err__") || (!(xaSbHasP(vn, nth(3, state)) == nil))) { return 0 }; return val }()
			nenv := xaAvlPut(vn, btyp, cenv)
			if (btodo == nil) {
				return xaTypEval(lastb, nenv, rem, state)
			} else {
				bn := alHead(btodo)
				nvn := alStr(xaMacBndVar(bn))
				return xaTypEval(nth(1, bn), oenv, alCons([]any{1, nvn, alTail(btodo), lastb, oenv, nenv}, rem), state)
			}
		} else if alEqual(kind, 2) {
			vn := nth(1, fr)
			btodo := nth(2, fr)
			lastb := nth(3, fr)
			cenv := nth(4, fr)
			btyp := func() any { if (alEqual(val, "__err__") || (!(xaSbHasP(vn, nth(3, state)) == nil))) { return 0 }; return val }()
			nenv := xaAvlPut(vn, btyp, cenv)
			if (btodo == nil) {
				return xaTypEval(lastb, nenv, rem, state)
			} else {
				bn := alHead(btodo)
				nvn := alStr(xaMacBndVar(bn))
				return xaTypEval(nth(1, bn), nenv, alCons([]any{2, nvn, alTail(btodo), lastb, nenv}, rem), state)
			}
		} else if alEqual(kind, 3) {
			return xaTypCont(func() any { if alEqual(val, "bool") { return "bool" }; return 0 }(), rem, state)
		} else if alEqual(kind, 4) {
			if alTruthy(xaTypIsStructP(val)) {
				return xaTypCont(xaTypStFieldFor(val, nth(1, fr), state), rem, state)
			} else {
				return xaTypCont(0, rem, state)
			}
		} else if alEqual(kind, 5) {
			if alTruthy(xaTypIsStructP(val)) {
				return xaTypVecsetStruct("vec-set", val, nth(1, fr), nth(2, fr), rem, state)
			} else {
				return xaTypCont("vec", rem, state)
			}
		} else if alEqual(kind, 6) {
			if (alEqual(val, "str") ||
				alEqual(val, "slice") ||
				alEqual(val, "i32-vec") ||
				alEqual(val, "u8-vec")) {
				return xaTypCont(1, rem, state)
			} else if (alEqual(val, "f64-vec") || alEqual(val, "f32-vec")) {
				return xaTypCont("f64", rem, state)
			} else {
				arg1 := nth(1, fr)
				if (alTruthy(xaTypIsStructP(val)) && numberp(arg1) && (arg1 >= 1)) {
					return xaTypCont(xaTypStFieldFor(val, arg1, state), rem, state)
				} else {
					return xaTypCont(0, rem, state)
				}
			}
		} else if alEqual(kind, 7) {
			if (alEqual(val, "map") ||
				alEqual(val, "vec") ||
				alEqual(val, "i64-vec") ||
				alEqual(val, "f64-vec") ||
				alEqual(val, "f32-vec") ||
				alEqual(val, "i32-vec") ||
				alEqual(val, "u8-vec")) {
				return xaTypCont(val, rem, state)
			} else if alTruthy(xaTypIsStructP(val)) {
				return xaTypVecsetStruct("put", val, nth(1, fr), nth(2, fr), rem, state)
			} else {
				return xaTypCont(0, rem, state)
			}
		} else if alEqual(kind, 8) {
			return xaTypCont(
				func() any {
					if alEqual(val, 1) {
						return 1
					} else if (alEqual(val, "int") || alEqual(val, "num")) {
						return "int"
					} else {
						return 0
					}
				}(),
				rem,
				state,
			)
		} else if alEqual(kind, 9) {
			if alTruthy(xaTypNumBaseMonoP(val)) {
				return xaTypEval(nth(1, fr), nth(2, fr), alCons([]any{10, val}, rem), state)
			} else {
				return xaTypCont(0, rem, state)
			}
		} else if alEqual(kind, 10) {
			return xaTypCont(xaTypNumResMono(nth(1, fr), val), rem, state)
		} else if alEqual(kind, 12) {
			if alEqual(val, nth(6, fr)) {
				return xaTypVecChkStep(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, state)
			} else {
				return xaTypCont(nth(2, fr), rem, state)
			}
		} else if alEqual(kind, 13) {
			if alEqual(val, "__err__") {
				return xaTypCont("__err__", rem, state)
			} else {
				return xaTypCont(
					func() any { if alEqual(val, nth(2, fr)) { return nth(1, fr) }; return "vec" }(),
					rem,
					state,
				)
			}
		} else if alEqual(kind, 14) {
			return xaTypCont(xaTypAnnWiden(nth(1, fr), val), rem, state)
		} else if alEqual(kind, 15) {
			return xaTypCont(xaRecMonoGet(val, nth(1, fr)), rem, state)
		} else if alEqual(kind, 16) {
			k := xaVluMonoVecKind(val)
			if stringp(k) {
				return xaTypCont(k, rem, state)
			} else if (!(nth(1, fr) == nil)) {
				return xaTypEval(nth(1, fr), nth(2, fr), alCons([]any{16, nil, nil}, rem), state)
			} else {
				return xaTypCont(0, rem, state)
			}
		} else {
			return xaTypCont(0, rem, state)
		}
	}
}

// Evaluates `xa-typ-eval` and maps unreachable `"__err__"` bottom results back to `0` (`any`).
func xaTypInferVal(expr any, env any, state any) any {
	r := xaTypEval(expr, env, nil, state)
	if alEqual(r, "__err__") {
		return 0
	} else {
		return r
	}
}

// Merges declared `i64` parameter types with inferred fixparam flags so codegen treats either as proven fixnum.
func xaTypMergeFpFlags(ptypes any, pflags any, acc any) any {
	if (ptypes == nil) {
		return reverse(acc)
	} else {
		pt := alHead(ptypes)
		pf := func() any { if (pflags == nil) { return 0 }; return alHead(pflags) }()
		nf := func() any { if (alEqual(pt, 1) || alEqual(pf, 1)) { return 1 }; return 0 }()
		return xaTypMergeFpFlags(
			alTail(ptypes),
			func() any { if (pflags == nil) { return nil }; return alTail(pflags) }(),
			alCons(nf, acc),
		)
	}
}

// Checks whether a fixparam flag list contains at least one proven fixnum (`1`) parameter.
func xaTypHasOneP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), 1) {
		return true
	} else {
		return xaTypHasOneP(alTail(xs))
	}
}

// Refines untyped (`0`) parameter slots in `ftypes` to `1` (`i64`) whenever inter-procedural fixparam
// inference proved them fixnum.
func xaTypEnrichPtypes(ptypes any, pflags any, acc any) any {
	if (ptypes == nil) {
		return reverse(acc)
	} else {
		pt := alHead(ptypes)
		pf := func() any { if (pflags == nil) { return 0 }; return alHead(pflags) }()
		nt := func() any { if (alEqual(pt, 0) && alEqual(pf, 1)) { return 1 }; return pt }()
		return xaTypEnrichPtypes(
			alTail(ptypes),
			func() any { if (pflags == nil) { return nil }; return alTail(pflags) }(),
			alCons(nt, acc),
		)
	}
}

// Converts a fixparam flag list (`1`/`0`) into a gradual parameter-type list for functions lacking explicit
// annotations.
func xaTypFlagsToPtypes(pflags any, acc any) any {
	if (pflags == nil) {
		return reverse(acc)
	} else {
		return xaTypFlagsToPtypes(
			alTail(pflags),
			alCons(func() any { if alEqual(alHead(pflags), 1) { return 1 }; return 0 }(), acc),
		)
	}
}

// Synchronizes `ftypes` and `xcmfixparams` bidirectionally across all functions so declared `i64` params
// and inferred fixparams reinforce each other.
func xaTypSyncFixLoop(names any, funs any, ftypes any, fixp any) any {
	if (names == nil) {
		return alCons(ftypes, fixp)
	} else {
		fn := alHead(names)
		fhit := xaSbGetVal(fn, ftypes)
		pflags := xaSbGetVal(fn, fixp)
		if (!(fhit == nil)) {
			ptypes := alHead(fhit)
			ret := alTail(fhit)
			mflags := xaTypMergeFpFlags(ptypes, pflags, nil)
			nfixp := func() any { if alTruthy(xaTypHasOneP(mflags)) { return xaSbPut(fn, mflags, fixp) }; return fixp }()
			eptypes := func() any { if (pflags == nil) { return ptypes }; return xaTypEnrichPtypes(ptypes, pflags, nil) }()
			nftypes := func() any { if (pflags == nil) { return ftypes }; return xaSbPut(fn, alCons(eptypes, ret), ftypes) }()
			return xaTypSyncFixLoop(alTail(names), funs, nftypes, nfixp)
		} else if (!(pflags == nil)) {
			if alTruthy(xaTypHasOneP(pflags)) {
				nptypes := xaTypFlagsToPtypes(pflags, nil)
				return xaTypSyncFixLoop(alTail(names), funs, xaSbPut(fn, alCons(nptypes, 0), ftypes), fixp)
			} else {
				return xaTypSyncFixLoop(alTail(names), funs, ftypes, fixp)
			}
		} else {
			return xaTypSyncFixLoop(alTail(names), funs, ftypes, fixp)
		}
	}
}

// Reuse mutability facts across the gradual passes, generic inference, and bottom-flag probes.
func xaTypBuildMsets(names any, funs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		body := nth(3, alGet(funs, fn))
		ms := func() any { if (body == nil) { return nil }; return xaTypScanMsetLoop(body, nil) }()
		return xaTypBuildMsets(
			alTail(names),
			funs,
			func() any { if (ms == nil) { return acc }; return alPut(acc, fn, ms) }(),
		)
	}
}

// Runs one inter-procedural gradual return-type inference pass over functions whose return type is still `0` (`any`).
func xaTypInferRound(names any, funs any, ftypes any, stypes any, msets any) any {
	if (names == nil) {
		return ftypes
	} else {
		fn := alHead(names)
		fhit := xaSbGetVal(fn, ftypes)
		ptypes := func() any { if (fhit == nil) { return nil }; return alHead(fhit) }()
		ret := func() any { if (fhit == nil) { return 0 }; return alTail(fhit) }()
		if (!(alEqual(ret, 0))) {
			return xaTypInferRound(alTail(names), funs, ftypes, stypes, msets)
		} else {
			frec := xaSbGetVal(fn, funs)
			params := nth(2, frec)
			body := nth(3, frec)
			if (body == nil) {
				return xaTypInferRound(alTail(names), funs, ftypes, stypes, msets)
			} else {
				mset := alGet(msets, fn)
				env0 := xaTypEnvBindParams(params, ptypes, nil)
				state := []any{fn, ftypes, stypes, mset, true, funs}
				inf := xaTypInferVal(xaTypLastExpr(body), env0, state)
				if (alEqual(inf, 0) || alEqual(inf, "nil")) {
					return xaTypInferRound(alTail(names), funs, ftypes, stypes, msets)
				} else {
					nptypes := func() any { if (ptypes == nil) { return xaTypMkZeros(xaListLen(params), nil) }; return ptypes }()
					return xaTypInferRound(alTail(names), funs, xaSbPut(fn, alCons(nptypes, inf), ftypes), stypes, msets)
				}
			}
		}
	}
}

// Expected argument-type table for `f32-vec`, `i32-vec`, and `u8-vec` builtins indexed by call arity and
// argument position.
func xaTypBuiltinVec3Arg(hn any, argc any, idx any) any {
	if ((alEqual(argc, 1) && alTruthy(xaStrIn(hn, "f32-vec-len", "f32-vec-sum"))) ||
		(alEqual(argc, 2) && alTruthy(xaStrIn(hn, "f32-vec-dot", "f32-vec-add")))) {
		return "f32-vec"
	} else if (alEqual(argc, 2) && alEqual(hn, "f32-vec-scale")) {
		if alEqual(idx, 0) {
			return "f32-vec"
		} else {
			return 0
		}
	} else if ((alEqual(argc, 2) && alEqual(hn, "f32-vec-ref")) ||
		(alEqual(argc, 3) && alEqual(hn, "f32-vec-set"))) {
		if alEqual(idx, 0) {
			return "f32-vec"
		} else if alEqual(idx, 1) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "f32-vec-make")) {
		if alEqual(idx, 0) {
			return 1
		} else {
			return 0
		}
	} else if ((alEqual(argc, 1) && alTruthy(xaStrIn(hn, "i32-vec-len", "i32-vec-sum"))) ||
		(alEqual(argc, 2) && alTruthy(xaStrIn(hn, "i32-vec-add", "i32-vec-dot")))) {
		return "i32-vec"
	} else if ((alEqual(argc, 2) && alEqual(hn, "i32-vec-ref")) ||
		(alEqual(argc, 3) && alEqual(hn, "i32-vec-set"))) {
		if alEqual(idx, 0) {
			return "i32-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "i32-vec-make")) {
		return 1
	} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "u8-vec-len", "u8-vec-sum"))) {
		return "u8-vec"
	} else if ((alEqual(argc, 2) &&
			alTruthy(xaStrIn(hn, "u8-vec-ref", "u8-vec-u16-at", "u8-vec-u32-at", "u8-vec-u56-at"))) ||
		(alEqual(argc, 3) &&
			alTruthy(xaStrIn(hn, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "u8-vec-find"))) ||
		(alEqual(argc, 4) && alEqual(hn, "u8-vec-fill"))) {
		if alEqual(idx, 0) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "u8-vec-make")) {
		return 1
	} else if (alEqual(argc, 3) && alEqual(hn, "u8-vec-copy-str")) {
		if alEqual(idx, 0) {
			return "u8-vec"
		} else if alEqual(idx, 1) {
			return 1
		} else {
			return "str"
		}
	} else if (alEqual(argc, 5) && alEqual(hn, "u8-vec-copy-str-2d")) {
		if alEqual(idx, 0) {
			return "u8-vec"
		} else if alEqual(idx, 4) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 5) && alTruthy(xaStrIn(hn, "u8-vec-copy", "u8-vec-eq-range"))) {
		if (alEqual(idx, 0) || alEqual(idx, 2)) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 6) && alEqual(hn, "u8-vec-lut256")) {
		if (alEqual(idx, 0) || alEqual(idx, 2) || alEqual(idx, 4)) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 6) && alEqual(hn, "u8-vec-swizzle4")) {
		if (alEqual(idx, 0) || alEqual(idx, 2)) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 7) && alEqual(hn, "u8-vec-deinterleave")) {
		if (alEqual(idx, 0) || alEqual(idx, 3)) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 7) && alEqual(hn, "u8-vec-interleave")) {
		if (alEqual(idx, 0) || alEqual(idx, 2)) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 8) && alEqual(hn, "u8-vec-blit-2d")) {
		if (alEqual(idx, 0) || alEqual(idx, 3)) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 8) && alEqual(hn, "u8-vec-byte-op")) {
		if alEqual(idx, 1) {
			return "u8-vec"
		} else if (alEqual(idx, 3) || alEqual(idx, 5)) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 8) && alEqual(hn, "u8-vec-macc-u8")) {
		if alEqual(idx, 1) {
			return 1
		} else if (alEqual(idx, 6) || alEqual(idx, 7)) {
			return "i64-vec"
		} else {
			return "u8-vec"
		}
	} else if (alEqual(argc, 8) && alEqual(hn, "u8-vec-resample-h")) {
		if alEqual(idx, 0) {
			return "i32-vec"
		} else if alEqual(idx, 2) {
			return "u8-vec"
		} else if (alEqual(idx, 1) || alEqual(idx, 3)) {
			return 1
		} else {
			return "i64-vec"
		}
	} else if (alEqual(argc, 8) && alEqual(hn, "u8-vec-resample-v16")) {
		if alEqual(idx, 0) {
			return "u8-vec"
		} else if alEqual(idx, 2) {
			return "i32-vec"
		} else if (alEqual(idx, 1) || alEqual(idx, 3)) {
			return 1
		} else {
			return "i64-vec"
		}
	} else if (alEqual(argc, 9) && alEqual(hn, "u8-vec-png-unfilter-row")) {
		if (alEqual(idx, 2) || alEqual(idx, 6)) {
			return "u8-vec"
		} else if alEqual(idx, 4) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 6) && alEqual(hn, "u8-vec-vp8-lpf")) {
		if alEqual(idx, 1) {
			return "u8-vec"
		} else {
			return 1
		}
	} else {
		return nil
	}
}

// Recognize the arity of each strbuf append for typing and ownership transfer.
func xaStrbufUpdateP(hn any, argc any) any {
	return alOr(
		alAnd(
			alEqual(argc, 2),
			func() any {
				return alOr(
					xaStrIn(hn, "strbuf-push-byte!", "strbuf-push-str!", "strbuf-push-i64!"),
					func() any {
						return alOr(xaWordPushP(hn), func() any { return xaWordPushfP(hn) })
					},
				)
			},
		),
		func() any {
			return alAnd(
				alEqual(argc, func() any { if alEqual(hn, "strbuf-push-backref!") { return 3 }; return 4 }()),
				func() any {
					return xaStrIn(hn, "strbuf-push-slice!", "strbuf-push-backref!")
				},
			)
		},
	)
}

// Filters builtin signatures by initial byte before checking arity and argument position.
func xaTypBuiltinArgType(hn any, argc any, idx any) any {
	if (alLen(hn) == 0) {
		return 0
	} else {
		__xar_case_k := alAt(hn, 0)
		switch __xar_case_k {
		case 101:
			if (alEqual(argc, 1) && alEqual(hn, "ext-bytes-from-str")) {
				return "str"
			} else if (alEqual(argc, 1) && alEqual(hn, "ext-bytes-len")) {
				return "ext-bytes"
			} else if (alEqual(argc, 2) &&
				alTruthy(xaStrIn(
					hn,
					"ext-bytes-u8-at",
					"ext-bytes-u16-at",
					"ext-bytes-u32-at",
					"ext-bytes-i64-at",
					"ext-bytes-u64-at",
				))) {
				if alEqual(idx, 0) {
					return "ext-bytes"
				} else {
					return 1
				}
			} else if (alEqual(argc, 2) && alEqual(hn, "ext-bytes-eq")) {
				return "ext-bytes"
			} else if (alEqual(argc, 3) && alTruthy(xaStrIn(hn, "ext-bytes-slice", "ext-bytes-to-str"))) {
				if alEqual(idx, 0) {
					return "ext-bytes"
				} else {
					return 1
				}
			} else if (alEqual(argc, 3) && alEqual(hn, "ext-bytes-eq-str-at")) {
				if alEqual(idx, 0) {
					return "ext-bytes"
				} else if alEqual(idx, 1) {
					return 1
				} else {
					return "str"
				}
			} else if (alEqual(argc, 4) && alEqual(hn, "ext-bytes-crc32c")) {
				if alEqual(idx, 1) {
					return "ext-bytes"
				} else {
					return 1
				}
			} else if (alEqual(argc, 4) && alEqual(hn, "ext-bytes-cmp-str-range")) {
				if alEqual(idx, 0) {
					return "ext-bytes"
				} else if alEqual(idx, 3) {
					return "str"
				} else {
					return 1
				}
			} else if (alEqual(argc, 4) && alTruthy(xaStrIn(hn, "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) {
				if alEqual(idx, 0) {
					return "ext-bytes"
				} else if alEqual(idx, 2) {
					return "f32-vec"
				} else {
					return 1
				}
			} else if (alEqual(argc, 9) && alEqual(hn, "ext-bytes-f32-dot-batch")) {
				if alEqual(idx, 0) {
					return "f32-vec"
				} else if alEqual(idx, 1) {
					return "ext-bytes"
				} else if alEqual(idx, 5) {
					return "i32-vec"
				} else if alEqual(idx, 8) {
					return "f64-vec"
				} else {
					return 1
				}
			} else if (alEqual(argc, 5) && alEqual(hn, "ext-bytes-f32-certify-slab")) {
				if alEqual(idx, 0) {
					return "ext-bytes"
				} else {
					return 1
				}
			} else if (alEqual(argc, 4) && alEqual(hn, "ext-bytes-f32-beam-search")) {
				if alEqual(idx, 0) {
					return "f32-vec"
				} else if alEqual(idx, 1) {
					return "ext-bytes"
				} else if alEqual(idx, 2) {
					return "i64-vec"
				} else {
					return "f64-vec"
				}
			} else {
				return 0
			}
		case 102:
			if (alEqual(argc, 1) && alEqual(hn, "ffi-ext-bytes-wrap")) {
				return 1
			} else if (alEqual(argc, 3) && alTruthy(xaStrIn(hn, "ffi-f64-dot-ptr", "ffi-f64-dot-norm-ptr"))) {
				return "int"
			} else if ((alEqual(hn, "fx-") && (alEqual(argc, 1) || alEqual(argc, 2))) ||
				(alEqual(argc, 2) &&
					alTruthy(xaStrIn(
						hn,
						"fx+",
						"fx*",
						"fx/",
						"fxmod",
						"fx<",
						"fx>",
						"fx<=",
						"fx>=",
						"fx=",
						"fxand",
						"fxor",
						"fxxor",
						"fxshl",
						"fxshr",
						"fxmulhi",
					)))) {
				return 1
			} else if ((alEqual(argc, 1) &&
					alTruthy(xaStrIn(
						hn,
						"f64sqrt",
						"f64-floor",
						"f64-ceil",
						"f64-trunc",
						"f64->int",
						"f64->str",
						"f64->bits",
					))) ||
				(alEqual(argc, 2) &&
					alTruthy(xaStrIn(hn, "f64+", "f64-", "f64*", "f64/", "f64<", "f64>", "f64=")))) {
				return "f64"
			} else if ((alEqual(argc, 1) && alTruthy(xaStrIn(hn, "f64-vec-len", "f64-vec-sum"))) ||
				(alEqual(argc, 2) && alTruthy(xaStrIn(hn, "f64-vec-dot", "f64-vec-add", "f64-vec-mul")))) {
				return "f64-vec"
			} else if (alEqual(argc, 2) && alEqual(hn, "f64-vec-scale")) {
				if alEqual(idx, 0) {
					return "f64-vec"
				} else {
					return "f64"
				}
			} else if (alEqual(argc, 3) && alEqual(hn, "f64-vec-set")) {
				if alEqual(idx, 0) {
					return "f64-vec"
				} else if alEqual(idx, 1) {
					return 1
				} else {
					return 0
				}
			} else if (alEqual(argc, 2) && alEqual(hn, "f64-vec-ref")) {
				if alEqual(idx, 0) {
					return "f64-vec"
				} else {
					return 1
				}
			} else if (alEqual(argc, 2) && alEqual(hn, "f64-vec-make")) {
				if alEqual(idx, 0) {
					return 1
				} else {
					return 0
				}
			} else if (alEqual(argc, 1) && alEqual(hn, "force")) {
				return "future"
			} else {
				ty := xaTypBuiltinVec3Arg(hn, argc, idx)
				if (ty == nil) {
					return 0
				} else {
					return ty
				}
			}
		case 105:
			if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "i64-popcnt", "i64-ctz", "i64-clz"))) {
				return "int"
			} else if (alEqual(argc, 2) && alEqual(hn, "i64-vec-make")) {
				return 1
			} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "i64-vec-len", "i64-vec-sum"))) {
				return "i64-vec"
			} else if (alEqual(argc, 2) && alEqual(hn, "i64-vec-ref")) {
				if alEqual(idx, 0) {
					return "i64-vec"
				} else {
					return 1
				}
			} else if (alEqual(argc, 3) && alEqual(hn, "i64-vec-set")) {
				if alEqual(idx, 0) {
					return "i64-vec"
				} else if alEqual(idx, 1) {
					return 1
				} else {
					return "int"
				}
			} else {
				ty := xaTypBuiltinVec3Arg(hn, argc, idx)
				if (ty == nil) {
					return 0
				} else {
					return ty
				}
			}
		case 117:
			ty := xaTypBuiltinVec3Arg(hn, argc, idx)
			if (ty == nil) {
				return xaWordArgType(hn, argc, idx)
			} else {
				return ty
			}
		case 98, 99, 104, 110, 115, 116:
			if (alEqual(argc, 1) && alEqual(hn, "strbuf-new")) {
				return 1
			} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "strbuf-to-str", "strbuf-len", "strbuf-clear!"))) {
				return "strbuf"
			} else if alTruthy(xaStrbufUpdateP(hn, argc)) {
				if alEqual(idx, 0) {
					return "strbuf"
				} else if alEqual(hn, "strbuf-push-i64!") {
					return 0
				} else if (alEqual(idx, 1) && alTruthy(xaStrIn(hn, "strbuf-push-str!", "strbuf-push-slice!"))) {
					return "str"
				} else if alTruthy(xaWordPushfP(hn)) {
					return "num"
				} else {
					if alTruthy(xaWordPushP(hn)) {
						return "int"
					} else {
						return 1
					}
				}
			} else if ((alEqual(argc, 4) && alEqual(hn, "bytes-find-byte-in")) ||
				(alEqual(argc, 3) && alTruthy(xaStrIn(hn, "bytes-find-json-special", "bytes-skip-json-ws"))) ||
				(alEqual(argc, 2) && alEqual(hn, "bytes-find-html-special"))) {
				if alEqual(idx, 0) {
					return "str"
				} else {
					return 1
				}
			} else if (alEqual(argc, 3) && alEqual(hn, "bytes-span-eq")) {
				if alEqual(idx, 1) {
					return 1
				} else {
					return "str"
				}
			} else if (alTruthy(xaStrIn(hn, "string-append", "cat")) ||
				(alEqual(argc, 2) && alEqual(hn, "hmac-sha256")) ||
				(alEqual(argc, 1) &&
					alTruthy(xaStrIn(hn, "string-length", "string-downcase", "string-to-symbol", "sha256", "try-parse-lisp")))) {
				return "str"
			} else if ((alEqual(argc, 2) && alTruthy(xaStrIn(hn, "string-ref", "char-code-at", "byte"))) ||
				(alEqual(argc, 3) && alTruthy(xaStrIn(hn, "substring", "sub")))) {
				if alEqual(idx, 0) {
					return "str"
				} else {
					return 1
				}
			} else if (alEqual(argc, 1) && alEqual(hn, "symbol-to-string")) {
				return "sym"
			} else if (alEqual(argc, 1) && alEqual(hn, "number-to-string")) {
				return "int"
			} else if (alEqual(argc, 2) && alEqual(idx, 0) && alEqual(hn, "send")) {
				return "pid"
			} else if (alEqual(argc, 2) && alEqual(idx, 0) && alEqual(hn, "has")) {
				return "map"
			} else {
				return xaWordArgType(hn, argc, idx)
			}
		case 100, 103, 109:
			if (alEqual(argc, 1) && alEqual(hn, "monitor")) {
				return "pid"
			} else if (alEqual(argc, 2) && alEqual(hn, "mod")) {
				return "int"
			} else if ((alEqual(argc, 1) && alTruthy(xaStrIn(hn, "map-len", "map-keys"))) ||
				(alEqual(argc, 2) &&
					(alEqual(hn, "map-merge") ||
						(alEqual(idx, 0) && alTruthy(xaStrIn(hn, "map-get", "get", "map-has", "map-del", "del"))))) ||
				(alEqual(argc, 3) &&
					alEqual(idx, 0) &&
					alTruthy(xaStrIn(hn, "map-put", "map-get-or", "get-or"))) ||
				(alEqual(argc, 3) && alEqual(idx, 2) && alEqual(hn, "map-fold"))) {
				return "map"
			} else {
				return xaTypMutBytesArgType(hn, argc, idx)
			}
		case 112:
			if ((alEqual(argc, 1) && alEqual(hn, "pvec-len")) ||
				(alEqual(argc, 2) && alEqual(idx, 0) && alTruthy(xaStrIn(hn, "pvec-ref", "pvec-push"))) ||
				(alEqual(argc, 3) && alEqual(idx, 0) && alTruthy(xaStrIn(hn, "pvec-set", "pvec-get-or")))) {
				return "pvec"
			} else if ((alEqual(argc, 2) && alEqual(idx, 1) && alEqual(hn, "pvec-ref")) ||
				(alEqual(argc, 3) && alEqual(idx, 1) && alTruthy(xaStrIn(hn, "pvec-set", "pvec-get-or")))) {
				return 1
			} else if (alEqual(argc, 2) && alEqual(idx, 1) && alEqual(hn, "pmap-vec")) {
				return "vec"
			} else {
				return 0
			}
		case 118:
			if (alEqual(argc, 3) && alEqual(hn, "vec-get-or")) {
				if alEqual(idx, 0) {
					return "vec"
				} else if alEqual(idx, 1) {
					return 1
				} else {
					return 0
				}
			} else {
				return xaWordArgType(hn, argc, idx)
			}
		case 97:
			if (alEqual(argc, 2) && alEqual(idx, 1) && alEqual(hn, "at")) {
				return 1
			} else {
				return xaWordArgType(hn, argc, idx)
			}
		default:
			return 0
		}
	}
}

// Pushes a sequence of body expressions onto the bidirectional typecheck stack, passing `exp` only to the
// final tail expression.
func xaTypChkPushSeq(exprs any, env any, exp any, stk any) any {
	if (exprs == nil) {
		return stk
	} else if (alTail(exprs) == nil) {
		return alCons([]any{alHead(exprs), env, exp}, stk)
	} else {
		return xaTypChkPushSeq(alTail(exprs), env, exp, alCons([]any{alHead(exprs), env, 0}, stk))
	}
}

// Checks `let` initializers in outer scope and extends the type environment with inferred types of unmutated bindings.
func xaTypChkLetBnds(bnds any, oenv any, cenv any, state any, stk any) any {
	if (bnds == nil) {
		return alCons(cenv, stk)
	} else {
		b := alHead(bnds)
		vn := alStr(xaMacBndVar(b))
		rhs := nth(1, b)
		tb := xaTypInferVal(rhs, oenv, state)
		tbind := func() any { if (xaSbHasP(vn, nth(3, state)) == nil) { return tb }; return 0 }()
		return xaTypChkLetBnds(
			alTail(bnds),
			oenv,
			xaAvlPut(vn, tbind, cenv),
			state,
			alCons([]any{rhs, oenv, 0}, stk),
		)
	}
}

// Checks `let*` initializers sequentially while threading each unmutated binding's inferred type into
// subsequent bindings.
func xaTypChkLetstarBnds(bnds any, cenv any, state any, stk any) any {
	if (bnds == nil) {
		return alCons(cenv, stk)
	} else {
		b := alHead(bnds)
		vn := alStr(xaMacBndVar(b))
		rhs := nth(1, b)
		tb := xaTypInferVal(rhs, cenv, state)
		tbind := func() any { if (xaSbHasP(vn, nth(3, state)) == nil) { return tb }; return 0 }()
		return xaTypChkLetstarBnds(
			alTail(bnds),
			xaAvlPut(vn, tbind, cenv),
			state,
			alCons([]any{rhs, cenv, 0}, stk),
		)
	}
}

// Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
// test's mono type minus `opt:` must be compatible with `exp`; a `nil`-typed test never takes the clause.
func xaTypChkTestOnly(test any, env any, exp any, state any) any {
	if alEqual(exp, 0) {
		return true
	} else {
		tr := func() any { if alTruthy(xaTypCondCatchAllP(test, env, nth(5, state))) { return "bool" }; return xaTypEval(test, env, nil, state) }()
		vt := func() any { if alTruthy(xaTypIsOptP(tr)) { return xaTypOptInner(tr) }; return tr }()
		if (alEqual(tr, "nil") || alEqual(tr, "__err__")) {
			return true
		} else if alTruthy(xaTypCompatP(vt, exp)) {
			return true
		} else {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": return expected ", alCat(xaTypName(exp), alCat(", got ", xaTypName(vt)))))))
		}
	}
}

// Checks each reachable `cond` test and body with facts from preceding tests and its own guard, stopping after a
// catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
func xaTypChkCondCls(cls any, env any, exp any, stk any, state any, exh any) any {
	if (cls == nil) {
		if (alTruthy(exh) || alEqual(exp, 0)) {
			return stk
		} else {
			return alCons([]any{nil, env, exp}, stk)
		}
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaTypChkCondCls(alTail(cls), env, exp, stk, state, exh)
		} else {
			test := alHead(cl)
			testStk := alCons([]any{test, env, 0}, stk)
			branch := xaTypF64TestEnv(test, true, env, state)
			next := xaTypF64TestEnv(test, nil, env, state)
			bodyStk := func() any {
				if alTruthy(branch) {
					if (alTail(cl) == nil) {
						_ok := xaTypChkTestOnly(test, env, exp, state)
						return testStk
					} else {
						return xaTypChkPushSeq(alTail(cl), alTail(branch), exp, testStk)
					}
				} else {
					return testStk
				}
			}()
			if ((next == nil) || alTruthy(xaTypCondCatchAllP(test, env, nth(5, state)))) {
				return bodyStk
			} else {
				return xaTypChkCondCls(
					alTail(cls),
					alTail(next),
					exp,
					bodyStk,
					state,
					alOr(exh, func() any { return xaTypCondLocalNeverNilP(test, env, state, true) }),
				)
			}
		}
	}
}

// Pushes all `case` clause body sequences checked against `exp` onto the typecheck stack,
// checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
func xaTypChkCaseCls(cls any, hasdef any, env any, exp any, stk any) any {
	if (cls == nil) {
		if (alTruthy(hasdef) || alEqual(exp, 0)) {
			return stk
		} else {
			return alCons([]any{nil, env, exp}, stk)
		}
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaTypChkCaseCls(alTail(cls), hasdef, env, exp, stk)
		} else {
			nd := alOr(
				hasdef,
				func() any {
					return alAnd(pairp(alTail(cl)), func() any { return xaCaseIsDefHeadP(alHead(cl)) })
				},
			)
			s1 := func() any { if (alTail(cl) == nil) { return func() any { if alEqual(exp, 0) { return stk }; return alCons([]any{nil, env, exp}, stk) }() }; return xaTypChkPushSeq(alTail(cl), env, exp, stk) }()
			return xaTypChkCaseCls(alTail(cls), nd, env, exp, s1)
		}
	}
}

// Pushes a list of expressions onto the typecheck stack with unconstrained (`0`) expected return type.
func xaTypChkPushAll0(exprs any, env any, stk any) any {
	if (exprs == nil) {
		return stk
	} else {
		return xaTypChkPushAll0(alTail(exprs), env, alCons([]any{alHead(exprs), env, 0}, stk))
	}
}

// Defers an `opt:*` mismatch against a nil-accepting target to `xa-gtyp-check-mod-lim` when `?has_gen` is set,
// because flow-sensitive nullable narrowing runs in `xa-gtyp-check-mod-lim` rather than the legacy mono pass.
func xaTypOptDeferP(ta any, exp any, stypes any) any {
	return alAnd(
		xaTypOptLikeP(ta),
		func() any {
			return alAnd(
				alOr(
					xaTypOptLikeP(exp),
					func() any {
						return (alEqual(exp, "nil") || alEqual(exp, "bool") || alEqual(exp, "list"))
					},
				),
				func() any {
					return alAnd((!(stypes == nil)), func() any { return xaSbHasP(" ?has_gen", stypes) })
				},
			)
		},
	)
}

// Recognizes both nullable runtime descriptor forms: the `"opt:<inner>"` string and the `(opt . inner)` pair.
func xaTypOptLikeP(tp any) any {
	return alOr(xaTypIsOptP(tp), func() any { return (pairp(tp) && alEq(alHead(tp), alSym("opt"))) })
}

// Verifies every call argument's inferred gradual type is compatible with the callee's declared parameter type.
func xaTypChkFnArgs(hn any, args any, ptypes any, env any, state any) any {
	if ((args == nil) || (ptypes == nil)) {
		return true
	} else {
		tk := alHead(ptypes)
		if alEqual(tk, 0) {
			return xaTypChkFnArgs(hn, alTail(args), alTail(ptypes), env, state)
		} else {
			ta := xaTypInferVal(alHead(args), env, state)
			if (alTruthy(xaTypCompatP(ta, tk)) || alTruthy(xaTypOptDeferP(ta, tk, nth(2, state)))) {
				return xaTypChkFnArgs(hn, alTail(args), alTail(ptypes), env, state)
			} else {
				panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to ", alCat(hn, alCat(" expected ", alCat(xaTypName(tk), alCat(", got ", xaTypName(ta)))))))))
			}
		}
	}
}

// Tests whether a non-generic gradual type is statically known to be non-numeric (unwrapping `opt:` for coarse legacy checking).
func xaTypNonNumP(ta0 any) any {
	ta := func() any { if alTruthy(xaTypIsOptP(ta0)) { return xaTypOptInner(ta0) }; return ta0 }()
	if alTruthy(xaNormOrDescP(ta)) {
		return xaTypNonNumAllP(alTail(ta))
	} else if (pairp(ta) && alEq(alHead(ta), alSym("opt"))) {
		return xaTypNonNumP(alTail(ta))
	} else {
		return ((!(alEqual(ta, 0))) &&
			(!(alEqual(ta, 1))) &&
			(!(alEqual(ta, "i64b"))) &&
			(!(alEqual(ta, "int"))) &&
			(!(alEqual(ta, "num"))) &&
			(!(alEqual(ta, "f64"))) &&
			(!(alEqual(ta, "__err__"))))
	}
}

// Tests whether EVERY member of a closed-union descriptor is non-numeric. The legacy mono pass stays
// permissive on a union that still has a numeric member, because flow-sensitive narrowing
// (`(if (numberp x) (+ x 1) 0)`) is proved by `xa-gtyp-check-mod-lim`, which rejects the un-narrowed call.
func xaTypNonNumAllP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (xaTypNonNumP(alHead(ms)) == nil) {
		return nil
	} else if (alTail(ms) == nil) {
		return true
	} else {
		return xaTypNonNumAllP(alTail(ms))
	}
}

// Tests whether a non-generic gradual type is statically known not to be a pair or list (unwrapping `opt:` for coarse legacy
// checking); `"nil"` is the empty list, so `(car nil)` / `(cdr nil)` stay legal and return `nil`.
func xaTypNonPairP(ta0 any) any {
	ta := func() any { if alTruthy(xaTypIsOptP(ta0)) { return xaTypOptInner(ta0) }; return ta0 }()
	if alTruthy(xaNormOrDescP(ta)) {
		return xaTypNonPairAllP(alTail(ta))
	} else if (pairp(ta) && alEq(alHead(ta), alSym("opt"))) {
		return xaTypNonPairP(alTail(ta))
	} else {
		return ((!(alEqual(ta, 0))) &&
			(!(alEqual(ta, "__err__"))) &&
			(!(alEqual(ta, "nil"))) &&
			(!(alEqual(ta, "pair"))) &&
			(!(alEqual(ta, "list"))))
	}
}

// Tests whether EVERY member of a closed-union descriptor is a non-pair type. The legacy mono pass stays
// permissive on a union that still has a pair/list member; `xa-gtyp-check-mod-lim` rejects the
// un-narrowed `car` / `cdr` call and accepts the `pairp`-narrowed one.
func xaTypNonPairAllP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (xaTypNonPairP(alHead(ms)) == nil) {
		return nil
	} else if (alTail(ms) == nil) {
		return true
	} else {
		return xaTypNonPairAllP(alTail(ms))
	}
}

// Strips one or more leading `"opt:"` prefixes from a mono-pass type string, mapping `"i64"` back to `1`.
func xaTypUnwrapOptStr(t0 any) any {
	if (stringp(t0) && (alLen(t0) >= 5) && alEqual(alSub(t0, 0, 4), "opt:")) {
		inner := alSub(t0, 4, alLen(t0))
		if alEqual(inner, "i64") {
			return 1
		} else {
			return xaTypUnwrapOptStr(inner)
		}
	} else {
		return t0
	}
}

// Unwraps `"opt:..."` on a non-mutated local variable in the else branch of an unshadowed `(null v)` / `(__xa_b_null v)` test.
func xaTypNullElseEnv(test any, env any, state any) any {
	if (pairp(test) &&
		symbolp(alHead(test)) &&
		pairp(alTail(test)) &&
		(alTail(alTail(test)) == nil) &&
		symbolp(nth(1, test))) {
		rhn := alStr(alHead(test))
		bn := xaBiName(rhn)
		unshad := alOr(
			xaBiAliasP(rhn),
			func() any {
				return ((xaSbHasP(rhn, env) == nil) && (xaSbHasP(rhn, nth(5, state)) == nil))
			},
		)
		if (alEqual(bn, "null") && alTruthy(unshad)) {
			vn := alStr(nth(1, test))
			mset := nth(4, state)
			cur := func() any { if alTruthy(xaSbHasP(vn, mset)) { return 0 }; return xaTypEnvGet(vn, env) }()
			if (stringp(cur) && (alLen(cur) >= 5) && alEqual(alSub(cur, 0, 4), "opt:")) {
				return xaAvlPut(vn, xaTypUnwrapOptStr(cur), env)
			} else {
				return env
			}
		} else {
			return env
		}
	} else {
		return env
	}
}

// Refines local variable types to `"pair"` inside truthy branches guarded by unshadowed `(pairp v)` (including `and` conjunctions).
func xaTypPairpEnvLoop(stk any, env any, state any) any {
	if (stk == nil) {
		return env
	} else {
		c := alHead(stk)
		rem := alTail(stk)
		if (pairp(c) && symbolp(alHead(c)) && alEqual(alStr(alHead(c)), "and")) {
			return xaTypPairpEnvLoop(xaRevPrepend(alTail(c), rem), env, state)
		} else if (pairp(c) &&
			symbolp(alHead(c)) &&
			alEqual(xaBiName(alStr(alHead(c))), "pairp") &&
			pairp(alTail(c)) &&
			(alTail(alTail(c)) == nil) &&
			symbolp(nth(1, c))) {
			rhn := alStr(alHead(c))
			unshad := alOr(
				xaBiAliasP(rhn),
				func() any {
					return ((xaSbHasP(rhn, env) == nil) && (xaSbHasP(rhn, nth(5, state)) == nil))
				},
			)
			vn := alStr(nth(1, c))
			mset := nth(4, state)
			cur := xaTypEnvGet(vn, env)
			return xaTypPairpEnvLoop(
				rem,
				func() any {
					if ((unshad == nil) ||
						alTruthy(xaSbHasP(vn, mset)) ||
						alEqual(cur, "pair") ||
						alEqual(cur, "list")) {
						return env
					} else {
						return xaAvlPut(vn, "pair", env)
					}
				}(),
				state,
			)
		} else {
			return xaTypPairpEnvLoop(rem, env, state)
		}
	}
}

// Verifies every builtin call argument's inferred gradual type matches `xa-typ-bi-argk` (allowing
// `"bool"` for `symbol-to-string` and rejecting known non-numeric / non-pair arguments).
func xaTypChkBiArgs(hn any, argc any, args any, idx any, env any, state any) any {
	if (alEqual(idx, 0) && alTruthy(xaVluBiP(hn, argc))) {
		return xaVluMonoChkBi(hn, argc, args, env, state)
	} else if (args == nil) {
		return true
	} else {
		tk := xaTypBiArgk(hn, argc, args, idx, env, state)
		if (!(alEqual(tk, 0))) {
			ta := xaTypInferVal(alHead(args), env, state)
			ok := func() any { if (alEqual(hn, "symbol-to-string") && alEqual(argc, 1)) { return alOr(xaTypCompatP(ta, "sym"), func() any { return xaTypCompatP(ta, "bool") }) }; return xaTypCompatP(ta, tk) }()
			if alTruthy(ok) {
				return xaTypChkBiArgs(hn, argc, alTail(args), (idx + 1), env, state)
			} else {
				panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to ", alCat(hn, alCat(" expected ", alCat(xaTypName(tk), alCat(", got ", xaTypName(ta)))))))))
			}
		} else if alTruthy(xaStrIn(hn, "+", "-", "*", "/", "<", "<=", ">", ">=")) {
			ta := xaTypInferVal(alHead(args), env, state)
			if alTruthy(xaTypNonNumP(ta)) {
				panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to ", alCat(hn, alCat(" expected numeric, got ", xaTypName(ta)))))))
			} else {
				return xaTypChkBiArgs(hn, argc, alTail(args), (idx + 1), env, state)
			}
		} else if ((alEqual(hn, "car") || alEqual(hn, "cdr")) && alEqual(argc, 1) && (!numberp(alHead(args)))) {
			ta := xaTypInferVal(alHead(args), env, state)
			if alTruthy(xaTypNonPairP(ta)) {
				panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to ", alCat(hn, alCat(" expected pair/list, got ", xaTypName(ta)))))))
			} else {
				return xaTypChkBiArgs(hn, argc, alTail(args), (idx + 1), env, state)
			}
		} else {
			return xaTypChkBiArgs(hn, argc, alTail(args), (idx + 1), env, state)
		}
	}
}

// Verifies an expression's inferred gradual type is compatible with its expected return type `exp`
// (skipping `"__err__"` and deferring `opt:*` narrowing mismatches to `xa-gtyp-check-mod-lim`).
func xaTypChkRet(expr any, env any, exp any, state any) any {
	if alEqual(exp, 0) {
		return true
	} else {
		tr := xaTypEval(expr, env, nil, state)
		if alEqual(tr, "__err__") {
			return true
		} else if alTruthy(xaTypCompatP(tr, exp)) {
			return true
		} else if alTruthy(xaTypOptDeferP(tr, exp, nth(2, state))) {
			return true
		} else {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": return expected ", alCat(xaTypName(exp), alCat(", got ", xaTypName(tr)))))))
		}
	}
}

// Bidirectional call-site checker validating return compatibility, callee/builtin argument types, and
// recursively checking arguments.
func xaTypChkCall(hn any, args any, expr any, env any, exp any, rem any, state any) any {
	_nt := xaNtChkMonoCall(hn, args, expr, env, exp, state)
	ok1 := func() any { if alEqual(exp, 0) { return true }; return xaTypChkRet(expr, env, exp, state) }()
	ok2 := func() any {
		if (xaSbHasP(hn, env) == nil) {
			fhit := xaSbGetVal(hn, nth(1, state))
			if (!(fhit == nil)) {
				ptypes := alHead(fhit)
				if (alEqual(xaListLen(args), xaListLen(ptypes)) &&
					(alAnd(
						xaRestAnyP(nth(2, state)),
						func() any {
							return xaSbGet(alCat(" ?rest:", hn), nth(2, state))
						},
					) == nil)) {
					return xaTypChkFnArgs(hn, args, ptypes, env, state)
				} else {
					return true
				}
			} else if (xaSbHasP(hn, nth(5, state)) == nil) {
				return xaTypChkBiArgs(xaBiName(hn), xaListLen(args), args, 0, env, state)
			} else {
				return true
			}
		} else {
			return true
		}
	}()
	if (alTruthy(ok1) && alTruthy(ok2)) {
		return xaTypChkLoop(xaTypChkPushAll0(args, env, rem), state)
	} else {
		return nil
	}
}

// Type-checks `__xa_setq` RHS compatibility against both the target variable's declared type and the
// enclosing expected type.
func xaTypChkSetq(args any, env any, exp any, rem any, state any) any {
	rhs := func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }()
	trhs := xaTypInferVal(rhs, env, state)
	tv := func() any { if (pairp(args) && symbolp(alHead(args))) { return xaTypEnvGet(alStr(alHead(args)), env) }; return 0 }()
	if ((!(alEqual(tv, 0))) && (!(alTruthy(xaTypCompatP(trhs, tv))))) {
		panic(alCat("Type error in ", alCat(alHead(state), alCat(": setq expected ", alCat(xaTypName(tv), alCat(", got ", xaTypName(trhs)))))))
	} else if ((!(alEqual(exp, 0))) && (!(alTruthy(xaTypCompatP(trhs, exp))))) {
		panic(alCat("Type error in ", alCat(alHead(state), alCat(": return expected ", alCat(xaTypName(exp), alCat(", got ", xaTypName(trhs)))))))
	} else {
		return xaTypChkLoop(
			func() any { if pairp(alTail(args)) { return alCons([]any{rhs, env, 0}, rem) }; return rem }(),
			state,
		)
	}
}

// Checks short-circuit operands with `f64p` and `(pairp v)` refinements from preceding tests.
func xaTypChkShortCircuit(args any, truth any, env any, stk any, state any) any {
	if (args == nil) {
		return stk
	} else {
		test := alHead(args)
		next := xaTypF64TestEnv(test, truth, env, state)
		s1 := alCons([]any{test, env, 0}, stk)
		if alTruthy(next) {
			nenv := func() any { if alTruthy(truth) { return xaTypPairpEnvLoop([]any{test}, alTail(next), state) }; return alTail(next) }()
			return xaTypChkShortCircuit(alTail(args), truth, nenv, s1, state)
		} else {
			return s1
		}
	}
}

// Explicit-stack bidirectional gradual typechecker enforcing declared parameter, builtin, `setq`, and return types.
func xaTypChkLoop(stk any, state any) any {
	if (stk == nil) {
		return true
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		expr := alHead(item)
		env := nth(1, item)
		exp := nth(2, item)
		if (pairp(expr) == nil) {
			if (alTruthy(xaNtChkSymVal(expr, env, nth(2, state))) &&
				(alEqual(exp, 0) || alTruthy(xaTypChkRet(expr, env, exp, state)))) {
				return xaTypChkLoop(rem, state)
			} else {
				return nil
			}
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaTypChkLoop(xaTypChkPushAll0(expr, env, rem), state)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					if (alEqual(exp, 0) || alTruthy(xaTypChkRet(expr, env, exp, state))) {
						return xaTypChkLoop(rem, state)
					} else {
						return nil
					}
				case alSym("progn"), alSym("with-arena"):
					return xaTypChkLoop(xaTypChkPushSeq(args, env, exp, rem), state)
				case alSym("let"):
					res := xaTypChkLetBnds(alHead(args), env, env, state, rem)
					return xaTypChkLoop(xaTypChkPushSeq(alTail(args), alHead(res), exp, alTail(res)), state)
				case alSym("let*"):
					res := xaTypChkLetstarBnds(alHead(args), env, state, rem)
					return xaTypChkLoop(xaTypChkPushSeq(alTail(args), alHead(res), exp, alTail(res)), state)
				case alSym("mv-let"):
					s1 := alCons([]any{nth(1, args), env, 0}, rem)
					nenv := xaTypEnvShadow(alHead(args), env)
					return xaTypChkLoop(xaTypChkPushSeq(alTail(alTail(args)), nenv, exp, s1), state)
				case alSym("lambda"):
					if alTruthy(xaTypChkRet(expr, env, exp, state)) {
						lh := xaParseLambdaHdr(args)
						nenv := xaTypEnvShadow(nth(1, lh), env)
						return xaTypChkLoop(xaTypChkPushAll0(nth(4, lh), nenv, rem), state)
					} else {
						return nil
					}
				case alSym("if"):
					yes := func() any { if pairp(args) { return xaTypF64TestEnv(alHead(args), true, env, state) }; return alCons(true, env) }()
					no := func() any { if pairp(args) { return xaTypF64TestEnv(alHead(args), nil, env, state) }; return alCons(true, env) }()
					tenv := func() any {
						if (alTruthy(yes) && pairp(args)) {
							return xaTypPairpEnvLoop([]any{alHead(args)}, alTail(yes), state)
						} else if alTruthy(yes) {
							return alTail(yes)
						} else {
							return env
						}
					}()
					eenv := func() any {
						if (alTruthy(no) && pairp(args)) {
							return xaTypNullElseEnv(alHead(args), alTail(no), state)
						} else if alTruthy(no) {
							return alTail(no)
						} else {
							return env
						}
					}()
					s1 := func() any {
						if alTruthy(no) {
							return alCons([]any{
								func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }(),
								eenv,
								exp,
							}, rem)
						} else {
							return rem
						}
					}()
					s2 := func() any { if (alTruthy(yes) && pairp(alTail(args))) { return alCons([]any{nth(1, args), tenv, exp}, s1) }; return s1 }()
					s3 := func() any { if pairp(args) { return alCons([]any{alHead(args), env, 0}, s2) }; return s2 }()
					return xaTypChkLoop(s3, state)
				case alSym("and"), alSym("or"):
					if alTruthy(xaTypChkRet(expr, env, exp, state)) {
						return xaTypChkLoop(xaTypChkShortCircuit(args, alEq(hd, alSym("and")), env, rem, state), state)
					} else {
						return nil
					}
				case alSym("cond"):
					return xaTypChkLoop(xaTypChkCondCls(args, env, exp, rem, state, nil), state)
				case alSym("case"):
					s1 := func() any { if pairp(args) { return alCons([]any{alHead(args), env, 0}, rem) }; return rem }()
					s2 := func() any {
						if pairp(alTail(args)) {
							return xaTypChkCaseCls(
								alTail(args),
								xaNtChkCaseMono(
									alHead(args),
									alTail(args),
									env,
									state,
									xaSymCaseExhMono(alHead(args), alTail(args), env, state),
								),
								env,
								exp,
								s1,
							)
						} else if alEqual(exp, 0) {
							return s1
						} else {
							return alCons([]any{nil, env, exp}, s1)
						}
					}()
					return xaTypChkLoop(s2, state)
				case alSym("error"):
					if ((xaSbHasP("error", env) == nil) && (xaSbHasP("error", nth(5, state)) == nil)) {
						return xaTypChkLoop(xaTypChkPushAll0(args, env, rem), state)
					} else {
						return xaTypChkCall("error", args, expr, env, exp, rem, state)
					}
				default:
					hn := alStr(hd)
					if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
						if alEqual(hn, "__xa_vec_lit") {
							if alTruthy(xaTypChkRet(expr, env, exp, state)) {
								return xaTypChkLoop(rem, state)
							} else {
								return nil
							}
						} else if alEqual(hn, "__xa_contract_fail") {
							return xaTypChkLoop(xaTypChkPushAll0(args, env, rem), state)
						} else if alEqual(hn, "__xa_uniq") {
							if alTruthy(xaMtyMarkerSpec(args)) {
								if alTruthy(xaMtyLegacyInnerP(args)) {
									return xaTypChkLoop(alCons([]any{nth(1, args), env, exp}, rem), state)
								} else {
									return xaTypChkLoop(rem, state)
								}
							} else if alTruthy(xaTrdynMspec(args)) {
								return xaTypChkLoop(rem, state)
							} else if (!(xaGtypMfldSpec(args) == nil)) {
								if alTruthy(xaTypChkRet(expr, env, exp, state)) {
									return xaTypChkLoop(rem, state)
								} else {
									return nil
								}
							} else if (pairp(alTail(args)) && pairp(alTail(alTail(args))) && alTruthy(xaCcCopyTagP(nth(2, args)))) {
								return xaTypChkLoop(alCons([]any{nth(1, nth(2, args)), env, exp}, rem), state)
							} else if pairp(alTail(args)) {
								return xaTypChkLoop(alCons([]any{nth(1, args), env, exp}, rem), state)
							} else {
								return xaTypChkLoop(rem, state)
							}
						} else if alEqual(hn, "__xa_setq") {
							return xaTypChkSetq(args, env, exp, rem, state)
						} else {
							return xaTypChkCall(hn, args, expr, env, exp, rem, state)
						}
					} else {
						return xaTypChkCall(hn, args, expr, env, exp, rem, state)
					}
				}
			}
		}
	}
}

// Normalizes a gradual base type to the generic unifier's representation (`nil` for any,
// `"i64"`/`"f64"`/canonical string, or `("?" inner)` for `"opt:..."`).
func xaGtypNormBase(t0 any) any {
	if ((t0 == nil) || alEqual(t0, 0)) {
		return nil
	} else if alEqual(t0, 1) {
		return "i64"
	} else if stringp(t0) {
		if alEqual(t0, "any") {
			return nil
		} else if (alEqual(t0, "i64") || alEqual(t0, "fixnum")) {
			return "i64"
		} else if alEqual(t0, "int") {
			return "int"
		} else if (alEqual(t0, "num") || alEqual(t0, "number")) {
			return "num"
		} else if alEqual(t0, "float") {
			return "f64"
		} else if alEqual(t0, "boolean") {
			return "bool"
		} else if alEqual(t0, "string") {
			return "str"
		} else if alEqual(t0, "symbol") {
			return "sym"
		} else if alEqual(t0, "vector") {
			return "vec"
		} else if alEqual(t0, "pvec") {
			return "pvec"
		} else if alEqual(t0, "function") {
			return "fn"
		} else if alTruthy(xaTypIsVecnP(t0)) {
			vk := xaTypVecnKind(t0)
			vl := xaTypVecnLen(t0)
			if ((!(vl == nil)) && (!alTruthy(xaVlinDescSuffixP(xaVecnDescSuffix(t0))))) {
				return xaGtypMkVn(
					vk,
					func() any { if alEqual(vk, "vec") { return nil }; return xaVecnPackedElem(vk) }(),
					vl,
				)
			} else {
				return vk
			}
		} else if alTruthy(xaTypIsTupP(t0)) {
			return "vec"
		} else if alTruthy(xaTypRecCodeP(t0)) {
			return xaGtrecFromCode(t0)
		} else if alTruthy(xaTypIsOptP(t0)) {
			in := xaTypOptInner(t0)
			return xaGtypMkOpt(
				func() any {
					if alEqual(in, 1) {
						return "i64"
					} else if alTruthy(xaTypRecCodeP(in)) {
						return xaGtrecFromCode(in)
					} else {
						return in
					}
				}(),
			)
		} else {
			return t0
		}
	} else if alTruthy(xaNormOrDescP(t0)) {
		return xaGtypMkOr(xaGtypNormList(alTail(t0), nil))
	} else if (pairp(t0) && alEq(alHead(t0), alSym("opt")) && alTruthy(xaNormOrDescP(alTail(t0)))) {
		return xaGtypMkOpt(xaGtypMkOr(xaGtypNormList(alTail(alTail(t0)), nil)))
	} else {
		return nil
	}
}

// Static type of an integer literal in the generic checker: a 61-bit fixnum is `i64`; a BigInt inside the
// signed 64-bit range is `"i64b"` (compatible with `i64`, `int`, and `num`, never with non-numeric types or
// nominal newtypes); anything wider is the exact `int`.
func xaGtypIntLitType(x any) any {
	if alTruthy(xaFixnumFits(x)) {
		return "i64"
	} else if ((x >= -9223372036854775808) && (x <= 9223372036854775807)) {
		return "i64b"
	} else {
		return "int"
	}
}

// Constructs a normalized nullable generic type `("?" t0)` (or `("?" t0 'inf)` when `inf` is non-nil for
// inferred branch-join nullability), collapsing `any`, `bool`, `list`, `(list T)`, heterogeneous lists, `nil`, and nested `(? ...)`.
func xaGtypMkOptK(t0 any, inf any) any {
	if (t0 == nil) {
		return nil
	} else if alTruthy(xaGtypEaP(t0)) {
		return []any{"ea"}
	} else if alTruthy(xaGtypJaP(t0)) {
		return xaGtypMkJa([]any{t0, "nil"})
	} else if alEqual(t0, "__err__") {
		return "nil"
	} else if (alEqual(t0, "bool") || alEqual(t0, "list") || alEqual(t0, "nil")) {
		return t0
	} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
		if (alTruthy(inf) && (!(xaNthSafe(2, t0) == nil))) {
			return t0
		} else {
			return []any{"?", nth(1, t0)}
		}
	} else if (pairp(t0) &&
		(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "h")) &&
		alEqual(nth(1, t0), "list")) {
		return t0
	} else {
		if alTruthy(inf) {
			return []any{"?", t0, alSym("inf")}
		} else {
			return []any{"?", t0}
		}
	}
}

// Constructs an explicit normalized nullable generic type `("?" t0)`.
func xaGtypMkOpt(t0 any) any {
	return xaGtypMkOptK(t0, nil)
}

// Tail-recursive structural membership test deduplicating closed-union members.
func xaGtypOrMemberP(m any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), m) {
		return true
	} else {
		return xaGtypOrMemberP(m, alTail(xs))
	}
}

// Adds one member to a closed-union accumulator `(reversed-members . nullable-flag)`, flattening nested
// `("or" ...)` and join-synthesized `("ja" ...)`, extracting `"nil"` / `("?" T)` nullability, dropping bottom
// and duplicates; explicit `("ea")` yields `'ea`, inferred `nil` yields `'any`, and an overflowing `"ja"` yields `'over`.
func xaGtypOrAdd(m any, acc any) any {
	if alEq(acc, alSym("ea")) {
		return acc
	} else if alTruthy(xaGtypEaP(m)) {
		return alSym("ea")
	} else if alEq(acc, alSym("any")) {
		return acc
	} else if (m == nil) {
		return alSym("any")
	} else if alEq(acc, alSym("over")) {
		return acc
	} else if alEqual(m, "__err__") {
		return acc
	} else if alEqual(m, "nil") {
		return alCons(alHead(acc), true)
	} else if alTruthy(xaGtypJaP(m)) {
		if alEq(nth(1, m), alSym("over")) {
			return alSym("over")
		} else {
			return xaGtypOrAddList(nth(1, m), acc)
		}
	} else if (pairp(m) && alEqual(alHead(m), "?")) {
		return xaGtypOrAdd(nth(1, m), alCons(alHead(acc), true))
	} else if (pairp(m) && alEqual(alHead(m), "or")) {
		return xaGtypOrAddList(nth(1, m), acc)
	} else if alTruthy(xaGtypOrMemberP(m, alHead(acc))) {
		return acc
	} else {
		return alCons(alCons(m, alHead(acc)), alTail(acc))
	}
}

// Folds a member list into a closed-union accumulator.
func xaGtypOrAddList(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xaGtypOrAddList(alTail(ms), xaGtypOrAdd(alHead(ms), acc))
	}
}

// Finalizes canonicalized union members into `T`, `("or" ms)` (or `("or" ms 'inf)` when `inf` is non-nil),
// or their nullable `("?" ...)` wrapper.
func xaGtypMkOrFinK(rs any, optp any, inf any) any {
	if (rs == nil) {
		if alTruthy(optp) {
			return "nil"
		} else {
			return nil
		}
	} else if (alTail(rs) == nil) {
		if alTruthy(optp) {
			return xaGtypMkOpt(alHead(rs))
		} else {
			return alHead(rs)
		}
	} else {
		u := func() any { if alTruthy(inf) { return []any{"or", rs, alSym("inf")} }; return []any{"or", rs} }()
		if alTruthy(optp) {
			return xaGtypMkOpt(u)
		} else {
			return u
		}
	}
}

// Finalizes canonicalized declared union members into `T`, `("or" ms)`, or their nullable `("?" ...)` wrapper.
func xaGtypMkOrFin(rs any, optp any) any {
	return xaGtypMkOrFinK(rs, optp, nil)
}

// Maximum member count of one canonical closed union; it bounds the member-by-member search the unifier
// runs for union subtyping.
func xaGtypOrLim() any {
	return 32
}

// Raises the closed-union member-budget diagnostic, naming the enclosing function when `subst` records `" ?fn"`.
func xaGtypOrBudgetErr(subst any) any {
	fn := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?fn") }()
	panic(func() any { if stringp(fn) { return alCat("Type error in ", alCat(fn, ": closed union exceeds the member type budget")) }; return "Type error: closed union exceeds the member type budget" }())
}

// Constructs the canonical closed-union type of `ms` under `subst`, carrying optional `'inf` provenance and naming
// the enclosing function on member-budget overflow.
func xaGtypMkOrKIn(ms any, inf any, subst any) any {
	acc := xaGtypOrAddList(ms, alCons(nil, nil))
	if alEq(acc, alSym("ea")) {
		return []any{"ea"}
	} else if alEq(acc, alSym("any")) {
		return nil
	} else if alEq(acc, alSym("over")) {
		return xaGtypOrBudgetErr(subst)
	} else {
		rs := reverse(alHead(acc))
		if (xaListLen(rs) > xaGtypOrLim()) {
			return xaGtypOrBudgetErr(subst)
		} else {
			return xaGtypMkOrFinK(rs, alTail(acc), inf)
		}
	}
}

// Constructs the canonical closed-union type of `ms` under `subst` (naming the enclosing function on budget overflow).
func xaGtypMkOrIn(ms any, subst any) any {
	return xaGtypMkOrKIn(ms, nil, subst)
}

// Constructs the canonical closed-union type of `ms`, carrying the optional `'inf` provenance marker when
// `inf` is non-nil (for inferred branch joins and narrowed symbol unions).
func xaGtypMkOrK(ms any, inf any) any {
	return xaGtypMkOrKIn(ms, inf, nil)
}

// Constructs the canonical closed-union type of `ms`: flattened, deduplicated, `any`-absorbing, with
// `"nil"` members hoisted into a surrounding `("?" ...)`.
func xaGtypMkOr(ms any) any {
	return xaGtypMkOrKIn(ms, nil, nil)
}

// Tests whether `nil` is a value of some member of a closed union (`"nil"`, `"bool"`, a `list` of any
// shape, or a nullable `(? T)` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
func xaGtypOrNilOkP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (alEqual(alHead(ms), "nil") ||
		alEqual(alHead(ms), "bool") ||
		alEqual(alHead(ms), "list") ||
		(pairp(alHead(ms)) && alEqual(alHead(alHead(ms)), "?")) ||
		(pairp(alHead(ms)) &&
			(alEqual(alHead(alHead(ms)), "g") || alEqual(alHead(alHead(ms)), "h")) &&
			alEqual(nth(1, alHead(ms)), "list"))) {
		return true
	} else {
		return xaGtypOrNilOkP(alTail(ms))
	}
}

// Tests whether any member of a closed union is statically known not to be a vector-like value (including an
// unrefined or non-vec rigid `("tp" ...)` parameter), so an un-narrowed union never reaches `vec-ref` / `vec-set`.
func xaGtypOrNonVecP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alEqual(alHead(alHead(ms)), "tp") &&
		(!alTruthy(xaGtypVecTpP(alHead(ms)))) &&
		(!(stringp(xaGtypTpRefKind(alHead(ms))) && alTruthy(xaTypIsStructP(xaGtypTpRefKind(alHead(ms))))))) {
		return true
	} else if alTruthy(func() any {
		k := xaGtypMemberKind(alHead(ms))
		return ((!(k == nil)) && (xaStrIn(k, "vec", "tuple", "struct") == nil))
	}()) {
		return true
	} else {
		return xaGtypOrNonVecP(alTail(ms))
	}
}

// Tests whether a dereferenced type term carries no length or index at all (`pid`, `future`, `strbuf`, a function
// value), so `len` / `vec-len` / `at` never silently report `i64` for a value that traps at runtime.
func xaGtypNoLenP(t0 any) any {
	return alOr(
		alEqual(t0, "pid"),
		func() any {
			return alOr(
				alEqual(t0, "future"),
				func() any {
					return alOr(
						alEqual(t0, "strbuf"),
						func() any {
							return alOr(
								(pairp(t0) && alEqual(alHead(t0), "fn")),
								func() any {
									return alAnd(
										pairp(t0),
										func() any {
											return alAnd(
												(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")),
												func() any {
													return xaStrIn(nth(1, t0), "pid", "future")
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

// Tests whether any member of a closed union carries no length or index, so an un-narrowed union never
// reaches `len` / `at`.
func xaGtypOrNonLenP(ms any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(func() any {
		k := xaGtypMemberKind(alHead(ms))
		return ((!(k == nil)) &&
			(xaStrIn(
				k,
				"str",
				"vec",
				"tuple",
				"struct",
				"map",
				"pvec",
				"list",
				"pair",
				"slice",
				"i64-vec",
				"f64-vec",
				"f32-vec",
				"i32-vec",
				"u8-vec",
				"nil",
			) == nil))
	}()) {
		return true
	} else {
		return xaGtypOrNonLenP(alTail(ms))
	}
}

// Tests whether any member of a closed union is a value the runtime `at` never indexes: besides the members
// `xa-gtyp-or-non-len-p` rejects, a map (`at` traps; use `get`) or a persistent vector (use `pvec-ref`).
func xaGtypOrNonIdxP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alEqual(alHead(alHead(ms)), "tp") &&
		(!alTruthy(xaStrIn(
			xaGtypTpRefKind(alHead(ms)),
			"vec",
			"str",
			"pair",
			"nil",
			"slice",
			"i64-vec",
			"f64-vec",
			"f32-vec",
			"i32-vec",
			"u8-vec",
		))) &&
		(!(stringp(xaGtypTpRefKind(alHead(ms))) && alTruthy(xaTypIsStructP(xaGtypTpRefKind(alHead(ms))))))) {
		return true
	} else if alTruthy(func() any {
		k := xaGtypMemberKind(alHead(ms))
		return ((!(k == nil)) &&
			(xaStrIn(
				k,
				"str",
				"vec",
				"tuple",
				"struct",
				"list",
				"pair",
				"slice",
				"i64-vec",
				"f64-vec",
				"f32-vec",
				"i32-vec",
				"u8-vec",
				"nil",
			) == nil))
	}()) {
		return true
	} else {
		return xaGtypOrNonIdxP(alTail(ms))
	}
}

// Recognizes the canonical closed-union generic type term `("or" (m1 m2 ...))`.
func xaGtypOrP(tp any) any {
	return (pairp(tp) && alEqual(alHead(tp), "or") && pairp(nth(1, tp)))
}

// Constructs a 3-elem `("fn" ps r)` when effect is unconstrained (`nil`) or a 4-elem `("fn" ps r eff)` otherwise.
func xaGtypMkFn(fps any, fret any, eff any) any {
	if (eff == nil) {
		return []any{"fn", fps, fret}
	} else {
		return []any{"fn", fps, fret, eff}
	}
}

// Returns the optional 4th effect slot `("eff" mask evars)` of a function type term, or `nil` if unconstrained.
func xaGtypFnEff(ft any) any {
	if (pairp(ft) && alEqual(alHead(ft), "fn")) {
		return xaNthSafe(3, ft)
	} else {
		return nil
	}
}

// Formats a parsed effect `("eff" mask evars)` into readable surface syntax (`()`, `!io`, `!e`, `(!io !e)`).
func xaGtypFmtEffItems(cs any, evs any, acc any) any {
	if (!(cs == nil)) {
		return xaGtypFmtEffItems(alTail(cs), evs, alCons(alCat("!", alHead(cs)), acc))
	} else if (!(evs == nil)) {
		ev := alHead(evs)
		return xaGtypFmtEffItems(
			nil,
			alTail(evs),
			alCons(func() any { if stringp(ev) { return alCat("!", ev) }; return "!e?" }(), acc),
		)
	} else {
		return reverse(acc)
	}
}

// Joins a non-empty list of formatted effect tokens with spaces inside parentheses.
func xaGtypFmtEffJoin(xs any, acc any) any {
	if (xs == nil) {
		return alCat(acc, ")")
	} else {
		sep := func() any { if alEqual(alLen(acc), 1) { return "" }; return " " }()
		return xaGtypFmtEffJoin(alTail(xs), alCat(acc, alCat(sep, alHead(xs))))
	}
}

// Pretty-prints an effect term `("eff" mask evars)` for type and capability diagnostics (formatting `nil` as `"dynamic"`).
func xaGtypFmtEff(eff any) any {
	if (eff == nil) {
		return "dynamic"
	} else {
		mask := nth(1, eff)
		evs := nth(2, eff)
		cs := func() any { if alEqual(mask, 0) { return nil }; return xaMaskToCaps(mask) }()
		items := xaGtypFmtEffItems(cs, evs, nil)
		if (items == nil) {
			return "()"
		} else if (alTail(items) == nil) {
			return alHead(items)
		} else {
			return xaGtypFmtEffJoin(items, "(")
		}
	}
}

// Generic-unifier term of an effect used as a type argument: a concrete capability (or `!pure`) becomes a
// closed `("eff" mask ())`, and an effect variable resolves through `tmap` so an instantiated
// effect-parameterized type substitutes the effect its use site supplied, else it stays rigid.
func xaGtypEffTerm(x any, tmap any) any {
	if alTruthy(xaEffListTargP(x)) {
		eff := xaParseFnTypeEff(x, nil, nil)
		_chk := xaGtypChkEffVarNames(nth(2, eff))
		return xaGtypSubstEff(eff, tmap)
	} else {
		nm := xaEffTokenName(x)
		if alEq(nm, alSym("cap")) {
			return xaParseFnTypeEff(x, nil, nil)
		} else {
			hit := xaAvlGet(alCat("!", nm), tmap)
			if ((!(hit == nil)) && pairp(alTail(hit)) && alEqual(alHead(alTail(hit)), "eff")) {
				return alTail(hit)
			} else {
				return []any{"eff", 0, []any{nm}}
			}
		}
	}
}

// Tests whether an effect variable token (string or `("euv" id)`) already appears in `xs`.
func xaGtypEffVarMemP(v any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(v, alHead(xs)) {
		return true
	} else {
		return xaGtypEffVarMemP(v, alTail(xs))
	}
}

// Prepends each effect variable of `xs` not already present in `acc`, keeping substituted effect sets duplicate-free.
func xaGtypEffAddUniq(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alTruthy(xaGtypEffVarMemP(alHead(xs), acc)) {
		return xaGtypEffAddUniq(alTail(xs), acc)
	} else {
		return xaGtypEffAddUniq(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Substitutes effect parameters bound in `tmap` into a parsed `("eff" mask evars)` term, so a field such as
// `(fn (A) R !e)` of `(Router !io)` is read back with `!io` instead of the formal `!e`.
func xaGtypSubstEff(eff any, tmap any) any {
	if ((eff == nil) || (tmap == nil) || (nth(2, eff) == nil)) {
		return eff
	} else {
		return xaGtypSubstEffLoop(nth(2, eff), tmap, nth(1, eff), nil)
	}
}

// Tail-recursive worker of `xa-gtyp-subst-eff` folding each formal effect variable into the substituted
// capability mask and deduplicated residual effect-variable list.
func xaGtypSubstEffLoop(evs any, tmap any, mask any, acc any) any {
	if (evs == nil) {
		return []any{"eff", mask, reverse(acc)}
	} else {
		ev := alHead(evs)
		hit := func() any { if stringp(ev) { return xaAvlGet(alCat("!", ev), tmap) }; return nil }()
		if ((!(hit == nil)) && pairp(alTail(hit)) && alEqual(alHead(alTail(hit)), "eff")) {
			return xaGtypSubstEffLoop(
				alTail(evs),
				tmap,
				(mask | nth(1, alTail(hit))),
				xaGtypEffAddUniq(nth(2, alTail(hit)), acc),
			)
		} else {
			return xaGtypSubstEffLoop(
				alTail(evs),
				tmap,
				mask,
				func() any { if alTruthy(xaGtypEffVarMemP(ev, acc)) { return acc }; return alCons(ev, acc) }(),
			)
		}
	}
}

// Rejects `!unique` and any other reserved word used as an effect VARIABLE. `!unique` reads as a
// uniqueness annotation everywhere else in the surface syntax, so binding it as an effect parameter
// would make `(Bad !unique)` mean two different things in two different passes.
func xaGtypChkEffVarName(nm any) any {
	if alEqual(nm, "unique") {
		panic("Type error: !unique is not a valid effect variable")
	} else {
		return true
	}
}

// Validates every effect variable name in an effect-list type argument against `xa-gtyp-chk-eff-var-name`.
func xaGtypChkEffVarNames(evs any) any {
	if (evs == nil) {
		return true
	} else {
		_c := xaGtypChkEffVarName(alHead(evs))
		return xaGtypChkEffVarNames(alTail(evs))
	}
}

// Raises the kind mismatch between a declared type parameter and the argument written at a use site:
// an effect parameter (`!e`) demands an effect argument (`!io`, `!pure`, `!e2`) and a type parameter
// demands a type, because the two live in different kinds and are substituted by different machinery.
func xaGtypKindErr(hs any, param any, arg any, wantEff any) any {
	panic(alCat("Type error: Type ", alCat(hs, alCat(func() any { if alTruthy(wantEff) { return " expects an effect argument for " }; return " expects a type argument for " }(), alCat(param, alCat(", got ", alStr(arg)))))))
}

// Checks every written type argument of a parameterized nominal type against its declared parameter's
// kind. `params` keeps declaration order with effect parameters marked by their `!` prefix; a `nil`
// `params` (a builtin container, or a type whose header is not recorded) admits no effect argument at all.
func xaGtypChkTargKinds(hs any, params any, args any) any {
	if (args == nil) {
		return true
	} else {
		p := func() any { if pairp(params) { return alHead(params) }; return nil }()
		pstr := func() any { if stringp(p) { return p }; return "" }()
		wantEff := ((alLen(pstr) > 0) && alEqual(alAt(pstr, 0), 33))
		got := func() any { if alTruthy(xaEffListTargP(alHead(args))) { return alSym("cap") }; return xaEffTokenName(alHead(args)) }()
		if (alTruthy(wantEff) && (got == nil)) {
			return xaGtypKindErr(hs, pstr, alHead(args), true)
		} else if ((wantEff == nil) && (!(got == nil))) {
			return xaGtypKindErr(
				hs,
				func() any { if alEqual(pstr, "") { return "this position" }; return pstr }(),
				alHead(args),
				nil,
			)
		} else {
			return xaGtypChkTargKinds(
				hs,
				func() any { if pairp(params) { return alTail(params) }; return nil }(),
				alTail(args),
			)
		}
	}
}

// Primitive or declared type a bare type symbol names in the generic pass. A `num` or `number` the program
// declares a struct, ADT or alias for resolves to that declaration; every other name keeps `xa-norm-sym-type`.
func xaGtypSymType(low any, st0 any) any {
	if (!(xaNtCodeOfRaw(alSym(low), st0) == nil)) {
		return xaNtNormCode(alSym(low), st0)
	} else if (alTruthy(xaNumPrimNameP(low)) && alTruthy(xaTdeclAnyP(low, st0))) {
		return alCat("struct:", low)
	} else {
		return xaNormSymType(low)
	}
}

// Explicit-stack evaluator instantiating a raw surface type expression into a generic-unifier term (`"tp"`,
// `"uv"`, `"g"`, `"?"`, `"values"`, `"fn"`, or base string). A bare name resolves to its `tmap` binding, else
// to a declared nullary type, else to an implicit module-wide type parameter, else to a builtin or struct name; in
// a type argument slot its generic type uses as a vector length or row, a shadowed implicit parameter stays itself.
func xaGtypRawEval(rawt any, tmap any, st0 any, kstk any) any {
	if ((rawt == nil) || alEqual(rawt, 0)) {
		return xaGtypRawCont(nil, tmap, st0, kstk)
	} else if alEqual(rawt, 1) {
		return xaGtypRawCont("i64", tmap, st0, kstk)
	} else if (!(xaEffTokenName(rawt) == nil)) {
		_evn := xaGtypChkEffVarName(xaEffTokenName(rawt))
		return xaGtypRawCont(xaGtypEffTerm(rawt, tmap), tmap, st0, kstk)
	} else if alTruthy(xaEffListTargP(rawt)) {
		return xaGtypRawCont(xaGtypEffTerm(rawt, tmap), tmap, st0, kstk)
	} else if (!(xaVecnParse(rawt) == nil)) {
		pr := xaVecnParse(rawt)
		vn := xaVecnRawLen(pr, rawt, tmap, st0)
		vk := nth(0, pr)
		if alEqual(vk, "vec") {
			return xaGtypRawEval(nth(1, pr), tmap, st0, alCons([]any{10, vk, vn}, kstk))
		} else {
			return xaGtypRawCont(xaGtypMkVn(vk, xaVecnPackedElem(vk), vn), tmap, st0, kstk)
		}
	} else if (alTruthy(xaNtNtuP(rawt)) || alTruthy(xaNtNtbP(rawt))) {
		return xaGtypRawEval(nth(1, rawt), tmap, st0, kstk)
	} else if alTruthy(xaBorTypeP(rawt)) {
		return xaGtypRawEval(xaBorErase(rawt), tmap, st0, kstk)
	} else if alTruthy(xaRecTypeP(rawt)) {
		return xaGtrecRawStart(rawt, tmap, st0, kstk)
	} else if alTruthy(xaTypeIsUniqueP(rawt)) {
		ubase := xaTypeUniqueBase(rawt)
		if (pairp(rawt) && pairp(alTail(rawt))) {
			args := alTail(rawt)
			return xaGtypRawEval(alHead(args), tmap, st0, alCons([]any{0, ubase, nil, alTail(args)}, kstk))
		} else {
			return xaGtypRawCont(xaGtypNormBase(ubase), tmap, st0, kstk)
		}
	} else if stringp(rawt) {
		return xaGtypRawCont(
			func() any { if alEqual(rawt, "any") { return []any{"ea"} }; return xaGtypNormBase(rawt) }(),
			tmap,
			st0,
			kstk,
		)
	} else if symbolp(rawt) {
		low := stringDowncase(alStr(rawt))
		thit := xaAvlGet(low, tmap)
		if (!(thit == nil)) {
			return xaGtypRawCont(alTail(thit), tmap, st0, kstk)
		} else if alEqual(low, "any") {
			return xaGtypRawCont([]any{"ea"}, tmap, st0, kstk)
		} else {
			alltp := xaSbGetVal(" ?all_tparams", st0)
			if (xaSbHasP(low, alltp) == nil) {
				return xaGtypRawCont(xaGtypNormBase(xaGtypSymType(low, st0)), tmap, st0, kstk)
			} else if (xaTparamShadowedP(low, st0, true) == nil) {
				return xaGtypRawCont([]any{"tp", low}, tmap, st0, kstk)
			} else if alTruthy(xaGtypLrSlotP(kstk, st0)) {
				return xaGtypRawCont(xaGtypLrTerm(low, tmap), tmap, st0, kstk)
			} else {
				return xaGtypRawCont(xaGtypNormBase(xaGtypSymType(low, st0)), tmap, st0, kstk)
			}
		}
	} else if (pairp(rawt) && symbolp(alHead(rawt))) {
		hs := stringDowncase(alStr(alHead(rawt)))
		tm := xaSbGetVal(alCat(" ?typmeta:", hs), st0)
		if ((!(tm == nil)) && (nth(0, tm) > 0)) {
			args := alTail(rawt)
			if (args == nil) {
				return xaGtypRawCont(alCat("struct:", hs), tmap, st0, kstk)
			} else {
				_kc := xaGtypChkTargKinds(hs, nth(1, tm), args)
				return xaGtypRawEval(alHead(args), tmap, st0, alCons([]any{0, hs, nil, alTail(args)}, kstk))
			}
		} else if (alEqual(hs, "vec") ||
			alEqual(hs, "list") ||
			alEqual(hs, "pvec") ||
			alEqual(hs, "map") ||
			alEqual(hs, "pair") ||
			alEqual(hs, "tuple") ||
			alEqual(hs, "pid") ||
			alEqual(hs, "future")) {
			args := alTail(rawt)
			if (args == nil) {
				return xaGtypRawCont(hs, tmap, st0, kstk)
			} else {
				_kc := xaGtypChkTargKinds(hs, nil, args)
				return xaGtypRawEval(alHead(args), tmap, st0, alCons([]any{0, hs, nil, alTail(args)}, kstk))
			}
		} else if alEqual(hs, "or") {
			args := xaOrNilMembersAsType(alTail(rawt), nil)
			if (args == nil) {
				return xaGtypRawCont(nil, tmap, st0, kstk)
			} else if (alTail(args) == nil) {
				return xaGtypRawEval(alHead(args), tmap, st0, kstk)
			} else {
				return xaGtypRawEval(alHead(args), tmap, st0, alCons([]any{5, nil, alTail(args)}, kstk))
			}
		} else if alTruthy(xaSymTypeQuoteP(rawt)) {
			return xaGtypRawCont(xaSymTypeQuoteNorm(rawt), tmap, st0, kstk)
		} else if alEqual(hs, "?") {
			if pairp(alTail(rawt)) {
				return xaGtypRawEval(nth(1, rawt), tmap, st0, alCons([]any{4}, kstk))
			} else {
				return xaGtypRawCont(nil, tmap, st0, kstk)
			}
		} else if alEqual(hs, "fn") {
			args := alTail(rawt)
			alen := xaListLen(args)
			if ((alEqual(alen, 2) || alEqual(alen, 3)) && alTruthy(xaProperListP(alHead(args)))) {
				fps := alHead(args)
				fret := nth(1, args)
				feff := func() any { if alEqual(alen, 3) { return xaGtypSubstEff(xaParseFnTypeEff(nth(2, args), nil, nil), tmap) }; return nil }()
				if (fps == nil) {
					return xaGtypRawEval(fret, tmap, st0, alCons([]any{2, nil, feff}, kstk))
				} else {
					return xaGtypRawEval(alHead(fps), tmap, st0, alCons([]any{1, nil, alTail(fps), fret, feff}, kstk))
				}
			} else {
				return xaGtypRawCont("fn", tmap, st0, kstk)
			}
		} else if alEqual(hs, "values") {
			args := alTail(rawt)
			if (args == nil) {
				return xaGtypRawCont(nil, tmap, st0, kstk)
			} else if (alTail(args) == nil) {
				return xaGtypRawEval(alHead(args), tmap, st0, kstk)
			} else {
				return xaGtypRawEval(alHead(args), tmap, st0, alCons([]any{3, nil, alTail(args)}, kstk))
			}
		} else if (alEqual(hs, "struct") && pairp(alTail(rawt)) && symbolp(nth(1, rawt))) {
			return xaGtypRawCont(alCat("struct:", stringDowncase(alStr(nth(1, rawt)))), tmap, st0, kstk)
		} else {
			args := alTail(rawt)
			if (args == nil) {
				return xaGtypRawCont(alCat("struct:", hs), tmap, st0, kstk)
			} else {
				return xaGtypRawEval(alHead(args), tmap, st0, alCons([]any{0, hs, nil, alTail(args)}, kstk))
			}
		}
	} else {
		return xaGtypRawCont(nil, tmap, st0, kstk)
	}
}

// Continuation step of `xa-gtyp-raw-eval` assembling `("g" ...)`, `("fn" ...)`, `("values" ...)`, and `("?" ...)` terms.
func xaGtypRawCont(val any, tmap any, st0 any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(2, fr))
			todo := nth(3, fr)
			if (todo == nil) {
				return xaGtypRawCont([]any{"g", nth(1, fr), reverse(ndone)}, tmap, st0, rem)
			} else {
				return xaGtypRawEval(alHead(todo), tmap, st0, alCons([]any{0, nth(1, fr), ndone, alTail(todo)}, rem))
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypRawEval(nth(3, fr), tmap, st0, alCons([]any{2, reverse(ndone), nth(4, fr)}, rem))
			} else {
				return xaGtypRawEval(
					alHead(todo),
					tmap,
					st0,
					alCons([]any{1, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypRawCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), tmap, st0, rem)
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypRawCont([]any{"values", reverse(ndone), true}, tmap, st0, rem)
			} else {
				return xaGtypRawEval(alHead(todo), tmap, st0, alCons([]any{3, ndone, alTail(todo)}, rem))
			}
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypRawCont(xaGtypMkOr(reverse(ndone)), tmap, st0, rem)
			} else {
				return xaGtypRawEval(alHead(todo), tmap, st0, alCons([]any{5, ndone, alTail(todo)}, rem))
			}
		} else if alEqual(kind, 10) {
			return xaGtypRawCont(xaGtypMkVn(nth(1, fr), val, nth(2, fr)), tmap, st0, rem)
		} else if alEqual(kind, 11) {
			return xaGtrecRawCont(val, tmap, st0, fr, rem)
		} else {
			return xaGtypRawCont(xaGtypMkOpt(val), tmap, st0, rem)
		}
	}
}

// Builds a rigid skolem substitution map (`tp -> ("tp" tp)`) for checking a generic function's own body.
func xaGtypSkolemTmap(tps any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		return xaGtypSkolemTmap(alTail(tps), xaAvlPut(alHead(tps), []any{"tp", alHead(tps)}, acc))
	}
}

// Rigid map of the plain (non-effect) parameters of type metadata `tm` (` ?typmeta:<n>`) for reading the raw field
// types of an instance whose arguments are unknown: each stays the declaration's own parameter even where a declared
// nullary type shares its name. Nil for a non-generic declaration.
func xaGtypTmOwnTmap(tm any) any {
	tps := func() any { if ((tm == nil) || (pairp(nth(1, tm)) == nil)) { return nil }; return xaNtPlainTps(nth(1, tm), nil) }()
	if (tps == nil) {
		return nil
	} else {
		return xaGtypSkolemTmap(tps, nil)
	}
}

// Instantiates a list of raw surface type expressions under a type-parameter substitution map `tmap`.
func xaGtypRawList(xs any, tmap any, st0 any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaGtypRawList(alTail(xs), tmap, st0, alCons(xaGtypRawEval(alHead(xs), tmap, st0, nil), acc))
	}
}

// Zips formal generic type-parameter names with concrete type arguments into an AVL substitution map.
func xaGtypBindTmap(tps any, targs any, tmap any) any {
	if ((tps == nil) || (targs == nil)) {
		return tmap
	} else {
		return xaGtypBindTmap(alTail(tps), alTail(targs), xaAvlPut(alHead(tps), alHead(targs), tmap))
	}
}

// Allocates fresh unification variables `("uv" id)` for every generic type parameter referenced in a signature.
// With the module's `st0` (an implicit module-wide parameter set), a name a declared nullary type shadows stays
// that type in a type-name position (`xa-tparam-shadowed-p`), but a vector length or record row variable spelled
// with it is still the implicit parameter and gets its variable under `xa-gtyp-lr-key`; `stk` is then the signature
// `(rawps rawret)`. A nil `st0` marks `alltp` as the signature's own header scope.
func xaGtypFreshTmapLoop(stk any, alltp any, tmap any, gid any, st0 any) any {
	return xaGtypFreshTmapWalk(stk, alltp, tmap, gid, st0, stk, nil)
}

// Worker of `xa-gtyp-fresh-tmap-loop`: `shd` collects the shadowed names met in `sig`, which then binds those it uses
// as lengths or rows (`xa-gtyp-fresh-lr-loop`).
func xaGtypFreshTmapWalk(stk any, alltp any, tmap any, gid any, st0 any, sig any, shd any) any {
	if ((alltp == nil) || (stk == nil)) {
		if (shd == nil) {
			return alCons(tmap, gid)
		} else {
			return xaGtypFreshLrLoop(xaGtypLrRoots(sig), shd, tmap, gid, st0)
		}
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			low := stringDowncase(alStr(x))
			if ((xaSbHasP(low, alltp) == nil) || (!(xaSbHasP(low, tmap) == nil))) {
				return xaGtypFreshTmapWalk(rem, alltp, tmap, gid, st0, sig, shd)
			} else if ((st0 == nil) || (xaTparamShadowedP(low, st0, true) == nil)) {
				return xaGtypFreshTmapWalk(rem, alltp, xaAvlPut(low, []any{"uv", gid}, tmap), (gid + 1), st0, sig, shd)
			} else {
				return xaGtypFreshTmapWalk(rem, alltp, tmap, gid, st0, sig, xaAvlPut(low, true, shd))
			}
		} else if pairp(x) {
			return xaGtypFreshTmapWalk(alCons(alHead(x), alCons(alTail(x), rem)), alltp, tmap, gid, st0, sig, shd)
		} else {
			return xaGtypFreshTmapWalk(rem, alltp, tmap, gid, st0, sig, shd)
		}
	}
}

// `tmap` key of an implicit parameter used as a vector length or record row variable while a declared nullary type
// of the same name shadows it in type-name positions, so the two meanings of one spelling never share an entry.
func xaGtypLrKey(nm any) any {
	return alCat(" ?lr:", nm)
}

// Name a `tmap` key spells: the parameter inside an `xa-gtyp-lr-key`, else the key itself.
func xaGtypLrPlain(k any) any {
	if (stringp(k) && (alLen(k) > 5) && alTruthy(stringEqAt(k, 0, " ?lr:"))) {
		return alSub(k, 5, alLen(k))
	} else {
		return k
	}
}

// Binding `(t . term)` of length or row variable `nm` in `tmap`: its own entry (a header parameter, or an implicit
// one no declared type shadows), else its `xa-gtyp-lr-key` entry, else nil.
func xaGtypLrGet(nm any, tmap any) any {
	hit := xaAvlGet(nm, tmap)
	if ((!(hit == nil)) || (tmap == nil) || (stringp(nm) == nil)) {
		return hit
	} else {
		return xaAvlGet(xaGtypLrKey(nm), tmap)
	}
}

// `xa-gtyp-lr-plain` of every key in `ks`, in order.
func xaGtypLrPlainList(ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaGtypLrPlainList(alTail(ks), alCons(xaGtypLrPlain(alHead(ks)), acc))
	}
}

// Role-scan worklist (`xa-vecn-roles-push`) of a signature `(rawps rawret)`: each parameter type, then the result.
func xaGtypLrRoots(sig any) any {
	return xaVecnRolesPushArgs(
		alHead(sig),
		func() any { if pairp(alTail(sig)) { return []any{alCons(nth(1, sig), nil)} }; return nil }(),
	)
}

// Gives each name of `shd` that the role-scan worklist `stk` meets as a vector length or a record row variable a
// fresh variable under its `xa-gtyp-lr-key`. Returns `(tmap . gid)`.
func xaGtypFreshLrLoop(stk any, shd any, tmap any, gid any, st0 any) any {
	if (stk == nil) {
		return alCons(tmap, gid)
	} else {
		it := alHead(stk)
		typ := alHead(it)
		rem := alTail(stk)
		if ((!(alTail(it) == nil)) && symbolp(typ) && (!(typ == nil))) {
			low := stringDowncase(alStr(typ))
			k := xaGtypLrKey(low)
			if ((!(xaSbHasP(low, shd) == nil)) && (xaSbHasP(k, tmap) == nil)) {
				return xaGtypFreshLrLoop(rem, shd, xaAvlPut(k, []any{"uv", gid}, tmap), (gid + 1), st0)
			} else {
				return xaGtypFreshLrLoop(rem, shd, tmap, gid, st0)
			}
		} else if (pairp(typ) && alTruthy(xaProperListP(typ))) {
			return xaGtypFreshLrLoop(xaGtypLrPush(typ, rem, st0), shd, tmap, gid, st0)
		} else {
			return xaGtypFreshLrLoop(rem, shd, tmap, gid, st0)
		}
	}
}

// `xa-vecn-roles-push` of `typ`, except that each argument of a generic declared type application is pushed in the
// role its parameter has inside that declaration (`xa-gtyp-tparam-role`).
func xaGtypLrPush(typ any, rem any, st0 any) any {
	if (xaGtypGenAppTm(typ, st0) == nil) {
		return xaVecnRolesPush(typ, rem)
	} else {
		return xaGtypLrPushTargs(stringDowncase(alStr(alHead(typ))), alTail(typ), 0, st0, rem)
	}
}

// Type metadata (` ?typmeta:<name>`) of `typ` when it applies a declared generic struct, ADT or newtype, else nil
// (a length-indexed vector, a record, a builtin container, or a non-generic head).
func xaGtypGenAppTm(typ any, st0 any) any {
	h := alHead(typ)
	hs := func() any { if (symbolp(h) && (!(h == nil))) { return stringDowncase(alStr(h)) }; return nil }()
	tm := func() any { if (hs == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", hs), st0) }()
	if ((tm == nil) ||
		(!(nth(0, tm) > 0)) ||
		(!(xaVecnParse(typ) == nil)) ||
		alTruthy(xaRecTypeP(typ))) {
		return nil
	} else {
		return tm
	}
}

// Pushes the type arguments `args` of generic type `hs`, from parameter index `idx` on, each in its parameter's role.
func xaGtypLrPushTargs(hs any, args any, idx any, st0 any, rem any) any {
	if (pairp(args) == nil) {
		return rem
	} else {
		return xaGtypLrPushTargs(
			hs,
			alTail(args),
			(idx + 1),
			st0,
			alCons(alCons(alHead(args), xaGtypTparamRole(hs, idx, st0)), rem),
		)
	}
}

// Role of the `idx`-th parameter of declared generic type `hs` inside its own definition: t when it only names vector
// lengths, `row` when it only names record row variables, else nil (a value type, or no such parameter). Passing it
// as an argument of a declared generic type counts as that type's own parameter's uses, followed transitively
// (`xa-gtyp-trole-loop`), so nested and self- or mutually recursive length- or row-indexed types keep the role.
func xaGtypTparamRole(hs any, idx any, st0 any) any {
	tm := xaSbGetVal(alCat(" ?typmeta:", hs), st0)
	p := func() any { if ((tm == nil) || (!(nth(0, tm) > 0))) { return nil }; return xaNthSafe(idx, nth(1, tm)) }()
	if (stringp(p) == nil) {
		return nil
	} else {
		return xaGtypTroleLoop(
			[]any{alCons(p, xaGtypTmRoleItems(tm))},
			xaAvlPut(xaGtypTroleKey(hs, idx), true, nil),
			st0,
			nil,
			nil,
			nil,
		)
	}
}

// Role-scan items (`xa-vecn-roles-push`) of the raw field types of type metadata `tm`, every variant's for an ADT.
func xaGtypTmRoleItems(tm any) any {
	return xaVecnRolesPushArgs(
		func() any { if alTruthy(nth(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }(),
		nil,
	)
}

// Visited-set key of the `idx`-th parameter of declared generic type `hs` in `xa-gtyp-trole-loop`.
func xaGtypTroleKey(hs any, idx any) any {
	return alCat(hs, alCat(" ", alStr(idx)))
}

// Explicit-stack worker of `xa-gtyp-tparam-role`. Each frame `(p . items)` scans role-scan items `(typ . role)` of one
// declaration for uses of its parameter `p`, accumulating length (`ln`), row (`rw`) and value (`vl`) uses; `vis` holds
// the `(type, index)` parameters already opened, so a recursive type ends. A value use settles the role at nil.
func xaGtypTroleLoop(frs any, vis any, st0 any, ln any, rw any, vl any) any {
	if ((frs == nil) || alTruthy(vl)) {
		if alTruthy(vl) {
			return nil
		} else if alTruthy(ln) {
			return true
		} else if alTruthy(rw) {
			return alSym("row")
		} else {
			return nil
		}
	} else if (alTail(alHead(frs)) == nil) {
		return xaGtypTroleLoop(alTail(frs), vis, st0, ln, rw, vl)
	} else {
		p := alHead(alHead(frs))
		it := alHead(alTail(alHead(frs)))
		typ := alHead(it)
		role := alTail(it)
		frs1 := alCons(alCons(p, alTail(alTail(alHead(frs)))), alTail(frs))
		if (alEq(role, alSym("row")) && symbolp(typ)) {
			return xaGtypTroleLoop(
				frs1,
				vis,
				st0,
				ln,
				alOr(rw, func() any { return alEqual(stringDowncase(alStr(typ)), p) }),
				vl,
			)
		} else if (alTruthy(role) && symbolp(typ)) {
			return xaGtypTroleLoop(
				frs1,
				vis,
				st0,
				alOr(ln, func() any { return alEqual(xaVecnLenSymName(typ), p) }),
				rw,
				vl,
			)
		} else if symbolp(typ) {
			return xaGtypTroleLoop(frs1, vis, st0, ln, rw, alEqual(stringDowncase(alStr(typ)), p))
		} else if (pairp(typ) && alTruthy(xaProperListP(typ))) {
			tm := xaGtypGenAppTm(typ, st0)
			if (tm == nil) {
				return xaGtypTroleLoop(
					alCons(alCons(p, xaVecnRolesPush(typ, alTail(alHead(frs1)))), alTail(frs1)),
					vis,
					st0,
					ln,
					rw,
					vl,
				)
			} else {
				return xaGtypTroleTargs(
					stringDowncase(alStr(alHead(typ))),
					tm,
					alTail(typ),
					0,
					frs1,
					vis,
					st0,
					ln,
					rw,
					vl,
				)
			}
		} else {
			return xaGtypTroleLoop(frs1, vis, st0, ln, rw, vl)
		}
	}
}

// Scans the arguments `args` of a declared generic application `hs` (metadata `tm`) from parameter index `idx` on, for
// the parameter `p` of the top frame of `frs`. An argument spelling exactly `p` opens a frame below the top one for
// `hs`'s own parameter at that index, once per `vis` entry; every other argument is pushed in value position.
func xaGtypTroleTargs(hs any, tm any, args any, idx any, frs any, vis any, st0 any, ln any, rw any, vl any) any {
	if (pairp(args) == nil) {
		return xaGtypTroleLoop(frs, vis, st0, ln, rw, vl)
	} else {
		a := alHead(args)
		top := alHead(frs)
		q := xaNthSafe(idx, nth(1, tm))
		k := xaGtypTroleKey(hs, idx)
		if ((a == nil) ||
			(symbolp(a) == nil) ||
			(stringp(q) == nil) ||
			(alEqual(stringDowncase(alStr(a)), alHead(top)) == nil)) {
			return xaGtypTroleTargs(
				hs,
				tm,
				alTail(args),
				(idx + 1),
				alCons(alCons(alHead(top), alCons(alCons(a, nil), alTail(top))), alTail(frs)),
				vis,
				st0,
				ln,
				rw,
				vl,
			)
		} else if (!(xaSbHasP(k, vis) == nil)) {
			return xaGtypTroleTargs(hs, tm, alTail(args), (idx + 1), frs, vis, st0, ln, rw, vl)
		} else {
			return xaGtypTroleTargs(
				hs,
				tm,
				alTail(args),
				(idx + 1),
				alCons(top, alCons(alCons(q, xaGtypTmRoleItems(tm)), alTail(frs))),
				xaAvlPut(k, true, vis),
				st0,
				ln,
				rw,
				vl,
			)
		}
	}
}

// True when the innermost frame of `xa-gtyp-raw-eval`'s stack `kstk` is a type argument slot that its declared
// generic type uses as a vector length or record row variable (`xa-gtyp-tparam-role`).
func xaGtypLrSlotP(kstk any, st0 any) any {
	fr := func() any { if pairp(kstk) { return alHead(kstk) }; return nil }()
	return (pairp(fr) &&
		alEqual(alHead(fr), 0) &&
		stringp(nth(1, fr)) &&
		(!(xaGtypTparamRole(nth(1, fr), xaListLen(nth(2, fr)), st0) == nil)))
}

// Term of implicit length or row variable `low` in `tmap` (`xa-gtyp-lr-get`), else its rigid `("tp" low)`.
func xaGtypLrTerm(low any, tmap any) any {
	h := xaGtypLrGet(low, tmap)
	if (h == nil) {
		return []any{"tp", low}
	} else {
		return alTail(h)
	}
}

// Marks type parameters absent from a variant's fields as bottom, so joins can use the other variant's payload type.
func xaGtypVariantBottom(params any, used any, tmap any) any {
	if (params == nil) {
		return tmap
	} else {
		return xaGtypVariantBottom(
			alTail(params),
			used,
			func() any { if alTruthy(xaSbHasP(alHead(params), used)) { return tmap }; return xaAvlPut(alHead(params), "__err__", tmap) }(),
		)
	}
}

// Refines a variant's return type without constraining any type parameter that its fields actually use.
func xaGtypVariantTmap(params any, fields any, tmap any) any {
	return xaGtypVariantBottom(
		params,
		alHead(xaGtypFreshTmapLoop([]any{fields}, xaStrListToAvl(params, nil), nil, 0, nil)),
		tmap,
	)
}

// Allocates fresh unification variables for an explicit list of generic type-parameter names.
func xaGtypFreshFromList(tps any, tmap any, gid any) any {
	if (tps == nil) {
		return alCons(tmap, gid)
	} else {
		tp := alHead(tps)
		if (xaSbHasP(tp, tmap) == nil) {
			return xaGtypFreshFromList(alTail(tps), xaAvlPut(tp, []any{"uv", gid}, tmap), (gid + 1))
		} else {
			return xaGtypFreshFromList(alTail(tps), tmap, gid)
		}
	}
}

// Extracts the ordered list of allocated unification variables corresponding to a type's formal `tps`.
func xaGtypUvsFromTmap(tps any, tmap any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		hit := xaAvlGet(alHead(tps), tmap)
		return xaGtypUvsFromTmap(
			alTail(tps),
			tmap,
			alCons(func() any { if (hit == nil) { return nil }; return alTail(hit) }(), acc),
		)
	}
}

// Substitution key of unification variable id `id`: the fixnum itself (hashed and compared without building a
// string), else its printed form as before.
func xaGtypUvKey(id any) any {
	if (numberp(id) && (!f64p(id))) {
		return id
	} else {
		return alStr(id)
	}
}

// Follows unification-variable chains without stripping join-synthesized `("ja" ...)` provenance; stored nil is `any`.
func xaGtypDerefRaw(tp any, subst any) any {
	if (alTruthy(subst) && pairp(tp) && alEqual(alHead(tp), "uv")) {
		key := xaGtypUvKey(nth(1, tp))
		val := alGet(subst, key)
		if alTruthy(val) {
			return xaGtypDerefRaw(val, subst)
		} else if alHas(subst, key) {
			return nil
		} else {
			return tp
		}
	} else {
		return tp
	}
}

// Follows unification-variable chains without a presence pair; stored nil, explicit `("ea")`, and join-synthesized
// `("ja" ...)` all mean `any`.
func xaGtypDeref(tp any, subst any) any {
	if pairp(tp) {
		if (alEqual(alHead(tp), "ja") || alEqual(alHead(tp), "ea")) {
			return nil
		} else if (alTruthy(subst) && alEqual(alHead(tp), "uv")) {
			key := xaGtypUvKey(nth(1, tp))
			val := alGet(subst, key)
			if alTruthy(val) {
				return xaGtypDeref(val, subst)
			} else if alHas(subst, key) {
				return nil
			} else {
				return tp
			}
		} else {
			return tp
		}
	} else {
		return tp
	}
}

// Size budget (term nodes) for one resolved/unified generic type: resolution copies shared sub-terms per occurrence,
// so `(cons v v)` chains and nested generic calls (`(dup (dup ...))`) would otherwise grow exponentially.
func xaGtypSizeLim() any {
	return 4096
}

// Rejects a generic type operation whose node count `n` passed `lim`, naming the enclosing function recorded in `subst`.
func xaGtypSizeChkIn(n any, lim any, subst any) any {
	if (n > lim) {
		fn := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?fn") }()
		panic(func() any { if stringp(fn) { return alCat("Type error: inferred type exceeds the type size budget (in ", alCat(fn, ")")) }; return "Type error: inferred type exceeds the type size budget" }())
	} else {
		return true
	}
}

// Rejects a generic type operation whose node count `n` passed the budget with a clean compile-time error.
func xaGtypSizeChk(n any, lim any) any {
	return xaGtypSizeChkIn(n, lim, nil)
}

// Module-wide generic inference work budget: 200000 charged type nodes in untrusted Tier-1 sandbox compiles (a
// 32,768-node sandbox snippet plus stdlib uses about 20000-60000), else unbounded (`nil`) for trusted AOT/JIT builds
// and the unforgeable compiler-internal defmacro scratch sandbox (`xa-macro-scratch`), which still enforces every
// per-operation F1 alias/size/unify/join/fmt DoS budget.
func xaGtypWorkLim(mod any) any {
	if alTruthy(xaCmodSandboxP(mod)) {
		cspec := xaCmodCaps(mod)
		if (pairp(cspec) && alEq(alHead(cspec), alSym("xa-macro-scratch"))) {
			return nil
		} else {
			return 200000
		}
	} else {
		return nil
	}
}

// Counts the nodes of generic type terms (dereferencing bound unification variables), stopping once past `lim`.
func xaGtypSizeN(stk any, subst any, n any, lim any) any {
	if ((stk == nil) || (n > lim)) {
		return n
	} else {
		t0 := xaGtypDerefRaw(alHead(stk), subst)
		rem := alTail(stk)
		if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
			s1 := xaRevPrepend(nth(2, t0), rem)
			lits := xaNthSafe(3, t0)
			s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
			return xaGtypSizeN(s2, subst, (n + 1), lim)
		} else if (pairp(t0) && alEqual(alHead(t0), "h")) {
			lits := xaNthSafe(2, t0)
			return xaGtypSizeN(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
				(n + 1),
				lim,
			)
		} else if (pairp(t0) && alEqual(alHead(t0), "values")) {
			return xaGtypSizeN(xaRevPrepend(nth(1, t0), rem), subst, (n + 1), lim)
		} else if alTruthy(xaGtypOrP(t0)) {
			return xaGtypSizeN(xaRevPrepend(nth(1, t0), rem), subst, (n + 1), lim)
		} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
			return xaGtypSizeN(alCons(nth(1, t0), rem), subst, (n + 1), lim)
		} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
			return xaGtypSizeN(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst, (n + 1), lim)
		} else if (pairp(t0) && alEqual(alHead(t0), "u")) {
			return xaGtypSizeN(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, (n + 1), lim)
		} else if alTruthy(xaGtypVnP(t0)) {
			return xaGtypSizeN(alCons(nth(2, t0), rem), subst, (n + 1), lim)
		} else if (pairp(t0) && alEqual(alHead(t0), "poly")) {
			return xaGtypSizeN(alCons(nth(2, t0), rem), subst, (n + 1), lim)
		} else {
			return xaGtypSizeN(rem, subst, (n + 1), lim)
		}
	}
}

// Checker state slots: fn, funs, ft2, st0, mset, grtbl, isinf, skolem map, wlim, raw-signature index,
// `" ?strict_tc"`, precomputed monomorphic signature index, pre-normalized `ft2` index, `" ?has-user-std"`, and `" ?has-struct-data"`.
func xaGtypMakeState(fn any, funs any, ft2 any, st0 any, mset any, grtbl any, isinf any, sktmap any, wlim any) any {
	return []any{
		fn,
		funs,
		ft2,
		st0,
		mset,
		grtbl,
		isinf,
		sktmap,
		wlim,
		xaSbGetVal(" ?gfn-index", st0),
		((!(st0 == nil)) && (!(xaSbGetVal(" ?strict_tc", st0) == nil))),
		xaSbGetVal(" ?gfn-mono", st0),
		xaSbGetVal(" ?ft2-norm", st0),
		((!(st0 == nil)) && (!(xaSbGetVal(" ?has-user-std", st0) == nil))),
		((!(st0 == nil)) && (!(xaSbGetVal(" ?has-struct-data", st0) == nil))),
	}
}

// Charges a sub-expression's type size (capped by `xa-gtyp-size-lim`) to the work clock kept in the fresh-id counter
// of `dyn` whenever `state` carries a budget, failing once the clock passes it.
func xaGtypCharge(val any, wlim any, dyn any) any {
	w := (alTail(dyn) + xaGtypSizeN([]any{val}, alHead(dyn), 0, xaGtypSizeLim()))
	if (w > wlim) {
		panic("Type error: type inference exceeds the sandbox work budget")
	} else {
		return alCons(alHead(dyn), w)
	}
}

// Explicit-stack deep substitution replacing all bound unification variables inside `"g"`, `"m"`, `"h"`,
// `"values"`, `"?"`, `"fn"`, and `"u"` types; every visited node counts toward `xa-gtyp-size-lim`.
func xaGtypResolveEval(tp any, subst any, kstk any) any {
	if ((kstk == nil) && (!pairp(tp))) {
		return tp
	} else {
		return xaGtypResolveEv(tp, subst, kstk, 0)
	}
}

// Worker of `xa-gtyp-resolve-eval` threading the visited-node count `n`; `"ja"` leaves resolve their members under an
// independent local budget so join provenance never inflates an enclosing type's size budget.
func xaGtypResolveEv(tp any, subst any, kstk any, n any) any {
	d := xaGtypDerefRaw(tp, subst)
	_c := xaGtypSizeChkIn(n, xaGtypSizeLim(), subst)
	if (pairp(d) && (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) && pairp(nth(2, d))) {
		args := nth(2, d)
		lits := xaNthSafe(3, d)
		return xaGtypResolveEv(
			alHead(args),
			subst,
			alCons([]any{0, alHead(d), nth(1, d), nil, alTail(args), lits}, kstk),
			(n + 1),
		)
	} else if (pairp(d) && alEqual(alHead(d), "h") && pairp(xaNthSafe(2, d))) {
		lits := nth(2, d)
		return xaGtypResolveEv(
			alHead(lits),
			subst,
			alCons([]any{8, nth(1, d), nil, alTail(lits), xaGtypHetObl(d)}, kstk),
			(n + 1),
		)
	} else if (pairp(d) && alEqual(alHead(d), "values") && pairp(nth(1, d))) {
		ts := nth(1, d)
		expl := xaNthSafe(2, d)
		return xaGtypResolveEv(alHead(ts), subst, alCons([]any{5, nil, alTail(ts), expl}, kstk), (n + 1))
	} else if alTruthy(xaGtypOrP(d)) {
		ms := nth(1, d)
		return xaGtypResolveEv(
			alHead(ms),
			subst,
			alCons([]any{9, nil, alTail(ms), xaNthSafe(2, d)}, kstk),
			(n + 1),
		)
	} else if (alTruthy(xaGtypJaP(d)) && pairp(nth(1, d))) {
		ms := nth(1, d)
		return xaGtypResolveEv(alHead(ms), subst, alCons([]any{11, nil, alTail(ms), (n + 1)}, kstk), 0)
	} else if (pairp(d) && alEqual(alHead(d), "?")) {
		return xaGtypResolveEv(nth(1, d), subst, alCons([]any{6, xaNthSafe(2, d)}, kstk), (n + 1))
	} else if (pairp(d) && alEqual(alHead(d), "fn")) {
		fps := nth(1, d)
		fret := nth(2, d)
		feff := xaGtypFnEff(d)
		if (fps == nil) {
			return xaGtypResolveEv(fret, subst, alCons([]any{2, nil, feff}, kstk), (n + 1))
		} else {
			return xaGtypResolveEv(
				alHead(fps),
				subst,
				alCons([]any{1, nil, alTail(fps), fret, feff}, kstk),
				(n + 1),
			)
		}
	} else if (pairp(d) && alEqual(alHead(d), "u")) {
		return xaGtypResolveEv(nth(1, d), subst, alCons([]any{3, nth(2, d)}, kstk), (n + 1))
	} else if alTruthy(xaGtypVnP(d)) {
		return xaGtypResolveEv(
			nth(2, d),
			subst,
			alCons([]any{10, nth(1, d), xaVecnResolveLen(nth(3, d), subst), xaNthSafe(4, d)}, kstk),
			(n + 1),
		)
	} else {
		return xaGtypResolveCont(d, subst, kstk, (n + 1))
	}
}

// Continuation step of `xa-gtyp-resolve-eval` rebuilding resolved `"g"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
func xaGtypResolveCont(val any, subst any, kstk any, n any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			lits := nth(5, fr)
			if (todo == nil) {
				rargs := reverse(ndone)
				if pairp(lits) {
					return xaGtypResolveEv(
						alHead(lits),
						subst,
						alCons([]any{7, nth(1, fr), nth(2, fr), rargs, nil, alTail(lits)}, rem),
						n,
					)
				} else if (!(lits == nil)) {
					return xaGtypResolveCont([]any{nth(1, fr), nth(2, fr), rargs, lits}, subst, rem, n)
				} else {
					return xaGtypResolveCont(xaGtrecResolvedFix([]any{nth(1, fr), nth(2, fr), rargs}), subst, rem, n)
				}
			} else {
				return xaGtypResolveEv(
					alHead(todo),
					subst,
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(todo), lits}, rem),
					n,
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypResolveEv(nth(3, fr), subst, alCons([]any{2, reverse(ndone), nth(4, fr)}, rem), n)
			} else {
				return xaGtypResolveEv(
					alHead(todo),
					subst,
					alCons([]any{1, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
					n,
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypResolveCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), subst, rem, n)
		} else if alEqual(kind, 3) {
			return xaGtypResolveEv(nth(1, fr), subst, alCons([]any{4, val}, rem), n)
		} else if alEqual(kind, 4) {
			return xaGtypResolveCont([]any{"u", nth(1, fr), val}, subst, rem, n)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			expl := nth(3, fr)
			if (todo == nil) {
				return xaGtypResolveCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					subst,
					rem,
					n,
				)
			} else {
				return xaGtypResolveEv(alHead(todo), subst, alCons([]any{5, ndone, alTail(todo), expl}, rem), n)
			}
		} else if alEqual(kind, 6) {
			return xaGtypResolveCont(xaGtypMkOptK(val, nth(1, fr)), subst, rem, n)
		} else if alEqual(kind, 7) {
			ndone := alCons(val, nth(4, fr))
			todo := nth(5, fr)
			if (todo == nil) {
				return xaGtypResolveCont([]any{nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)}, subst, rem, n)
			} else {
				return xaGtypResolveEv(
					alHead(todo),
					subst,
					alCons([]any{7, nth(1, fr), nth(2, fr), nth(3, fr), ndone, alTail(todo)}, rem),
					n,
				)
			}
		} else if alEqual(kind, 9) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			inf := nth(3, fr)
			if (todo == nil) {
				return xaGtypResolveCont(xaGtypMkOrKIn(reverse(ndone), inf, subst), subst, rem, n)
			} else {
				return xaGtypResolveEv(alHead(todo), subst, alCons([]any{9, ndone, alTail(todo), inf}, rem), n)
			}
		} else if alEqual(kind, 10) {
			return xaGtypResolveCont(
				func() any { if (nth(2, fr) == nil) { return func() any { if alEqual(nth(1, fr), "vec") { return []any{"g", "vec", []any{val}} }; return nth(1, fr) }() }; return xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)) }(),
				subst,
				rem,
				n,
			)
		} else if alEqual(kind, 11) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypResolveCont(xaGtypMkJa(reverse(ndone)), subst, rem, nth(3, fr))
			} else {
				return xaGtypResolveEv(alHead(todo), subst, alCons([]any{11, ndone, alTail(todo), nth(3, fr)}, rem), n)
			}
		} else {
			ndone := alCons(val, nth(2, fr))
			todo := nth(3, fr)
			if (todo == nil) {
				return xaGtypResolveCont(xaGtypMkH(nth(1, fr), reverse(ndone), nth(4, fr)), subst, rem, n)
			} else {
				return xaGtypResolveEv(
					alHead(todo),
					subst,
					alCons([]any{8, nth(1, fr), ndone, alTail(todo), nth(4, fr)}, rem),
					n,
				)
			}
		}
	}
}

// Deeply resolves every type term in a list under `subst`.
func xaGtypResolveList(xs any, subst any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaGtypResolveList(alTail(xs), subst, alCons(xaGtypResolveEval(alHead(xs), subst, nil), acc))
	}
}

// Explicit-stack pretty-printer formatting a generic/unifier/function/nullable/values/union type for diagnostics (bounded at 256 visited nodes).
func xaGtypFmtEval(tp any, subst any, kstk any) any {
	return xaGtypFmtEvalN(tp, subst, kstk, 0)
}

// Worker of `xa-gtyp-fmt-eval` threading visited-node budget `n`, truncating huge DAGs to `"..."` once `n > 256`.
func xaGtypFmtEvalN(tp any, subst any, kstk any, n any) any {
	if (n > 256) {
		return xaGtypFmtContN("...", subst, kstk, n)
	} else {
		d := xaGtypDeref(tp, subst)
		n1 := alWrap((n + 1))
		if (d == nil) {
			return xaGtypFmtContN("any", subst, kstk, n1)
		} else if alEqual(d, "__unk__") {
			return xaGtypFmtContN("unknown", subst, kstk, n1)
		} else if alEqual(d, "__het__") {
			return xaGtypFmtContN("mixed", subst, kstk, n1)
		} else if alEqual(d, "__err__") {
			return xaGtypFmtContN("?", subst, kstk, n1)
		} else if alEqual(d, "i64b") {
			return xaGtypFmtContN("int", subst, kstk, n1)
		} else if alTruthy(xaNtCodeP(d)) {
			return xaGtypFmtContN(xaNtCodeName(d), subst, kstk, n1)
		} else if stringp(d) {
			return xaGtypFmtContN(
				func() any { if alTruthy(xaSymLitP(d)) { return xaSymDisp(d) }; return d }(),
				subst,
				kstk,
				n1,
			)
		} else if (pairp(d) && alEqual(alHead(d), "uv")) {
			return xaGtypFmtContN("?", subst, kstk, n1)
		} else if (pairp(d) && alEqual(alHead(d), "tp")) {
			return xaGtypFmtContN(xaGtypTpFmtName(nth(1, d)), subst, kstk, n1)
		} else if (pairp(d) && alEqual(alHead(d), "h")) {
			return xaGtypFmtContN(alCat(nth(1, d), " (heterogeneous)"), subst, kstk, n1)
		} else if (pairp(d) && alEqual(alHead(d), "values")) {
			ts := nth(1, d)
			if pairp(ts) {
				return xaGtypFmtEvalN(alHead(ts), subst, alCons([]any{0, "values", "", alTail(ts)}, kstk), n1)
			} else {
				return xaGtypFmtContN("(values)", subst, kstk, n1)
			}
		} else if alTruthy(xaGtypOrP(d)) {
			ms := nth(1, d)
			return xaGtypFmtEvalN(alHead(ms), subst, alCons([]any{0, "or", "", alTail(ms)}, kstk), n1)
		} else if (pairp(d) && alEqual(alHead(d), "?")) {
			return xaGtypFmtEvalN(nth(1, d), subst, alCons([]any{5}, kstk), n1)
		} else if alTruthy(xaGtrecTermP(d)) {
			return xaGtypFmtContN(xaGtrecFmt(d, subst), subst, kstk, n1)
		} else if (pairp(d) &&
			alEqual(alHead(d), "g") &&
			alEqual(nth(1, d), "vec") &&
			pairp(nth(2, d)) &&
			(xaGtypDeref(alHead(nth(2, d)), subst) == nil) &&
			(!(xaNthSafe(3, d) == nil))) {
			return xaGtypFmtContN("vec", subst, kstk, n1)
		} else if (pairp(d) && (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) && pairp(nth(2, d))) {
			args := nth(2, d)
			return xaGtypFmtEvalN(alHead(args), subst, alCons([]any{0, nth(1, d), "", alTail(args)}, kstk), n1)
		} else if (pairp(d) && alEqual(alHead(d), "fn")) {
			fps := nth(1, d)
			fret := nth(2, d)
			feff := xaGtypFnEff(d)
			if (fps == nil) {
				return xaGtypFmtEvalN(fret, subst, alCons([]any{2, "", feff}, kstk), n1)
			} else {
				return xaGtypFmtEvalN(alHead(fps), subst, alCons([]any{1, "", alTail(fps), fret, feff}, kstk), n1)
			}
		} else if (pairp(d) && alEqual(alHead(d), "u")) {
			return xaGtypFmtEvalN(nth(1, d), subst, alCons([]any{3, nth(2, d)}, kstk), n1)
		} else if (pairp(d) && alEqual(alHead(d), "eff")) {
			return xaGtypFmtContN(xaGtypFmtEff(d), subst, kstk, n1)
		} else if alTruthy(xaGtypVnP(d)) {
			if alEqual(nth(1, d), "vec") {
				return xaGtypFmtEvalN(
					nth(2, d),
					subst,
					alCons([]any{6, "vec", xaVecnFmtLen(nth(3, d), subst)}, kstk),
					n1,
				)
			} else {
				return xaGtypFmtContN(
					alCat("(", alCat(nth(1, d), alCat(" ", alCat(xaVecnFmtLen(nth(3, d), subst), ")")))),
					subst,
					kstk,
					n1,
				)
			}
		} else {
			return xaGtypFmtContN("any", subst, kstk, n1)
		}
	}
}

// Continuation step of `xa-gtyp-fmt-eval-n` formatting `(Name Arg1 Arg2)`, `(? T)`, `(fn (A B) R [eff])`, and `(union A B)`.
func xaGtypFmtContN(val any, subst any, kstk any, n any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if (n > 256) {
			return xaGtypFmtContN("...", subst, rem, n)
		} else if alEqual(kind, 0) {
			nacc := alCat(nth(2, fr), alCat(" ", val))
			todo := nth(3, fr)
			if (todo == nil) {
				return xaGtypFmtContN(alCat("(", alCat(nth(1, fr), alCat(nacc, ")"))), subst, rem, n)
			} else {
				return xaGtypFmtEvalN(alHead(todo), subst, alCons([]any{0, nth(1, fr), nacc, alTail(todo)}, rem), n)
			}
		} else if alEqual(kind, 1) {
			cur := nth(1, fr)
			nacc := func() any { if alEqual(alLen(cur), 0) { return val }; return alCat(cur, alCat(" ", val)) }()
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypFmtEvalN(nth(3, fr), subst, alCons([]any{2, nacc, nth(4, fr)}, rem), n)
			} else {
				return xaGtypFmtEvalN(
					alHead(todo),
					subst,
					alCons([]any{1, nacc, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
					n,
				)
			}
		} else if alEqual(kind, 2) {
			feff := nth(2, fr)
			if ((feff == nil) || (alEqual(nth(1, feff), 0) && (nth(2, feff) == nil))) {
				return xaGtypFmtContN(alCat("(fn (", alCat(nth(1, fr), alCat(") ", alCat(val, ")")))), subst, rem, n)
			} else {
				return xaGtypFmtContN(
					alCat("(fn (", alCat(nth(1, fr), alCat(") ", alCat(val, alCat(" ", alCat(xaGtypFmtEff(feff), ")")))))),
					subst,
					rem,
					n,
				)
			}
		} else if alEqual(kind, 3) {
			return xaGtypFmtEvalN(nth(1, fr), subst, alCons([]any{4, val}, rem), n)
		} else if alEqual(kind, 4) {
			return xaGtypFmtContN(alCat("(union ", alCat(nth(1, fr), alCat(" ", alCat(val, ")")))), subst, rem, n)
		} else if alEqual(kind, 6) {
			return xaGtypFmtContN(
				alCat("(", alCat(nth(1, fr), alCat(" ", alCat(val, alCat(" ", alCat(nth(2, fr), ")")))))),
				subst,
				rem,
				n,
			)
		} else {
			return xaGtypFmtContN(alCat("(? ", alCat(val, ")")), subst, rem, n)
		}
	}
}

// Explicit-stack occurs check preventing cyclic/infinite unification bindings (bounded by 4x `xa-gtyp-size-lim` nodes).
func xaGtypOccursP(uid any, stk any, subst any) any {
	return xaGtypOccursN(uid, stk, subst, 0)
}

// Worker of `xa-gtyp-occurs-p` threading the visited-node count `n`.
func xaGtypOccursN(uid any, stk any, subst any, n any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		n1 := (n + 1)
		_c := xaGtypSizeChk(n1, (4 * xaGtypSizeLim()))
		if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			if alEqual(nth(1, t0), uid) {
				return true
			} else {
				return xaGtypOccursN(uid, rem, subst, n1)
			}
		} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
			s1 := xaRevPrepend(nth(2, t0), rem)
			lits := xaNthSafe(3, t0)
			s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
			return xaGtypOccursN(uid, s2, subst, n1)
		} else if (pairp(t0) && alEqual(alHead(t0), "h")) {
			lits := xaNthSafe(2, t0)
			return xaGtypOccursN(
				uid,
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
				n1,
			)
		} else if (pairp(t0) && alEqual(alHead(t0), "values")) {
			return xaGtypOccursN(uid, xaRevPrepend(nth(1, t0), rem), subst, n1)
		} else if alTruthy(xaGtypOrP(t0)) {
			return xaGtypOccursN(uid, xaRevPrepend(nth(1, t0), rem), subst, n1)
		} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
			return xaGtypOccursN(uid, alCons(nth(1, t0), rem), subst, n1)
		} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
			return xaGtypOccursN(uid, alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst, n1)
		} else if (pairp(t0) && alEqual(alHead(t0), "u")) {
			return xaGtypOccursN(uid, alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, n1)
		} else if alTruthy(xaGtypVnP(t0)) {
			return xaGtypOccursN(uid, alCons(nth(2, t0), alCons(nth(3, t0), rem)), subst, n1)
		} else if alTruthy(xaVlinP(t0)) {
			return xaGtypOccursN(uid, xaVluPushVars(nth(2, t0), rem), subst, n1)
		} else {
			return xaGtypOccursN(uid, rem, subst, n1)
		}
	}
}

// Zips two parallel type-argument lists onto the unification constraint stack.
func xaGtypPushPairs[A any, B any](xs []A, ys []B, stk XaCompAnaPairList[A, B]) XaCompAnaPairList[A, B] {
	if ((xs == nil) || (ys == nil)) {
		return stk
	} else {
		return xaGtypPushPairs(alTail(xs), alTail(ys), alCons(alCons(alHead(xs), alHead(ys)), stk))
	}
}

// Tests gradual compatibility between a parameterized container `("g"|"m" ctor args)` and a bare
// container base name (`vec`, `list`/`pair`, `map`, `pvec`, `future`, `tuple`).
func xaGtypGradualCompatP(g any, s string) bool {
	c := nth(1, g)
	if alEqual(c, "vec") {
		return alEqual(s, "vec")
	} else if alEqual(c, "tuple") {
		return alEqual(s, "vec")
	} else if alEqual(c, "list") {
		return (alEqual(s, "list") || alEqual(s, "pair"))
	} else if alEqual(c, "map") {
		return alEqual(s, "map")
	} else if alEqual(c, "pair") {
		return (alEqual(s, "pair") || alEqual(s, "list"))
	} else if alEqual(c, "pvec") {
		return alEqual(s, "pvec")
	} else if alEqual(c, "future") {
		return alEqual(s, "future")
	} else if alEqual(c, "pid") {
		return alEqual(s, "pid")
	} else {
		return nil
	}
}

// Tests gradual compatibility between a statically heterogeneous container `("h" ctor)` and a bare
// container base string (allowing `"pair"` for `"list"`).
func xaGtypHetCompatStrP(h any, s string) bool {
	c := nth(1, h)
	return (alEqual(c, s) || (alEqual(c, "list") && alEqual(s, "pair")))
}

// Tests whether a statically heterogeneous container `("h" ctor)` may unify with a parameterized type
// `("g" ctor args)`, permitting only unconstrained `any` (`nil`) element slots.
func xaGtypHetCompatGP(h any, g any, subst any) any {
	hc := nth(1, h)
	gc := nth(1, g)
	gargs := nth(2, g)
	if (alEqual(hc, gc) && alEqual(xaListLen(gargs), 1)) {
		return (xaGtypDeref(alHead(gargs), subst) == nil)
	} else if (alEqual(hc, "list") && alEqual(gc, "pair") && alEqual(xaListLen(gargs), 2)) {
		return ((xaGtypDeref(nth(0, gargs), subst) == nil) && (xaGtypDeref(nth(1, gargs), subst) == nil))
	} else {
		return nil
	}
}

// Type of a heterogeneous `(list ...)` literal: `("h" "list" ds)` records its distinct element types `ds` so
// the literal can still flow into a closed-union element type such as `(list (or i64 str))`. It stays
// element-less past `xa-gtyp-or-lim` distinct types or when an element type is not closed
// (`xa-gtyp-het-closed-p`), so `ds` never holds a variable, skolem or function type that the instantiation,
// generalization, erasure and effect-binding walkers would have to rewrite. An element-less literal still records
// the resolved element types owing a negative effect claim as `("h" "list" nil obl)`, so the list owes them too.
func xaGtypMkHetList(ts any, subst any) any {
	ds := xaGtypHetDistinct(ts, subst, nil, 0)
	if (ds == nil) {
		return xaGtypMkH("list", nil, xaGtypHetOblCollect(ts, subst, nil))
	} else {
		return []any{"h", "list", ds}
	}
}

// Heterogeneous container type `("h" ctor ds obl)` with recorded element types `ds` and obligated element types
// `obl` (`xa-gtyp-mk-het-list`), dropping empty trailing slots so a list owing nothing keeps its old shape.
func xaGtypMkH(ctor any, ds any, obl any) any {
	if pairp(obl) {
		return []any{"h", ctor, func() any { if pairp(ds) { return ds }; return nil }(), obl}
	} else if pairp(ds) {
		return []any{"h", ctor, ds}
	} else {
		return []any{"h", ctor}
	}
}

// Obligation slot (slot 3) of a heterogeneous type: the element types owing a negative effect claim, else nil.
func xaGtypHetObl(h any) any {
	o := xaNthSafe(3, h)
	if pairp(o) {
		return o
	} else {
		return nil
	}
}

// Distinct resolved element types of `ts` that owe a negative effect claim at any depth (`xa-gtyp-eff-claim-neg-p`,
// which reads a nested obligated list through its slot 3), appended to `acc`.
func xaGtypHetOblCollect(ts any, subst any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		d := xaGtypDeref(alHead(ts), subst)
		if alTruthy(xaGtypEffClaimNegP(d, subst)) {
			r := xaGtypResolveEval(d, subst, nil)
			return xaGtypHetOblCollect(
				alTail(ts),
				subst,
				func() any { if alTruthy(xaGtypOrMemberP(r, acc)) { return acc }; return alCons(r, acc) }(),
			)
		} else {
			return xaGtypHetOblCollect(alTail(ts), subst, acc)
		}
	}
}

// Union of two obligation slots (`xa-gtyp-het-obl`), keeping the order of `a` then the new members of `b`.
func xaGtypHetOblUnion(a any, b any) any {
	if (b == nil) {
		return a
	} else if alTruthy(xaGtypOrMemberP(alHead(b), a)) {
		return xaGtypHetOblUnion(a, alTail(b))
	} else {
		return xaGtypHetOblUnion(xaAppendFast(a, []any{alHead(b)}), alTail(b))
	}
}

// Collects the distinct (`equal`) dereferenced element types of a heterogeneous list literal, or `nil` once
// more than `xa-gtyp-or-lim` of them turn up or one of them is not closed.
func xaGtypHetDistinct(ts any, subst any, acc any, n any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		d := xaGtypDeref(alHead(ts), subst)
		if alTruthy(xaGtypOrMemberP(d, acc)) {
			return xaGtypHetDistinct(alTail(ts), subst, acc, n)
		} else if (n >= xaGtypOrLim()) {
			return nil
		} else if (xaGtypHetClosedP([]any{d}, subst, 0) == nil) {
			return nil
		} else {
			return xaGtypHetDistinct(alTail(ts), subst, alCons(d, acc), (n + 1))
		}
	}
}

// Explicit-stack test that a type term is closed and first-order within a 64-node budget: no gradual `any`,
// unbound unification variable, rigid skolem, generalized binding or function type (whose effects an
// effect-polymorphic callee would have to bind) at any depth. Bound variables are followed through `subst`.
func xaGtypHetClosedP(stk any, subst any, n any) any {
	if (stk == nil) {
		return true
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (n > 64) {
			return nil
		} else if (t0 == nil) {
			return nil
		} else if stringp(t0) {
			if (alEqual(t0, "fn") || alEqual(t0, "__het__")) {
				return nil
			} else {
				return xaGtypHetClosedP(rem, subst, (n + 1))
			}
		} else if (pairp(t0) == nil) {
			return nil
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			s1 := xaRevPrepend(nth(2, t0), rem)
			lits := xaNthSafe(3, t0)
			return xaGtypHetClosedP(
				func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }(),
				subst,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "h") && pairp(xaGtypHetObl(t0))) {
			return nil
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypHetClosedP(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypHetClosedP(xaRevPrepend(nth(1, t0), rem), subst, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypHetClosedP(alCons(nth(1, t0), rem), subst, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypHetClosedP(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, (n + 1))
		} else {
			return nil
		}
	}
}

// True when a heterogeneous list type records its element types. Only a literal (`xa-gtyp-mk-het-list`) or a
// branch join of two literals records them; a type-variable binding or a container-literal element join
// strips them (`xa-gtyp-strip-vec-tp`), so a recorded list always covers every element the value can hold.
func xaGtypHetListElemsP(h any) any {
	return (alEqual(nth(1, h), "list") && pairp(xaNthSafe(2, h)))
}

// Tests whether a dereferenced element type is a closed union or a nullable closed union.
func xaGtypOrElemTypeP(d any, subst any) any {
	return alOr(
		xaGtypOrP(d),
		func() any {
			return alAnd(
				pairp(d),
				func() any {
					return alAnd(alEqual(alHead(d), "?"), func() any { return xaGtypOrP(xaGtypDeref(nth(1, d), subst)) })
				},
			)
		},
	)
}

// True when a heterogeneous list literal type meets `(list E)` with a closed-union element `E`: the unifier
// then checks every recorded element type against `E` on its own (`(list 1 "a")` into `(list (or i64 str))`).
func xaGtypHetOrElemP(h any, g any, subst any) any {
	return alAnd(
		xaGtypHetListElemsP(h),
		func() any {
			return alAnd(
				alEqual(nth(1, g), "list"),
				func() any {
					return alAnd(
						alEqual(xaListLen(nth(2, g)), 1),
						func() any {
							return xaGtypOrElemTypeP(xaGtypDeref(alHead(nth(2, g)), subst), subst)
						},
					)
				},
			)
		},
	)
}

// Branch join of two heterogeneous list types: the result records the element types of both sides, or none
// when either side records none; then it owes the obligations of both sides (slot 3, or a side's own recorded
// obligated element types).
func xaGtypHetListJoin(h1 any, h2 any, subst any) any {
	if (alTruthy(xaGtypHetListElemsP(h1)) && alTruthy(xaGtypHetListElemsP(h2))) {
		return xaGtypMkHetList(xaAppendFast(nth(2, h1), nth(2, h2)), subst)
	} else {
		return xaGtypMkH(
			"list",
			nil,
			xaGtypHetOblUnion(xaGtypHetOwnObl(h1, subst), xaGtypHetOwnObl(h2, subst)),
		)
	}
}

// Obligations a heterogeneous type owes: its slot 3, or the obligated members of its recorded element types.
func xaGtypHetOwnObl(h any, subst any) any {
	return xaGtypHetOblUnion(xaGtypHetObl(h), xaGtypHetOblCollect(xaGtypHetElems(h), subst, nil))
}

// Element types a heterogeneous literal type `("h" ctor elems)` carries (one per literal slot or distinct closed
// set from `xa-gtyp-mk-het-list`), or `nil` when it carries none (an `append` result or non-closed element).
func xaGtypHetElems(h any) any {
	es := xaNthSafe(2, h)
	if pairp(es) {
		return es
	} else {
		return nil
	}
}

// Tests whether every rigid effect variable string in `evs1` appears in `evs2`.
func xaGtypEvarsSubsetP(evs1 any, evs2 any) any {
	if (evs1 == nil) {
		return true
	} else if pairp(alHead(evs1)) {
		return xaGtypEvarsSubsetP(alTail(evs1), evs2)
	} else if alTruthy(xaStrInListP(alHead(evs1), evs2)) {
		return xaGtypEvarsSubsetP(alTail(evs1), evs2)
	} else {
		return nil
	}
}

// Tests whether an effect variable list contains an instantiated call-site effect unification variable `("euv" ...)`.
func xaGtypEvarsHasEuvP(evs any) any {
	if (evs == nil) {
		return nil
	} else if (pairp(alHead(evs)) && alEqual(alHead(alHead(evs)), "euv")) {
		return true
	} else {
		return xaGtypEvarsHasEuvP(alTail(evs))
	}
}

