// [Alien pure view (go) | 113 fns, 0 structs | 30 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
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

// Skip the actor-state lookup below both non-tail stack limits.
func xaeDepthLimitP(d int64, genv []any) bool {
	return ((d >= 2500) && ((d >= 12000) || alTruthy(alAt(genv, 4))))
}

// Syncs unboxed depth `d` into genv slot 8 only when crossing from the fast `-d` evaluator into a cold helper.
func xaeSyncDepth(genv []any, d int64) []any {
	if (d == xaeGenvDepth(genv)) {
		return genv
	} else {
		return xaeGenvWithDepth(genv, d)
	}
}

// Restores original genv slot 8 after a cold helper returns `(values v ng)` from a depth-synced call.
func xaeUnsyncDepth(genv []any, gSync []any, ng []any) []any {
	if alEq(ng, gSync) {
		return genv
	} else {
		d0 := xaeGenvDepth(genv)
		if (d0 == xaeGenvDepth(ng)) {
			return ng
		} else {
			return xaeGenvWithDepth(ng, d0)
		}
	}
}

// Fast non-tail evaluation threading unboxed depth `d` without allocating a genv copy per subexpression.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalNtRawD(expr any, lenv any, genv any, d int64) any {
	if pairp(expr) {
		if alTruthy(xaeDepthLimitM(d, genv)) {
			return xaeRaise("Maximum recursion depth exceeded")
		} else {
			return xaeEvalRawD(expr, lenv, genv, alWrap((d + 1)))
		}
	} else {
		return xaeEvalRawD(expr, lenv, genv, d)
	}
}

// Non-tail evaluation: bounds native recursion depth (clean LispError instead of
// SIGSEGV) and isolates pending typed-return checks of the enclosing tail chain.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalNtRaw(expr any, lenv any, genv any) any {
	return xaeEvalNtRawD(expr, lenv, genv, xaeGenvDepth(genv))
}

// Fast single-value non-tail evaluation threading unboxed depth `d`, with inline 2-frame lexical hit fast path.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalNtD(expr any, lenv any, genv any, d int64) any {
	if symbolp(expr) {
		if (pairp(lenv) && alEq(alHead(alHead(lenv)), expr)) {
			return alValues(alTail(alHead(lenv)), genv)
		} else if (pairp(lenv) && pairp(alTail(lenv)) && alEq(alHead(alHead(alTail(lenv))), expr)) {
			return alValues(alTail(alHead(alTail(lenv))), genv)
		} else {
			v := xaeEnvLookup(expr, lenv, genv)
			return alValues(func() any { if alTruthy(functionp(v)) { return xaeChkNotTraitValue(expr, v) }; return v }(), genv)
		}
	} else if pairp(expr) {
		if alTruthy(xaeDepthLimitM(d, genv)) {
			return xaeRaise("Maximum recursion depth exceeded")
		} else {
			v, ng := xaeEvalRawD(expr, lenv, genv, alWrap((d + 1)))
			return alValues(xaeSingleM(v), ng)
		}
	} else {
		return alValues(expr, genv)
	}
}

// Evaluates atoms directly and truncates any multi-value expression result to its first value.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalNt(expr any, lenv any, genv any) any {
	return xaeEvalNtD(expr, lenv, genv, xaeGenvDepth(genv))
}

// Non-tail closure application from a builtin (pmap, xa-try, ...).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyNt(fn any, args any, genv any) (any, any) {
	d := xaeGenvDepth(genv)
	if alTruthy(xaeDepthLimitP(d, genv)) {
		return xaeRaise("Maximum recursion depth exceeded")
	} else {
		v, ng := xaeApplyTailD(fn, args, genv, alWrap((d + 1)))
		return xaeSingle(v), ng
	}
}

// Task boundary (pmap, pmap-vec, pfold, force, par-let): like the compiled runtime's task barrier a (return-val ...) inside a task body
// cannot unwind into the caller's catch-return; it raises "return-val outside catch-return" (a plain error) instead. This is a flag in
// the evaluator state (not a native catch-return record, so deep pmap recursion does not use up the catch-return table): set while a
// task body runs, cleared inside a catch-return of that body, checked by return-val. Like a compiled task, the body also starts with
// a fresh with-arena budget (the 64-level limit is per task, not inherited from the caller's open scopes).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyTask(fn any, args any, genv any) (any, any) {
	b0 := xaeGenvBarrier(genv)
	a0 := xaeGenvArenaDepth(genv)
	c0 := xaeGenvCaps(genv)
	v, ng := xaeApplyTail(
	fn,
	args,
	xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(genv, true), 0), 0),
)
	return v, xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(ng, b0), a0), c0)
}

// Applies a parallel-task body in non-tail position under both the recursion-depth cap and task barrier.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyTaskNt(fn any, args any, genv any) (any, any) {
	d := xaeGenvDepth(genv)
	if alTruthy(xaeDepthLimitP(d, genv)) {
		return xaeRaise("Maximum recursion depth exceeded")
	} else {
		v, ng := xaeApplyTask(fn, args, xaeGenvWithDepth(genv, alWrap((d + 1))))
		return xaeSingle(v), xaeGenvWithDepth(ng, d)
	}
}

// Evaluates an implicit progn body sequentially with explicit unboxed depth `d`, preserving tail position on the last form.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalSeqD(forms any, lenv any, genv any, d int64) any {
	if (forms == nil) {
		return alValues(nil, genv)
	} else if (alTail(forms) == nil) {
		return xaeEvalRawD(alHead(forms), lenv, genv, d)
	} else {
		_, ng := xaeEvalNtRawD(alHead(forms), lenv, genv, d)
		return xaeEvalSeqD(alTail(forms), lenv, ng, d)
	}
}

// Evaluates call arguments left-to-right in single-value non-tail context with unboxed depth `d`.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalArgsLoopD(exprs any, lenv any, genv any, d int64, acc any) any {
	if (exprs == nil) {
		return alValues(reverse(acc), genv)
	} else if pairp(exprs) {
		v, ng := xaeEvalNtD(alHead(exprs), lenv, genv, d)
		return xaeEvalArgsLoopD(alTail(exprs), lenv, ng, d, alCons(v, acc))
	} else {
		return xaeRaise("Malformed argument list")
	}
}

// Builds short (0..3) call argument lists directly with unboxed depth `d`, preserving left-to-right effects and errors.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalArgsD(exprs any, lenv any, genv any, d int64) any {
	if (exprs == nil) {
		return alValues(nil, genv)
	} else if pairp(exprs) {
		a, ng1 := xaeEvalNtD(alHead(exprs), lenv, genv, d)
		r1 := alTail(exprs)
		if (r1 == nil) {
			return alValues([]any{a}, ng1)
		} else if pairp(r1) {
			b, ng2 := xaeEvalNtD(alHead(r1), lenv, ng1, d)
			r2 := alTail(r1)
			if (r2 == nil) {
				return alValues([]any{a, b}, ng2)
			} else if pairp(r2) {
				c, ng3 := xaeEvalNtD(alHead(r2), lenv, ng2, d)
				r3 := alTail(r2)
				if (r3 == nil) {
					return alValues([]any{a, b, c}, ng3)
				} else {
					return xaeEvalArgsLoopD(r3, lenv, ng3, d, []any{c, b, a})
				}
			} else {
				return xaeRaise("Malformed argument list")
			}
		} else {
			return xaeRaise("Malformed argument list")
		}
	} else {
		return xaeRaise("Malformed argument list")
	}
}

// Parses a let/let* binding LHS (bare symbol or typed pair), validating any ! uniqueness annotation.
func xaeExtractBindLhs(lhs any) any {
	if symbolp(lhs) {
		return lhs
	} else if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs)) && (alTail(alTail(lhs)) == nil)) {
		_chk := xaeValidateTypeExprBangs(alHead(alTail(lhs)))
		return alHead(lhs)
	} else {
		return nil
	}
}

// Bind parallel let initializers against the original lexical scope, while building
// the body scope directly in reverse binding order. Duplicate names are case-insensitive.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalLetBndsD(bnds any, lenv any, genv any, d int64, bodyEnv XaeLenv, seen any, who any) any {
	if (bnds == nil) {
		return alValues(bodyEnv, genv)
	} else if pairp(bnds) {
		b := alHead(bnds)
		rest := alTail(bnds)
		if ((seen == nil) &&
			(rest == nil) &&
			pairp(b) &&
			symbolp(alHead(b)) &&
			(!(alHead(b) == nil)) &&
			pairp(alTail(b)) &&
			(alTail(alTail(b)) == nil)) {
			vsym := alHead(b)
			v, ng0 := xaeEvalNtD(alHead(alTail(b)), lenv, genv, d)
			return alValues(alCons(alCons(vsym, v), bodyEnv), xaeGenvMarkHotIf(vsym, ng0))
		} else {
			lhs := func() any { if pairp(b) { return alHead(b) }; return nil }()
			vsym := func() any { if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) { return func() any { if symbolp(lhs) { return lhs }; return xaeT21aExtractBindLhs(lhs, xaeGenvStructs(genv)) }() }; return nil }()
			if (!(vsym == nil)) {
				key := stringDowncase(alStr(vsym))
				if (alTruthy(seen) && alHas(seen, key)) {
					return xaeRaise(alCat("Duplicate binding ", alStr(vsym), " in ", who))
				} else {
					v, ng0 := xaeEvalNtD(alHead(alTail(b)), lenv, genv, d)
					ng1 := xaeGenvMarkHotIf(vsym, ng0)
					nextEnv := alCons(alCons(vsym, v), bodyEnv)
					if symbolp(lhs) {
						if (rest == nil) {
							return alValues(nextEnv, ng1)
						} else {
							return xaeEvalLetBndsD(
								rest,
								lenv,
								ng1,
								d,
								nextEnv,
								alPut(alOr(seen, func() any { return map[any]any{} }), key, true),
								who,
							)
						}
					} else {
						_, ng := xaeT12CheckTypedBinder(lhs, alCons(alCons(vsym, v), lenv), ng1, who)
						if (rest == nil) {
							return alValues(nextEnv, ng)
						} else {
							return xaeEvalLetBndsD(
								rest,
								lenv,
								ng,
								d,
								nextEnv,
								alPut(alOr(seen, func() any { return map[any]any{} }), key, true),
								who,
							)
						}
					}
				}
			} else {
				return xaeRaise(alCat("Invalid ", who, " binding: ", xaeFormatSexp(b)))
			}
		}
	} else {
		return xaeRaise(alCat("Malformed ", who, " bindings list"))
	}
}

// Evaluates sequential let* bindings left-to-right, fast-pathing plain untyped symbol binders.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalLetstarBndsD(bnds any, lenv any, genv any, d int64) any {
	if (bnds == nil) {
		return alValues(lenv, genv)
	} else if pairp(bnds) {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			lhs := alHead(b)
			vsym := func() any { if symbolp(lhs) { return lhs }; return xaeT21aExtractBindLhs(lhs, xaeGenvStructs(genv)) }()
			if (!(vsym == nil)) {
				v, ng0 := xaeEvalNtD(alHead(alTail(b)), lenv, genv, d)
				nlenv := alCons(alCons(vsym, v), lenv)
				ng1 := xaeGenvMarkHotIf(vsym, ng0)
				if symbolp(lhs) {
					return xaeEvalLetstarBndsD(alTail(bnds), nlenv, ng1, d)
				} else {
					_, ng2 := xaeT12CheckTypedBinder(lhs, nlenv, ng1, "let*")
					return xaeEvalLetstarBndsD(alTail(bnds), nlenv, ng2, d)
				}
			} else {
				return xaeRaise(alCat("Invalid let* binding: ", xaeFormatSexp(b)))
			}
		} else {
			return xaeRaise(alCat("Invalid let* binding: ", xaeFormatSexp(b)))
		}
	} else {
		return xaeRaise("Malformed let* bindings list")
	}
}

// Binds mv-let/bind target variables to positional multi-values, padding missing values with nil.
func xaeBindMvVars(vars XaeSymList, mvals []any, lenv XaeLenv) XaeLenv {
	if (vars == nil) {
		return lenv
	} else {
		v := alListHeadOr(mvals, nil)
		rm := func() any { if pairp(mvals) { return alTail(mvals) }; return nil }()
		return xaeBindMvVars(alTail(vars), rm, alCons(alCons(alHead(vars), v), lenv))
	}
}

// Checks whether a case key equals any datum in a clause's datum list.
func xaeCaseMatchList(key any, datums any) any {
	if (datums == nil) {
		return nil
	} else if pairp(datums) {
		if alTruthy(xaeEqual(key, alHead(datums))) {
			return true
		} else {
			return xaeCaseMatchList(key, alTail(datums))
		}
	} else {
		return xaeRaise("Malformed case datum list")
	}
}

// Validates that a case clause datum list is a proper list before matching.
func xaeCaseCheckDatums(ds any) any {
	if alTruthy(xaeCaseProperP(ds)) {
		return ds
	} else {
		return xaeRaise("Malformed case datum list")
	}
}

// Proper-list predicate specialized for validating case clause datum lists.
func xaeCaseProperP(ds any) any {
	if (ds == nil) {
		return true
	} else if pairp(ds) {
		return xaeCaseProperP(alTail(ds))
	} else {
		return nil
	}
}

// Detects disallowed f64 literals in a case clause head or datum list for AOT compiler parity.
func xaeCaseFloatKeyP(chd any) any {
	if f64p(chd) {
		return true
	} else if pairp(chd) {
		if f64p(alHead(chd)) {
			return true
		} else {
			return xaeCaseFloatKeyP(alTail(chd))
		}
	} else {
		return nil
	}
}

// Recognizes unshadowed t, else, or otherwise cond tests so shadowed variables still evaluate normally.
func xaeCondDefaultP(tst any, lenv any, genv any) any {
	if alEq(tst, true) {
		return (xaeLenvFind(true, lenv) == nil)
	} else if (alEq(tst, alSym("else")) || alEq(tst, alSym("otherwise"))) {
		return ((xaeLenvFind(tst, lenv) == nil) && (!(alHas(xaeGenvBindings(genv), tst))))
	} else {
		return nil
	}
}

// Preserve the task barrier for par-let and use the same parallel lexical binding rules as let; each binding runs as a
// task with a fresh with-arena budget.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalParLetBndsD(bnds any, lenv any, genv any, d int64) (any, any) {
	b0 := xaeGenvBarrier(genv)
	a0 := xaeGenvArenaDepth(genv)
	c0 := xaeGenvCaps(genv)
	bodyEnv, ng := xaeEvalLetBndsD(
	bnds,
	lenv,
	xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(genv, true), 0), 0),
	d,
	lenv,
	nil,
	"par-let",
)
	return bodyEnv, xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(ng, b0), a0), c0)
}

// Evaluates a catch-return block, clearing the task barrier inside and restoring depth/type-check/barrier/arena state on exit.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCatch(body any, lenv any, genv any) (any, any) {
	d0 := xaeGenvDepth(genv)
	c0 := xaeGenvChk(genv)
	b0 := xaeGenvBarrier(genv)
	a0 := xaeGenvArenaDepth(genv)
	caught := alCatchReturn(func() any {
		v, ng := xaeEvalNtRaw(alCons(alSym("progn"), body), lenv, xaeGenvWithBarrier(genv, nil))
		return []any{xaeOkSentinel, v, ng}
	})
	if (vecp(caught) &&
		(alLen(caught) == 3) &&
		(alEq(alAt(caught, 0), xaeOkSentinel) || alEq(alAt(caught, 0), xaeRetSentinel))) {
		return alAt(caught, 1), xaeGenvWithArenaDepth(
			xaeGenvWithBarrier(xaeGenvWithChk(xaeGenvWithDepth(alAt(caught, 2), d0), c0), b0),
			a0,
		)
	} else {
		alReturnVal(caught)
	}
}

// Evaluates a with-arena body non-tail with explicit depth `d`, enforcing the 64-level nesting limit and restoring depth on exit.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalWithArenaD(args any, lenv any, genv any, d int64) (any, any) {
	ad := xaeGenvArenaDepth(genv)
	if (ad >= 64) {
		return xaeRaiseNonl("with-arena nesting depth exceeded")
	} else {
		deeper := xaeGenvWithArenaDepth(genv, alWrap((ad + 1)))
		v, ng := xaeEvalSeqD(args, lenv, deeper, d)
		return v, func() any { if alEq(ng, deeper) { return genv }; return xaeGenvWithArenaDepth(ng, ad) }()
	}
}

// Binds positional call arguments to parameter names while enforcing exact arity.
func xaeBindParamsLoop(params XaeSymList, args []any, lenv XaeLenv, fnName any, nDone int64) XaeLenv {
	if (params == nil) {
		if (args == nil) {
			return lenv
		} else {
			return xaeRaiseArity(fnName, nDone, alWrap((nDone + xaeProperListLenLoop(args, 0))))
		}
	} else if (args == nil) {
		return xaeRaiseArity(fnName, alWrap((nDone + xaeProperListLenLoop(params, 0))), nDone)
	} else {
		return xaeBindParamsLoop(
			alTail(params),
			alTail(args),
			alCons(alCons(alHead(params), alHead(args)), lenv),
			fnName,
			alWrap((nDone + 1)),
		)
	}
}

// Splits call arguments at fixed-param count k, packing any trailing arguments into one final list
// and raising a minimum-arity error when fewer than k arguments are supplied.
func xaePackRestArgsLoop(args []any, k int64, i int64, acc []any, fnName any) []any {
	if (i >= k) {
		return xaeRevAppend(acc, []any{args})
	} else if (args == nil) {
		return xaeRaiseArityMin(fnName, k, i)
	} else {
		return xaePackRestArgsLoop(alTail(args), k, alWrap((i + 1)), alCons(alHead(args), acc), fnName)
	}
}

// Packs trailing arguments of a variadic &rest call into the final positional slot after k fixed args.
func xaePackRestArgs(args []any, k int64, fnName any) []any {
	if (k == 0) {
		return []any{args}
	} else {
		return xaePackRestArgsLoop(args, k, 0, nil, fnName)
	}
}

// Identifies apply targets exempt from the 1030-argument cap: the variadic builtins (+, *, list, vec,
// append, string-append, cat) and any &rest callee, whose arguments collapse into the single packed rest
// slot before the call, exactly as the compiled front end packs them.
func xaeLargeApplyBuiltinP(fn any) bool {
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return nil
	} else {
		desc := fn()
		if alEq(alAt(desc, 0), alSym("xae-builtin")) {
			bn := alAt(desc, 1)
			return (alEq(bn, alSym("+")) ||
				alEq(bn, alSym("*")) ||
				alEq(bn, alSym("list")) ||
				alEq(bn, alSym("vec")) ||
				alEq(bn, alSym("append")) ||
				alEq(bn, alSym("string-append")) ||
				alEq(bn, alSym("cat")))
		} else if alEq(alAt(desc, 0), alSym("xae-clo")) {
			return (alVecGetOr(desc, 12, -1) >= 0)
		} else {
			return nil
		}
	}
}

// Extracts the display name of an apply target for argument-limit mismatch diagnostics.
func xaeCalleeApplyName(fn XaeCallable) string {
	desc := fn()
	if alEq(alAt(desc, 0), alSym("xae-clo")) {
		return xaeArityDisplayName(alAt(desc, 5))
	} else if alEq(alAt(desc, 0), alSym("xae-raw-ctor")) {
		return xaeArityDisplayName(alAt(desc, 6))
	} else {
		return "function"
	}
}

// Raises the compiled-runtime-parity error when apply exceeds 1030 arguments on a non-exempt callable.
func xaeRaiseApplyLimit(fn any) any {
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return xaeRaise("Not callable")
	} else {
		return xaeRaise(alCat("Arity mismatch: apply of ", xaeCalleeApplyName(fn), " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)"))
	}
}

// Validates the final apply list argument is proper, checking the 1030-arg cap lazily only if length reaches 1031.
func xaeWalkApplyTail(cur any, cnt int64, fn any) any {
	if (cur == nil) {
		return cnt
	} else if pairp(cur) {
		ncnt := alWrap((cnt + 1))
		if (ncnt == 1031) {
			if alTruthy(xaeLargeApplyBuiltinP(fn)) {
				return xaeWalkApplyTailUnbounded(alTail(cur), ncnt)
			} else {
				return xaeRaiseApplyLimit(fn)
			}
		} else {
			return xaeWalkApplyTail(alTail(cur), ncnt, fn)
		}
	} else {
		return xaeRaise(alCat("apply expects a proper list as its last argument, got ", xaeTypeName(cur)))
	}
}

// Validates properness of an apply tail list beyond 1030 args for exempt variadic builtins.
func xaeWalkApplyTailUnbounded(cur any, cnt int64) any {
	if (cur == nil) {
		return cnt
	} else if pairp(cur) {
		return xaeWalkApplyTailUnbounded(alTail(cur), alWrap((cnt + 1)))
	} else {
		return xaeRaise(alCat("apply expects a proper list as its last argument, got ", xaeTypeName(cur)))
	}
}

// Flattens apply's prefix arguments with its validated final list, fast-pathing 0 and 1 prefix args.
func xaeFlattenApplyArgs(fn any, xs any, acc any, npfx int64) any {
	if (alTail(xs) == nil) {
		lastL := alHead(xs)
		_chk0 := func() any { if ((npfx > 1030) && (!alTruthy(xaeLargeApplyBuiltinP(fn)))) { return xaeRaiseApplyLimit(fn) }; return nil }()
		_tot := func() any { if (npfx > 1030) { return xaeWalkApplyTailUnbounded(lastL, npfx) }; return xaeWalkApplyTail(lastL, npfx, fn) }()
		if (acc == nil) {
			return lastL
		} else if (alTail(acc) == nil) {
			return alCons(alHead(acc), lastL)
		} else {
			return xaeRevAppend(acc, lastL)
		}
	} else {
		return xaeFlattenApplyArgs(fn, alTail(xs), alCons(alHead(xs), acc), alWrap((npfx + 1)))
	}
}

// Evaluates requires or ensures contract predicates under --check-contracts, raising on any falsy clause.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCheckContractList(exprs any, lenv any, genv any, kind any, cname any) (any, any) {
	if (exprs == nil) {
		return true, genv
	} else {
		e := alHead(exprs)
		v, ng := xaeEvalNt(e, lenv, genv)
		if alTruthy(v) {
			return xaeCheckContractList(alTail(exprs), lenv, ng, kind, cname)
		} else {
			return xaeRaise(alCat("Contract violation (", kind, ") in ", cname, ": ", xaeFormatSexp(e)))
		}
	}
}

// Evaluates decreases termination measures under --check-contracts, requiring non-negative integer values.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCheckDecreasesList(exprs any, lenv any, genv any, cname any) (any, any) {
	if (exprs == nil) {
		return true, genv
	} else {
		e := alHead(exprs)
		v, ng := xaeEvalNt(e, lenv, genv)
		if (numberp(v) && (v >= 0)) {
			return xaeCheckDecreasesList(alTail(exprs), lenv, ng, cname)
		} else {
			return xaeRaise(alCat("Contract violation (decreases) in ", cname, ": ", xaeFormatSexp(e)))
		}
	}
}

// Fast-path parameter binder for 0, 1, 2, and 3 positional args before falling back to xae-bind-params-loop.
func xaeBindParamsFast(params XaeSymList, args []any, lenv XaeLenv, fnName any) XaeLenv {
	if (params == nil) {
		if (args == nil) {
			return lenv
		} else {
			return xaeBindParamsLoop(params, args, lenv, fnName, 0)
		}
	} else if (args == nil) {
		return xaeBindParamsLoop(params, args, lenv, fnName, 0)
	} else if (alTail(params) == nil) {
		if (alTail(args) == nil) {
			return alCons(alCons(alHead(params), alHead(args)), lenv)
		} else {
			return xaeBindParamsLoop(params, args, lenv, fnName, 0)
		}
	} else if (alTail(args) == nil) {
		return xaeBindParamsLoop(params, args, lenv, fnName, 0)
	} else if (alTail(alTail(params)) == nil) {
		if (alTail(alTail(args)) == nil) {
			return alCons(alCons(alHead(alTail(params)), alHead(alTail(args))), alCons(alCons(alHead(params), alHead(args)), lenv))
		} else {
			return xaeBindParamsLoop(params, args, lenv, fnName, 0)
		}
	} else if (alTail(alTail(args)) == nil) {
		return xaeBindParamsLoop(params, args, lenv, fnName, 0)
	} else if (alTail(alTail(alTail(params))) == nil) {
		if (alTail(alTail(alTail(args))) == nil) {
			return alCons(alCons(alHead(alTail(alTail(params))), alHead(alTail(alTail(args)))), alCons(alCons(alHead(alTail(params)), alHead(alTail(args))), alCons(alCons(alHead(params), alHead(args)), lenv)))
		} else {
			return xaeBindParamsLoop(params, args, lenv, fnName, 0)
		}
	} else {
		return xaeBindParamsLoop(params, args, lenv, fnName, 0)
	}
}

// Dispatches the hottest pure builtins directly without syncing depth into genv, falling back to xae-dispatch-builtin.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeDispatchBuiltinD(bname AlSym, argVals any, genv any, d int64) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("="):
		return alValues(xaeBNumEq(argVals, genv), genv)
	case alSym("-"):
		return alValues(xaeBSub(argVals, genv), genv)
	case alSym("+"):
		return alValues(xaeBAdd(argVals, genv), genv)
	case alSym("*"):
		return alValues(xaeBMul(argVals, genv), genv)
	case alSym("cons"):
		return alValues(xaeBCons(argVals, genv), genv)
	case alSym("car"):
		return alValues(xaeBCar(argVals, genv), genv)
	case alSym("cdr"):
		return alValues(xaeBCdr(argVals, genv), genv)
	case alSym("list"):
		return alValues(xaeBList(argVals, genv), genv)
	case alSym("null"):
		return alValues(xaeBNull(argVals, genv), genv)
	case alSym("not"):
		return alValues(xaeBNot(argVals, genv), genv)
	case alSym("eq"):
		return alValues(xaeBEq(argVals, genv), genv)
	case alSym("<"):
		return alValues(xaeBLt(argVals, genv), genv)
	case alSym(">"):
		return alValues(xaeBGt(argVals, genv), genv)
	case alSym("<="):
		return alValues(xaeBLe(argVals, genv), genv)
	case alSym(">="):
		return alValues(xaeBGe(argVals, genv), genv)
	case alSym("fx+"):
		return alValues(xaeBFxAdd(argVals, genv), genv)
	case alSym("fx-"):
		return alValues(xaeBFxSub(argVals, genv), genv)
	case alSym("fx*"):
		return alValues(xaeBFxMul(argVals, genv), genv)
	case alSym("fx="):
		return alValues(xaeBFxEq(argVals, genv), genv)
	case alSym("fx<"):
		return alValues(xaeBFxLt(argVals, genv), genv)
	case alSym("fx>"):
		return alValues(xaeBFxGt(argVals, genv), genv)
	case alSym("fx<="):
		return alValues(xaeBFxLe(argVals, genv), genv)
	case alSym("fx>="):
		return alValues(xaeBFxGe(argVals, genv), genv)
	case alSym("pairp"):
		return alValues(xaeBPairp(argVals, genv), genv)
	case alSym("equal"):
		return alValues(xaeBEqual(argVals, genv), genv)
	case alSym("cadr"):
		return alValues(xaeBCadr(argVals, genv), genv)
	case alSym("cddr"):
		return alValues(xaeBCddr(argVals, genv), genv)
	case alSym("mod"):
		return alValues(xaeBMod(argVals, genv), genv)
	case alSym("get"), alSym("map-get"):
		return alValues(xaeBMapGet(argVals, genv), genv)
	case alSym("put"):
		return alValues(xaeBPut(argVals, genv), genv)
	case alSym("map-put"):
		return alValues(xaeBMapPut(argVals, genv), genv)
	case alSym("numberp"), alSym("integerp"):
		return alValues(xaeBNumberp(argVals, genv), genv)
	case alSym("symbolp"):
		return alValues(xaeBSymbolp(argVals, genv), genv)
	default:
		gSync := xaeSyncDepth(genv, d)
		v, ng := xaeDispatchBuiltin(bname, argVals, gSync)
		return alValues(v, xaeUnsyncDepth(genv, gSync, ng))
	}
}

// Applies an interpreted closure under its narrowed capability context: when the closure's declared capabilities
// narrow the running context, the call runs in the narrowed context and the caller's is restored on return (a
// non-tail frame, at most one per distinct narrowing along a call chain since contexts only shrink); otherwise it
// stays a tail call.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyCloCapsD(desc any, argVals any, genv any, d int64) (any, any) {
	dc := func() any { if (alLen(desc) > 13) { return alAt(desc, 13) }; return -1 }()
	if (alTruthy(fixnump(dc)) && (dc < 0)) {
		return xaeApplyCloD(desc, argVals, genv, d)
	} else {
		ctx := func() any { if (alLen(genv) > 18) { return alAt(genv, 18) }; return 767 }()
		nctx := xaeCapsNarrow(
			ctx,
			func() any { if alTruthy(fixnump(dc)) { return dc }; return xaeCapsResolve(dc, argVals, genv) }(),
		)
		if (nctx == ctx) {
			return xaeApplyCloD(desc, argVals, genv, d)
		} else {
			res, ng := xaeApplyCloD(desc, argVals, alPut(genv, 18, nctx), d)
			return res, alPut(ng, 18, ctx)
		}
	}
}

// Tail-applies a decoded callable descriptor `desc` with explicit unboxed depth `d`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyDescD(desc any, argVals any, genv any, d int64) any {
	kind := alAt(desc, 0)
	if alEq(kind, alSym("xae-clo")) {
		return xaeApplyCloCapsD(desc, argVals, genv, d)
	} else {
		return xaeApplyDescOtherD(kind, desc, argVals, genv, d)
	}
}

// Applies an interpreted closure: fast-paths untyped and plain-typed same-env defs before general guards/contracts.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyCloD(desc any, argVals any, genv any, d int64) any {
	params := alAt(desc, 1)
	body := alAt(desc, 2)
	clenv := alAt(desc, 3)
	cgenv := alAt(desc, 4)
	cname := alAt(desc, 5)
	flags := alAt(desc, 11)
	sameEnv := alEq(alAt(cgenv, 7), alAt(genv, 7))
	if ((flags == 0) && alTruthy(sameEnv)) {
		callLenv := xaeBindParamsFast(params, argVals, clenv, cname)
		if (pairp(body) && (alTail(body) == nil)) {
			return xaeEvalRawD(alHead(body), callLenv, genv, d)
		} else {
			return xaeEvalSeqD(body, callLenv, genv, d)
		}
	} else if (alTruthy(sameEnv) && ((flags & -135) == 0)) {
		callLenv := xaeBindParamsFast(params, argVals, clenv, cname)
		if (!((flags & 2) == 0)) {
			xaeCheckPtypes(alAt(desc, 9), argVals, alAt(genv, 5), cname)
		}
		return xaeCallTypedBodyD(body, callLenv, genv, flags, alAt(desc, 10), cname, d)
	} else {
		reqs := alAt(desc, 6)
		ens := alAt(desc, 7)
		decs := alAt(desc, 8)
		ptypes := alAt(desc, 9)
		rawRt := alAt(desc, 10)
		useGenv0 := func() any {
			if alTruthy(sameEnv) {
				return genv
			} else {
				return xaeGenvWithCaps(
					xaeGenvWithArenaDepth(
						xaeGenvWithNestTry(
							xaeGenvWithTryDepth(
								xaeGenvWithBarrier(xaeGenvWithDepth(cgenv, d), xaeGenvBarrier(genv)),
								xaeGenvTryDepth(genv),
							),
							xaeGenvNestTry(genv),
						),
						xaeGenvArenaDepth(genv),
					),
					xaeGenvCaps(genv),
				)
			}
		}()
		useGenv := func() any { if ((!((flags & 32) == 0)) && (alAt(useGenv0, 16) == 0)) { return alPut(useGenv0, 16, 1) }; return useGenv0 }()
		chkCtr := xaeGenvCtr(useGenv)
		hasRt := (!((flags & 4) == 0))
		hasLg := (!((flags & 64) == 0))
		effArgs := func() any { if ((flags & 16) == 0) { return argVals }; return xaePackRestArgs(argVals, alAt(desc, 12), cname) }()
		callLenv := xaeBindParamsFast(params, effArgs, clenv, cname)
		_ptchk := func() any {
			if (!((flags & 2) == 0)) {
				if ((flags & 8) == 0) {
					xaeCheckPtypes(ptypes, effArgs, alAt(useGenv, 5), cname)
					if alTruthy(hasLg) {
						return xaeT21CheckEntryGuards(ptypes, rawRt, effArgs, cname)
					} else {
						return true
					}
				} else {
					return xaeCheckLamPtypes(params, ptypes, effArgs, alAt(useGenv, 5))
				}
			} else {
				return nil
			}
		}()
		rt := func() any { if (alTruthy(hasRt) && alTruthy(hasLg) && ((flags & 8) == 0)) { return xaeT21RtLenvar(rawRt, ptypes, effArgs) }; return rawRt }()
		if (((chkCtr == nil) || ((flags & 1) == 0)) && alTruthy(sameEnv)) {
			if alTruthy(hasRt) {
				return xaeEvalSeqRtD(body, callLenv, useGenv, rt, cname, d)
			} else {
				return xaeEvalSeqD(body, callLenv, useGenv, d)
			}
		} else {
			gSync := xaeSyncDepth(useGenv, d)
			_, ng1 := func() any { if ((reqs == nil) || (chkCtr == nil)) { return alValues(true, gSync) }; return xaeCheckContractList(reqs, callLenv, gSync, "requires", cname) }()
			_, ng2 := func() any { if ((decs == nil) || (chkCtr == nil)) { return alValues(true, ng1) }; return xaeCheckDecreasesList(decs, callLenv, ng1, cname) }()
			if ((ens == nil) || (chkCtr == nil)) {
				if alTruthy(sameEnv) {
					ng2u := xaeUnsyncDepth(useGenv, gSync, ng2)
					if alTruthy(hasRt) {
						return xaeEvalSeqRtD(body, callLenv, ng2u, rt, cname, d)
					} else {
						return xaeEvalSeqD(body, callLenv, ng2u, d)
					}
				} else {
					res, _ := func() any { if alTruthy(hasRt) { return xaeEvalSeqRtD(body, callLenv, ng2, rt, cname, d) }; return xaeEvalSeqD(body, callLenv, ng2, d) }()
					return alValues(res, genv)
				}
			} else {
				res, ng3 := func() any { if alTruthy(hasRt) { return xaeEvalSeqRtD(body, callLenv, ng2, rt, cname, d) }; return xaeEvalSeqD(body, callLenv, ng2, d) }()
				ensLenv := xaeT12BindEnsResults(res, callLenv)
				_, ng4 := xaeCheckContractList(ens, ensLenv, ng3, "ensures", cname)
				return alValues(res, func() any { if alTruthy(sameEnv) { return xaeUnsyncDepth(useGenv, gSync, ng4) }; return genv }())
			}
		}
	}
}

// Tail-applies a builtin, raw constructor or trait dispatcher descriptor.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyDescOtherD(kind any, desc any, argVals any, genv any, d int64) any {
	if alEq(kind, alSym("xae-builtin")) {
		bname := alAt(desc, 1)
		if alEq(bname, alSym("funcall")) {
			if (argVals == nil) {
				return xaeRaiseArityMin("funcall", 1, 0)
			} else {
				return xaeApplyTailD(alHead(argVals), alTail(argVals), genv, d)
			}
		} else if alEq(bname, alSym("apply")) {
			if ((argVals == nil) || (alTail(argVals) == nil)) {
				return xaeRaiseArityMin("apply", 2, xaeProperListLenLoop(argVals, 0))
			} else {
				return xaeApplyTailD(
					alHead(argVals),
					xaeFlattenApplyArgs(alHead(argVals), alTail(argVals), nil, 0),
					genv,
					d,
				)
			}
		} else {
			return xaeDispatchBuiltinD(bname, argVals, genv, d)
		}
	} else if alEq(kind, alSym("xae-raw-ctor")) {
		params := alAt(desc, 1)
		tag := alAt(desc, 2)
		rkind := alAt(desc, 3)
		ptypes := alAt(desc, 4)
		cgenv := alAt(desc, 5)
		cname := alAt(desc, 6)
		reqs := alAt(desc, 7)
		sameEnv := alEq(xaeGenvId(cgenv), xaeGenvId(genv))
		smap := xaeGenvStructs(func() any { if alTruthy(sameEnv) { return genv }; return cgenv }())
		clenv := xaeBindParamsFast(params, argVals, nil, cname)
		if (!(ptypes == nil)) {
			xaeCheckPtypes(ptypes, argVals, smap, cname)
		}
		_, ng := func() any { if ((reqs == nil) || (xaeGenvCtr(genv) == nil)) { return alValues(true, genv) }; return xaeCheckContractList(reqs, clenv, genv, "requires", cname) }()
		return alValues(xaeMakeRawStruct(rkind, alApply(vec, alCons(tag, argVals))), ng)
	} else if alEq(kind, alSym("xae-trait-disp")) {
		tr := alAt(desc, 1)
		m := alAt(desc, 2)
		self := alAt(desc, 3)
		ar := alAt(desc, 4)
		n := xaeProperListLenLoop(argVals, 0)
		if (!(n == ar)) {
			return xaeRaise(alCat("Type error: trait method ", m, " expects ", alStr(ar), " arguments"))
		} else {
			smap := alAt(genv, 5)
			trec := alGet(smap, func() any { if (alLen(desc) > 5) { return alAt(desc, 5) }; return xaeTraitKey(tr) }())
			if ((self == 0) && pairp(argVals) && alTruthy(xaeT18bDynValP(alHead(argVals)))) {
				return xaeT18bDispDyn(alHead(argVals), tr, m, argVals, smap, genv, d)
			} else if ((!(trec == nil)) && alTruthy(xaeT15MpTraitP(trec))) {
				return xaeT15DispMp(trec, tr, m, argVals, smap, genv, d)
			} else {
				sv := nth(self, argVals)
				rty := xaeTraitDispKeyTrec(trec, tr, m, self, argVals, smap)
				ty := func() any { if (rty == nil) { return xaeTraitValTyname(sv, smap) }; return rty }()
				impl := func() any { if (rty == nil) { return nil }; return xaeLookupImpl(tr, ty, smap) }()
				if (impl == nil) {
					return xaeRaise(alCat("Type error: type ", ty, " does not implement trait ", tr, " (calling trait method ", m, ")"))
				} else {
					msym := func() any { if (alLen(desc) > 6) { return alAt(desc, 6) }; return alSym(m) }()
					fn := func() any { if (alGet(impl, msym) == nil) { return nil }; return alGet(alAt(genv, 0), xaeImplFnSym(tr, ty, m)) }()
					if (!alTruthy(functionp(fn))) {
						return xaeRaise(alCat("Type error: impl of trait ", tr, " for type ", ty, " defines no method ", m))
					} else {
						_at := xaeTraitChkArgTysTrec(trec, tr, m, ty, argVals, smap)
						return xaeApplyTailD(fn, argVals, genv, d)
					}
				}
			}
		}
	} else {
		return xaeRaise("Not callable")
	}
}

// Tail-applies builtins or interpreted closures with explicit unboxed depth `d` and single descriptor lookup.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyTailD(fn any, argVals any, genv any, d int64) any {
	if (!alTruthy(functionp(fn))) {
		return xaeRaise("Not callable")
	} else {
		return xaeApplyDescD(fn(), argVals, genv, d)
	}
}

// Inlines the tail entry for a plain closure body, constructing its frame only once.
// macro
func xaeCallPlainBody(body any, frame any, genv any, depth any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("body#"), alUnquote(body)), alList(alSym("frame#"), alUnquote(frame))), alList(alSym("if"), alList(alSym("and"), alList(alSym("pairp"), alSym("body#")), alList(alSym("null"), alList(alSym("cdr"), alSym("body#")))), alList(alSym("xae-eval-raw-d"), alList(alSym("car"), alSym("body#")), alSym("frame#"), alUnquote(genv), alUnquote(depth)), alList(alSym("xae-eval-seq-d"), alSym("body#"), alSym("frame#"), alUnquote(genv), alUnquote(depth)))))
}

// Evaluates argument expressions before applying a descriptor through the general call path.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCallArgsD(desc any, args any, lenv any, genv any, d int64) any {
	argVals, ng := xaeEvalArgsD(args, lenv, genv, d)
	return xaeApplyDescD(desc, argVals, ng, d)
}

// Walks the paired formal/actual spines up to four slots before any operand is evaluated.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCallPlainD(desc any, args any, lenv any, genv any, d int64) any {
	params := alAt(desc, 1)
	body := alAt(desc, 2)
	clenv := alAt(desc, 3)
	if ((params == nil) && (args == nil)) {
		return xaeCallPlainBody(body, clenv, genv, d)
	} else if (!(pairp(params) && pairp(args))) {
		return xaeEvalCallArgsD(desc, args, lenv, genv, d)
	} else {
		p1 := alTail(params)
		a1 := alTail(args)
		if ((p1 == nil) && (a1 == nil)) {
			v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
			return xaeCallPlainBody(body, alCons(alCons(alHead(params), v0), clenv), ng1, d)
		} else if (!(pairp(p1) && pairp(a1))) {
			return xaeEvalCallArgsD(desc, args, lenv, genv, d)
		} else {
			p2 := alTail(p1)
			a2 := alTail(a1)
			if ((p2 == nil) && (a2 == nil)) {
				v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
				v1, ng2 := xaeEvalNtD(alHead(a1), lenv, ng1, d)
				return xaeCallPlainBody(
					body,
					alCons(alCons(alHead(p1), v1), alCons(alCons(alHead(params), v0), clenv)),
					ng2,
					d,
				)
			} else if (!(pairp(p2) && pairp(a2))) {
				return xaeEvalCallArgsD(desc, args, lenv, genv, d)
			} else {
				p3 := alTail(p2)
				a3 := alTail(a2)
				if ((p3 == nil) && (a3 == nil)) {
					v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
					v1, ng2 := xaeEvalNtD(alHead(a1), lenv, ng1, d)
					v2, ng3 := xaeEvalNtD(alHead(a2), lenv, ng2, d)
					return xaeCallPlainBody(
						body,
						alCons(alCons(alHead(p2), v2), alCons(alCons(alHead(p1), v1), alCons(alCons(alHead(params), v0), clenv))),
						ng3,
						d,
					)
				} else if (pairp(p3) && (alTail(p3) == nil) && pairp(a3) && (alTail(a3) == nil)) {
					v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
					v1, ng2 := xaeEvalNtD(alHead(a1), lenv, ng1, d)
					v2, ng3 := xaeEvalNtD(alHead(a2), lenv, ng2, d)
					v3, ng4 := xaeEvalNtD(alHead(a3), lenv, ng3, d)
					return xaeCallPlainBody(
						body,
						alCons(alCons(alHead(p3), v3), alCons(alCons(alHead(p2), v2), alCons(alCons(alHead(p1), v1), alCons(alCons(alHead(params), v0), clenv)))),
						ng4,
						d,
					)
				} else {
					return xaeEvalCallArgsD(desc, args, lenv, genv, d)
				}
			}
		}
	}
}

// Fast typed body entry for `xae-call-typed-d` avoiding genv slot-10 copies when bit 7 (`no-tc`) is set,
// hot builtins are unshadowed, and no enclosing tail-return check frame matches the current depth.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCallTypedBodyD(body any, frame any, genv any, flags int64, rt any, cname any, d int64) any {
	if ((flags & 4) == 0) {
		return xaeCallPlainBody(body, frame, genv, d)
	} else if ((!((flags & 128) == 0)) &&
		(alAt(genv, 16) == 0) &&
		alTruthy(func() any {
			cur := alAt(genv, 10)
			return ((cur == nil) || (!(alHead(cur) == d)))
		}())) {
		if alTruthy(xaeDepthLimitM(d, genv)) {
			return xaeRaise("Maximum recursion depth exceeded")
		} else {
			res, ng := func() any { if (pairp(body) && (alTail(body) == nil)) { return xaeEvalRawD(alHead(body), frame, genv, alWrap((d + 1))) }; return xaeEvalSeqD(body, frame, genv, alWrap((d + 1))) }()
			return alValues(func() any { if (alEq(rt, 1) && alTruthy(fixnump(res))) { return res }; return xaeCheckRets([]any{rt}, res, alAt(ng, 5), cname) }(), ng)
		}
	} else {
		return xaeEvalSeqRtD(body, frame, genv, rt, cname, d)
	}
}

// Inline scalar parameter type check (0=any, 1=i64 fixnum) falling back to `xae-check-ptypes` for compound types or errors.
// macro
func xaePtOkFast(pt any, v any) any {
	return alQuasiquote(alList(alSym("or"), alList(alSym("eq"), alUnquote(pt), 0), alList(alSym("and"), alList(alSym("eq"), alUnquote(pt), 1), alList(alSym("fixnump"), alUnquote(v)))))
}

// Directly evaluates 1..3 arguments for a plain-typed same-environment closure (flags in {2,4,6,130,132,134})
// without allocating an argument list or calling `xae-apply-clo-d`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCallTypedD(desc any, args any, lenv any, genv any, d int64) any {
	params := alAt(desc, 1)
	body := alAt(desc, 2)
	clenv := alAt(desc, 3)
	cname := alAt(desc, 5)
	pts := alAt(desc, 9)
	rt := alAt(desc, 10)
	flags := alAt(desc, 11)
	if ((params == nil) && (args == nil)) {
		return xaeCallTypedBodyD(body, clenv, genv, flags, rt, cname, d)
	} else if (!(pairp(params) && pairp(args))) {
		return xaeEvalCallArgsD(desc, args, lenv, genv, d)
	} else {
		p1 := alTail(params)
		a1 := alTail(args)
		if ((p1 == nil) && (a1 == nil)) {
			v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
			if ((!((flags & 2) == 0)) && pairp(pts) && (!(alTruthy(xaePtOkFast(alHead(pts), v0))))) {
				xaeCheckPtypes(pts, []any{v0}, alAt(ng1, 5), cname)
			}
			return xaeCallTypedBodyD(body, alCons(alCons(alHead(params), v0), clenv), ng1, flags, rt, cname, d)
		} else if (!(pairp(p1) && pairp(a1))) {
			return xaeEvalCallArgsD(desc, args, lenv, genv, d)
		} else {
			p2 := alTail(p1)
			a2 := alTail(a1)
			if ((p2 == nil) && (a2 == nil)) {
				v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
				v1, ng2 := xaeEvalNtD(alHead(a1), lenv, ng1, d)
				if ((!((flags & 2) == 0)) &&
					pairp(pts) &&
					((!(alTruthy(xaePtOkFast(alHead(pts), v0)))) ||
						(pairp(alTail(pts)) && (!(alTruthy(xaePtOkFast(alHead(alTail(pts)), v1))))))) {
					xaeCheckPtypes(pts, []any{v0, v1}, alAt(ng2, 5), cname)
				}
				return xaeCallTypedBodyD(
					body,
					alCons(alCons(alHead(p1), v1), alCons(alCons(alHead(params), v0), clenv)),
					ng2,
					flags,
					rt,
					cname,
					d,
				)
			} else if (pairp(p2) && (alTail(p2) == nil) && pairp(a2) && (alTail(a2) == nil)) {
				v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
				v1, ng2 := xaeEvalNtD(alHead(a1), lenv, ng1, d)
				v2, ng3 := xaeEvalNtD(alHead(a2), lenv, ng2, d)
				if (!((flags & 2) == 0)) {
					xaeCheckPtypes(pts, []any{v0, v1, v2}, alAt(ng3, 5), cname)
				}
				return xaeCallTypedBodyD(
					body,
					alCons(alCons(alHead(p2), v2), alCons(alCons(alHead(p1), v1), alCons(alCons(alHead(params), v0), clenv))),
					ng3,
					flags,
					rt,
					cname,
					d,
				)
			} else {
				return xaeEvalCallArgsD(desc, args, lenv, genv, d)
			}
		}
	}
}

// Directly evaluates up to four arguments for a plain or simple-typed same-environment closure.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCallFnDirectD(fn any, args any, lenv any, genv any, d int64) any {
	if (!alTruthy(functionp(fn))) {
		_, _ = xaeEvalArgsD(args, lenv, genv, d)
		return xaeRaise("Not callable")
	} else {
		desc := fn()
		if (alEq(alAt(desc, 0), alSym("xae-clo")) &&
			alEq(alAt(alAt(desc, 4), 7), alAt(genv, 7)) &&
			alTruthy(func() any {
				dc := func() any { if (alLen(desc) > 13) { return alAt(desc, 13) }; return -1 }()
				return alOr(
					alAnd(fixnump(dc), func() any { return (dc < 0) }),
					func() any {
						return xaeCapsKeepsP(func() any { if (alLen(genv) > 18) { return alAt(genv, 18) }; return 767 }(), dc)
					},
				)
			}())) {
			fl := alAt(desc, 11)
			if (fl == 0) {
				return xaeCallPlainD(desc, args, lenv, genv, d)
			} else if ((fl & -135) == 0) {
				return xaeCallTypedD(desc, args, lenv, genv, d)
			} else {
				return xaeEvalCallArgsD(desc, args, lenv, genv, d)
			}
		} else {
			return xaeEvalCallArgsD(desc, args, lenv, genv, d)
		}
	}
}

// Tail-applies builtins or interpreted closures, enforcing arity, runtime type guards, contracts, and typed TCO.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeApplyTail(fn any, argVals any, genv any) any {
	return xaeApplyTailD(fn, argVals, genv, xaeGenvDepth(genv))
}

// Matches a fixed-length (list ...) pattern element-by-element against a runtime list value.
func xaeMatchListElems(pats any, val any, lenv any, genv any) any {
	if (pats == nil) {
		if (val == nil) {
			return alCons(true, lenv)
		} else {
			return nil
		}
	} else if (!pairp(val)) {
		return nil
	} else {
		r1 := xaeMatchPat(alHead(pats), alHead(val), lenv, genv)
		if (r1 == nil) {
			return nil
		} else {
			return xaeMatchListElems(alTail(pats), alTail(val), alTail(r1), genv)
		}
	}
}

// Matches positional sub-patterns against vector or struct/ADT payload slots starting at a given index.
func xaeMatchVecElems(pats any, val any, idx any, n any, lenv any, genv any) any {
	if (idx >= n) {
		return alCons(true, lenv)
	} else {
		r1 := xaeMatchPat(alHead(pats), alAt(val, idx), lenv, genv)
		if (r1 == nil) {
			return nil
		} else {
			return xaeMatchVecElems(alTail(pats), val, alWrap((idx + 1)), n, alTail(r1), genv)
		}
	}
}

// Evaluates an (or ...) pattern left-to-right, returning bindings from the first matching alternative.
func xaeMatchOrPats(pats any, val any, lenv any, genv any) any {
	if (pats == nil) {
		return nil
	} else {
		r1 := xaeMatchPat(alHead(pats), val, lenv, genv)
		if alTruthy(r1) {
			return r1
		} else {
			return xaeMatchOrPats(alTail(pats), val, lenv, genv)
		}
	}
}

// Looks up a struct descriptor in the registry with case-insensitive symbol fallback.
func xaeStructLookup(s any, smap XaeSymMap) any {
	return alOr(
		alGet(smap, s),
		func() any {
			return func() any { if symbolp(s) { return alGet(smap, alSym(stringDowncase(alStr(s)))) }; return nil }()
		},
	)
}

// Looks up an ADT variant descriptor (vtag . arity) in the registry under its dedicated __dvar: namespace.
func xaeDvarLookup(s any, smap XaeSymMap) any {
	if symbolp(s) {
		return alGet(smap, alSym(alCat("__dvar:", stringDowncase(alStr(s)))))
	} else {
		return nil
	}
}

// Tests whether a symbol names a registered ADT variant (stored under __dvar: so structs and variants never collide).
func xaeIsAdtVariantSymP(s any, smap XaeSymMap) bool {
	return (!(xaeDvarLookup(s, smap) == nil))
}

// Determines whether a match form targets an ADT so exhaustiveness, wildcard, and t/else rules match AOT.
func xaeIsAdtMatchP(cls any, smap XaeSymMap) bool {
	if ((cls == nil) || (!pairp(cls))) {
		return nil
	} else {
		cl := alHead(cls)
		if (!pairp(cl)) {
			return xaeIsAdtMatchP(alTail(cls), smap)
		} else {
			pat := alHead(cl)
			if (pairp(pat) && symbolp(alHead(pat))) {
				if alTruthy(xaeIsAdtVariantSymP(alHead(pat), smap)) {
					return true
				} else {
					return xaeIsAdtMatchP(alTail(cls), smap)
				}
			} else if symbolp(pat) {
				sn := stringDowncase(alStr(pat))
				if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t") || alEqual(sn, "nil")) {
					return xaeIsAdtMatchP(alTail(cls), smap)
				} else if alTruthy(xaeIsAdtVariantSymP(pat, smap)) {
					return true
				} else {
					return xaeIsAdtMatchP(alTail(cls), smap)
				}
			} else {
				return xaeIsAdtMatchP(alTail(cls), smap)
			}
		}
	}
}

// Normalizes a bare top-level else clause head to the non-binding wildcard _ in every match and recv-match
// (top-level t only in ADT matches), like the compiler; an else nested in a pattern is an ordinary variable.
func xaeNormTopPat(pat any, isAdt any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return alSym("_")
	} else if (alTruthy(isAdt) && alEq(pat, true)) {
		return alSym("_")
	} else {
		return pat
	}
}

// Finds the payload matching a constructor tag, keeping raw kinds distinct from plain vectors.
// local
func xaePatternPayload(val any, tag any, n int64, smap XaeSymMap) any {
	if (!alTruthy(xaeVecp(val))) {
		return nil
	} else if symbolp(tag) {
		rk := alMapGetOr(smap, alSym(alCat("__raw_tag:", alStr(tag))), nil)
		raw := xaeRawStructP(val)
		payload := func() any {
			if (rk == nil) {
				if alTruthy(raw) {
					return nil
				} else {
					return val
				}
			} else if (alTruthy(raw) && alEq(xaeRawStructRkind(val), rk)) {
				return xaeRawStructInner(val)
			} else {
				return nil
			}
		}()
		if (alTruthy(payload) && (alLen(payload) == n) && alEq(alAt(payload, 0), tag)) {
			return payload
		} else {
			return nil
		}
	} else if ((!alTruthy(xaeRawStructP(val))) && (alLen(val) == n) && alEqual(alAt(val, 0), tag)) {
		return val
	} else {
		return nil
	}
}

// Resolves an ADT or struct pattern and checks its arity before inspecting the scrutinee.
// local
func xaeMatchConstructor(hd any, pargs any, val any, lenv any, genv any) any {
	smap := xaeGenvStructs(genv)
	st := alOr(xaeDvarLookup(hd, smap), func() any { return xaeStructLookup(hd, smap) })
	if (st == nil) {
		return xaeRaise(alCat("match: unknown pattern head: ", alStr(hd)))
	} else if (!(xaeProperListLenLoop(pargs, 0) == alTail(st))) {
		return xaeRaise(alCat("match: wrong arity for struct ", alStr(hd)))
	} else {
		n := alWrap((alTail(st) + 1))
		payload := xaePatternPayload(val, alHead(st), n, smap)
		if alTruthy(payload) {
			return xaeMatchVecElems(pargs, payload, 1, n, lenv, genv)
		} else {
			return nil
		}
	}
}

// Matches a single pattern (literal, variable, wildcard, list, cons, vec, or, struct, ADT variant) against a value.
func xaeMatchPat(pat any, val any, lenv any, genv any) any {
	if (pat == nil) {
		if (val == nil) {
			return alCons(true, lenv)
		} else {
			return nil
		}
	} else if alEq(pat, true) {
		if alEq(val, true) {
			return alCons(true, lenv)
		} else {
			return nil
		}
	} else if (numberp(pat) || stringp(pat)) {
		if alEqual(val, pat) {
			return alCons(true, lenv)
		} else {
			return nil
		}
	} else if symbolp(pat) {
		if alEq(pat, alSym("_")) {
			return alCons(true, lenv)
		} else if alEq(pat, nil) {
			if (val == nil) {
				return alCons(true, lenv)
			} else {
				return nil
			}
		} else if alEq(pat, true) {
			if alEq(val, true) {
				return alCons(true, lenv)
			} else {
				return nil
			}
		} else {
			st := xaeDvarLookup(pat, xaeGenvStructs(genv))
			if (!(st == nil)) {
				vtag := alHead(st)
				nf := alTail(st)
				if (!(nf == 0)) {
					return xaeRaise(alCat("match: wrong arity for variant ", alStr(pat)))
				} else if (alTruthy(xaePlainVecP(val)) && (alLen(val) == 1) && alEq(alAt(val, 0), vtag)) {
					return alCons(true, lenv)
				} else {
					return nil
				}
			} else {
				return alCons(true, alCons(alCons(pat, val), lenv))
			}
		}
	} else if (!pairp(pat)) {
		if alTruthy(xaeEqual(val, pat)) {
			return alCons(true, lenv)
		} else {
			return nil
		}
	} else {
		hd := alHead(pat)
		pargs := alTail(pat)
		if (!symbolp(hd)) {
			return xaeRaise("match: invalid pattern")
		} else if alEq(hd, alSym("quote")) {
			if (pairp(pargs) && alTruthy(xaeEqual(val, alHead(pargs)))) {
				return alCons(true, lenv)
			} else {
				return nil
			}
		} else if alEq(hd, alSym("__xa_vec_lit")) {
			if alTruthy(xaeEqual(val, alApply(vec, pargs))) {
				return alCons(true, lenv)
			} else {
				return nil
			}
		} else if alEq(hd, alSym("list")) {
			return xaeMatchListElems(pargs, val, lenv, genv)
		} else if alEq(hd, alSym("cons")) {
			if (!(pairp(pargs) && pairp(alTail(pargs)) && (alTail(alTail(pargs)) == nil))) {
				return xaeRaise("match: cons pattern expects 2 args")
			} else if (!pairp(val)) {
				return nil
			} else {
				r1 := xaeMatchPat(alHead(pargs), alHead(val), lenv, genv)
				if (r1 == nil) {
					return nil
				} else {
					return xaeMatchPat(alHead(alTail(pargs)), alTail(val), alTail(r1), genv)
				}
			}
		} else if alEq(hd, alSym("vec")) {
			k := xaeProperListLenLoop(pargs, 0)
			if alTruthy(xaeVecp(val)) {
				iv := xaeVecUnwrap(val)
				if (alLen(iv) == k) {
					return xaeMatchVecElems(pargs, iv, 0, k, lenv, genv)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if alEq(hd, alSym("or")) {
			return xaeMatchOrPats(pargs, val, lenv, genv)
		} else if alTruthy(xaeT18RecPatP(pat)) {
			return xaeT18MatchRecord(pat, val, lenv, genv)
		} else if alTruthy(xaeT18TyPatP(pat)) {
			return xaeT18MatchType(pat, val, lenv, genv)
		} else {
			return xaeMatchConstructor(hd, pargs, val, lenv, genv)
		}
	}
}

// Checks a sequence of sub-patterns for duplicate bound variable names.
func xaePatCheckDupsList(pats any, genv any, seen any) any {
	if (pats == nil) {
		return seen
	} else if (!pairp(pats)) {
		return xaeRaise("match: invalid pattern list")
	} else {
		return xaePatCheckDupsList(alTail(pats), genv, xaePatCheckDups(alHead(pats), genv, seen))
	}
}

// Checks duplicate variables within each (or ...) alternative against the shared outer seen set.
func xaePatCheckDupsOr(pats any, genv any, baseSeen any, mergedSeen any) any {
	if (pats == nil) {
		return mergedSeen
	} else if (!pairp(pats)) {
		return xaeRaise("match: invalid or pattern")
	} else {
		bseen := xaePatCheckDups(alHead(pats), genv, baseSeen)
		return xaePatCheckDupsOr(alTail(pats), genv, baseSeen, mapMerge(mergedSeen, bseen))
	}
}

// Rejects duplicate pattern variable bindings within a match arm for compiler parity.
func xaePatCheckDups(pat any, genv any, seen any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return seen
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) || alEq(pat, nil) || alEq(pat, true)) {
			return seen
		} else {
			st := xaeDvarLookup(pat, xaeGenvStructs(genv))
			if (!(st == nil)) {
				return seen
			} else if alHas(seen, pat) {
				return xaeRaise(alCat("Match error: duplicate pattern variable ", alStr(pat)))
			} else {
				return alPut(seen, pat, true)
			}
		}
	} else if (!pairp(pat)) {
		return seen
	} else {
		hd := alHead(pat)
		pargs := alTail(pat)
		if (!symbolp(hd)) {
			return xaeRaise("match: invalid pattern")
		} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
			if alTruthy(xaeCaseProperP(pargs)) {
				return seen
			} else {
				return xaeRaise("match: invalid pattern list")
			}
		} else if alEq(hd, alSym("or")) {
			return xaePatCheckDupsOr(pargs, genv, seen, seen)
		} else if alTruthy(xaeT18RecPatP(pat)) {
			return xaeT18PatDupsRec(pat, genv, seen)
		} else if alTruthy(xaeT18TyPatP(pat)) {
			return xaePatCheckDups(alHead(xaeT18ParseTyPat(pat)), genv, seen)
		} else {
			return xaePatCheckDupsList(pargs, genv, seen)
		}
	}
}

// Collects the variables one or-pattern alternative binds (a nested or-pattern contributes its first
// alternative), mirroring the compiler's binder-consistency rule.
func xaePatOrVars(pat any, genv any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) || alEq(pat, nil) || alEq(pat, true)) {
			return acc
		} else {
			st := xaeDvarLookup(pat, xaeGenvStructs(genv))
			if (!(st == nil)) {
				return acc
			} else {
				return alPut(acc, pat, true)
			}
		}
	} else if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return acc
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return acc
	} else if alTruthy(xaeT18RecPatP(pat)) {
		return xaeT18PatOrVarsRec(pat, genv, acc)
	} else if alTruthy(xaeT18TyPatP(pat)) {
		if pairp(alTail(pat)) {
			return xaePatOrVars(alHead(alTail(pat)), genv, acc)
		} else {
			return acc
		}
	} else if alEq(alHead(pat), alSym("or")) {
		if pairp(alTail(pat)) {
			return xaePatOrVars(alHead(alTail(pat)), genv, acc)
		} else {
			return acc
		}
	} else {
		return xaePatOrVarsList(alTail(pat), genv, acc)
	}
}

// Folds xae-pat-or-vars over the sub-patterns of a compound pattern.
func xaePatOrVarsList(pats any, genv any, acc any) any {
	if pairp(pats) {
		return xaePatOrVarsList(alTail(pats), genv, xaePatOrVars(alHead(pats), genv, acc))
	} else {
		return acc
	}
}

// Tests whether every key of a variable list is present in a variable map.
func xaeVarKeysInP(ks any, m any) any {
	if (ks == nil) {
		return true
	} else if alHas(m, alHead(ks)) {
		return xaeVarKeysInP(alTail(ks), m)
	} else {
		return nil
	}
}

// Rejects an or-pattern alternative whose bound variables differ from the first alternative's.
func xaePatCheckOrAlts(alts any, genv any, ref any) any {
	if (alts == nil) {
		return true
	} else {
		vs := xaePatOrVars(alHead(alts), genv, map[any]any{})
		if ((alLen(vs) == alLen(ref)) && alTruthy(xaeVarKeysInP(mapKeys(vs), ref))) {
			return xaePatCheckOrAlts(alTail(alts), genv, ref)
		} else {
			return xaeRaise("Match error: or-pattern alternatives must bind identical variables")
		}
	}
}

// Validates every or-pattern nested anywhere in a match pattern (non-empty proper list, identical binders),
// raising the compiler's diagnostics.
func xaePatCheckOrs(pat any, genv any) any {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return true
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return true
	} else if alTruthy(xaeT18TyPatP(pat)) {
		if pairp(alTail(pat)) {
			return xaePatCheckOrs(alHead(alTail(pat)), genv)
		} else {
			return true
		}
	} else if alTruthy(xaeT18RecPatP(pat)) {
		return xaePatCheckOrsList(alTail(xaeT18RecExtractItems(alTail(pat), nil, nil)), genv)
	} else {
		if alEq(alHead(pat), alSym("or")) {
			if ((alTail(pat) == nil) || (xaeProperListLenLoop(alTail(pat), 0) < 0)) {
				xaeRaise("Match error: invalid or-pattern")
			} else {
				xaePatCheckOrAlts(
					alTail(alTail(pat)),
					genv,
					xaePatOrVars(alHead(alTail(pat)), genv, map[any]any{}),
				)
			}
		} else {
			_ = true
		}
		return xaePatCheckOrsList(alTail(pat), genv)
	}
}

// Applies xae-pat-check-ors to each sub-pattern of a compound pattern.
func xaePatCheckOrsList(pats any, genv any) any {
	if pairp(pats) {
		xaePatCheckOrs(alHead(pats), genv)
		return xaePatCheckOrsList(alTail(pats), genv)
	} else {
		return true
	}
}

// Parses a match clause into #(pat has-guard guard-expr body-forms), validating optional :when guards.
func xaeSplitMatchClause(cl any) any {
	if ((!pairp(cl)) || (xaeProperListLenLoop(cl, 0) < 0)) {
		return xaeRaise("Match error: invalid match clause")
	} else {
		pat := alHead(cl)
		crest := alTail(cl)
		if (pairp(crest) &&
			symbolp(alHead(crest)) &&
			alEqual(stringDowncase(alStr(alHead(crest))), ":when")) {
			if (!pairp(alTail(crest))) {
				return xaeRaise("Match error: :when expects guard expression")
			} else if (!pairp(alTail(alTail(crest)))) {
				return xaeRaise("Match error: missing body after :when guard")
			} else {
				return []any{pat, true, alHead(alTail(crest)), alTail(alTail(crest))}
			}
		} else {
			return []any{pat, nil, true, crest}
		}
	}
}

// Validates all match arms up front for syntax, duplicate binders, T18 patterns, and unreachable arms after ADT wildcards.
func xaeValidateMatchClauses(cls any, genv any, isAdt any, tpset any) any {
	if (cls == nil) {
		return true
	} else if (!pairp(cls)) {
		return xaeRaise("Malformed match clauses")
	} else {
		sc := xaeSplitMatchClause(alHead(cls))
		pat := alAt(sc, 0)
		npat := xaeNormTopPat(pat, alEq(isAdt, true))
		xaePatCheckDups(npat, genv, map[any]any{})
		xaePatCheckOrs(npat, genv)
		xaeT18ValidatePatRt(npat, xaeGenvStructs(genv), tpset, nil)
		if (alEq(isAdt, true) &&
			(!(alTruthy(alAt(sc, 1)))) &&
			alEq(npat, alSym("_")) &&
			pairp(alTail(cls))) {
			return xaeRaise("Match error: unreachable arm after wildcard")
		} else {
			return xaeValidateMatchClauses(alTail(cls), genv, isAdt, tpset)
		}
	}
}

// Evaluates match arms in order with explicit unboxed depth `d`, preserving tail-call optimization for arm bodies.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalMatchClausesD(scrut any, cls any, lenv any, genv any, isAdt any, d int64) any {
	if (cls == nil) {
		if alTruthy(isAdt) {
			return xaeRaiseNonl("Match failure")
		} else {
			return alValues(nil, genv)
		}
	} else if (!pairp(cls)) {
		return xaeRaise("Malformed match clauses")
	} else {
		sc := xaeSplitMatchClause(alHead(cls))
		pat := alAt(sc, 0)
		hasg := alAt(sc, 1)
		guard := alAt(sc, 2)
		body := alAt(sc, 3)
		res := xaeMatchPat(xaeNormTopPat(pat, alEq(isAdt, true)), scrut, lenv, genv)
		if (res == nil) {
			return xaeEvalMatchClausesD(scrut, alTail(cls), lenv, genv, isAdt, d)
		} else {
			alenv, ng0 := xaeT18FinishArmD(alTail(res), lenv, genv, d)
			mg := func() any { if ((xaeGenvHotRedef(ng0) == 0) && alTruthy(xaeLenvHasHotBiP(alenv, lenv))) { return alPut(ng0, 16, 1) }; return ng0 }()
			if (!alTruthy(hasg)) {
				if (body == nil) {
					return alValues(nil, mg)
				} else {
					return xaeEvalSeqD(body, alenv, mg, d)
				}
			} else {
				gv, ng := xaeEvalNtD(guard, alenv, mg, d)
				if alTruthy(gv) {
					if (body == nil) {
						return alValues(nil, ng)
					} else {
						return xaeEvalSeqD(body, alenv, ng, d)
					}
				} else {
					return xaeEvalMatchClausesD(scrut, alTail(cls), lenv, ng, isAdt, d)
				}
			}
		}
	}
}

// Recognizes built-in Alien type names and reserved keywords that cannot be used as generic type parameters.
func xaeKnownTypeSymP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := stringDowncase(alStr(sym))
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "fixnum") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			alEqual(s, "f64") ||
			alEqual(s, "float") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "sym") ||
			alEqual(s, "symbol") ||
			alEqual(s, "slice") ||
			alEqual(s, "strbuf") ||
			alEqual(s, "f64-vec") ||
			alEqual(s, "i64-vec") ||
			alEqual(s, "f32-vec") ||
			alEqual(s, "i32-vec") ||
			alEqual(s, "u8-vec") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector") ||
			alEqual(s, "pvec") ||
			alEqual(s, "map") ||
			alEqual(s, "record") ||
			alEqual(s, "pid") ||
			alEqual(s, "any") ||
			alEqual(s, "t") ||
			alEqual(s, "nil") ||
			alEqual(s, "_") ||
			alEqual(s, "list") ||
			alEqual(s, "pair") ||
			alEqual(s, "fn") ||
			alEqual(s, "function") ||
			alEqual(s, "values") ||
			alEqual(s, "future") ||
			alEqual(s, "tuple") ||
			alEqual(s, "?") ||
			alEqual(s, "struct") ||
			alEqual(s, "dyn") ||
			alEqual(s, "data") ||
			alEqual(s, "type") ||
			alEqual(s, "module") ||
			alEqual(s, "import"))
	}
}

// Recognizes built-in atomic type names valid bare in type positions (excluding declaration keywords and non-atomic ctors).
func xaeAtomicTypeSymP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := stringDowncase(alStr(sym))
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "fixnum") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			alEqual(s, "f64") ||
			alEqual(s, "float") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "sym") ||
			alEqual(s, "symbol") ||
			alEqual(s, "slice") ||
			alEqual(s, "f64-vec") ||
			alEqual(s, "i64-vec") ||
			alEqual(s, "f32-vec") ||
			alEqual(s, "i32-vec") ||
			alEqual(s, "u8-vec") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector") ||
			alEqual(s, "pvec") ||
			alEqual(s, "map") ||
			alEqual(s, "pid") ||
			alEqual(s, "any") ||
			alEqual(s, "t") ||
			alEqual(s, "nil") ||
			alEqual(s, "_") ||
			alEqual(s, "list") ||
			alEqual(s, "pair") ||
			alEqual(s, "fn") ||
			alEqual(s, "function") ||
			alEqual(s, "future") ||
			alEqual(s, "strbuf"))
	}
}

// Built-in type names a user declaration (a trait, a trait constraint or a `(type ...)` alias) may not take.
// `num` / `number` became builtin types in Wave-T11, but the compiler deliberately keeps them out of its reserved
// list (`xa-numeric-type-name-p`), so any declaration may shadow them and a pre-existing `(trait (Num a) ...)` or
// `(type num i64)` keeps working in `alien-eval` exactly as it does natively.
func xaeUserTypeNameClashP(sym any) bool {
	return (alTruthy(xaeKnownTypeSymP(sym)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(sym))
			return (!(alEqual(s, "num") || alEqual(s, "number")))
		}()))
}

// Lists the container base types eligible for ! uniqueness/FBIP annotations.
func xaeTypeFbipBaseP(s any) any {
	return (alEqual(s, "vec") ||
		alEqual(s, "map") ||
		alEqual(s, "record") ||
		alEqual(s, "strbuf") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Tests whether a symbol starts with '!' (used for capability and uniqueness type annotations).
func xaeSymBangP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return func() any {
				s := alStr(x)
				return ((alLen(s) > 0) && (alAt(s, 0) == 33))
			}()
		},
	)
}

// Checks whether a surface type expression carries a top-level !-prefixed uniqueness annotation.
func xaeTypeHasTopBangP(texpr any) bool {
	return (alTruthy(xaeSymBangP(texpr)) || (pairp(texpr) && alTruthy(xaeSymBangP(alHead(texpr)))))
}

// Checks whether a symbol has the syntactic shape of a single !cap/!e/!pure effect atom (length >= 2).
func xaeFnEffSymShapeP(x any) bool {
	return (symbolp(x) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) >= 2) && (alAt(s, 0) == 33))
		}()))
}

// Checks whether a non-empty list is a proper list of !-prefixed effect symbols.
func xaeFnEffListShapeP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaeFnEffSymShapeP(alHead(xs)))) {
		return xaeFnEffListShapeP(alTail(xs))
	} else {
		return nil
	}
}

// Checks whether an optional third argument to (fn (A ...) R eff) has valid effect clause syntax.
func xaeFnEffShapeP(eff any) bool {
	if (eff == nil) {
		return true
	} else if alTruthy(xaeFnEffSymShapeP(eff)) {
		return true
	} else if pairp(eff) {
		return xaeFnEffListShapeP(eff)
	} else {
		return nil
	}
}

// Raises a Type error when a (fn (A ...) R eff) effect clause fails basic syntactic shape validation.
func xaeValidateFnEffShape(eff any) any {
	if alTruthy(xaeFnEffShapeP(eff)) {
		return true
	} else {
		return xaeRaise(alCat("Type error: invalid fn effect specifier ", xaeFormatSexp(eff)))
	}
}

// Validates every effect symbol inside a (fn (A ...) R (!cap1 !e ...)) effect list against builtin caps and effset.
func xaeValidateFnEffList(xs any, effset any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return xaeRaise("Type error: invalid fn effect list")
	} else {
		c := alHead(xs)
		if (!alTruthy(xaeFnEffSymShapeP(c))) {
			return xaeRaise(alCat("Type error: invalid fn effect specifier ", xaeFormatSexp(c)))
		} else {
			low := stringDowncase(alStr(c))
			base := alSub(low, 1, alLen(low))
			if (alTruthy(xaeCapNameValidP(base)) || alHas(effset, low)) {
				return xaeValidateFnEffList(alTail(xs), effset)
			} else {
				return xaeRaise(alCat("Type error: unknown effect ", low))
			}
		}
	}
}

// Validates a (fn (A ...) R eff) effect clause: (), !pure, a single !cap/declared !e, or a proper list of !cap/declared !e.
func xaeValidateFnEff(eff any, effset any) any {
	if (eff == nil) {
		return true
	} else if symbolp(eff) {
		if (!alTruthy(xaeFnEffSymShapeP(eff))) {
			return xaeRaise(alCat("Type error: invalid fn effect specifier ", xaeFormatSexp(eff)))
		} else {
			low := stringDowncase(alStr(eff))
			base := alSub(low, 1, alLen(low))
			if (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base)) || alHas(effset, low)) {
				return true
			} else {
				return xaeRaise(alCat("Type error: unknown effect ", low))
			}
		}
	} else if pairp(eff) {
		return xaeValidateFnEffList(eff, effset)
	} else {
		return xaeRaise(alCat("Type error: invalid fn effect specifier ", xaeFormatSexp(eff)))
	}
}

// Validates a !-prefixed uniqueness type annotation and returns its lowercase base container name.
func xaeCheckBangType(typ any) any {
	s := func() any { if stringp(typ) { return typ }; return alStr(typ) }()
	base := func() any { if (alLen(s) > 1) { return stringDowncase(alSub(s, 1, alLen(s))) }; return "" }()
	if alTruthy(xaeTypeFbipBaseP(base)) {
		return base
	} else {
		return xaeRaise("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")
	}
}

// Validates every type expression element in a proper type argument list with the given allow-bang policy (disallowing (values ...)).
func xaeValidateTypeExprList(xs any, allowBang any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		xaeValidateTypeExprBangsIn(alHead(xs), allowBang, nil)
		return xaeValidateTypeExprList(alTail(xs), allowBang)
	} else {
		return xaeRaise("Type error: malformed type argument list")
	}
}

// Validates !-uniqueness annotations (disallowing nested !), return-only (values ...), container arities, and non-type/reserved/wildcard args.
func xaeValidateTypeExprBangsIn(texpr any, allowBang any, allowVal any) any {
	if (texpr == nil) {
		if alEq(allowBang, true) {
			return true
		} else {
			return xaeRaise("Type error: invalid type argument nil")
		}
	} else if symbolp(texpr) {
		s := stringDowncase(alStr(texpr))
		if alTruthy(xaeSymBangP(texpr)) {
			if alEq(allowBang, true) {
				xaeCheckBangType(texpr)
				return true
			} else {
				return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
			}
		} else if (alEqual(s, "?") || alEqual(s, "tuple") || alEqual(s, "dyn")) {
			return xaeRaise(alCat("Type error: invalid type expression ", s))
		} else if (!(alEq(allowBang, true))) {
			if (alEqual(s, "values") ||
				alEqual(s, "struct") ||
				alEqual(s, "data") ||
				alEqual(s, "type") ||
				alEqual(s, "module") ||
				alEqual(s, "import") ||
				alEqual(s, "_") ||
				alEqual(s, "nil") ||
				alEqual(s, "t")) {
				return xaeRaise(alCat("Type error: invalid type argument ", s))
			} else {
				return true
			}
		} else {
			return true
		}
	} else if pairp(texpr) {
		if (symbolp(alHead(texpr)) && (!(alHead(texpr) == nil)) && (xaeProperListLenLoop(texpr, 0) >= 0)) {
			hd := alHead(texpr)
			args := alTail(texpr)
			isb := xaeSymBangP(hd)
			s := func() any { if alTruthy(isb) { return xaeCheckBangType(hd) }; return stringDowncase(alStr(hd)) }()
			n := xaeProperListLenLoop(args, 0)
			if alTruthy(xaeT12QuoteTypeP(texpr)) {
				xaeT12ChkSingleton(texpr)
				return true
			} else if alTruthy(xaeT12RefineShapeP(texpr)) {
				return xaeValidateTypeExprBangsIn(alHead(texpr), nil, nil)
			} else if (alTruthy(isb) && (!(alEq(allowBang, true)))) {
				return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
			} else if (alTruthy(isb) && alEqual(s, "vec")) {
				if (n == 1) {
					return xaeValidateTypeExprList(args, nil)
				} else if alTruthy(xaeVecLenFormP(args, n, "!vec")) {
					return xaeValidateTypeExprBangsIn(alHead(args), nil, nil)
				} else {
					return xaeRaise("Type error: !vec expects 1 type argument")
				}
			} else if (alTruthy(isb) && alEqual(s, "map")) {
				if (!(n == 2)) {
					return xaeRaise("Type error: !map expects 2 type arguments")
				} else {
					return xaeValidateTypeExprList(args, nil)
				}
			} else if (alTruthy(isb) && alTruthy(xaeTypedVecHeadP(s))) {
				if alTruthy(xaeTypedVecLenFormP(args, n, alCat("!", s))) {
					return true
				} else {
					return xaeRaise(alCat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
				}
			} else if alTruthy(isb) {
				return xaeRaise(alCat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
			} else if alEqual(s, "vec") {
				if (n == 1) {
					return xaeValidateTypeExprList(args, nil)
				} else if alTruthy(xaeVecLenFormP(args, n, "vec")) {
					return xaeValidateTypeExprBangsIn(alHead(args), nil, nil)
				} else {
					return xaeRaise("Type error: vec expects 1 type argument")
				}
			} else if alTruthy(xaeTypedVecHeadP(s)) {
				if alTruthy(xaeTypedVecLenFormP(args, n, s)) {
					return true
				} else {
					return xaeRaise(alCat("Type error: type ", s, " expects 0 type arguments, got ", alStr(n)))
				}
			} else if (alEqual(s, "list") || alEqual(s, "pvec") || alEqual(s, "?") || alEqual(s, "future")) {
				if (!(n == 1)) {
					return xaeRaise(alCat("Type error: ", s, " expects 1 type argument"))
				} else {
					return xaeValidateTypeExprList(args, nil)
				}
			} else if (alEqual(s, "map") || alEqual(s, "pair")) {
				if (!(n == 2)) {
					return xaeRaise(alCat("Type error: ", s, " expects 2 type arguments"))
				} else {
					return xaeValidateTypeExprList(args, nil)
				}
			} else if alEqual(s, "pid") {
				if (!(n == 1)) {
					return xaeRaise("Type error: pid expects 1 type argument")
				} else {
					return xaeValidateTypeExprList(args, nil)
				}
			} else if alEqual(s, "or") {
				if (n < 2) {
					return xaeRaise("Type error: or expects at least 2 type arguments")
				} else if (!alTruthy(xaeUnionHasNonnilP(args))) {
					return xaeRaise("Type error: union type or cannot contain only nil")
				} else {
					return xaeValidateUnionMembersShape(args)
				}
			} else if alEqual(s, "values") {
				if (!alTruthy(allowVal)) {
					return xaeRaise(alCat("Type error: (values ...) is only allowed as a return type, got ", xaeFormatSexp(texpr)))
				} else if (n < 1) {
					return xaeRaise("Type error: values expects at least 1 type argument")
				} else {
					return xaeValidateTypeExprList(args, nil)
				}
			} else if alEqual(s, "tuple") {
				if (n < 1) {
					return xaeRaise("Type error: tuple expects at least 1 type argument")
				} else {
					return xaeValidateTypeExprList(args, nil)
				}
			} else if alEqual(s, "struct") {
				if ((!(n == 1)) || (!symbolp(alHead(args))) || (alHead(args) == nil)) {
					return xaeRaise("Type error: invalid struct type specifier")
				} else {
					return true
				}
			} else if alEqual(s, "dyn") {
				return xaeT18bValidateDynBangs(texpr, args)
			} else if (alEqual(s, "fn") || alEqual(s, "function")) {
				if (((!(n == 2)) && (!(n == 3))) || (xaeProperListLenLoop(alHead(args), 0) < 0)) {
					return xaeRaise(alCat("Type error: invalid ", s, " type specifier"))
				} else {
					xaeValidateTypeExprList(alHead(args), nil)
					xaeValidateTypeExprBangsIn(alHead(alTail(args)), nil, true)
					if (n == 3) {
						return xaeValidateFnEffShape(nth(2, args))
					} else {
						return true
					}
				}
			} else {
				return xaeValidateTargListShape(args)
			}
		} else {
			return xaeRaise(alCat("Type error: invalid type expression ", xaeFormatSexp(texpr)))
		}
	} else {
		if alEq(allowBang, true) {
			return xaeRaise(alCat("Type error: invalid type expression ", xaeFormatSexp(texpr)))
		} else {
			return xaeRaise(alCat("Type error: invalid type argument ", xaeFormatSexp(texpr)))
		}
	}
}

// Top-level entry validating !-uniqueness annotations, non-return (values ...) bans, and container type arguments.
func xaeValidateTypeExprBangs(texpr any) any {
	return xaeValidateTypeExprBangsIn(texpr, true, nil)
}

// Recognizes built-in parameterized type constructors (vec, pvec, list, map, pair, values, fn, function, struct, ?, tuple, future, pid, or).
func xaeBuiltinTypeCtorP(s any) any {
	return (alEqual(s, "vec") ||
		alEqual(s, "pvec") ||
		alEqual(s, "list") ||
		alEqual(s, "map") ||
		alEqual(s, "pair") ||
		alEqual(s, "values") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "struct") ||
		alEqual(s, "dyn") ||
		alEqual(s, "?") ||
		alEqual(s, "tuple") ||
		alEqual(s, "future") ||
		alEqual(s, "pid") ||
		alEqual(s, "or"))
}

// Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
func xaeVecLenMax() int64 {
	return 1048576
}

// Classifies a length-index argument of (vec T N) / (f64-vec N): t for a usable index (an in-range integer or a
// Wave-T12 length variable), nil when the argument is not an index at all (so the caller reports its own arity
// error), and a range error for an out-of-bounds integer.
func xaeVecLenIndexP(x any, disp string) bool {
	if alTruthy(xaeT21F64LitP(x)) {
		return nil
	} else if pairp(x) {
		xaeT21ParseData(x, nil)
		return true
	} else if alTruthy(xaeT12LenSymP(x)) {
		return true
	} else if ((!numberp(x)) || f64p(x)) {
		return nil
	} else if ((x >= 0) && (x <= xaeVecLenMax())) {
		return true
	} else {
		return xaeRaise(alCat("Type error: ", disp, " length index ", alStr(x), " is out of range 0..", alStr(xaeVecLenMax())))
	}
}

// Non-raising length-index predicate used by the shape-only type recognizers that must never abort a disambiguation.
func xaeVecLenOkP(x any) bool {
	return (alTruthy(xaeT12LenSymP(x)) ||
		alTruthy(xaeT21LenShapeP(x)) ||
		(numberp(x) && (!f64p(x)) && (x >= 0) && (x <= xaeVecLenMax())))
}

// Recognizes the five unboxed typed-array heads that accept a length index, e.g. (f64-vec 4).
func xaeTypedVecHeadP(s string) bool {
	return (alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Runtime descriptor prefix of a length-indexed typed array, keyed by its unbanged head name.
func xaeTypedVecPfx(s string) string {
	if alEqual(s, "f64-vec") {
		return "f64vn:"
	} else if alEqual(s, "i64-vec") {
		return "i64vn:"
	} else if alEqual(s, "f32-vec") {
		return "f32vn:"
	} else if alEqual(s, "i32-vec") {
		return "i32vn:"
	} else {
		return "u8vn:"
	}
}

// True for a (vec T N) / (!vec T N) argument list, raising on an out-of-range integer index.
func xaeVecLenFormP(args any, n int64, disp string) bool {
	return ((n == 2) && alTruthy(xaeVecLenIndexP(alHead(alTail(args)), disp)))
}

// True for a (f64-vec N) .. (u8-vec N) argument list, raising on an out-of-range integer index.
func xaeTypedVecLenFormP(args any, n int64, disp string) bool {
	return ((n == 1) && alTruthy(xaeVecLenIndexP(alHead(args), disp)))
}

// Recognizes a single !-prefixed symbol that names an effect rather than a uniqueness annotation, so it can be told
// apart from `!vec`/`!map` container sigils wherever an effect argument is legal.
func xaeEffSymShapeP(x any) bool {
	return (alTruthy(xaeSymBangP(x)) &&
		alTruthy(func() any {
			base := xaeUnbangTypeStr(x)
			return ((alLen(base) > 0) && (!alTruthy(xaeTypeFbipBaseP(base))))
		}()))
}

// True when every element of a proper list `xs` is a non-`!pure` effect symbol (shape of `(!io !actors)`).
func xaeEffListElemsShapeP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		h := alHead(xs)
		return (alTruthy(xaeEffSymShapeP(h)) &&
			(!(alEqual(xaeUnbangTypeStr(h), "pure"))) &&
			alTruthy(xaeEffListElemsShapeP(alTail(xs))))
	} else {
		return nil
	}
}

// Recognizes an effect type argument shape: a single `!`-effect symbol or a non-empty list `(!io !actors)`.
func xaeEffArgShapeP(x any) bool {
	return (alTruthy(xaeEffSymShapeP(x)) || (pairp(x) && alTruthy(xaeEffListElemsShapeP(x))))
}

// Validates every element of an effect-list type argument against concrete capabilities and enclosing effect params.
func xaeEffListTypeArgP(xs any, effset any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		low := stringDowncase(alStr(alHead(xs)))
		base := alSub(low, 1, alLen(low))
		return ((alTruthy(xaeCapNameValidP(base)) || alHas(effset, low)) &&
			alTruthy(xaeEffListTypeArgP(alTail(xs), effset)))
	} else {
		return nil
	}
}

// True for a non-empty proper list of effect symbols such as `(!io !fs)` or `(!io !e)` (shape only).
func xaeEffListShapeP(x any) bool {
	return (pairp(x) && alTruthy(xaeEffListElemsShapeP(x)))
}

// True when a lowercased parameter string from a declaration header is an `!e` effect parameter.
func xaeTparamIsEffP(s string) bool {
	return ((alLen(s) > 1) && (alAt(s, 0) == 33))
}

// Accepts an effect type argument (`(Router !io)`, `(Router !pure)`, `(Router !e)`, or `(Router (!io !fs))`):
// a concrete capability, `!pure`, a declared effect parameter, or a non-empty list of capabilities/effect vars.
func xaeEffTypeArgP(x any, effset any) bool {
	if alTruthy(xaeEffSymShapeP(x)) {
		low := stringDowncase(alStr(x))
		base := alSub(low, 1, alLen(low))
		return (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base)) || alHas(effset, low))
	} else if (pairp(x) && alTruthy(xaeEffListElemsShapeP(x))) {
		return xaeEffListTypeArgP(x, effset)
	} else {
		return nil
	}
}

// Validates one positional argument of a user-declared parameterized type against its formal parameter kind.
// Effect slots of a type alias are checked lazily, as the compiler's alias expander does: an argument is validated
// only where the expanded body uses it (an unused `(Phantom i64)` is accepted, while `(Handler i64)` fails once the
// expansion substitutes `i64` into its `fn` effect clause). Effect slots of a nominal struct/data accept one effect
// symbol or a non-empty effect list, and value slots reject every effect argument.
func xaeValidateTargPos(x any, fp any, isAlias any, tname string, smap any, tpset any, effset any) any {
	if (fp == nil) {
		if alTruthy(xaeEffArgShapeP(x)) {
			if alTruthy(xaeEffTypeArgP(x, effset)) {
				return true
			} else {
				return xaeRaise(alCat("Type error: unknown effect ", stringDowncase(alStr(x))))
			}
		} else {
			return xaeValidateTypeExpr(x, smap, tpset, effset, true, nil)
		}
	} else if alTruthy(xaeTparamIsEffP(fp)) {
		if alTruthy(isAlias) {
			return true
		} else if (x == nil) {
			return xaeRaise("Type error: invalid type argument nil")
		} else if alTruthy(xaeEffArgShapeP(x)) {
			if alTruthy(xaeEffTypeArgP(x, effset)) {
				return true
			} else {
				return xaeRaise(alCat("Type error: unknown effect ", stringDowncase(alStr(x))))
			}
		} else {
			return xaeRaise(alCat("Type error: type ", tname, " expects an effect argument for ", fp, ", got ", xaeFormatSexp(x)))
		}
	} else {
		return xaeValidateTypeExpr(x, smap, tpset, effset, true, nil)
	}
}

// Validates every positional argument of a user-declared parameterized type against its formal parameters.
func xaeValidateTargListPos(xs any, dparams any, isAlias any, tname string, smap any, tpset any, effset any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		xaeValidateTargPos(
			alHead(xs),
			func() any { if pairp(dparams) { return alHead(dparams) }; return nil }(),
			isAlias,
			tname,
			smap,
			tpset,
			effset,
		)
		return xaeValidateTargListPos(
			alTail(xs),
			func() any { if pairp(dparams) { return alTail(dparams) }; return nil }(),
			isAlias,
			tname,
			smap,
			tpset,
			effset,
		)
	} else {
		return xaeRaise("Type error: malformed type argument list")
	}
}

// Shape-only mirror of xae-validate-targ-list-pos for the !-annotation pass, where no declaration table is known yet.
func xaeValidateTargListShape(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if ((alHead(xs) == nil) ||
			alTruthy(xaeEffArgShapeP(alHead(xs))) ||
			alTruthy(xaeEffListShapeP(alHead(xs)))) {
			_ = true
		} else {
			xaeValidateTypeExprBangsIn(alHead(xs), nil, nil)
		}
		return xaeValidateTargListShape(alTail(xs))
	} else {
		return xaeRaise("Type error: malformed type argument list")
	}
}

// Validates and lowercases generic type parameters and !-prefixed effect parameters for struct/data/type headers,
// rejecting reserved names, slashes, concrete capability binders, and duplicates.
func xaeParseTparamsLoop(ps any, nstr any, seen any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if (!symbolp(p)) {
			return xaeRaise(alCat("Type error: invalid type parameter ", alStr(p), " in ", nstr))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if alTruthy(xaeT15KwSymP(low)) {
				return xaeRaise(alCat("Type error: keyword ", low, " is not a type parameter"))
			} else if ((alLen(raw) == 0) || (stringFind(raw, "/", 0) >= 0)) {
				return xaeRaise(alCat("Type error: invalid type parameter ", raw, " in ", nstr))
			} else if (alAt(raw, 0) == 33) {
				base := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
				if ((alLen(base) == 0) ||
					alEqual(base, "pure") ||
					alEqual(base, "unique") ||
					alTruthy(xaeCapNameValidP(base)) ||
					alTruthy(xaeTypeFbipBaseP(base))) {
					return xaeRaise(alCat("Type error: invalid effect parameter ", raw, " in ", nstr))
				} else if alHas(seen, low) {
					return xaeRaise(alCat("Type error: duplicate effect parameter ", low, " in ", nstr))
				} else {
					return xaeParseTparamsLoop(alTail(ps), nstr, alPut(seen, low, true), alCons(low, acc))
				}
			} else if alTruthy(xaeKnownTypeSymP(p)) {
				return xaeRaise(alCat("Type error: invalid type parameter ", raw, " in ", nstr))
			} else if alHas(seen, low) {
				return xaeRaise(alCat("Type error: duplicate type parameter ", low, " in ", nstr))
			} else {
				return xaeParseTparamsLoop(alTail(ps), nstr, alPut(seen, low, true), alCons(low, acc))
			}
		}
	}
}

// Validates the trait names of one `(tp Trait ...)` constrained type parameter, rejecting non-symbols,
// reserved type names, and repeats.
func xaeParseTconTraits(ts any, nstr string, low string, seen any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		tr := alHead(ts)
		if ((!symbolp(tr)) ||
			(tr == nil) ||
			alEq(tr, true) ||
			alTruthy(xaeSymBangP(tr)) ||
			alTruthy(xaeUserTypeNameClashP(tr))) {
			return xaeRaise(alCat("Type error: invalid trait constraint on type parameter ", low, " in ", nstr))
		} else {
			tlow := stringDowncase(alStr(tr))
			if alHas(seen, tlow) {
				return xaeRaise(alCat("Type error: duplicate trait constraint ", tlow, " on type parameter ", low, " in ", nstr))
			} else {
				return xaeParseTconTraits(alTail(ts), nstr, low, alPut(seen, tlow, true), alCons(tlow, acc))
			}
		}
	}
}

// Parses one `(tp Trait ...)` constrained generic type-parameter entry of a def header into (values tp traits).
func xaeParseTconEntry(p any, nstr string, seen any) any {
	if ((xaeProperListLenLoop(p, 0) < 2) || (!symbolp(alHead(p))) || (alHead(p) == nil)) {
		return xaeRaise(alCat("Type error: malformed trait constraint in ", nstr))
	} else {
		raw := alStr(alHead(p))
		low := stringDowncase(raw)
		if ((alLen(raw) == 0) ||
			(stringFind(raw, "/", 0) >= 0) ||
			(alAt(raw, 0) == 33) ||
			alTruthy(xaeKnownTypeSymP(alHead(p)))) {
			return xaeRaise(alCat("Type error: invalid type parameter ", raw, " in ", nstr))
		} else if alHas(seen, low) {
			return xaeRaise(alCat("Type error: duplicate type parameter ", low, " in ", nstr))
		} else {
			return alValues(low, xaeParseTconTraits(alTail(p), nstr, low, map[any]any{}, nil))
		}
	}
}

// Validates generic type parameters, `(a Trait ...)` trait constraints, `:where` constraints, and `!`-prefixed effect
// parameters in a def/defun header, returning (values tparams eparams constraints where-constraints).
func xaeParseFnTparamsLoop(ps any, nstr any, seen any, tpacc any, epacc any, cacc any) (any, any, any, any) {
	if (ps == nil) {
		return reverse(tpacc), reverse(epacc), reverse(cacc), nil
	} else {
		p := alHead(ps)
		if pairp(p) {
			clow, ctraits := xaeParseTconEntry(p, nstr, seen)
			return xaeParseFnTparamsLoop(
				alTail(ps),
				nstr,
				alPut(seen, clow, true),
				alCons(clow, tpacc),
				epacc,
				alCons(alCons(clow, ctraits), cacc),
			)
		} else if (!symbolp(p)) {
			return xaeRaise(alCat("Type error: invalid type parameter ", alStr(p), " in ", nstr))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if alEqual(low, ":where") {
				wc := xaeT15ParseWhereTail(alTail(ps), nstr, seen)
				return reverse(tpacc), reverse(epacc), reverse(cacc), wc
			} else if alTruthy(xaeT15KwSymP(low)) {
				return xaeRaise(alCat("Type error: keyword ", low, " is not a type parameter"))
			} else if ((alLen(raw) == 0) || (stringFind(raw, "/", 0) >= 0)) {
				return xaeRaise(alCat("Type error: invalid type parameter ", raw, " in ", nstr))
			} else if (alAt(raw, 0) == 33) {
				base := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
				if ((alLen(base) == 0) ||
					alEqual(base, "pure") ||
					alEqual(base, "unique") ||
					alTruthy(xaeCapNameValidP(base)) ||
					alTruthy(xaeTypeFbipBaseP(base))) {
					return xaeRaise(alCat("Type error: invalid effect parameter ", raw, " in ", nstr))
				} else if alHas(seen, low) {
					return xaeRaise(alCat("Type error: duplicate effect parameter ", low, " in ", nstr))
				} else {
					return xaeParseFnTparamsLoop(alTail(ps), nstr, alPut(seen, low, true), tpacc, alCons(low, epacc), cacc)
				}
			} else if alTruthy(xaeKnownTypeSymP(p)) {
				return xaeRaise(alCat("Type error: invalid type parameter ", raw, " in ", nstr))
			} else if alHas(seen, low) {
				return xaeRaise(alCat("Type error: duplicate type parameter ", low, " in ", nstr))
			} else {
				return xaeParseFnTparamsLoop(alTail(ps), nstr, alPut(seen, low, true), alCons(low, tpacc), epacc, cacc)
			}
		}
	}
}

// Parses a struct or data type header (bare name or generic (Name T ...)) into #(name arity tparams).
func xaeParseTypeHdr(hdr any, errpfx any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		raw := alStr(hdr)
		_chk := xaeT15ChkDeclTypeName(raw, errpfx)
		return []any{stringDowncase(raw), 0, nil}
	} else if (pairp(hdr) &&
		(xaeProperListLenLoop(hdr, 0) >= 0) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil))) {
		raw := alStr(alHead(hdr))
		_chk := xaeT15ChkDeclTypeName(raw, errpfx)
		nstr := stringDowncase(raw)
		if (!pairp(alTail(hdr))) {
			return xaeRaise(alCat("Type error: generic ", nstr, " expects at least 1 type parameter"))
		} else {
			tps := xaeParseTparamsLoop(alTail(hdr), nstr, map[any]any{}, nil)
			return []any{nstr, xaeProperListLenLoop(tps, 0), tps}
		}
	} else {
		return xaeRaise(alCat(errpfx, ": expected type name"))
	}
}

// Extracts the function or type name symbol from a plain symbol or generic (Name T ...) header, or nil if invalid.
func xaeDefHdrName(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		return hdr
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return alHead(hdr)
	} else {
		return nil
	}
}

// Parses a def/def-/defun/defun-local header (name or (name tp1 (tp2 Trait ...) ... !e ... [:where ...])) into
// #(name-sym tparams tpset eparams effset constraints where-constraints).
func xaeParseFnHdr(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		return []any{hdr, nil, map[any]any{}, nil, map[any]any{}, nil, nil}
	} else if pairp(hdr) {
		if (xaeProperListLenLoop(hdr, 0) < 0) {
			return xaeRaise("Type error: malformed generic function header")
		} else if ((!symbolp(alHead(hdr))) || (alHead(hdr) == nil)) {
			return xaeRaise("Type error: invalid generic function header")
		} else if (!pairp(alTail(hdr))) {
			return xaeRaise(alCat("Type error: generic ", stringDowncase(alStr(alHead(hdr))), " expects at least 1 type parameter"))
		} else {
			nstr := stringDowncase(alStr(alHead(hdr)))
			tps, eps, cns, wcons := xaeParseFnTparamsLoop(alTail(hdr), nstr, map[any]any{}, nil, nil, nil)
			tpset := xaeTparamSet(tps, map[any]any{})
			cns2 := xaeT15MergeUnaryWcons(wcons, tpset, cns)
			return []any{alHead(hdr), tps, tpset, eps, xaeTparamSet(eps, map[any]any{}), cns2, wcons}
		}
	} else {
		return xaeRaise("defun requires name, params, and body")
	}
}

