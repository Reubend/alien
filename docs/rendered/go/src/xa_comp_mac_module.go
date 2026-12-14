// [Alien pure view (go) | 208 fns, 0 structs | 0 effectful]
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

// Merges local module type arities with unqualified imported exported types into one lookup map.
func xaModAllTypesEnv(env any) any {
	typmap := nth(2, env)
	unqual := nth(4, env)
	modmap := nth(6, env)
	return xaModCollectTypsUnqual(xaAvlKeysStk([]any{unqual}, nil), unqual, modmap, typmap)
}

// Populates an AVL map with generic arities of all unqualified imported exported types.
func xaModCollectTypsUnqual(ks any, unqual any, modmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		tmod := alHead(alTail(xaAvlGet(k, unqual)))
		ar := xaModExportedTypeArity(tmod, k, modmap)
		if (!(ar == nil)) {
			return xaModCollectTypsUnqual(alTail(ks), unqual, modmap, xaAvlPut(k, ar, acc))
		} else {
			return xaModCollectTypsUnqual(alTail(ks), unqual, modmap, acc)
		}
	}
}

// Resolves the declared generic type-parameter arity of a bare or alias-qualified type symbol in the
// current module env.
func xaModTypeArity(t0 any, env any) any {
	if (symbolp(t0) == nil) {
		return nil
	} else {
		nm := stringDowncase(alStr(t0))
		sl := xaModLastSlash(nm, 0, -1)
		if (sl < 0) {
			typmap := xaModAllTypesEnv(env)
			thit := xaAvlGet(nm, typmap)
			if (!(thit == nil)) {
				return alTail(thit)
			} else {
				tophit := xaAvlGet(nm, xaNthSafe(12, env))
				if (tophit == nil) {
					return nil
				} else {
					return alTail(tophit)
				}
			}
		} else {
			pfx := alSub(nm, 0, sl)
			mem := alSub(nm, (sl + 1), alLen(nm))
			ahit := xaAvlGet(pfx, nth(5, env))
			if (ahit == nil) {
				return nil
			} else {
				rec := alTail(ahit)
				tm := nth(0, rec)
				if ((xaSbHasP(mem, nth(2, rec)) == nil) || (xaSbHasP(mem, nth(1, rec)) == nil)) {
					return nil
				} else {
					return xaModExportedTypeArity(tm, mem, nth(6, env))
				}
			}
		}
	}
}

// Qualifies a `->` return annotation, distinguishing generic type args from `(Type (pred result ...))` refinements.
// A compound head (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped
// `pred` (`xa-ref-ret-pred-form-p`) is a refinement whose head keeps the parameters and `result` in scope too
// (`xa-mod-rw-type-lex`): qualified with an empty scope, a parameter `lim` read by
// `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`. A one-field `(record (:a Foo))` is no
// `(T pred)` either: its field rewritten as a predicate expression, a parameter `Foo` hid the module type `m/Foo`. A type
// application keeps that scope as well, so a container's element spec still reads a parameter `lim` in `-> (vec (i64 p
// (funcall lim p)))`, and a container whose element types reach a spec (`xa-mod-ctr-spec-p`) is that type even when the
// spec reads `result`: as a predicate, `(i64 p (> p (len result)))` had its binder `p` qualified like a module helper.
func xaModRwRetSig(rawret any, lex any, env any) any {
	typmap := xaModAllTypesEnv(env)
	fntps := xaNthSafe(11, env)
	if (pairp(rawret) &&
		alTruthy(xaProperListP(rawret)) &&
		pairp(alTail(rawret)) &&
		(alTail(alTail(rawret)) == nil)) {
		t0 := alHead(rawret)
		p0 := nth(1, rawret)
		rlex := xaAvlPut("result", true, lex)
		resIsTp := ((!(fntps == nil)) && (!(xaSbHasP("result", fntps) == nil)))
		mentRes := alAnd((resIsTp == nil), func() any { return xaRetMentionsResultP(p0) })
		if (pairp(t0) && alTruthy(xaRefRetPredFormP(p0, xaModResultTn(env), fntps))) {
			return []any{xaModRwTypeLex(t0, fntps, env, rlex), xaModRwExpr(p0, rlex, env)}
		} else if alTruthy(xaModRetResultP(t0, p0, env, fntps)) {
			return []any{xaModRwType(t0, fntps, env), xaModRwExpr(p0, rlex, env)}
		} else if (pairp(p0) == nil) {
			return xaModRwType(rawret, fntps, env)
		} else if symbolp(t0) {
			ts := stringDowncase(alStr(t0))
			if (alTruthy(xaXifLenvecRetP(rawret)) ||
				alTruthy(xaStrIn(ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))) {
				return xaModRwTypeLex(
					rawret,
					fntps,
					env,
					func() any { if alTruthy(xaStrIn(ts, "values", "?", "record", "!record")) { return rlex }; return nil }(),
				)
			} else {
				ar := xaModTypeArity(t0, env)
				if (((!(ar == nil)) && alEqual(ar, 1) && (mentRes == nil)) ||
					(alTruthy(xaStrIn(ts, "list", "vec", "pvec", "!vec", "future", "pid")) &&
						(mentRes == nil) &&
						(xaRetPredHeadCtxP(p0, []any{alSym("env"), env}) == nil)) ||
					alTruthy(xaModCtrSpecP(rawret, fntps, env))) {
					return xaModRwTypeLex(rawret, fntps, env, rlex)
				} else {
					return []any{xaModRwType(t0, fntps, env), xaModRwExpr(p0, rlex, env)}
				}
			}
		} else {
			return []any{xaModRwType(t0, fntps, env), xaModRwExpr(p0, rlex, env)}
		}
	} else {
		return xaModRwTypeLex(rawret, fntps, env, xaAvlPut("result", true, lex))
	}
}

// True when the `result` of a two-element `(T result)` return is its predicate rather than a type argument, as
// alien-eval's `xae-mod-rw-ret-sig` reads it: `T` is a template hole or a symbol heading no wrapper or compound type,
// and neither a type parameter nor a 0-arity type the module sees is named `result`, the one type a bare `result` can
// stand for. Qualified as a type, `-> (Port result)` beside an imported `(Result a e)` became `(Port r/result)`.
func xaModRetResultP(t0 any, p0 any, env any, tpset any) any {
	return alAnd(
		symbolp(p0),
		func() any {
			return alAnd(
				alEqual(xaRefLow2(p0), "result"),
				func() any {
					return alAnd(
						alOr(
							xaMtpHoleP(t0),
							func() any {
								return (symbolp(t0) &&
									(!(t0 == nil)) &&
									(xaStrIn(xaRefLow(t0), "values", "fn", "function", "struct", "?", "tuple", "record", "!record") == nil))
							},
						),
						func() any {
							return ((xaSbHasP("result", tpset) == nil) && (!(alEqual(xaModTypeArity(p0, env), 0))))
						},
					)
				},
			)
		},
	)
}

// The type arities `xa-ref-ret-pred-form-p` reads for a module or template return: `result` at arity 0 when a 0-arity
// type of that name is in scope (`xa-mod-type-arity`), else none. Read with none, a compound-head `((? Port) result)` or
// `((record ...) result)` beside a 0-arity `Result` compiled as a refinement inside a module, while the same return at
// top level is the invalid type it spells.
func xaModResultTn(env any) any {
	if alEqual(xaModTypeArity(alSym("result"), env), 0) {
		return xaAvlPut("result", 0, nil)
	} else {
		return nil
	}
}

// Qualifies field type annotations on a `struct`/`defstruct` or ADT variant while preserving generic type parameters.
// Extra spec elements and an improper tail are kept verbatim, so the field validator still rejects them after expansion.
func xaModRwStructFields(fields any, tpset any, env any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if (!pairp(fields)) {
		return xaRevPrepend(acc, fields)
	} else {
		sp := alHead(fields)
		if (pairp(sp) && pairp(alTail(sp))) {
			return xaModRwStructFields(
				alTail(fields),
				tpset,
				env,
				alCons(alCons(alHead(sp), alCons(xaModRwTypeLex(nth(1, sp), tpset, env, xaModFieldLex(sp)), xaModRwFieldTail(sp, env))), acc),
			)
		} else {
			return xaModRwStructFields(alTail(fields), tpset, env, alCons(sp, acc))
		}
	}
}

// Qualifies ADT variant constructor names with the current module prefix, auto-promotes bare 0-arity type
// fields in the module's scope before qualifying each variant's field types, and keeps malformed variants
// and an improper variant tail verbatim for the post-expansion `data` validator.
func xaModRwDataVars(vars any, curmod any, alltyps any, tpset any, env any, acc any) any {
	if (vars == nil) {
		return reverse(acc)
	} else if (!pairp(vars)) {
		return xaRevPrepend(acc, vars)
	} else {
		v := alHead(vars)
		if symbolp(v) {
			vn := stringDowncase(alStr(v))
			nv := func() any { if (curmod == nil) { return v }; return alSym(alCat(curmod, alCat("/", vn))) }()
			return xaModRwDataVars(alTail(vars), curmod, alltyps, tpset, env, alCons(nv, acc))
		} else if pairp(v) {
			vn := stringDowncase(alStr(alHead(v)))
			nv := func() any { if (curmod == nil) { return alHead(v) }; return alSym(alCat(curmod, alCat("/", vn))) }()
			fspecs := xaMacRewriteFieldsTypePromote(alTail(v), alltyps, tpset, nil)
			rfs := xaModRwStructFields(fspecs, tpset, env, nil)
			return xaModRwDataVars(alTail(vars), curmod, alltyps, tpset, env, alCons(alCons(nv, rfs), acc))
		} else {
			return xaModRwDataVars(alTail(vars), curmod, alltyps, tpset, env, alCons(v, acc))
		}
	}
}

// Qualifies a top-level `struct`/`data` header symbol (or generic `(Name T...)` head) with the current module prefix.
func xaModRwTopHdr(hdr any, curmod any) any {
	if (curmod == nil) {
		return hdr
	} else if symbolp(hdr) {
		return alSym(alCat(curmod, alCat("/", stringDowncase(alStr(hdr)))))
	} else {
		return alCons(alSym(alCat(curmod, alCat("/", stringDowncase(alStr(alHead(hdr)))))), alTail(hdr))
	}
}

// Attaches a function-scoped type-parameter set to slot 11 of a module rewrite environment so `tparams` stay unprefixed.
func xaModEnvWithTpset(env any, tpset any) any {
	return []any{
		xaNthSafe(0, env),
		xaNthSafe(1, env),
		xaNthSafe(2, env),
		xaNthSafe(3, env),
		xaNthSafe(4, env),
		xaNthSafe(5, env),
		xaNthSafe(6, env),
		xaNthSafe(7, env),
		xaNthSafe(8, env),
		xaNthSafe(9, env),
		xaNthSafe(10, env),
		tpset,
		xaNthSafe(12, env),
		xaNthSafe(13, env),
	}
}

// Resolves the trait names of one `(a Ord ...)` constrained type parameter of a `def` header in the module's
// scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
func xaModRwHdrTnames(ts any, env any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else if (!pairp(ts)) {
		return xaRevPrepend(acc, ts)
	} else {
		return xaModRwHdrTnames(
			alTail(ts),
			env,
			alCons(func() any { if symbolp(alHead(ts)) { return xaModRwSym(alHead(ts), nil, nil, env) }; return alHead(ts) }(), acc),
		)
	}
}

// Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
func xaModRwHdrTcon(p any, env any) any {
	if (pairp(p) && alTruthy(xaProperListP(p)) && symbolp(alHead(p)) && pairp(alTail(p))) {
		return alCons(alHead(p), xaModRwHdrTnames(alTail(p), env, nil))
	} else {
		return p
	}
}

// Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
func xaModRwHdrTcons(ps any, env any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (!pairp(ps)) {
		return xaRevPrepend(acc, ps)
	} else if alTruthy(xaTrmpKwP(alHead(ps))) {
		return xaRevPrepend(
			acc,
			alCons(alHead(ps), xaModRwWhereCons(alTail(ps), xaModPimplTpSet(reverse(acc), xaNthSafe(11, env)), env, nil)),
		)
	} else {
		return xaModRwHdrTcons(alTail(ps), env, alCons(xaModRwHdrTcon(alHead(ps), env), acc))
	}
}

// Resolves the Wave-T15 `:where` constraints of a generic header in the module's scope: each trait name, and
// the associated type names and types of their arguments, with the header's own type parameters `tpset` kept.
func xaModRwWhereCons(cs any, tpset any, env any, acc any) any {
	if (pairp(cs) == nil) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		return xaModRwWhereCons(
			alTail(cs),
			tpset,
			env,
			alCons(func() any {
				if alTruthy(xaTrmpEqConP(c)) {
					return alCons(alHead(c), xaModRwTypeAll(alTail(c), tpset, env, nil))
				} else if (pairp(c) && alTruthy(xaProperListP(c)) && symbolp(alHead(c)) && (!(alHead(c) == nil))) {
					return alCons(xaModRwSym(alHead(c), nil, nil, env), xaModRwTypeAll(alTail(c), tpset, env, nil))
				} else {
					return c
				}
			}(), acc),
		)
	}
}

// Qualifies every type of a list in the module's scope.
func xaModRwTypeAll(ts any, tpset any, env any, acc any) any {
	if (pairp(ts) == nil) {
		return reverse(acc)
	} else {
		return xaModRwTypeAll(alTail(ts), tpset, env, alCons(xaModRwType(alHead(ts), tpset, env), acc))
	}
}

// Resolves the trait constraints of a definition header before it is qualified.
func xaModRwDefHdrCons(hdr any, env any) any {
	if (pairp(hdr) && alTruthy(xaProperListP(hdr)) && symbolp(alHead(hdr))) {
		return alCons(alHead(hdr), xaModRwHdrTcons(alTail(hdr), env, nil))
	} else {
		return hdr
	}
}

// Rewrites a `def`/`defun` form: qualifies its name, marks non-exported module defs `defun-local`, and
// qualifies signature/body.
func xaModRwDefForm(f any, env any) any {
	curmod := nth(0, env)
	hn := stringDowncase(alStr(alHead(f)))
	hdr := nth(1, f)
	isgen := pairp(hdr)
	hinfo := func() any { if alTruthy(isgen) { return xaParseFnHdr(hdr, "Function error") }; return nil }()
	lowfn := func() any { if alTruthy(isgen) { return nth(0, hinfo) }; return stringDowncase(alStr(hdr)) }()
	nhdr := xaModRwTopHdr(xaModRwDefHdrCons(hdr, env), curmod)
	env1 := func() any { if alTruthy(isgen) { return xaModEnvWithTpset(env, xaStrListToAvl(nth(2, hinfo), nil)) }; return env }()
	expmap := func() any { if (curmod == nil) { return nil }; return nth(0, alTail(xaAvlGet(curmod, nth(6, env)))) }()
	isloc := (alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		((!(curmod == nil)) && (xaSbHasP(lowfn, expmap) == nil)))
	outhd := func() any { if alTruthy(isloc) { return alSym("defun-local") }; return alSym("defun") }()
	pr := xaModRwParams(nth(2, f), nil, env1)
	nparams := nth(0, pr)
	lex0 := nth(1, pr)
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	hasret := nth(0, sig)
	nret := func() any { if alTruthy(hasret) { return xaModRwRetSig(nth(1, sig), lex0, env1) }; return nil }()
	hascap := nth(2, sig)
	rawcap := nth(3, sig)
	nbody := xaModRwContractsBody(nth(4, sig), lex0, env1, nil)
	withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, nbody) }; return nbody }()
	nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
	return alCons(outhd, alCons(nhdr, alCons(nparams, nrest)))
}

// Copies module type-arity entries into a temporary `__typ_decl:` AVL table for `xa-mac-struct-fields-in-with`.
func xaModPutTdecls(ks any, typmap any, stbl any) any {
	if (ks == nil) {
		return stbl
	} else {
		k := alHead(ks)
		thit := xaAvlGet(k, typmap)
		ar := func() any { if (thit == nil) { return 0 }; return alTail(thit) }()
		return xaModPutTdecls(
			alTail(ks),
			typmap,
			xaAvlPut(alCat("__typ_decl:", k), []any{true, ar, nil}, stbl),
		)
	}
}

// Collects `defmacro` parameter names (including dotted rest args, ignoring `&rest`) into the macro's lexical scope.
func xaModMacParamLex(ps any, lex any) any {
	if (ps == nil) {
		return lex
	} else if symbolp(ps) {
		return xaAvlPut(stringDowncase(alStr(ps)), true, lex)
	} else if pairp(ps) {
		p := alHead(ps)
		if (symbolp(p) && (alEqual(stringDowncase(alStr(p)), "&rest") == nil)) {
			return xaModMacParamLex(alTail(ps), xaAvlPut(stringDowncase(alStr(p)), true, lex))
		} else {
			return xaModMacParamLex(alTail(ps), lex)
		}
	} else {
		return lex
	}
}

// the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
func xaModEnvMt(env any) any {
	return []any{
		nth(0, env),
		nth(1, env),
		nth(2, env),
		nth(3, env),
		nth(4, env),
		nth(5, env),
		nth(6, env),
		true,
		nth(8, env),
		nth(9, env),
		nth(10, env),
		xaNthSafe(11, env),
		xaNthSafe(12, env),
		xaNthSafe(13, env),
	}
}

// names of the module's function definitions that some flowing position names (they get a macro-time copy)
func xaMflCopyset(forms any, fv any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		fn0 := func() any { if (pairp(f) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
		return xaMflCopyset(
			alTail(forms),
			fv,
			func() any {
				if (pairp(f) &&
					symbolp(alHead(f)) &&
					(!(fn0 == nil)) &&
					pairp(alTail(alTail(f))) &&
					alTruthy(func() any {
						hn := stringDowncase(alStr(alHead(f)))
						return (alEqual(hn, "def") ||
							alEqual(hn, "defun") ||
							alEqual(hn, "def-") ||
							alEqual(hn, "defun-local"))
					}()) &&
					(!(xaSbHasP(stringDowncase(alStr(fn0)), fv) == nil))) {
					return xaAvlPut(stringDowncase(alStr(fn0)), true, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
func xaModRwDefCopy(f any, env any) any {
	curmod := nth(0, env)
	hdr := nth(1, f)
	fn0 := xaDefHdrName(hdr)
	lowfn := func() any { if (fn0 == nil) { return "" }; return stringDowncase(alStr(fn0)) }()
	if ((!(curmod == nil)) && (!(fn0 == nil)) && (!(xaSbHasP(lowfn, nth(10, env)) == nil))) {
		mhsym := alSym(alCat("__xa_mh_", lowfn))
		mhhdr := func() any { if pairp(hdr) { return alCons(mhsym, alTail(hdr)) }; return mhsym }()
		cf := xaModRwDefForm(alCons(alHead(f), alCons(mhhdr, alTail(alTail(f)))), xaModEnvMt(env))
		return alCons(alSym("defun-local"), alTail(cf))
	} else {
		return nil
	}
}

// Qualifies a `defmacro` name and rewrites its body in macro-time hygiene mode (`xa-mod-env-mt`).
func xaModRwDefmacroForm(f any, env any) any {
	if ((xaProperListP(f) == nil) || (xaListLen(f) < 4) || (symbolp(nth(1, f)) == nil)) {
		panic("Malformed defmacro: expected (defmacro name (params...) body...)")
	} else {
		curmod := nth(0, env)
		fnm := nth(1, f)
		lowfn := stringDowncase(alStr(fnm))
		nfnm := func() any { if (curmod == nil) { return fnm }; return alSym(alCat(curmod, alCat("/", lowfn))) }()
		ps := nth(2, f)
		lex0 := xaModMacParamLex(ps, nil)
		env2 := func() any { if ((curmod == nil) && (nth(4, env) == nil) && (nth(5, env) == nil)) { return env }; return xaModEnvMt(env) }()
		nbody := xaModRwExprsRev(alTail(alTail(alTail(f))), lex0, env2, nil)
		return alCons(alSym("defmacro"), alCons(nfnm, alCons(ps, nbody)))
	}
}

// Qualifies the name a `trait` declaration binds inside a module (`Ord` -> `m/Ord`). A declared name is a
// binder, never a reference, so a `/` written by hand is rejected with the trait pass's own diagnostic: a
// qualified binder would otherwise claim a name another module owns.
func xaModRwTraitName(s any, curmod any) any {
	nm := stringDowncase(alStr(s))
	if (stringFind(nm, "/", 0) >= 0) {
		panic(alCat("Trait error: invalid trait name ", nm))
	} else if (curmod == nil) {
		return alSym(nm)
	} else {
		return alSym(alCat(curmod, alCat("/", nm)))
	}
}

// Qualifies a method name a `trait` or `impl` block declares inside a module (`cmp` -> `m/cmp`). An impl of
// another module's trait defines its methods under the module writing it, which is what keeps each impl body
// with the privacy of its own module; a `/` written by hand is rejected as in a trait declaration.
func xaModRwMethodName(s any, curmod any, tdisp any) any {
	nm := stringDowncase(alStr(s))
	if (stringFind(nm, "/", 0) >= 0) {
		panic(alCat("Trait error: invalid method name ", alCat(nm, alCat(" in trait ", tdisp))))
	} else if (curmod == nil) {
		return alSym(nm)
	} else {
		return alSym(alCat(curmod, alCat("/", nm)))
	}
}

// Collects the type-parameter names of a `(Name a)` trait header into a lexical set, so the trait's own type
// parameter stays unqualified in every method signature.
func xaModTpSet(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else {
		return xaModTpSet(
			alTail(ps),
			func() any { if symbolp(alHead(ps)) { return xaAvlPut(stringDowncase(alStr(alHead(ps))), true, acc) }; return acc }(),
		)
	}
}

// Qualifies the `requires` / `ensures` / `decreases` clauses that may follow a trait method's signature (no body
// follows them, so unlike a function's contracts every remaining clause is one).
func xaModRwTraitCtrs(cs any, lex any, env any, acc any) any {
	if (pairp(cs) == nil) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		if (pairp(c) && symbolp(alHead(c)) && alTruthy(xaProperListP(c))) {
			elex := func() any { if alEqual(stringDowncase(alStr(alHead(c))), "ensures") { return xaAvlPut("result", true, lex) }; return lex }()
			return xaModRwTraitCtrs(
				alTail(cs),
				lex,
				env,
				alCons(alCons(alHead(c), xaModRwExprs(alTail(c), elex, env)), acc),
			)
		} else {
			return xaModRwTraitCtrs(alTail(cs), lex, env, alCons(c, acc))
		}
	}
}

// Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
// the trait validator to report. The return goes through `xa-mod-rw-ret-sig`, as an impl method's does: read as a
// plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became `m/pos-p`, and every
// impl was rejected for returning a different type.
func xaModRwTraitMsig(rest any, lex any, env any) any {
	if ((pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest))) == nil) {
		return rest
	} else {
		nret := xaModRwRetSig(nth(1, rest), lex, env)
		tail := alTail(alTail(rest))
		has := alAnd(pairp(tail), func() any { return xaTrCapSpecP(alHead(tail)) })
		ctrs := xaModRwTraitCtrs(
			func() any { if alTruthy(has) { return alTail(tail) }; return tail }(),
			lex,
			env,
			nil,
		)
		wcap := func() any { if alTruthy(has) { return alCons(alHead(tail), ctrs) }; return ctrs }()
		return alCons(alHead(rest), alCons(nret, wcap))
	}
}

// Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
// module and every type and contract expression is resolved in the module's scope. A Wave-T11 default method
// `(def le ((x a) (y a)) -> bool ...)` is qualified like an impl method, so the module prefix lands on the
// method name (`m/le`, a real exported member) and never on the `def` keyword that heads the entry.
func xaModRwTraitMethod(m any, curmod any, tpset any, env any, tdisp any) any {
	if (xaTrChkTraitEntry(m, tdisp) == nil) {
		return m
	} else if alTruthy(xaModTraitDefEntryP(m)) {
		return xaModRwImplMethod(m, curmod, xaModEnvWithTpset(env, tpset), tdisp)
	} else if (alAnd(
		pairp(m),
		func() any {
			return alAnd(
				symbolp(alHead(m)),
				func() any {
					return alAnd(
						(!(alHead(m) == nil)),
						func() any {
							return alAnd(xaProperListP(m), func() any { return pairp(alTail(m)) })
						},
					)
				},
			)
		},
	) == nil) {
		return m
	} else {
		nm := xaModRwMethodName(alHead(m), curmod, tdisp)
		env1 := xaModEnvWithTpset(env, tpset)
		pr := xaModRwParams(nth(1, m), nil, env1)
		nsig := xaModRwTraitMsig(alTail(alTail(m)), nth(1, pr), env1)
		return alCons(nm, alCons(nth(0, pr), nsig))
	}
}

// Qualifies every method declaration of one trait, parsing an optional `:super <spec>` clause rather than
// mistaking the keyword's spec for a method declaration. The spec's trait names resolve in the module's own
// scope, so `:super (Eq a)` written inside `(module m ...)` becomes `:super (m/Eq a)` and `:super (m1/Eq a)`
// keeps the one canonical identity of the imported trait; `((Eq a) (Show a))` resolves each entry. Neither the
// `:super` keyword nor any entry of its spec is ever qualified as a trait method.
func xaModRwTraitMethods(ms any, curmod any, tpset any, env any, tdisp any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else if (alTruthy(xaTrSuperKwP(alHead(ms))) && pairp(alTail(ms))) {
		return xaModRwTraitMethods(
			alTail(alTail(ms)),
			curmod,
			tpset,
			env,
			tdisp,
			alCons(xaModRwSuperSpec(nth(1, ms), env), alCons(alHead(ms), acc)),
		)
	} else if alTruthy(xaTrmpAssocEntryP(alHead(ms))) {
		return xaModRwTraitMethods(
			alTail(ms),
			curmod,
			tpset,
			env,
			tdisp,
			alCons(xaModRwAssocDecl(alHead(ms), curmod, env, tdisp), acc),
		)
	} else {
		return xaModRwTraitMethods(
			alTail(ms),
			curmod,
			tpset,
			env,
			tdisp,
			alCons(xaModRwTraitMethod(alHead(ms), curmod, tpset, env, tdisp), acc),
		)
	}
}

// Resolves the trait names of a `:super` clause spec in the module's scope. A single `(Eq a)` entry and the
// `((Eq a) (Show a))` list of several are told apart exactly as `xa-tr-split-super` tells them apart, by
// whether the spec's first element is the trait name or a nested entry; a malformed spec is left for the
// trait validator to report.
func xaModRwSuperSpec(spec any, env any) any {
	if (alAnd(pairp(spec), func() any { return xaProperListP(spec) }) == nil) {
		return spec
	} else if symbolp(alHead(spec)) {
		return xaModRwSuperEntry(spec, env)
	} else {
		return xaModRwSuperList(spec, env, nil)
	}
}

// Resolves each entry of a multi-supertrait `:super` spec.
func xaModRwSuperList(es any, env any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else if (!pairp(es)) {
		return xaRevPrepend(acc, es)
	} else {
		return xaModRwSuperList(alTail(es), env, alCons(xaModRwSuperEntry(alHead(es), env), acc))
	}
}

// Resolves one `(Super a)` entry of a `:super` clause: only the trait name is qualified, the declaring trait's
// own type parameter stays exactly as written.
func xaModRwSuperEntry(e any, env any) any {
	if (pairp(e) && alTruthy(xaProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
		return alCons(xaModRwSym(alHead(e), nil, nil, env), alTail(e))
	} else {
		return e
	}
}

// Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name` and
// each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept private
// and aliased exactly as a struct or a function of the same module is.
func xaModRwTraitForm(f any, env any) any {
	curmod := nth(0, env)
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			pairp(hdr) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr))) {
			return true
		} else {
			panic("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
		}
	}()
	tdisp := stringDowncase(alStr(alHead(hdr)))
	nname := xaModRwTraitName(alHead(hdr), curmod)
	tpset := xaModTpSet(alTail(hdr), nil)
	nms := xaModRwTraitMethods(alTail(alTail(f)), curmod, tpset, env, tdisp, nil)
	return alCons(alHead(f), alCons(alCons(nname, alTail(hdr)), nms))
}

// Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
// module writing the impl, and its signature, contracts and body are resolved in that module's scope.
func xaModRwImplMethod(d any, curmod any, env any, tdisp any) any {
	if (alAnd(
		pairp(d),
		func() any {
			return alAnd(
				symbolp(alHead(d)),
				func() any {
					return alAnd(
						xaProperListP(d),
						func() any {
							return alAnd(
								xaStrIn(stringDowncase(alStr(alHead(d))), "def", "defun", "def-", "defun-local"),
								func() any {
									return (pairp(alTail(d)) && symbolp(nth(1, d)) && (!(nth(1, d) == nil)) && pairp(alTail(alTail(d))))
								},
							)
						},
					)
				},
			)
		},
	) == nil) {
		return d
	} else {
		nm := xaModRwMethodName(nth(1, d), curmod, tdisp)
		pr := xaModRwParams(nth(2, d), nil, env)
		lex := nth(1, pr)
		sig := xaSplitDefunSig(alTail(alTail(alTail(d))))
		hasret := nth(0, sig)
		nret := func() any { if alTruthy(hasret) { return xaModRwRetSig(nth(1, sig), lex, env) }; return nil }()
		hascap := nth(2, sig)
		nbody := xaModRwContractsBody(nth(4, sig), lex, env, nil)
		withcap := func() any { if alTruthy(hascap) { return alCons(nth(3, sig), nbody) }; return nbody }()
		nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
		return alCons(alHead(d), alCons(nm, alCons(nth(0, pr), nrest)))
	}
}

// Qualifies every method of one impl block.
func xaModRwImplMethods(ds any, curmod any, env any, tdisp any, acc any) any {
	if (pairp(ds) == nil) {
		return reverse(acc)
	} else {
		return xaModRwImplMethods(
			alTail(ds),
			curmod,
			env,
			tdisp,
			alCons(func() any { if alTruthy(xaTrmpAssocEntryP(alHead(ds))) { return xaModRwAssocBind(alHead(ds), env) }; return xaModRwImplMethod(alHead(ds), curmod, env, tdisp) }(), acc),
		)
	}
}

// Qualifies a trait's `(:type Name Bound ...)` entry inside a module: the name becomes the member `m/Name` (the
// spelling the module's type scope resolves `Name` to) and each bound resolves as a trait.
func xaModRwAssocDecl(e any, curmod any, env any, tdisp any) any {
	if (alTruthy(xaProperListP(e)) && pairp(alTail(e)) && symbolp(nth(1, e)) && (!(nth(1, e) == nil))) {
		return alCons(alHead(e), alCons(xaModRwMethodName(nth(1, e), curmod, tdisp), xaModRwHdrTnames(alTail(alTail(e)), env, nil)))
	} else {
		return e
	}
}

// Qualifies an impl's `(:type Name T)` binding: the name resolves as a type-scope member, `T` as a type (the
// impl's own type parameters are already in the environment's type-parameter scope).
func xaModRwAssocBind(e any, env any) any {
	if (alTruthy(xaProperListP(e)) &&
		alEqual(xaListLen(e), 3) &&
		symbolp(nth(1, e)) &&
		(!(nth(1, e) == nil))) {
		return []any{
			alHead(e),
			xaModRwSym(nth(1, e), xaNthSafe(11, env), true, env),
			xaModRwType(nth(2, e), xaNthSafe(11, env), env),
		}
	} else {
		return e
	}
}

// Qualifies an `(impl ...)` declaration, concrete or parameterized. The two spellings are told apart by the
// one shared predicate Pass A uses (`xa-tr-pimpl-form-p`), so module flattening and trait lowering can never
// disagree about which shape a form has.
func xaModRwImplForm(f any, env any) any {
	if alTruthy(xaTrPimplFormP(f)) {
		return xaModRwPimplForm(f, env)
	} else {
		return xaModRwCimplForm(f, env)
	}
}

// Qualifies a concrete `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
// declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps private),
// and the target type through the same type scope every signature uses, so one `(trait, type)` pair names one
// impl across the whole program wherever either side was declared.
func xaModRwCimplForm(f any, env any) any {
	curmod := nth(0, env)
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			pairp(hdr) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr)) &&
			pairp(alTail(hdr))) {
			return true
		} else {
			panic("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
		}
	}()
	tdisp := stringDowncase(alStr(alHead(hdr)))
	ntr := xaModRwSym(alHead(hdr), nil, nil, env)
	ntys := xaModRwTypeAll(alTail(hdr), nil, env, nil)
	nds := xaModRwImplMethods(alTail(alTail(f)), curmod, env, tdisp, nil)
	return alCons(alHead(f), alCons(alCons(ntr, ntys), nds))
}

// Qualifies a parameterized `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` declaration, the
// bare `(impl (a) ...)` spelling of an unconstrained parameter included. The impl's own type parameters are
// put in scope first, so they stay unqualified in the target type and in every method signature, while each
// constraint trait, the header trait and the target constructor resolve exactly as in a concrete impl. Before
// Wave-T11 this form fell into the concrete shape check and failed any program that declared a module.
func xaModRwPimplForm(f any, env any) any {
	curmod := nth(0, env)
	tpsraw := nth(1, f)
	hdr := nth(2, f)
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			alTruthy(xaProperListP(tpsraw)) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr)) &&
			pairp(alTail(hdr))) {
			return true
		} else {
			panic("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
		}
	}()
	tpset := xaModPimplTpSet(tpsraw, xaNthSafe(11, env))
	env1 := xaModEnvWithTpset(env, tpset)
	tdisp := stringDowncase(alStr(alHead(hdr)))
	ntps := xaModRwPimplTps(tpsraw, env, nil)
	ntr := xaModRwSym(alHead(hdr), nil, nil, env)
	ntys := xaModRwTypeAll(alTail(hdr), tpset, env1, nil)
	nds := xaModRwImplMethods(alTail(alTail(alTail(f))), curmod, env1, tdisp, nil)
	return alCons(alHead(f), alCons(ntps, alCons(alCons(ntr, ntys), nds)))
}

// Collects the type-parameter names a parameterized impl declares, the bare `a` and the constrained
// `(a Trait ...)` spellings alike, onto the enclosing type-parameter scope.
func xaModPimplTpSet(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else {
		return xaModPimplTpSet(
			alTail(ps),
			func() any {
				p := alHead(ps)
				if (symbolp(p) && (!(p == nil))) {
					return xaAvlPut(stringDowncase(alStr(p)), true, acc)
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return xaAvlPut(stringDowncase(alStr(alHead(p))), true, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Resolves the trait names constraining each type parameter of a parameterized impl through the module's
// scope (and the `:where` constraints after a keyword, as in a generic header), leaving a bare or malformed
// parameter for the trait validator to report.
func xaModRwPimplTps(ps any, env any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (!pairp(ps)) {
		return xaRevPrepend(acc, ps)
	} else if alTruthy(xaTrmpKwP(alHead(ps))) {
		return xaRevPrepend(
			acc,
			alCons(alHead(ps), xaModRwWhereCons(alTail(ps), xaModPimplTpSet(reverse(acc), xaNthSafe(11, env)), env, nil)),
		)
	} else {
		return xaModRwPimplTps(alTail(ps), env, alCons(xaModRwHdrTcon(alHead(ps), env), acc))
	}
}

// Explicit-stack Pass 2 of module expansion returning `(rewritten-forms . top-unqual)`: flattens `module` bodies,
// processes `import`s, emits helper copies, and qualifies forms while preserving top-level unqualified imports.
func xaModRwTopListU(globalDecls any, partial any, forms any, env any, stk any, acc any) any {
	if (forms == nil) {
		if (stk == nil) {
			return alCons(reverse(acc), nth(4, env))
		} else {
			top := alHead(stk)
			return xaModRwTopListU(globalDecls, partial, alTail(top), alHead(top), alTail(stk), acc)
		}
	} else {
		f := alHead(forms)
		curmod := nth(0, env)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				mname := stringDowncase(alStr(nth(1, f)))
				mrec := alTail(xaAvlGet(mname, nth(6, env)))
				mfl := xaMflModule(alTail(alTail(f)))
				menv := []any{
					mname,
					nth(1, mrec),
					nth(2, mrec),
					nth(3, mrec),
					nil,
					nil,
					nth(6, env),
					nil,
					alTail(mfl),
					alHead(mfl),
					func() any { if (alHead(mfl) == nil) { return nil }; return xaMflCopyset(alTail(alTail(f)), alHead(mfl), nil) }(),
					nil,
					xaNthSafe(12, env),
					xaNthSafe(13, env),
				}
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(alTail(f)),
					menv,
					alCons(alCons(env, alTail(forms)), stk),
					acc,
				)
			} else if alEqual(hn, "import") {
				res := xaModProcessImport(f, curmod, nth(1, env), nth(4, env), nth(5, env), nth(6, env), partial)
				nenv := []any{
					curmod,
					nth(1, env),
					nth(2, env),
					nth(3, env),
					alHead(res),
					alTail(res),
					nth(6, env),
					nil,
					nth(8, env),
					nth(9, env),
					nth(10, env),
					xaNthSafe(11, env),
					xaNthSafe(12, env),
					xaNthSafe(13, env),
				}
				return xaModRwTopListU(globalDecls, partial, alTail(forms), nenv, stk, acc)
			} else if alEqual(hn, "export") {
				if (curmod == nil) {
					return xaModRwTopListU(globalDecls, partial, alTail(forms), env, stk, alCons(f, acc))
				} else {
					return xaModRwTopListU(globalDecls, partial, alTail(forms), env, stk, acc)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				cp := xaModRwDefCopy(f, env)
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(forms),
					env,
					stk,
					func() any { if (cp == nil) { return alCons(xaModRwDefForm(f, env), acc) }; return alCons(cp, alCons(xaModRwDefForm(f, env), acc)) }(),
				)
			} else if alEqual(hn, "trait") {
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(forms),
					env,
					stk,
					alCons(xaModRwTraitForm(f, env), acc),
				)
			} else if alEqual(hn, "impl") {
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(forms),
					env,
					stk,
					alCons(xaModRwImplForm(f, env), acc),
				)
			} else if alEqual(hn, "defmacro") {
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(forms),
					env,
					stk,
					alCons(xaModRwDefmacroForm(f, env), acc),
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				_pchk := func() any { if alTruthy(xaProperListP(f)) { return true }; return func() any { panic("Struct error: malformed struct form") }() }()
				tpset := xaStrListToAvl(nth(2, hinfo), nil)
				alltypmap := xaModAllTypesEnv(env)
				alltyps := xaModPutTdecls(
					xaAvlKeysStk([]any{alltypmap}, nil),
					alltypmap,
					xaAvlPut("__all_tparams", tpset, globalDecls),
				)
				fields0 := xaMacStructFieldsInWith(f, alltyps, tpset)
				fields := xaMacRewriteFieldsTypePromote(fields0, alltyps, tpset, nil)
				qname := func() any { if (curmod == nil) { return nth(0, hinfo) }; return alCat(curmod, alCat("/", nth(0, hinfo))) }()
				_fchk := xaMacValidateFields(fields, "Struct error", qname, nil)
				nhdr := xaModRwTopHdr(nth(1, f), curmod)
				nfs := xaModRwStructFields(fields, tpset, env, nil)
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(forms),
					env,
					stk,
					alCons(alCons(alHead(f), alCons(nhdr, nfs)), acc),
				)
			} else if alEqual(hn, "data") {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tpset := xaStrListToAvl(nth(2, hinfo), nil)
				alltypmap := xaModAllTypesEnv(env)
				alltyps := xaModPutTdecls(
					xaAvlKeysStk([]any{alltypmap}, nil),
					alltypmap,
					xaAvlPut("__all_tparams", tpset, globalDecls),
				)
				nhdr := xaModRwTopHdr(nth(1, f), curmod)
				nvs := xaModRwDataVars(alTail(alTail(f)), curmod, alltyps, tpset, env, nil)
				return xaModRwTopListU(
					globalDecls,
					partial,
					alTail(forms),
					env,
					stk,
					alCons(alCons(alSym("data"), alCons(nhdr, nvs)), acc),
				)
			} else if alEqual(hn, "type") {
				if ((xaProperListP(f) == nil) || (!(alEqual(xaListLen(f), 3)))) {
					panic("Type error: expected (type Name Target)")
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Type error")
					tpset := xaStrListToAvl(nth(2, hinfo), nil)
					nhdr := xaModRwTopHdr(nth(1, f), curmod)
					ntgt := xaModRwType(nth(2, f), tpset, env)
					return xaModRwTopListU(
						globalDecls,
						partial,
						alTail(forms),
						env,
						stk,
						alCons([]any{alSym("type"), nhdr, ntgt}, acc),
					)
				}
			} else {
				nf := xaModRwExpr(f, nil, env)
				outf := func() any { if (curmod == nil) { return nf }; return []any{alSym("__xa_mod_top"), curmod, nf} }()
				return xaModRwTopListU(globalDecls, partial, alTail(forms), env, stk, alCons(outf, acc))
			}
		} else {
			nf := xaModRwExpr(f, nil, env)
			outf := func() any { if (curmod == nil) { return nf }; return []any{alSym("__xa_mod_top"), curmod, nf} }()
			return xaModRwTopListU(globalDecls, partial, alTail(forms), env, stk, alCons(outf, acc))
		}
	}
}

// Records every non-exported `mod/name` symbol of one module into the module-privacy map.
func xaModPrivKeysLoop(ks any, mname any, expmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		d := alHead(ks)
		nacc := func() any { if (xaSbHasP(d, expmap) == nil) { return xaAvlPut(alCat(mname, alCat("/", d)), mname, acc) }; return acc }()
		return xaModPrivKeysLoop(alTail(ks), mname, expmap, nacc)
	}
}

// Builds the whole-program privacy map (`mod/name -> owning-mod`) across all declared modules.
func xaModBuildPrivmapLoop(mnames any, modmap any, acc any) any {
	if (mnames == nil) {
		return acc
	} else {
		mname := alHead(mnames)
		mrec := alTail(xaAvlGet(mname, modmap))
		expmap := nth(0, mrec)
		defmap := nth(1, mrec)
		nacc := xaModPrivKeysLoop(xaAvlKeysStk([]any{defmap}, nil), mname, expmap, acc)
		return xaModBuildPrivmapLoop(alTail(mnames), modmap, nacc)
	}
}

// Increments the authorized definition count for a module-qualified `fn:`/`mac:`/`typ:` key.
func xaModAcInc(key any, acc any) any {
	hit := xaAvlGet(key, acc)
	return xaAvlPut(key, func() any { if (hit == nil) { return 1 }; return (alTail(hit) + 1) }(), acc)
}

// Increments authorized definition counts for a list of generated symbol keys.
func xaModAcIncList(keys any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		return xaModAcIncList(alTail(keys), xaModAcInc(alHead(keys), acc))
	}
}

// Consumes one authorized slot for a module-qualified definition, failing if user/macro code forged an
// unauthorized `mod/name` def.
func xaModAcConsume(key any, acc any) any {
	hit := xaAvlGet(key, acc)
	if ((hit == nil) || (alTail(hit) <= 0)) {
		return alCons(nil, acc)
	} else {
		return alCons(true, xaAvlPut(key, (alTail(hit) - 1), acc))
	}
}

// Generates authorized `fn:` keys for a module-qualified struct's `<name>-<field>` and `<name>-with-<field>` functions
// (an improper tail is skipped: the expanded declaration is rejected later by the field validator).
func xaModStructFieldKeys(sname any, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fnm := stringDowncase(alStr(xaMacFieldName(alHead(fields))))
		return xaModStructFieldKeys(
			sname,
			alTail(fields),
			alCons(alCat("fn:", alCat(sname, alCat("-", fnm))), alCons(alCat("fn:", alCat(sname, alCat("-with-", fnm))), acc)),
		)
	}
}

// Generates the complete list of authorized `fn:` keys (`make-*`, `*-p`, accessors/updaters) for a module struct.
func xaModStructGenKeys(sname any, fields any) any {
	mp := xaSplitModPrefix(sname)
	mk := alCat("fn:", alCat(alHead(mp), alCat("make-", alTail(mp))))
	pr := alCat("fn:", alCat(sname, "-p"))
	return xaModStructFieldKeys(sname, fields, []any{mk, pr})
}

// Generates authorized `fn:` keys for an ADT variant's `<variant>-<field>` accessors, skipping an improper tail that the
// expanded `data` validator rejects.
func xaModDataFieldKeys(vname any, fspecs any, acc any) any {
	if (!pairp(fspecs)) {
		return acc
	} else {
		fnm := stringDowncase(alStr(xaMacFieldName(alHead(fspecs))))
		return xaModDataFieldKeys(
			vname,
			alTail(fspecs),
			alCons(alCat("fn:", alCat(vname, alCat("-", fnm))), acc),
		)
	}
}

// Generates authorized `fn:` keys for every ADT variant's constructor, `-p` predicate, and field accessors, tolerating
// malformed variants (rejected later by the expanded `data` validator).
func xaModDataVarKeys(vars any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		vname := stringDowncase(alStr(func() any { if pairp(v) { return alHead(v) }; return v }()))
		fspecs := func() any { if symbolp(v) { return nil }; return alTail(v) }()
		a1 := alCons(alCat("fn:", vname), alCons(alCat("fn:", alCat(vname, "-p")), acc))
		return xaModDataVarKeys(alTail(vars), xaModDataFieldKeys(vname, fspecs, a1))
	}
}

// Generates the complete list of authorized `fn:` keys for a module-qualified `data` declaration.
func xaModDataGenKeys(tname any, vars any) any {
	return xaModDataVarKeys(vars, []any{alCat("fn:", alCat(tname, "-p"))})
}

// Associates a module-qualified struct/data type with its expansion-authorized `fn:` keys under `"exp:<tname>"`.
func xaModPutExpKeys(tname any, gkeys any, acc any) any {
	ehit := xaAvlGet(alCat("exp:", tname), acc)
	prev := func() any { if (ehit == nil) { return nil }; return alTail(ehit) }()
	return xaAvlPut(alCat("exp:", tname), xaAppendFast(gkeys, prev), acc)
}

// Tallies every legitimate module-qualified function, macro, struct, ADT, trait (`trt:<name>`) and impl (`imp:<module>`,
// one per impl block a module writes) emitted by `xa-expand-modules` to block forged `/` declarations.
func xaModBuildAuthcounts(stbl any, forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "def") ||
					alEqual(hn, "def-")) &&
				(!(xaDefHdrName(nth(1, f)) == nil))) {
				low := stringDowncase(alStr(xaDefHdrName(nth(1, f))))
				if (stringFind(low, "/", 0) >= 0) {
					return xaModBuildAuthcounts(stbl, alTail(forms), xaModAcInc(alCat("fn:", low), acc))
				} else {
					return xaModBuildAuthcounts(stbl, alTail(forms), acc)
				}
			} else if (alEqual(hn, "trait") || alEqual(hn, "impl")) {
				names := xaModDeclNames(hn, f)
				own := func() any { if (names == nil) { return nil }; return xaTrNameMod(alHead(names)) }()
				return xaModBuildAuthcounts(
					stbl,
					alTail(forms),
					func() any {
						if (own == nil) {
							return acc
						} else if alEqual(hn, "trait") {
							return xaModAcInc(alCat("trt:", alHead(names)), acc)
						} else {
							return xaModAcInc(alCat("imp:", own), acc)
						}
					}(),
				)
			} else if (alEqual(hn, "defmacro") && symbolp(nth(1, f))) {
				low := stringDowncase(alStr(nth(1, f)))
				if (stringFind(low, "/", 0) >= 0) {
					return xaModBuildAuthcounts(stbl, alTail(forms), xaModAcInc(alCat("mac:", low), acc))
				} else {
					return xaModBuildAuthcounts(stbl, alTail(forms), acc)
				}
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sname := nth(0, hinfo)
				if (stringFind(sname, "/", 0) >= 0) {
					tpset := xaStrListToAvl(nth(2, hinfo), nil)
					fields := xaMacStructFieldsInWith(f, stbl, tpset)
					gkeys := xaModStructGenKeys(sname, fields)
					__th_1 := acc
					__th_2 := xaModAcInc(alCat("typ:", sname), __th_1)
					__th_3 := xaModPutExpKeys(sname, gkeys, __th_2)
					return xaModBuildAuthcounts(stbl, alTail(forms), __th_3)
				} else {
					return xaModBuildAuthcounts(stbl, alTail(forms), acc)
				}
			} else if alEqual(hn, "data") {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tname := nth(0, hinfo)
				if (stringFind(tname, "/", 0) >= 0) {
					gkeys := xaModDataGenKeys(tname, alTail(alTail(f)))
					__th_1 := acc
					__th_2 := xaModAcInc(alCat("typ:", tname), __th_1)
					__th_3 := xaModPutExpKeys(tname, gkeys, __th_2)
					return xaModBuildAuthcounts(stbl, alTail(forms), __th_3)
				} else {
					return xaModBuildAuthcounts(stbl, alTail(forms), acc)
				}
			} else if alEqual(hn, "type") {
				hinfo := xaParseTypeHdr(nth(1, f), "Type error")
				tname := nth(0, hinfo)
				if (stringFind(tname, "/", 0) >= 0) {
					return xaModBuildAuthcounts(stbl, alTail(forms), xaModAcInc(alCat("typ:", tname), acc))
				} else {
					return xaModBuildAuthcounts(stbl, alTail(forms), acc)
				}
			} else {
				return xaModBuildAuthcounts(stbl, alTail(forms), acc)
			}
		} else {
			return xaModBuildAuthcounts(stbl, alTail(forms), acc)
		}
	}
}

// Collects lowercase symbol names from a top-level import's `:only` list without throwing on malformed input.
func xaModImpOnlySet(syms any, acc any) any {
	if (syms == nil) {
		return alCons(true, acc)
	} else if (pairp(syms) && symbolp(alHead(syms)) && (!(alHead(syms) == nil))) {
		return xaModImpOnlySet(alTail(syms), xaAvlPut(stringDowncase(alStr(alHead(syms))), true, acc))
	} else {
		return nil
	}
}

// Parses top-level import options to detect unqualified imports (`:as` absent) and any `:only` filter without throwing.
func xaModImpUnqualOpts(opts any, hasonly any, onlyset any) any {
	if (opts == nil) {
		return []any{true, hasonly, onlyset}
	} else if (symbolp(alHead(opts)) == nil) {
		return nil
	} else {
		ks := stringDowncase(alStr(alHead(opts)))
		if alEqual(ks, ":as") {
			return nil
		} else if alEqual(ks, ":only") {
			if (alTruthy(hasonly) || (pairp(alTail(opts)) == nil) || (xaProperListP(nth(1, opts)) == nil)) {
				return nil
			} else {
				os := xaModImpOnlySet(nth(1, opts), nil)
				if (os == nil) {
					return nil
				} else {
					return xaModImpUnqualOpts(alTail(alTail(opts)), true, alTail(os))
				}
			}
		} else {
			return nil
		}
	}
}

// Adds unqualified-imported exported type declarations from one module into `stbl` for top-level struct parsing.
func xaModImpAddTypes(ks any, expmap any, typmap any, hasonly any, onlyset any, stbl any) any {
	if (ks == nil) {
		return stbl
	} else {
		k := alHead(ks)
		if ((!(xaSbHasP(k, expmap) == nil)) && ((hasonly == nil) || (!(xaSbHasP(k, onlyset) == nil)))) {
			thit := xaAvlGet(k, typmap)
			ar := func() any { if (thit == nil) { return 0 }; return alTail(thit) }()
			return xaModImpAddTypes(
				alTail(ks),
				expmap,
				typmap,
				hasonly,
				onlyset,
				xaAvlPut(alCat("__typ_decl:", k), []any{true, ar, nil}, stbl),
			)
		} else {
			return xaModImpAddTypes(alTail(ks), expmap, typmap, hasonly, onlyset, stbl)
		}
	}
}

// Extends `stbl` with exported type declarations brought into scope by an unqualified top-level `(import ...)`.
func xaModImpTypesStep(impform any, modmap any, stbl any) any {
	if ((xaProperListP(impform) == nil) ||
		(pairp(alTail(impform)) == nil) ||
		(symbolp(nth(1, impform)) == nil)) {
		return stbl
	} else {
		mhit := xaAvlGet(stringDowncase(alStr(nth(1, impform))), modmap)
		if (mhit == nil) {
			return stbl
		} else {
			opts := xaModImpUnqualOpts(alTail(alTail(impform)), nil, nil)
			if (opts == nil) {
				return stbl
			} else {
				mrec := alTail(mhit)
				typmap := nth(2, mrec)
				return xaModImpAddTypes(
					xaAvlKeysStk([]any{typmap}, nil),
					nth(0, mrec),
					typmap,
					nth(1, opts),
					nth(2, opts),
					stbl,
				)
			}
		}
	}
}

// Adds the names a top-level `struct`/`data`/`type`/`trait` declaration defines (type or trait name, constructor,
// predicate, field accessors and updaters) to the top-level definition set, tracking unqualified imported types in
// source order so single-field structs referencing imported types parse accurately before collision checks.
func xaModTopDeclDefs(forms any, modmap any, stbl any, defs any) any {
	if (forms == nil) {
		return defs
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "import") {
				return xaModTopDeclDefs(alTail(forms), modmap, xaModImpTypesStep(f, modmap, stbl), defs)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sname := nth(0, hinfo)
				d0 := xaAvlPut(
					sname,
					true,
					xaAvlPut(alCat("make-", sname), true, xaAvlPut(alCat(sname, "-p"), true, defs)),
				)
				d1 := func() any {
					if alTruthy(xaProperListP(f)) {
						fields := xaMacStructFieldsInWith(f, stbl, xaStrListToAvl(nth(2, hinfo), nil))
						if alTruthy(xaProperListP(fields)) {
							return xaModAddStructDefs(sname, fields, d0)
						} else {
							return d0
						}
					} else {
						return d0
					}
				}()
				return xaModTopDeclDefs(alTail(forms), modmap, stbl, d1)
			} else if alEqual(hn, "data") {
				tname := nth(0, xaParseTypeHdr(nth(1, f), "Data error"))
				return xaModTopDeclDefs(
					alTail(forms),
					modmap,
					stbl,
					xaAvlPut(tname, true, xaAvlPut(alCat(tname, "-p"), true, defs)),
				)
			} else if alEqual(hn, "type") {
				tname := nth(0, xaParseTypeHdr(nth(1, f), "Type error"))
				return xaModTopDeclDefs(alTail(forms), modmap, stbl, xaAvlPut(tname, true, defs))
			} else if (alEqual(hn, "trait") &&
				pairp(nth(1, f)) &&
				symbolp(alHead(nth(1, f))) &&
				(!(alHead(nth(1, f)) == nil))) {
				return xaModTopDeclDefs(
					alTail(forms),
					modmap,
					stbl,
					xaAvlPut(stringDowncase(alStr(alHead(nth(1, f)))), true, defs),
				)
			} else {
				return xaModTopDeclDefs(alTail(forms), modmap, stbl, defs)
			}
		} else {
			return xaModTopDeclDefs(alTail(forms), modmap, stbl, defs)
		}
	}
}

// Checks whether `xs` is a proper list of non-empty strings (for validating `__xa_mod_meta` lists).
func xaModValidStrListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if (stringp(alHead(xs)) && (alLen(alHead(xs)) > 0)) {
		return xaModValidStrListP(alTail(xs))
	} else {
		return nil
	}
}

// Checks whether `xs` is a proper list of `(name . arity)` pairs with non-empty string names and non-negative fixnum arities.
func xaModValidTypListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else {
		e := alHead(xs)
		if (pairp(e) &&
			stringp(alHead(e)) &&
			(alLen(alHead(e)) > 0) &&
			numberp(alTail(e)) &&
			alTruthy(xaFixnumFits(alTail(e))) &&
			(alTail(e) >= 0)) {
			return xaModValidTypListP(alTail(xs))
		} else {
			return nil
		}
	}
}

// Validates the shape and invariants of an `(__xa_mod_meta name exps typs nullaries macs)` XIF record.
func xaModValidMetaP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaProperListP(m),
				func() any {
					return alAnd(
						alEqual(xaListLen(m), 6),
						func() any {
							return alAnd(
								symbolp(alHead(m)),
								func() any {
									return alAnd(
										alEqual(stringDowncase(alStr(alHead(m))), "__xa_mod_meta"),
										func() any {
											return alAnd(
												stringp(nth(1, m)),
												func() any {
													return alAnd(
														xaModValidNameP(stringDowncase(nth(1, m))),
														func() any {
															return alAnd(
																xaModValidStrListP(nth(2, m)),
																func() any {
																	return alAnd(
																		xaModValidTypListP(nth(3, m)),
																		func() any {
																			return alAnd(xaModValidStrListP(nth(4, m)), func() any { return xaModValidStrListP(nth(5, m)) })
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

// Inserts every lowercased string in `xs` into an AVL map bound to `val`.
func xaModAvlFromStrs(xs any, val any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaModAvlFromStrs(alTail(xs), val, xaAvlPut(stringDowncase(alHead(xs)), val, acc))
	}
}

// Inserts every `(name . arity)` entry in `xs` into a type-arity AVL map.
func xaModAvlFromTyps(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		e := alHead(xs)
		return xaModAvlFromTyps(alTail(xs), xaAvlPut(stringDowncase(alHead(e)), alTail(e), acc))
	}
}

// Extracts sibling `(__xa_mod_meta ...)` records from XIF metadata into an initial `modmap` for cross-unit imports.
func xaModIfmMods(ifm any, acc any) any {
	if (ifm == nil) {
		return acc
	} else {
		m := alHead(ifm)
		if (pairp(m) && symbolp(alHead(m)) && alEqual(stringDowncase(alStr(alHead(m))), "__xa_mod_meta")) {
			if (xaModValidMetaP(m) == nil) {
				panic("Module error: malformed __xa_mod_meta record")
			} else {
				mnm := stringDowncase(nth(1, m))
				expmap := xaModAvlFromStrs(nth(2, m), true, nil)
				typmap := xaModAvlFromTyps(nth(3, m), nil)
				adtset := xaModAvlFromStrs(nth(4, m), alSym("nullary"), nil)
				macset := xaModAvlFromStrs(nth(5, m), true, nil)
				mrec := []any{expmap, expmap, typmap, adtset, macset}
				return xaModIfmMods(alTail(ifm), xaAvlPut(mnm, mrec, acc))
			}
		} else {
			return xaModIfmMods(alTail(ifm), acc)
		}
	}
}

// Seeds `mod-exptyps` (module -> exported type-arity AVL map) from pre-seeded sibling module interfaces.
func xaModSeedExptyps(ks any, modmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		mrec := alTail(xaAvlGet(k, modmap))
		expmap := nth(0, mrec)
		typmap := nth(2, mrec)
		exptyps := xaModFilterExpTypes(xaAvlKeysStk([]any{typmap}, nil), typmap, expmap, nil)
		return xaModSeedExptyps(alTail(ks), modmap, xaAvlPut(k, exptyps, acc))
	}
}

// Collects exported `(name . arity)` pairs from a module's `typmap` and `expmap`.
func xaModExportedTypPairs(ks any, typmap any, expmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		if (!(xaSbHasP(k, expmap) == nil)) {
			return xaModExportedTypPairs(
				alTail(ks),
				typmap,
				expmap,
				alCons(alCons(k, alTail(xaAvlGet(k, typmap))), acc),
			)
		} else {
			return xaModExportedTypPairs(alTail(ks), typmap, expmap, acc)
		}
	}
}

// Collects exported nullary ADT variant names from a module's `adtset` and `expmap`.
func xaModExportedNullaries(ks any, adtset any, expmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		if ((!(xaSbHasP(k, expmap) == nil)) && alTruthy(xaModIsNullaryAdtP(k, adtset))) {
			return xaModExportedNullaries(alTail(ks), adtset, expmap, alCons(k, acc))
		} else {
			return xaModExportedNullaries(alTail(ks), adtset, expmap, acc)
		}
	}
}

// Collects exported `defmacro` names from a module's `macset` and `expmap`.
func xaModExportedMacs(ks any, expmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		if (!(xaSbHasP(k, expmap) == nil)) {
			return xaModExportedMacs(alTail(ks), expmap, alCons(k, acc))
		} else {
			return xaModExportedMacs(alTail(ks), expmap, acc)
		}
	}
}

// Serializes one module's collected interface `mrec` into an XIF `(__xa_mod_meta ...)` form.
func xaModMrecToMeta(mname any, mrec any) any {
	expmap := nth(0, mrec)
	typmap := nth(2, mrec)
	adtset := nth(3, mrec)
	macset := nth(4, mrec)
	exps := xaAvlKeysStk([]any{expmap}, nil)
	typs := xaModExportedTypPairs(xaAvlKeysStk([]any{typmap}, nil), typmap, expmap, nil)
	nullaries := xaModExportedNullaries(xaAvlKeysStk([]any{adtset}, nil), adtset, expmap, nil)
	macs := xaModExportedMacs(xaAvlKeysStk([]any{macset}, nil), expmap, nil)
	return []any{alSym("__xa_mod_meta"), mname, exps, typs, nullaries, macs}
}

// Extracts `(__xa_mod_meta ...)` forms and local module names for all `(module ...)` blocks declared in `forms`.
func xaModExtractMetasLoop(forms any, modmap any, macc any, nacc any) any {
	if (forms == nil) {
		return alCons(reverse(macc), reverse(nacc))
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f))) {
			mname := stringDowncase(alStr(nth(1, f)))
			mhit := xaAvlGet(mname, modmap)
			if (mhit == nil) {
				return xaModExtractMetasLoop(alTail(forms), modmap, macc, nacc)
			} else {
				return xaModExtractMetasLoop(
					alTail(forms),
					modmap,
					alCons(xaModMrecToMeta(mname, alTail(mhit)), macc),
					alCons(mname, nacc),
				)
			}
		} else {
			return xaModExtractMetasLoop(alTail(forms), modmap, macc, nacc)
		}
	}
}

// Computes `(mod-metas . privmap)` for all `(module ...)` blocks declared in a compilation unit, seeded by sibling `ifm`.
func xaModUnitIface(forms any, ifm any) any {
	outerTypes := xaModIfmTypes(ifm, nil)
	seedMods := xaModIfmMods(ifm, nil)
	globalTypes := xaModPrescanTypes(forms, outerTypes)
	globalDecls := xaModPutTdecls(xaAvlKeysStk([]any{globalTypes}, nil), globalTypes, nil)
	modExptyps := xaModPrescanModExptyps(
		forms,
		xaModSeedExptyps(xaAvlKeysStk([]any{seedMods}, nil), seedMods, nil),
	)
	col := xaModCollectLoop(forms, seedMods, nil, nil, nil, globalDecls, modExptyps)
	modmap := nth(0, col)
	ex := xaModExtractMetasLoop(forms, modmap, nil, nil)
	privmap := xaModBuildPrivmapLoop(alTail(ex), modmap, nil)
	return alCons(alHead(ex), privmap)
}

// Rewrites generated `defun`/`def` forms that `xa-mod-priv-hit` finds private in `privmap` to `defun-local` so private
// module struct/data helpers, impl helpers of private traits and specializations of private generics stay unexported.
func xaModLocalizePrivDefs(forms any, privmap any, acc any) any {
	if (privmap == nil) {
		return forms
	} else if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		nf := func() any {
			if (pairp(f) &&
				symbolp(alHead(f)) &&
				pairp(alTail(f)) &&
				alTruthy(func() any {
					hn := stringDowncase(alStr(alHead(f)))
					return (alEqual(hn, "defun") || alEqual(hn, "def"))
				}())) {
				fn0 := xaDefHdrName(nth(1, f))
				if ((!(fn0 == nil)) && (!(xaModPrivHit(stringDowncase(alStr(fn0)), privmap) == nil))) {
					return alCons(alSym("defun-local"), alTail(f))
				} else {
					return f
				}
			} else {
				return f
			}
		}()
		return xaModLocalizePrivDefs(alTail(forms), privmap, alCons(nf, acc))
	}
}

// Filters a list of generated `defun` forms to only those `xa-mod-priv-hit` does not find module-private in
// `privmap` (impl helpers of private traits and specializations of private generics included), returning
// `(pub-defs . pub-name-set)`.
func xaModFilterPubDefs(defs any, privmap any, dacc any, nset any) any {
	if (defs == nil) {
		return alCons(reverse(dacc), nset)
	} else {
		f := alHead(defs)
		fn0 := func() any { if (pairp(f) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
		low := func() any { if (fn0 == nil) { return "" }; return stringDowncase(alStr(fn0)) }()
		if ((!(privmap == nil)) && (!(fn0 == nil)) && (!(xaModPrivHit(low, privmap) == nil))) {
			return xaModFilterPubDefs(alTail(defs), privmap, dacc, nset)
		} else {
			return xaModFilterPubDefs(
				alTail(defs),
				privmap,
				alCons(f, dacc),
				func() any { if (fn0 == nil) { return nset }; return xaAvlPut(low, true, nset) }(),
			)
		}
	}
}

// Checks whether any public generated function name in `ks` has prefix `pfx` (`"<struct>-"`).
func xaModAnyKeyPrefixP(ks any, pfx any, plen any) any {
	if (ks == nil) {
		return nil
	} else if ((alLen(alHead(ks)) >= plen) && alEqual(alSub(alHead(ks), 0, plen), pfx)) {
		return true
	} else {
		return xaModAnyKeyPrefixP(alTail(ks), pfx, plen)
	}
}

// Checks whether any variant constructor, predicate, or field accessor of a `data` meta is publicly exported in `pub-set`.
func xaModAnyVmetaPubP(vmeta any, pubSet any, pubKeys any) any {
	if (vmeta == nil) {
		return nil
	} else {
		vname := stringDowncase(alHead(alHead(vmeta)))
		vpfx := alCat(vname, "-")
		if ((!(xaSbHasP(vname, pubSet) == nil)) ||
			(!(xaSbHasP(alCat(vname, "-p"), pubSet) == nil)) ||
			alTruthy(xaModAnyKeyPrefixP(pubKeys, vpfx, alLen(vpfx)))) {
			return true
		} else {
			return xaModAnyVmetaPubP(alTail(vmeta), pubSet, pubKeys)
		}
	}
}

// Filters XIF1 metas to omit completely private module types unless referenced in an exported function's signature (`sig-types`),
// keeping `(__xa_data_base name base)` reservations for private `data` ADTs so whole-program tag-base allocation never collides.
func xaModFilterPubMetas(metas any, privmap any, pubSet any, pubKeys any, sigTypes any, acc any) any {
	if (privmap == nil) {
		return metas
	} else if (metas == nil) {
		return reverse(acc)
	} else {
		m := alHead(metas)
		mh := func() any { if (pairp(m) && symbolp(alHead(m))) { return stringDowncase(alStr(alHead(m))) }; return "" }()
		nm := func() any { if (pairp(m) && pairp(alTail(m)) && stringp(nth(1, m))) { return stringDowncase(nth(1, m)) }; return "" }()
		inSig := ((!(sigTypes == nil)) && (!(xaSbHasP(nm, sigTypes) == nil)))
		keep := func() any {
			if alEqual(mh, "__xa_type_meta") {
				return alOr((xaSbHasP(nm, privmap) == nil), func() any { return inSig })
			} else if alTruthy(xaStrIn(mh, "__xa_struct_meta", "__xa_newtype_meta")) {
				if ((xaSbHasP(nm, privmap) == nil) || alTruthy(inSig)) {
					return true
				} else {
					mp := xaSplitModPrefix(nm)
					mk := alCat(alHead(mp), alCat("make-", alTail(mp)))
					spfx := alCat(nm, "-")
					return alOr(
						(!(xaSbHasP(mk, pubSet) == nil)),
						func() any {
							return alOr(
								(!(xaSbHasP(alCat(nm, "-p"), pubSet) == nil)),
								func() any {
									return xaModAnyKeyPrefixP(pubKeys, spfx, alLen(spfx))
								},
							)
						},
					)
				}
			} else if alEqual(mh, "__xa_data_meta") {
				if ((xaSbHasP(nm, privmap) == nil) || alTruthy(inSig)) {
					return true
				} else {
					return alOr(
						(!(xaSbHasP(alCat(nm, "-p"), pubSet) == nil)),
						func() any {
							return alAnd(
								pairp(alTail(alTail(alTail(m)))),
								func() any {
									return xaModAnyVmetaPubP(nth(3, m), pubSet, pubKeys)
								},
							)
						},
					)
				}
			} else {
				return true
			}
		}()
		acc1 := func() any {
			if alTruthy(keep) {
				return alCons(m, acc)
			} else if (alEqual(mh, "__xa_data_meta") && pairp(alTail(alTail(m)))) {
				return alCons([]any{alSym("__xa_data_base"), nm, nth(2, m)}, acc)
			} else {
				return acc
			}
		}()
		return xaModFilterPubMetas(alTail(metas), privmap, pubSet, pubKeys, sigTypes, acc1)
	}
}

// Collects XIF type names for field parsing without treating them as local module members.
func xaModIfmTypes(ifm any, acc any) any {
	if (ifm == nil) {
		return acc
	} else {
		m := alHead(ifm)
		hn := func() any { if (pairp(m) && symbolp(alHead(m))) { return alHead(m) }; return nil }()
		if ((hn == nil) || alEqual(hn, alSym("__xa_mod_meta")) || alEqual(hn, alSym("__xa_data_base"))) {
			return xaModIfmTypes(alTail(ifm), acc)
		} else {
			nm := stringDowncase(nth(1, m))
			arity := func() any {
				if (alEqual(hn, alSym("__xa_type_meta")) || alEqual(hn, alSym("__xa_newtype_meta"))) {
					return nth(2, m)
				} else if (pairp(alTail(alTail(alTail(alTail(m))))) && numberp(nth(4, m))) {
					return nth(4, m)
				} else {
					return 0
				}
			}()
			return xaModIfmTypes(alTail(ifm), xaAvlPut(nm, arity, acc))
		}
	}
}

// Module-system expander returning `(expanded-forms . top-unqual)` with optional sibling metadata and trait checks.
func xaExpandModulesIfExt(forms any, ifm any) any {
	return xaExpandModulesWithModsExt(forms, xaModIfmTypes(ifm, nil), xaModIfmMods(ifm, nil), ifm, nil)
}

// Module-system expander with optional sibling type and module metadata and Phase-1 XIF partial-discovery flag.
func xaExpandModulesIfOpt(forms any, ifm any, partial any) any {
	return alHead(xaExpandModulesWithModsExt(forms, xaModIfmTypes(ifm, nil), xaModIfmMods(ifm, nil), ifm, partial))
}

// Module-system expander with optional sibling type and module metadata for XAO builds.
func xaExpandModulesIf(forms any, ifm any) any {
	return xaExpandModulesIfOpt(forms, ifm, nil)
}

// Flatten modules with outer types and pre-seeded sibling interfaces, rejecting unqualified imports (and module-body
// bindings, `xa-mod-chk-scope-traits`) that collide with trait methods in `forms` or `tr-ifm`; returns
// `(expanded-forms . top-unqual)` for macro-wave and XAO checks.
func xaExpandModulesWithModsExt(forms any, outerTypes any, seedMods any, trIfm any, partial any) any {
	globalTypes := xaModPrescanTypes(forms, outerTypes)
	globalDecls := xaModPutTdecls(xaAvlKeysStk([]any{globalTypes}, nil), globalTypes, nil)
	seedExptyps := func() any { if (seedMods == nil) { return nil }; return xaModSeedExptyps(xaAvlKeysStk([]any{seedMods}, nil), seedMods, nil) }()
	modExptyps := xaModPrescanModExptyps(forms, seedExptyps)
	col := xaModCollectLoop(forms, seedMods, nil, nil, nil, globalDecls, modExptyps)
	modmap := nth(0, col)
	toptypes := nth(2, col)
	topadt := nth(3, col)
	topdefs := xaModTopDeclDefs(forms, modmap, globalDecls, nth(1, col))
	topmfl := func() any { if (modmap == nil) { return alCons(nil, nil) }; return xaMflModule(forms) }()
	env0 := []any{
		nil,
		topdefs,
		toptypes,
		topadt,
		nil,
		nil,
		modmap,
		nil,
		alTail(topmfl),
		alHead(topmfl),
		nil,
		nil,
		toptypes,
		topadt,
	}
	rwp := xaModRwTopListU(globalDecls, partial, forms, env0, nil, nil)
	rws := alHead(rwp)
	topUnqual := alTail(rwp)
	_tic := xaTrChkUnqualImports(forms, trIfm, topUnqual)
	_msc := xaModChkScopeTraits(forms, trIfm, modmap)
	out := func() any {
		if (modmap == nil) {
			return rws
		} else {
			privmap := xaModBuildPrivmapLoop(xaAvlKeysStk([]any{modmap}, nil), modmap, nil)
			authcounts := xaModBuildAuthcounts(globalDecls, rws, nil)
			return alCons([]any{alSym("__xa_mod_priv_meta"), privmap, authcounts}, rws)
		}
	}()
	return alCons(out, topUnqual)
}

// Flatten modules with outer types and pre-seeded sibling module interfaces available; `partial` defers unknown
// sibling imports and local/import collisions only during isolated Phase-1 XIF discovery before sibling metas arrive.
func xaExpandModulesWithModsOpt(forms any, outerTypes any, seedMods any, partial any) any {
	return alHead(xaExpandModulesWithModsExt(forms, outerTypes, seedMods, nil, partial))
}

// Standalone module expansion has no sibling XIF metadata.
func xaExpandModules(forms any) any {
	return xaExpandModulesIf(forms, nil)
}

// Pushes parameter refinement predicates onto a worklist for nested-module or privacy validation (a non-list or dotted
// parameter list stops the walk, leaving its diagnostic to the frontend shape check).
func xaModPushParamPreds(ps any, stk any) any {
	if (!pairp(ps)) {
		return stk
	} else {
		p := alHead(ps)
		ns := func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return alCons(nth(2, p), stk) }; return stk }()
		return xaModPushParamPreds(alTail(ps), ns)
	}
}

// Pushes `case`/`match`/`recv-match` clause bodies onto a validation stack while skipping keys/patterns.
func xaModPushClauseBodies(cls any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		ns := func() any { if pairp(cl) { return xaRevPrepend(alTail(cl), xaRevPrepend(xaMpatDfltExprs(alHead(cl)), stk)) }; return stk }()
		return xaModPushClauseBodies(alTail(cls), ns)
	}
}

// Pushes all elements (including improper tails) of a list onto a module-validation stack.
func xaModPushAny(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaModPushAny(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Pushes only compound `pairp` elements of a list onto a module-validation stack, skipping atoms inline.
func xaModPushPairs(xs any, stk any) any {
	if pairp(xs) {
		el := alHead(xs)
		return xaModPushPairs(alTail(xs), func() any { if pairp(el) { return alCons(el, stk) }; return stk }())
	} else {
		return stk
	}
}

// Case-folded fallback step of `xa-mod-chk-expr-loop` for heads containing uppercase letters or internal `__xa_` prefixes.
func xaModChkExprSlow(hn any, args any, rem any) any {
	if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		return xaModChkExprLoop(rem)
	} else if alEqual(hn, "quasiquote") {
		return xaModChkExprLoop(
			xaChkPushQqUnqRaw(
				func() any { if pairp(args) { return []any{alCons(alHead(args), 0)} }; return nil }(),
				rem,
			),
		)
	} else if alEqual(hn, "defmacro") {
		mbody := func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(alTail(args)) }; return nil }()
		return xaModChkExprLoop(xaModPushPairs(mbody, rem))
	} else if alEqual(hn, "module") {
		panic("Module error: module must be at top level")
	} else if alEqual(hn, "import") {
		panic("Module error: (import ...) is only allowed at top level or inside (module ...)")
	} else if (alEqual(hn, "defun") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "def") ||
		alEqual(hn, "def-")) {
		if (pairp(args) && pairp(alTail(args))) {
			return xaModChkExprLoop(xaModPushParamPreds(nth(1, args), xaModPushPairs(alTail(alTail(args)), rem)))
		} else {
			return xaModChkExprLoop(xaModPushPairs(args, rem))
		}
	} else if (alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "type")) {
		return xaModChkExprLoop(rem)
	} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
		if pairp(args) {
			return xaModChkExprLoop(xaModPushPairs(alTail(args), xaPushMcRhssSafe(alHead(args), rem)))
		} else {
			return xaModChkExprLoop(rem)
		}
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			return xaModChkExprLoop(xaModPushPairs(nth(4, xaParseLambdaHdr(args)), rem))
		} else {
			return xaModChkExprLoop(rem)
		}
	} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
		if (pairp(args) && pairp(alTail(args))) {
			return xaModChkExprLoop(alCons(nth(1, args), xaModPushPairs(alTail(alTail(args)), rem)))
		} else {
			return xaModChkExprLoop(xaModPushPairs(args, rem))
		}
	} else if alEqual(hn, "__xa_setq") {
		if (pairp(args) && pairp(alTail(args))) {
			return xaModChkExprLoop(alCons(nth(1, args), rem))
		} else {
			return xaModChkExprLoop(rem)
		}
	} else if (alEqual(hn, "match") || alEqual(hn, "case")) {
		if pairp(args) {
			return xaModChkExprLoop(alCons(alHead(args), xaModPushClauseBodies(alTail(args), rem)))
		} else {
			return xaModChkExprLoop(rem)
		}
	} else if alEqual(hn, "recv-match") {
		return xaModChkExprLoop(xaModPushClauseBodies(args, rem))
	} else {
		return xaModChkExprLoop(xaModPushPairs(args, rem))
	}
}

// Explicit-stack check ensuring `(module ...)` and `(import ...)` never appear nested inside expressions or
// definitions.
func xaModChkExprLoop(stk any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaModChkExprLoop(rem)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if (symbolp(hd) == nil) {
				return xaModChkExprLoop(xaModPushPairs(e, rem))
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaModChkExprLoop(rem)
				case alSym("quasiquote"):
					return xaModChkExprLoop(
						xaChkPushQqUnqRaw(
							func() any { if pairp(args) { return []any{alCons(alHead(args), 0)} }; return nil }(),
							rem,
						),
					)
				case alSym("defmacro"):
					mbody := func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(alTail(args)) }; return nil }()
					return xaModChkExprLoop(xaModPushPairs(mbody, rem))
				case alSym("module"):
					panic("Module error: module must be at top level")
				case alSym("import"):
					panic("Module error: (import ...) is only allowed at top level or inside (module ...)")
				case alSym("defun"), alSym("defun-local"), alSym("def"), alSym("def-"):
					if (pairp(args) && pairp(alTail(args))) {
						return xaModChkExprLoop(xaModPushParamPreds(nth(1, args), xaModPushPairs(alTail(alTail(args)), rem)))
					} else {
						return xaModChkExprLoop(xaModPushPairs(args, rem))
					}
				case alSym("struct"), alSym("defstruct"), alSym("data"), alSym("type"):
					return xaModChkExprLoop(rem)
				case alSym("let"), alSym("let*"), alSym("par-let"):
					if pairp(args) {
						return xaModChkExprLoop(xaModPushPairs(alTail(args), xaPushMcRhssSafe(alHead(args), rem)))
					} else {
						return xaModChkExprLoop(rem)
					}
				case alSym("lambda"):
					if pairp(args) {
						return xaModChkExprLoop(xaModPushPairs(nth(4, xaParseLambdaHdr(args)), rem))
					} else {
						return xaModChkExprLoop(rem)
					}
				case alSym("mv-let"), alSym("bind"):
					if (pairp(args) && pairp(alTail(args))) {
						return xaModChkExprLoop(alCons(nth(1, args), xaModPushPairs(alTail(alTail(args)), rem)))
					} else {
						return xaModChkExprLoop(xaModPushPairs(args, rem))
					}
				case alSym("match"), alSym("case"):
					if pairp(args) {
						return xaModChkExprLoop(alCons(alHead(args), xaModPushClauseBodies(alTail(args), rem)))
					} else {
						return xaModChkExprLoop(rem)
					}
				case alSym("recv-match"):
					return xaModChkExprLoop(xaModPushClauseBodies(args, rem))
				default:
					raw := alStr(hd)
					n := alLen(raw)
					if ((n > 0) && (!(alAt(raw, 0) == 95)) && (xaStrHasUpperP(raw, 0, n) == nil)) {
						return xaModChkExprLoop(xaModPushPairs(args, rem))
					} else {
						return xaModChkExprSlow(stringDowncase(raw), args, rem)
					}
				}
			}
		}
	}
}

// Pushes non-`import` forms of a top-level `module` body onto the nested-module/import check stack.
func xaModChkModbody(body any, stk any) any {
	if (body == nil) {
		return stk
	} else {
		f := alHead(body)
		ns := func() any { if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "import")) { return stk }; return alCons(f, stk) }()
		return xaModChkModbody(alTail(body), ns)
	}
}

// Pushes top-level forms (unwrapping top-level `module` bodies and allowing top-level `import`) for nesting validation.
func xaModChkTopPush(forms any, stk any) any {
	if (forms == nil) {
		return stk
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				return xaModChkTopPush(alTail(forms), xaModChkModbody(alTail(alTail(f)), stk))
			} else if alEqual(hn, "import") {
				return xaModChkTopPush(alTail(forms), stk)
			} else {
				return xaModChkTopPush(alTail(forms), alCons(f, stk))
			}
		} else {
			return xaModChkTopPush(alTail(forms), alCons(f, stk))
		}
	}
}

// Preflight gate rejecting misplaced `(module ...)` or `(import ...)` forms anywhere outside top level.
func xaModChkNestedModimp(forms any) any {
	return xaModChkExprLoop(xaModChkTopPush(forms, nil))
}

// Extracts the owning module name before the final `/` of a qualified function name (or nil if top-level).
func xaModPrivOfFn(fnm any) any {
	low := stringDowncase(fnm)
	sl := xaModLastSlash(low, 0, -1)
	if (sl < 0) {
		return nil
	} else {
		return alSub(low, 0, sl)
	}
}

// Walks quoted/quasiquoted data to ensure macro expansions cannot smuggle private `mod/sym` references across modules.
func xaModChkPrivQuote(stk any, privmap any, ownmod any) any {
	if (stk == nil) {
		return true
	} else {
		stk0 := func() any { if pairp(stk) { return stk }; return []any{stk} }()
		q := alHead(stk0)
		rem := alTail(stk0)
		if symbolp(q) {
			_ok := xaModPrivFail(stringDowncase(alStr(q)), privmap, ownmod)
			return xaModChkPrivQuote(rem, privmap, ownmod)
		} else if pairp(q) {
			return xaModChkPrivQuote(alCons(alHead(q), alCons(alTail(q), rem)), privmap, ownmod)
		} else {
			return xaModChkPrivQuote(rem, privmap, ownmod)
		}
	}
}

// Collects type expressions from typed `(var Type ...)` parameter or `bind`/`mv-let` binder entries.
func xaModPushParamTypes(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else {
		p := alHead(ps)
		return xaModPushParamTypes(
			alTail(ps),
			func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(nth(1, p), acc) }; return acc }(),
		)
	}
}

// Collects type expressions from typed `((var Type) init)` bindings in `let`/`let*`/`par-let`.
func xaModPushLetLhsTypes(bnds any, acc any) any {
	if (pairp(bnds) == nil) {
		return acc
	} else {
		b := alHead(bnds)
		return xaModPushLetLhsTypes(
			alTail(bnds),
			func() any { if (pairp(b) && pairp(alHead(b)) && pairp(alTail(alHead(b)))) { return alCons(nth(1, alHead(b)), acc) }; return acc }(),
		)
	}
}

// Explicit-stack post-expansion privacy enforcer ensuring no code outside a module references its non-exported symbols
// (checking inline `let`/`lambda`/`bind` type annotations too when `chk-types-p` is non-nil; a dotted tail such as an
// improper field spec is walked as one more element, leaving its diagnostic to the validators).
func xaModChkPrivLoopEx(stk any, privmap any, ownmod any, chkTypesP any) any {
	if ((privmap == nil) || (stk == nil)) {
		return true
	} else {
		stk0 := func() any { if pairp(stk) { return stk }; return []any{stk} }()
		e := alHead(stk0)
		rem := alTail(stk0)
		if symbolp(e) {
			_ok := xaModPrivFail(stringDowncase(alStr(e)), privmap, ownmod)
			return xaModChkPrivLoopEx(rem, privmap, ownmod, chkTypesP)
		} else if (pairp(e) == nil) {
			return xaModChkPrivLoopEx(rem, privmap, ownmod, chkTypesP)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if symbolp(hd) {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "__xa_vec_lit") || alEqual(hn, "quote") || alEqual(hn, "quasiquote")) {
					_qok := xaModChkPrivQuote(args, privmap, ownmod)
					return xaModChkPrivLoopEx(rem, privmap, ownmod, chkTypesP)
				} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
					_tok := func() any { if (alTruthy(chkTypesP) && pairp(args)) { return xaModChkPrivQuote(xaModPushLetLhsTypes(alHead(args), nil), privmap, ownmod) }; return true }()
					return xaModChkPrivLoopEx(
						xaRevPrependSafe(alTail(args), xaPushMcRhssSafe(alHead(args), rem)),
						privmap,
						ownmod,
						chkTypesP,
					)
				} else if alEqual(hn, "lambda") {
					lh := xaParseLambdaHdr(args)
					_tok := func() any {
						if alTruthy(chkTypesP) {
							ts0 := xaModPushParamTypes(nth(0, lh), nil)
							ts1 := func() any { if alTruthy(nth(2, lh)) { return alCons(nth(3, lh), ts0) }; return ts0 }()
							return xaModChkPrivQuote(ts1, privmap, ownmod)
						} else {
							return true
						}
					}()
					return xaModChkPrivLoopEx(xaRevPrependSafe(nth(4, lh), rem), privmap, ownmod, chkTypesP)
				} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
					_tok := func() any { if (alTruthy(chkTypesP) && pairp(args)) { return xaModChkPrivQuote(xaModPushParamTypes(alHead(args), nil), privmap, ownmod) }; return true }()
					return xaModChkPrivLoopEx(
						alCons(nth(1, args), xaRevPrependSafe(alTail(alTail(args)), rem)),
						privmap,
						ownmod,
						chkTypesP,
					)
				} else if alEqual(hn, "case") {
					return xaModChkPrivLoopEx(
						alCons(alHead(args), xaModPushClauseBodies(alTail(args), rem)),
						privmap,
						ownmod,
						chkTypesP,
					)
				} else if alEqual(hn, "__xa_setq") {
					return xaModChkPrivLoopEx(alCons(alHead(args), alCons(nth(1, args), rem)), privmap, ownmod, chkTypesP)
				} else if alEqual(hn, "__xa_uniq") {
					return xaModChkPrivUniq(args, rem, privmap, ownmod, chkTypesP)
				} else {
					return xaModChkPrivLoopEx(alCons(hd, xaRevPrependSafe(args, rem)), privmap, ownmod, chkTypesP)
				}
			} else {
				return xaModChkPrivLoopEx(alCons(hd, xaRevPrependSafe(args, rem)), privmap, ownmod, chkTypesP)
			}
		}
	}
}

// Rejects top-level `(export ...)` declarations that try to re-export a private module-qualified symbol (impl helpers
// and specializations included, through `xa-mod-priv-hit`).
func xaModChkExportPriv(syms any, privmap any) any {
	if (syms == nil) {
		return true
	} else {
		s := alHead(syms)
		_ok := func() any {
			if symbolp(s) {
				low := stringDowncase(alStr(s))
				if (!(xaModPrivHit(low, privmap) == nil)) {
					panic(alCat("Module error: cannot export private module symbol ", alStr(s)))
				} else {
					return true
				}
			} else {
				return true
			}
		}()
		return xaModChkExportPriv(alTail(syms), privmap)
	}
}

// Enforces module privacy across a `defun`'s parameter types/predicates, return type/refinement, and body under `ownmod`.
func xaModChkDefunPrivInEx(f any, privmap any, ownmod any, chkTypesP any) any {
	fntps := func() any { if pairp(nth(1, f)) { return xaStrListToAvl(nth(2, xaParseFnHdr(nth(1, f), "Function error")), nil) }; return nil }()
	s0 := xaModPushParamPreds(nth(2, f), nil)
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	sp := func() any { if alTruthy(alHead(sig)) { return xaSplitRetRefinementTp(nth(1, sig), nil, nil, fntps) }; return alCons(nil, nil) }()
	_tok := func() any {
		if alTruthy(chkTypesP) {
			ts0 := xaModPushParamTypes(nth(2, f), nil)
			ts1 := func() any { if (alTruthy(alHead(sig)) && (!(alHead(sp) == nil))) { return alCons(alHead(sp), ts0) }; return ts0 }()
			return xaModChkPrivQuote(ts1, privmap, ownmod)
		} else {
			return true
		}
	}()
	s1 := func() any { if (!(alTail(sp) == nil)) { return alCons(alTail(sp), s0) }; return s0 }()
	s2 := xaRevPrependSafe(nth(4, sig), s1)
	return xaModChkPrivLoopEx(s2, privmap, ownmod, chkTypesP)
}

// Scans expanded forms for `__xa_mod_priv_meta` and `__xa_mod_top` markers to recover `privmap` and `authcounts`.
func xaModFindPrivmeta(forms any, hasmeta any, privmap any, hasauth any, authcounts any) any {
	if (forms == nil) {
		return []any{hasmeta, privmap, hasauth, authcounts}
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "__xa_mod_priv_meta") {
				npm := func() any { if (privmap == nil) { return nth(1, f) }; return privmap }()
				nha := alOr(hasauth, func() any { return pairp(alTail(alTail(f))) })
				nac := func() any { if ((authcounts == nil) && pairp(alTail(alTail(f)))) { return nth(2, f) }; return authcounts }()
				return xaModFindPrivmeta(alTail(forms), true, npm, nha, nac)
			} else if alEqual(hn, "__xa_mod_top") {
				return xaModFindPrivmeta(alTail(forms), true, privmap, hasauth, authcounts)
			} else {
				return xaModFindPrivmeta(alTail(forms), hasmeta, privmap, hasauth, authcounts)
			}
		} else {
			return xaModFindPrivmeta(alTail(forms), hasmeta, privmap, hasauth, authcounts)
		}
	}
}

// Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
// definition or type name, the variant and field names a declaration derives definitions from
// (`xa-mod-chk-mtop-members`), and every name a trait, impl or `extern-c` binds (module flattening leaves its own
// trait and impl declarations unwrapped, so a wrapped one is macro output).
func xaModChkMtopInnerDef(inner any) any {
	if (pairp(inner) && symbolp(alHead(inner)) && pairp(alTail(inner))) {
		hn := stringDowncase(alStr(alHead(inner)))
		if (alEqual(hn, "defun") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defmacro")) {
			fn0 := xaDefHdrName(nth(1, inner))
			if (!(fn0 == nil)) {
				return xaModCheckNoSlashSym(fn0, hn)
			} else {
				return true
			}
		} else if (alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type")) {
			hinfo := xaParseTypeHdr(
				nth(1, inner),
				func() any {
					if alEqual(hn, "data") {
						return "Data error"
					} else if alEqual(hn, "type") {
						return "Type error"
					} else {
						return "Struct error"
					}
				}(),
			)
			tname := nth(0, hinfo)
			if (stringFind(tname, "/", 0) >= 0) {
				panic(alCat("Module error: identifier cannot contain '/': ", tname))
			} else {
				return xaModChkMtopMembers(hn, inner)
			}
		} else if alTruthy(xaStrIn(hn, "trait", "impl", "extern-c")) {
			return xaModChkNamesOwn(xaModDeclNames(hn, inner), nil)
		} else {
			return true
		}
	} else {
		return true
	}
}

// The lowercase names declaration `f` (head `hn`) binds globally, in order: a trait's name (`""` when its header is
// malformed) and then its members (`xa-mod-trait-members`), an impl's methods, or an `extern-c` binding.
func xaModDeclNames(hn any, f any) any {
	a1 := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	if alEqual(hn, "trait") {
		return alCons(func() any { if (pairp(a1) && symbolp(alHead(a1)) && (!(alHead(a1) == nil))) { return stringDowncase(alStr(alHead(a1))) }; return "" }(), reverse(
			xaModTraitMembers(
				func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }(),
				nil,
			),
		))
	} else if alEqual(hn, "impl") {
		return reverse(xaModImplMembers(alTail(f), nil))
	} else if (symbolp(a1) && (!(a1 == nil))) {
		return []any{stringDowncase(alStr(a1))}
	} else {
		return nil
	}
}

// The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
// method `(def m ...)` and associated type `(:type Name ...)`; the `:super` clause names other traits and is skipped.
func xaModTraitMembers(ms any, acc any) any {
	if (!pairp(ms)) {
		return acc
	} else if (alTruthy(xaTrSuperKwP(alHead(ms))) && pairp(alTail(ms))) {
		return xaModTraitMembers(alTail(alTail(ms)), acc)
	} else {
		m := alHead(ms)
		s := func() any {
			if (!pairp(m)) {
				return nil
			} else if (alTruthy(xaTrmpAssocEntryP(m)) || alTruthy(xaModTraitDefEntryP(m))) {
				return xaNthSafe(1, m)
			} else {
				return alHead(m)
			}
		}()
		return xaModTraitMembers(
			alTail(ms),
			func() any { if (symbolp(s) && (!(s == nil))) { return alCons(stringDowncase(alStr(s)), acc) }; return acc }(),
		)
	}
}

// The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed), each read as
// `xa-tr-impl-owner-loop` reads the first (whose module owns the impl).
func xaModImplMembers(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		x := alHead(xs)
		return xaModImplMembers(
			alTail(xs),
			func() any {
				if (pairp(x) &&
					symbolp(alHead(x)) &&
					(!(alHead(x) == nil)) &&
					alTruthy(xaStrIn(stringDowncase(alStr(alHead(x))), "def", "defun", "def-", "defun-local")) &&
					pairp(alTail(x)) &&
					symbolp(nth(1, x)) &&
					(!(nth(1, x) == nil))) {
					return alCons(stringDowncase(alStr(nth(1, x))), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
// `own/<member>`, so a top-level declaration (nil `own`) or one that macro output wraps binds `/`-free names only.
func xaModChkNamesOwn(names any, own any) any {
	if (names == nil) {
		return true
	} else if ((stringFind(alHead(names), "/", 0) >= 0) &&
		((own == nil) || (!(alEqual(xaTrNameMod(alHead(names)), own))))) {
		panic(alCat("Module error: identifier cannot contain '/': ", alHead(names)))
	} else {
		return xaModChkNamesOwn(alTail(names), own)
	}
}

// The `xa-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
// member names that are names under every struct reading (`xa-mod-gen-sure-fields`); the guard checks the rest.
func xaModChkMtopMembers(hn any, f any) any {
	if alEqual(hn, "data") {
		return xaModChkVariantMembers(alTail(alTail(f)), "")
	} else if alEqual(hn, "type") {
		return true
	} else {
		return xaModChkNoSlashNames(xaModGenSureFields(alTail(alTail(f))))
	}
}

// Reports whether `nm` is a generated XAO prelude-mangled name `__xam_p<digits>_...`, whose embedded `/` is
// internal mangling rather than a module qualifier.
func xaModXamMangledP(nm any) any {
	return alAnd(
		(alLen(nm) >= 8),
		func() any {
			return alAnd(
				alEqual(alSub(nm, 0, 7), "__xam_p"),
				func() any {
					return func() any {
						c := alAt(nm, 7)
						return ((c >= 48) && (c <= 57))
					}()
				},
			)
		},
	)
}

// Owning module of a definition the enforcement pass walks: the module prefix of a `mod/name` definition, or,
// for an impl helper the trait lowering generated under the shared global naming contract, the module whose
// `(impl ...)` wrote it, recorded by Pass B under `__xat_own:<helper>`.
func xaModOwnOfDef(lowfn any, hassl any, privmap any) any {
	if alTruthy(hassl) {
		return xaModPrivOfFn(lowfn)
	} else {
		hit := func() any { if (alTruthy(xaTrImplHelperP(lowfn)) || alTruthy(xaTrBimplNameP(lowfn))) { return xaAvlGet(alCat("__xat_own:", lowfn), privmap) }; return nil }()
		if (hit == nil) {
			return nil
		} else {
			return alTail(hit)
		}
	}
}

// Tests whether a name is one of the `__xat_impl_` helpers the trait lowering owns.
func xaTrImplHelperP(nm any) any {
	return (stringp(nm) && (alLen(nm) >= 11) && alEqual(alSub(nm, 0, 11), "__xat_impl_"))
}

// Post-expansion module security pass stripping `__xa_mod_*` wrappers, enforcing privacy, and verifying
// authorized `/` defs (`chk-types-p` enables type-annotation privacy checks before type-alias expansion).
func xaModEnforceLoop(forms any, privmap any, hasauth any, authcounts any, chkTypesP any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "__xa_mod_priv_meta") {
				return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, acc)
			} else if alEqual(hn, "__xa_type_meta") {
				return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
			} else if alEqual(hn, "__xa_mod_top") {
				ownmod := nth(1, f)
				inner := nth(2, f)
				_ns := xaModChkMtopInnerDef(inner)
				_ok := xaModChkPrivLoopEx([]any{inner}, privmap, ownmod, chkTypesP)
				return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(inner, acc))
			} else if (alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-")) {
				fn0 := func() any { if pairp(alTail(f)) { return xaDefHdrName(nth(1, f)) }; return nil }()
				if ((!(fn0 == nil)) && pairp(alTail(alTail(f)))) {
					lowfn := stringDowncase(alStr(fn0))
					isXamp := xaModXamMangledP(lowfn)
					hassl := ((!alTruthy(isXamp)) && (stringFind(lowfn, "/", 0) >= 0))
					cr := func() any { if (alTruthy(hassl) && alTruthy(hasauth)) { return xaModAcConsume(alCat("fn:", lowfn), authcounts) }; return alCons(true, authcounts) }()
					_auth := func() any { if (alHead(cr) == nil) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alStr(fn0))) }() }; return true }()
					ownmod := xaModOwnOfDef(lowfn, hassl, privmap)
					_ok := xaModChkDefunPrivInEx(f, privmap, ownmod, chkTypesP)
					nf := func() any { if ((alEqual(hn, "defun") || alEqual(hn, "def")) && (!(xaModPrivHit(lowfn, privmap) == nil))) { return alCons(alSym("defun-local"), alTail(f)) }; return f }()
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, alTail(cr), chkTypesP, alCons(nf, acc))
				} else {
					_ok := xaModChkPrivLoopEx([]any{f}, privmap, nil, chkTypesP)
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
				}
			} else if alEqual(hn, "defmacro") {
				if (pairp(alTail(f)) && symbolp(nth(1, f))) {
					lowfn := stringDowncase(alStr(nth(1, f)))
					isXamp := xaModXamMangledP(lowfn)
					hassl := ((!alTruthy(isXamp)) && (stringFind(lowfn, "/", 0) >= 0))
					cr := func() any { if (alTruthy(hassl) && alTruthy(hasauth)) { return xaModAcConsume(alCat("mac:", lowfn), authcounts) }; return alCons(true, authcounts) }()
					_auth := func() any { if (alHead(cr) == nil) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alStr(nth(1, f)))) }() }; return true }()
					ownmod := func() any { if alTruthy(hassl) { return xaModPrivOfFn(lowfn) }; return nil }()
					_ok := xaModChkPrivLoopEx(alTail(alTail(alTail(f))), privmap, ownmod, chkTypesP)
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, alTail(cr), chkTypesP, alCons(f, acc))
				} else {
					_ok := xaModChkPrivLoopEx([]any{f}, privmap, nil, chkTypesP)
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
				}
			} else if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				if pairp(alTail(f)) {
					hinfo := xaParseTypeHdr(
						nth(1, f),
						func() any {
							if alEqual(hn, "data") {
								return "Data error"
							} else if alEqual(hn, "type") {
								return "Type error"
							} else {
								return "Struct error"
							}
						}(),
					)
					tname := nth(0, hinfo)
					hassl := (stringFind(tname, "/", 0) >= 0)
					cr := func() any { if (alTruthy(hassl) && alTruthy(hasauth)) { return xaModAcConsume(alCat("typ:", tname), authcounts) }; return alCons(true, authcounts) }()
					_auth := func() any { if (alHead(cr) == nil) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", tname)) }() }; return true }()
					ownmod := func() any { if alTruthy(hassl) { return xaModPrivOfFn(tname) }; return nil }()
					_ok := xaModChkPrivLoopEx(alTail(alTail(f)), privmap, ownmod, chkTypesP)
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, alTail(cr), chkTypesP, alCons(f, acc))
				} else {
					_ok := xaModChkPrivLoopEx([]any{f}, privmap, nil, chkTypesP)
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
				}
			} else if alEqual(hn, "export") {
				_ok := xaModChkExportPriv(alTail(f), privmap)
				return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
			} else if alTruthy(xaStrIn(hn, "trait", "impl", "extern-c")) {
				names := xaModDeclNames(hn, f)
				own := func() any { if ((names == nil) || alEqual(hn, "extern-c")) { return nil }; return xaTrNameMod(alHead(names)) }()
				_m := xaModChkNamesOwn(names, own)
				cr := func() any {
					if (alTruthy(own) && alTruthy(hasauth)) {
						return xaModAcConsume(
							func() any { if alEqual(hn, "trait") { return alCat("trt:", alHead(names)) }; return alCat("imp:", own) }(),
							authcounts,
						)
					} else {
						return alCons(true, authcounts)
					}
				}()
				_auth := func() any { if alTruthy(alHead(cr)) { return true }; return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alHead(names))) }() }()
				_ok := xaModChkPrivLoopEx([]any{f}, privmap, own, chkTypesP)
				return xaModEnforceLoop(alTail(forms), privmap, hasauth, alTail(cr), chkTypesP, alCons(f, acc))
			} else if alTruthy(xaStrIn(hn, "__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta")) {
				if (alTruthy(hasauth) &&
					pairp(alTail(f)) &&
					stringp(nth(1, f)) &&
					(xaTrdynNameP(nth(1, f)) == nil)) {
					tname := nth(1, f)
					if (stringFind(tname, "/", 0) >= 0) {
						cr := xaModAcConsume(alCat("typ:", tname), authcounts)
						_auth := func() any { if (alHead(cr) == nil) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", tname)) }() }; return true }()
						ehit := xaAvlGet(alCat("exp:", tname), alTail(cr))
						ac2 := func() any { if (ehit == nil) { return alTail(cr) }; return xaModAcIncList(alTail(ehit), alTail(cr)) }()
						return xaModEnforceLoop(alTail(forms), privmap, hasauth, ac2, chkTypesP, alCons(f, acc))
					} else {
						return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
					}
				} else {
					return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
				}
			} else {
				_ok := xaModChkPrivLoopEx([]any{f}, privmap, nil, chkTypesP)
				return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
			}
		} else {
			_ok := xaModChkPrivLoopEx([]any{f}, privmap, nil, chkTypesP)
			return xaModEnforceLoop(alTail(forms), privmap, hasauth, authcounts, chkTypesP, alCons(f, acc))
		}
	}
}

// Entry point running post-expansion module privacy and authorization enforcement with explicit `chk-types-p`.
func xaModEnforcePrivsOpts(forms any, chkTypesP any) any {
	mr := xaModFindPrivmeta(forms, nil, nil, nil, nil)
	if (nth(0, mr) == nil) {
		return forms
	} else {
		_gc := xaModChkGenCollisions(forms, nil)
		return xaModEnforceLoop(forms, nth(1, mr), nth(2, mr), nth(3, mr), chkTypesP, nil)
	}
}

// Generated-name collision guard. Macro output in a `__xa_mod_top` wrapper defines global names (by design), so a
// same-named definition with a different form from another scope (a module, or top-level code) would silently rebind
// the first scope's calls; such a pair is rejected. Tracked: every `/`-free `def`/`def-`/`defun`/`defun-local` name
// and every helper a `/`-free `struct`/`defstruct`/`data` declaration generates. One scope may repeat a name (last
// wins) until a second scope binds it; from then on every definition of it, from any scope, must be equivalent. Every
// declaration's member names are checked for a forged `/` too (`xa-mod-chk-decl-members`).
func xaModChkGenCollisions(forms any, seen any) any {
	units := xaModGenUnits(xaModGenOwnAll(nil, forms, nil), nil)
	return xaModGenScan(units, units, seen, nil, xaModGenDecls(forms, nil))
}

// Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
func xaModGenOwnAll(own any, xs any, rest any) any {
	return xaAppendFast(xaModGenOwnRev(own, xs, nil), rest)
}

// `(own . x)` for each form x of `xs`, preserving order.
func xaModGenOwnRev(own any, xs any, acc any) any {
	if pairp(xs) {
		return xaModGenOwnRev(own, alTail(xs), alCons(alCons(own, alHead(xs)), acc))
	} else {
		return reverse(acc)
	}
}

// Lowercase head of a top-level form with at least one argument, or "".
func xaModGenHead(f any) any {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return ""
	}
}

// The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
// a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
func xaModGenUnits(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		u := alHead(stk)
		f := alTail(u)
		hn := xaModGenHead(f)
		if (alEqual(hn, "__xa_mod_top") && pairp(alTail(alTail(f)))) {
			return xaModGenUnits(alCons(alCons(nth(1, f), nth(2, f)), alTail(stk)), acc)
		} else if (alEqual(hn, "progn") && alTruthy(xaProperListP(f))) {
			return xaModGenUnits(xaModGenOwnAll(alHead(u), alTail(f), alTail(stk)), acc)
		} else {
			return xaModGenUnits(alTail(stk), alCons(u, acc))
		}
	}
}

// Lowercase header name of a definition or type declaration `f`, or "" when it has none.
func xaModGenHdrStr(f any) any {
	nm0 := xaDefHdrName(nth(1, f))
	if (symbolp(nm0) && (!(nm0 == nil))) {
		return stringDowncase(alStr(nm0))
	} else {
		return ""
	}
}

// Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xa-mod-gen-note`, `decls` the declared
// types of `xa-mod-gen-decls`.
func xaModGenScan(rest any, units any, seen any, pins any, decls any) any {
	if (rest == nil) {
		return true
	} else {
		own := alHead(alHead(rest))
		f := alTail(alHead(rest))
		hn := xaModGenHead(f)
		r := func() any {
			if alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) {
				nm := xaModGenHdrStr(f)
				if (alEqual(nm, "") || (stringFind(nm, "/", 0) >= 0)) {
					return alCons(seen, pins)
				} else {
					return xaModGenNote(
						nm,
						own,
						alCons(func() any { if alTruthy(xaStrIn(hn, "def", "defun")) { return alSym("def") }; return alSym("def-") }(), alTail(f)),
						units,
						seen,
						pins,
						decls,
					)
				}
			} else if alTruthy(xaStrIn(hn, "struct", "defstruct", "data")) {
				_m := xaModChkDeclMembers(hn, f, decls)
				return xaModGenNoteAll(
					xaModGenDeclNames(hn, f, decls),
					own,
					[]any{
						alSym("__xa_gen_decl"),
						alCons(func() any { if alEqual(hn, "data") { return alSym("data") }; return alSym("struct") }(), alTail(f)),
					},
					units,
					seen,
					pins,
					decls,
				)
			} else {
				return alCons(seen, pins)
			}
		}()
		return xaModGenScan(alTail(rest), units, alHead(r), alTail(r), decls)
	}
}

// `xa-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
func xaModGenNoteAll(names any, own any, form any, units any, seen any, pins any, decls any) any {
	if (names == nil) {
		return alCons(seen, pins)
	} else {
		r := xaModGenNote(alHead(names), own, form, units, seen, pins, decls)
		return xaModGenNoteAll(alTail(names), own, form, units, alHead(r), alTail(r), decls)
	}
}

// Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
// `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
// redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
// definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
// until a comparison first needs `(list (xa-mod-gen-pins units nil decls))`.
func xaModGenNote(nm any, own any, form any, units any, seen any, pins any, decls any) any {
	hit := xaAvlGet(nm, seen)
	if (hit == nil) {
		return alCons(xaAvlPut(nm, []any{own, nil, nil, form}, seen), pins)
	} else if ((nth(1, alTail(hit)) == nil) && alEqual(own, nth(0, alTail(hit)))) {
		return alCons(xaAvlPut(nm, []any{own, nil, nil, form}, seen), pins)
	} else {
		e := alTail(hit)
		pins1 := func() any { if ((!(pins == nil)) || alEqual(nth(3, e), form)) { return pins }; return []any{xaModGenPins(units, nil, decls)} }()
		if alTruthy(xaModGenSameP(nth(3, e), form, alHead(pins1))) {
			return alCons(func() any { if alTruthy(nth(1, e)) { return seen }; return xaAvlPut(nm, []any{nth(0, e), true, own, nth(3, e)}, seen) }(), pins1)
		} else {
			panic(alCat("Module error: generated definition `", nm, "` in ", xaModGenScope(own), " conflicts with the one in ", xaModGenScope(func() any { if (alTruthy(nth(1, e)) && alEqual(own, nth(0, e))) { return nth(2, e) }; return nth(0, e) }()), " (macro-generated definition names are global; give each expansion a distinct name)"))
		}
	}
}

// Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
func xaModGenScope(own any) any {
	if (own == nil) {
		return "top-level code"
	} else {
		return alCat("module ", alStr(own))
	}
}

// The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
// qualified or unnamed one. `decls` as in `xa-mod-gen-sfields`.
func xaModGenDeclNames(hn any, f any, decls any) any {
	nm := xaModGenHdrStr(f)
	if (alEqual(nm, "") || (stringFind(nm, "/", 0) >= 0)) {
		return nil
	} else if alEqual(hn, "data") {
		return xaModGenVariantNames(alTail(alTail(f)), []any{alCat(nm, "-p")})
	} else {
		return xaMresFieldNames(
			nm,
			xaModGenSfields(nth(1, f), alTail(alTail(f)), decls),
			[]any{alCat("make-", nm), alCat(nm, "-p")},
		)
	}
}

// Field specs of struct specs `r2` (header `hdr`), read as `xa-mac-struct-fields-in-with` does: a lone list spec
// `(a X)`, or `(a X (pred ...))` with an inline refinement, is the typed field `a` when X is surely a type
// (`xa-mod-gen-sure-type-p`, with the declared types `decls`); otherwise it may be the old-syntax field list `a X ...`,
// decided later against the type table, whose names include the typed reading's, so its elements are returned.
func xaModGenSfields(hdr any, r2 any, decls any) any {
	f0 := func() any { if (pairp(r2) && (alTail(r2) == nil)) { return alHead(r2) }; return nil }()
	if (!pairp(f0)) {
		return r2
	} else if (symbolp(alHead(f0)) &&
		pairp(alTail(f0)) &&
		alTruthy(xaRefFieldTailOkP(alTail(alTail(f0)))) &&
		alTruthy(xaModGenSureTypeP(nth(1, f0), hdr, decls))) {
		return r2
	} else {
		return f0
	}
}

// Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
// `(C ...)`, a `/`-qualified name, a `!` name (a unique container or an effect), a builtin type the reader takes bare
// (`xa-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters.
func xaModGenSureTypeP(x any, hdr any, decls any) any {
	if pairp(x) {
		return alAnd(
			symbolp(alHead(x)),
			func() any {
				return alAnd((!(alHead(x) == nil)), func() any { return xaProperListP(x) })
			},
		)
	} else if (symbolp(x) && (!(x == nil))) {
		s := stringDowncase(alStr(x))
		return alOr(
			(stringFind(s, "/", 0) >= 0),
			func() any {
				return alOr(
					((alLen(s) > 1) && alEqual(alAt(s, 0), 33)),
					func() any {
						return alOr(
							xaModGenBuiltinTypeP(s),
							func() any {
								return alOr(
									(!(xaAvlGet(s, decls) == nil)),
									func() any {
										return alAnd(pairp(hdr), func() any { return xaModGenSymInP(s, alTail(hdr)) })
									},
								)
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Builtin type names the struct reader takes as a bare field type: every primitive name (`xa-prim-type-name-p`, with
// `num` and `number`, types even when a declaration shadows them) but the keywords `xa-is-type-expr-loop` refuses.
func xaModGenBuiltinTypeP(s any) any {
	return alAnd(
		xaPrimTypeNameP(s),
		func() any {
			return (!alTruthy(xaStrIn(
				s,
				"values",
				"struct",
				"data",
				"type",
				"module",
				"import",
				"t",
				"nil",
				"_",
				"?",
				"or",
				"tuple",
			)))
		},
	)
}

// The lowercase names (a set) of the struct, defstruct, data and type declarations the struct reader knows as declared
// types: each written directly at top level or as the form of a `(__xa_mod_top mod form)` wrapper, whose headers
// `xa-mac-collect-hdrs` registers (a `progn` body is not registered, so its types stay unknown to the reader).
func xaModGenDecls(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f0 := alHead(forms)
		f := func() any { if (alEqual(xaModGenHead(f0), "__xa_mod_top") && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		declP := alAnd(
			pairp(f),
			func() any {
				return alAnd(
					symbolp(alHead(f)),
					func() any {
						return alAnd(
							pairp(alTail(f)),
							func() any {
								return xaStrIn(stringDowncase(alStr(alHead(f))), "struct", "defstruct", "data", "type")
							},
						)
					},
				)
			},
		)
		nm := func() any { if alTruthy(declP) { return xaModGenHdrStr(f) }; return "" }()
		return xaModGenDecls(
			alTail(forms),
			func() any { if alEqual(nm, "") { return acc }; return xaAvlPut(nm, true, acc) }(),
		)
	}
}

// Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`), whose generated
// constructor, predicate or accessor would define another module's qualified function: every struct field (read with
// `decls`, `xa-mod-gen-sfields`) and variant field must be `/`-free under any type name, and every variant too under an
// unqualified type; a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/`.
func xaModChkDeclMembers(hn any, f any, decls any) any {
	nm := xaModGenHdrStr(f)
	sl := xaModLastSlash(nm, 0, -1)
	if alEqual(hn, "data") {
		return xaModChkVariantMembers(
			alTail(alTail(f)),
			func() any { if (sl < 0) { return "" }; return alSub(nm, 0, (sl + 1)) }(),
		)
	} else {
		return xaModChkNoSlashNames(xaModGenSfields(nth(1, f), alTail(alTail(f)), decls))
	}
}

// Checks data variants `vars` for `xa-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
// of its qualified type (empty for an unqualified type), and a variant field never.
func xaModChkVariantMembers(vars any, pfx any) any {
	if (!pairp(vars)) {
		return true
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return stringDowncase(alStr(vs)) }; return "" }()
		ownP := ((alLen(pfx) > 0) && (alLen(vn) >= alLen(pfx)) && alEqual(alSub(vn, 0, alLen(pfx)), pfx))
		_vn := func() any { if (stringFind(vn, "/", func() any { if alTruthy(ownP) { return alLen(pfx) }; return 0 }()) >= 0) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alStr(vs))) }() }; return true }()
		_vf := func() any { if pairp(v) { return xaModChkNoSlashNames(alTail(v)) }; return true }()
		return xaModChkVariantMembers(alTail(vars), pfx)
	}
}

// Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
func xaModChkNoSlashNames(specs any) any {
	if (!pairp(specs)) {
		return true
	} else {
		fs := xaMacFieldName(alHead(specs))
		_ok := func() any { if (symbolp(fs) && (!(fs == nil)) && (stringFind(alStr(fs), "/", 0) >= 0)) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alStr(fs))) }() }; return true }()
		return xaModChkNoSlashNames(alTail(specs))
	}
}

// The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)` or
// `(a X (pred ...))` gives only `a` (X is a field only when it is no type, so then it carries no `/`, and only the
// declared-type-aware guard can tell a refinement from a field); every other spec list is all fields.
func xaModGenSureFields(r2 any) any {
	f0 := func() any { if (pairp(r2) && (alTail(r2) == nil)) { return alHead(r2) }; return nil }()
	if (!pairp(f0)) {
		return r2
	} else if (symbolp(alHead(f0)) && pairp(alTail(f0)) && alTruthy(xaRefFieldTailOkP(alTail(alTail(f0))))) {
		return []any{alHead(f0)}
	} else {
		return f0
	}
}

// Whether some symbol of list `xs` has the lowercase name `s`.
func xaModGenSymInP(s any, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && alEqual(stringDowncase(alStr(alHead(xs))), s)) {
		return true
	} else {
		return xaModGenSymInP(s, alTail(xs))
	}
}

// The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
func xaModGenVariantNames(vars any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return stringDowncase(alStr(vs)) }; return "" }()
		return xaModGenVariantNames(
			alTail(vars),
			func() any {
				if (alEqual(vn, "") || (stringFind(vn, "/", 0) >= 0)) {
					return acc
				} else if pairp(v) {
					return xaMresVfieldNames(vn, alTail(v), alCons(vn, alCons(alCat(vn, "-p"), acc)))
				} else {
					return alCons(vn, alCons(alCat(vn, "-p"), acc))
				}
			}(),
		)
	}
}

// True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
// their local names, so two expansions of one hygienic macro match. A gensym in `pins` (it names a global or is used as
// data somewhere) must match exactly: copies that call their own expansion's hidden helper, or compare against their
// own expansion's quoted tag, never compare equal.
func xaModGenSameP(a any, b any, pins any) any {
	return alOr(
		alEqual(a, b),
		func() any {
			return xaMpmTokensEq(
				xaModGenCanon([]any{a}, nil, nil, 0, pins),
				xaModGenCanon([]any{b}, nil, nil, 0, pins),
			)
		},
	)
}

// `xa-mpm-canon-loop` keeping every symbol of `pins` (lowercase names) as a plain symbol.
func xaModGenCanon(stk any, acc any, idmap any, nid any, pins any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaModGenCanon(rem, alCons(alCons("n", nil), acc), idmap, nid, pins)
		} else if symbolp(x) {
			s := alStr(x)
			ls := stringDowncase(s)
			sp := func() any { if (xaAvlGet(ls, pins) == nil) { return xaMpmMgSpan(ls) }; return nil }()
			if (sp == nil) {
				return xaModGenCanon(rem, alCons(alCons("s", s), acc), idmap, nid, pins)
			} else {
				id := alSub(s, (alHead(sp) + 5), alTail(sp))
				hit := xaAvlGet(id, idmap)
				k := func() any { if (hit == nil) { return nid }; return alTail(hit) }()
				return xaModGenCanon(
					rem,
					alCons(alCons("g", alCat(alSub(s, 0, alHead(sp)), "__mg_c", alStr(k), alSub(s, alTail(sp), alLen(s)))), acc),
					func() any { if (hit == nil) { return xaAvlPut(id, k, idmap) }; return idmap }(),
					func() any { if (hit == nil) { return (nid + 1) }; return nid }(),
					pins,
				)
			}
		} else if pairp(x) {
			return xaModGenCanon(
				alCons(alHead(x), alCons(alTail(x), rem)),
				alCons(alCons("p", nil), acc),
				idmap,
				nid,
				pins,
			)
		} else if vecp(x) {
			return xaModGenCanon(
				xaUmacPushVec(x, 0, alLen(x), rem),
				alCons(alCons("v", alLen(x)), acc),
				idmap,
				nid,
				pins,
			)
		} else {
			return xaModGenCanon(rem, alCons(alCons("a", x), acc), idmap, nid, pins)
		}
	}
}

// The gensym-bearing (`__mg_`) names (lowercase set) that `xa-mod-gen-same-p` must compare exactly, over the top-level
// `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
// and every gensym used as data (`xa-mod-gen-pin-walk`); in any other top-level form, every gensym. What is left is a
// gensym used only as a local name inside one definition, whose consistent renaming keeps the definition's meaning.
func xaModGenPins(units any, acc any, decls any) any {
	if (units == nil) {
		return acc
	} else {
		f := alTail(alHead(units))
		hn := xaModGenHead(f)
		return xaModGenPins(
			alTail(units),
			func() any {
				if alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) {
					return xaModGenPinWalk([]any{alCons(f, nil)}, xaModGenPinStrs([]any{xaModGenHdrStr(f)}, acc))
				} else if alTruthy(xaStrIn(hn, "struct", "defstruct", "data")) {
					return xaModGenPinWalk(
						[]any{alCons(f, nil)},
						xaModGenPinStrs(alCons(xaModGenHdrStr(f), xaModGenDeclNames(hn, f, decls)), acc),
					)
				} else {
					return xaModGenPinWalk([]any{alCons(f, true)}, acc)
				}
			}(),
			decls,
		)
	}
}

// Adds each gensym-bearing name of `strs` to the set `acc`.
func xaModGenPinStrs(strs any, acc any) any {
	if (strs == nil) {
		return acc
	} else if (stringFind(alHead(strs), "__mg_", 0) >= 0) {
		return xaModGenPinStrs(alTail(strs), xaAvlPut(alHead(strs), true, acc))
	} else {
		return xaModGenPinStrs(alTail(strs), acc)
	}
}

// Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
// that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
// form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a
// `quasiquote` template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code.
func xaModGenPinWalk(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(alHead(stk))
		d := alTail(alHead(stk))
		rem := alTail(stk)
		hn := func() any { if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		if (symbolp(x) && (!(x == nil))) {
			return xaModGenPinWalk(
				rem,
				func() any { if alTruthy(d) { return xaModGenPinStrs([]any{stringDowncase(alStr(x))}, acc) }; return acc }(),
			)
		} else if alTruthy(xaStrIn(hn, "quote", "__xa_vec_lit")) {
			return xaModGenPinWalk(alCons(alCons(alTail(x), true), rem), acc)
		} else if alEqual(hn, "quasiquote") {
			return xaModGenPinWalk(
				alCons(alCons(alTail(x), func() any {
					if (d == nil) {
						return 1
					} else if alEq(d, true) {
						return true
					} else {
						return (d + 1)
					}
				}()), rem),
				acc,
			)
		} else if (alTruthy(xaStrIn(hn, "unquote", "unquote-splicing")) && numberp(d)) {
			return xaModGenPinWalk(
				alCons(alCons(alTail(x), func() any { if (d > 1) { return (d - 1) }; return nil }()), rem),
				acc,
			)
		} else if (alEqual(hn, "case") && pairp(alTail(x))) {
			return xaModGenPinWalk(
				alCons(alCons(nth(1, x), d), xaModGenPinClauses(alTail(alTail(x)), d, rem)),
				acc,
			)
		} else if alTruthy(xaStrIn(hn, "record", "!record")) {
			return xaModGenPinWalk(xaModGenPinRec(alTail(x), d, rem), acc)
		} else if pairp(x) {
			return xaModGenPinWalk(alCons(alCons(alHead(x), d), alCons(alCons(alTail(x), d), rem)), acc)
		} else if vecp(x) {
			return xaModGenPinWalk(xaModGenPinVec(x, 0, alLen(x), rem), acc)
		} else {
			return xaModGenPinWalk(rem, acc)
		}
	}
}

// Pushes the items `its` of a record type onto `rem` for `xa-mod-gen-pin-walk`: each field's key as data, the rest of
// the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d`.
func xaModGenPinRec(its any, d any, rem any) any {
	if (!pairp(its)) {
		return alCons(alCons(its, d), rem)
	} else if pairp(alHead(its)) {
		return xaModGenPinRec(
			alTail(its),
			d,
			alCons(alCons(alHead(alHead(its)), true), alCons(alCons(alTail(alHead(its)), d), rem)),
		)
	} else {
		return xaModGenPinRec(alTail(its), d, alCons(alCons(alHead(its), d), rem))
	}
}

// Pushes the elements of vector `v` from index `i` onto `rem` as data items.
func xaModGenPinVec(v any, i any, n any, rem any) any {
	if (i >= n) {
		return rem
	} else {
		return xaModGenPinVec(v, (i + 1), n, alCons(alCons(alAt(v, i), true), rem))
	}
}

// Pushes the `case` clauses `cls` onto `rem` for `xa-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
func xaModGenPinClauses(cls any, d any, rem any) any {
	if (!pairp(cls)) {
		return alCons(alCons(cls, d), rem)
	} else if pairp(alHead(cls)) {
		return xaModGenPinClauses(
			alTail(cls),
			d,
			alCons(alCons(alHead(alHead(cls)), true), alCons(alCons(alTail(alHead(cls)), d), rem)),
		)
	} else {
		return xaModGenPinClauses(alTail(cls), d, alCons(alCons(alHead(cls), d), rem))
	}
}

// Non-stripping pre-pass checking module privacy and `authcounts` before alias expansion or between macro waves.
func xaModChkPrivsPre(forms any) any {
	mr := xaModFindPrivmeta(forms, nil, nil, nil, nil)
	if (nth(0, mr) == nil) {
		return true
	} else {
		_ok := xaModEnforceLoop(forms, nth(1, mr), nth(2, mr), nth(3, mr), true, nil)
		return true
	}
}

// Entry point running post-expansion module privacy and authorization enforcement whenever module metadata is present.
func xaModEnforcePrivs(forms any) any {
	return xaModEnforcePrivsOpts(forms, true)
}

// Extracts the function name symbol from either a plain symbol or a generic `(name tp1 ...)` header.
func xaDefHdrName(hdr any) any {
	if symbolp(hdr) {
		return hdr
	} else if (pairp(hdr) && symbolp(alHead(hdr))) {
		return alHead(hdr)
	} else {
		return nil
	}
}

// Fast-path scan checking whether top-level forms or XIF metas contain any `(type ...)` alias definitions.
func xaTaHasAliasP(forms any, ifm any) any {
	if pairp(forms) {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "type")) {
			return true
		} else {
			return xaTaHasAliasP(alTail(forms), ifm)
		}
	} else if pairp(ifm) {
		m := alHead(ifm)
		if (pairp(m) && symbolp(alHead(m)) && alEqual(stringDowncase(alStr(alHead(m))), "__xa_type_meta")) {
			return true
		} else {
			return xaTaHasAliasP(nil, alTail(ifm))
		}
	} else {
		return nil
	}
}

// Collects lowercased `struct`/`defstruct`/`data` and XIF meta type names with arities to detect alias collisions.
func xaTaCollectSdLoop(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data")) {
				hinfo := xaParseTypeHdr(
					nth(1, f),
					func() any { if alEqual(hn, "data") { return "Data error" }; return "Struct error" }(),
				)
				return xaTaCollectSdLoop(
					alTail(forms),
					xaTaSdMarkNt(nth(0, hinfo), xaNtCarrierP(f), xaAvlPut(nth(0, hinfo), nth(1, hinfo), acc)),
				)
			} else if alTruthy(xaNtMetaFormP(f)) {
				return xaTaCollectSdLoop(
					alTail(forms),
					xaTaSdMarkNt(nth(1, f), true, xaAvlPut(nth(1, f), nth(2, f), acc)),
				)
			} else if (alEqual(hn, "__xa_struct_meta") || alEqual(hn, "__xa_data_meta")) {
				nt := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
				return xaTaCollectSdLoop(alTail(forms), xaAvlPut(nth(1, f), nt, acc))
			} else {
				return xaTaCollectSdLoop(alTail(forms), acc)
			}
		} else {
			return xaTaCollectSdLoop(alTail(forms), acc)
		}
	}
}

// Adds newtype name `nm` (when `nt-p`, for a carrier struct or a newtype record) to the reserved ` ?nts` name set of
// `sdmap`, which tells `xa-ta-rw-type` a newtype from a declared struct; `xa-ta-put-decls` skips the key.
func xaTaSdMarkNt(nm any, ntP any, sdmap any) any {
	if alTruthy(ntP) {
		return xaAvlPut(" ?nts", xaAvlPut(nm, true, xaSbGetVal(" ?nts", sdmap)), sdmap)
	} else {
		return sdmap
	}
}

// Validates that a `__xa_type_meta` type-parameter list is a proper list of distinct non-reserved strings.
// An `!e` entry is an EFFECT parameter and is accepted under the same rules a `(type (Handler !e) ...)`
// header parses, so a cross-unit effect-parameterized alias survives XIF/XAO interface validation.
func xaTaValidTparamsP(tps any, seen any) any {
	if (tps == nil) {
		return true
	} else if (pairp(tps) == nil) {
		return nil
	} else {
		p := alHead(tps)
		if (stringp(p) == nil) {
			return nil
		} else {
			low := stringDowncase(p)
			if (alEqual(alLen(p), 0) || (stringFind(p, "/", 0) >= 0)) {
				return nil
			} else if alEqual(alAt(p, 0), 33) {
				en := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
				if (alEqual(alLen(en), 0) ||
					alEqual(en, "pure") ||
					alTruthy(xaCapNameValidP(en)) ||
					alTruthy(xaTypeFbipBaseP(en)) ||
					(!(xaSbHasP(low, seen) == nil))) {
					return nil
				} else {
					return xaTaValidTparamsP(alTail(tps), xaAvlPut(low, true, seen))
				}
			} else if alTruthy(xaPrimTypeNameP(low)) {
				return nil
			} else if (!(xaSbHasP(low, seen) == nil)) {
				return nil
			} else {
				return xaTaValidTparamsP(alTail(tps), xaAvlPut(low, true, seen))
			}
		}
	}
}

// Validates the shape and invariants of an `(__xa_type_meta name arity tparams target [refined])` XIF record.
// The optional 6th slot is the Wave-T12 refined-alias marker and may only be `t`: XIF1 carries an alias
// TARGET but not its refinement predicate, so the marker is what lets an importing unit fail closed.
func xaTaValidMetaP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaProperListP(m),
				func() any {
					return alAnd(
						alOr(
							alEqual(xaListLen(m), 5),
							func() any {
								return alAnd(
									alEqual(xaListLen(m), 6),
									func() any {
										return alOr(alEq(nth(5, m), true), func() any { return xaRefMarkShapeP(nth(5, m)) })
									},
								)
							},
						),
						func() any {
							return alAnd(
								symbolp(alHead(m)),
								func() any {
									return alAnd(
										alEqual(stringDowncase(alStr(alHead(m))), "__xa_type_meta"),
										func() any {
											return func() any {
												nm := nth(1, m)
												ar := nth(2, m)
												tps := nth(3, m)
												return alAnd(
													stringp(nm),
													func() any {
														return alAnd(
															(alLen(nm) > 0),
															func() any {
																return alAnd(
																	(!(alEqual(alAt(nm, 0), 33))),
																	func() any {
																		return alAnd(
																			(xaBuiltinTypeNameP(stringDowncase(nm)) == nil),
																			func() any {
																				return alAnd(
																					numberp(ar),
																					func() any {
																						return alAnd(
																							xaFixnumFits(ar),
																							func() any {
																								return alAnd(
																									(ar >= 0),
																									func() any {
																										return alAnd(xaTaValidTparamsP(tps, nil), func() any { return alEqual(xaListLen(tps), ar) })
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
											}()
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

// Seeds the type-alias table from sibling-module `(__xa_type_meta name arity tparams target)` XIF records,
// rejecting malformed records, builtin hijacks, and struct/data collisions.
func xaTaSeedMetas(ifm any, sdmap any, tamap any) any {
	if (ifm == nil) {
		return tamap
	} else {
		m := alHead(ifm)
		if (pairp(m) && symbolp(alHead(m)) && alEqual(stringDowncase(alStr(alHead(m))), "__xa_type_meta")) {
			if (xaTaValidMetaP(m) == nil) {
				panic("Type error: malformed __xa_type_meta record")
			} else {
				nm := stringDowncase(nth(1, m))
				ent := func() any { if alEqual(xaListLen(m), 6) { return []any{nth(2, m), nth(3, m), nth(4, m), nth(5, m)} }; return []any{nth(2, m), nth(3, m), nth(4, m)} }()
				prev := xaAvlGet(nm, tamap)
				if (!(xaSbHasP(nm, sdmap) == nil)) {
					panic(alCat("Type error: type alias ", alCat(nm, " conflicts with struct/data definition")))
				} else if ((!(prev == nil)) && (!(alEqual(alTail(prev), ent)))) {
					panic(alCat("Type error: duplicate type alias ", nm))
				} else {
					return xaTaSeedMetas(alTail(ifm), sdmap, xaAvlPut(nm, ent, tamap))
				}
			}
		} else {
			return xaTaSeedMetas(alTail(ifm), sdmap, tamap)
		}
	}
}

// Collects and validates top-level `(type hdr target)` definitions, rejecting builtins, duplicates, and struct/data collisions.
func xaTaCollectAliases(forms any, sdmap any, tamap any, order any) any {
	if (forms == nil) {
		return alCons(tamap, reverse(order))
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "type")) {
			if ((xaProperListP(f) == nil) || (!(alEqual(xaListLen(f), 3)))) {
				panic("Type error: expected (type Name Target)")
			} else {
				hinfo := xaParseTypeHdr(nth(1, f), "Type error")
				tname := nth(0, hinfo)
				ar := nth(1, hinfo)
				tps := nth(2, hinfo)
				tgt := nth(2, f)
				_effok := xaValidateTdeclEffs([]any{tgt}, xaHdrEffparamsOnly(tps, nil))
				if (alEqual(alLen(tname), 0) || alEqual(alAt(tname, 0), 33)) {
					panic(alCat("Type error: invalid type alias name ", tname))
				} else if alEqual(alAt(tname, 0), 32) {
					return xaRecChkDeclName(tname)
				} else if alTruthy(xaBuiltinTypeNameP(tname)) {
					panic(alCat("Type error: cannot redefine builtin type ", tname))
				} else if (!(xaSbHasP(tname, tamap) == nil)) {
					panic(alCat("Type error: duplicate type alias ", tname))
				} else if (!(xaSbHasP(tname, sdmap) == nil)) {
					panic(alCat("Type error: type alias ", alCat(tname, " conflicts with struct/data definition")))
				} else {
					return xaTaCollectAliases(
						alTail(forms),
						sdmap,
						xaAvlPut(tname, []any{ar, tps, tgt}, tamap),
						alCons(tname, order),
					)
				}
			}
		} else {
			return xaTaCollectAliases(alTail(forms), sdmap, tamap, order)
		}
	}
}

// Builds an identity substitution map for enclosing generic type parameters so they shadow top-level type aliases.
func xaTaTpsetSubmap(tps any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		return xaTaTpsetSubmap(alTail(tps), xaAvlPut(alHead(tps), alSym(alHead(tps)), acc))
	}
}

// Zips formal type-alias parameters with already-expanded argument types into a fresh capture-avoiding substitution map.
func xaTaBindSubmap(tps any, vals any, acc any) any {
	if ((tps == nil) || (vals == nil)) {
		return acc
	} else {
		return xaTaBindSubmap(alTail(tps), alTail(vals), xaAvlPut(alHead(tps), alHead(vals), acc))
	}
}

// Explicit-stack type-alias expander enforcing arity, capture-avoiding substitution (wrapping bare 0-arity
// struct/data names inside alias bodies as `(struct Name)`), cycle detection, and a work bound: `steps0` starts at
// minus the budget and every visited node (plus every alias application) counts one step until it passes 0.
func xaTaExpEval(texpr any, submap any, vis any, sdmap any, tamap any, kstk any, steps0 any) any {
	steps := (steps0 + 1)
	return xaTaExpEvalAt(texpr, submap, vis, sdmap, tamap, kstk, steps)
}

// Dispatch body of `xa-ta-exp-eval` for one node once its visit has been charged to `steps`.
func xaTaExpEvalAt(texpr any, submap any, vis any, sdmap any, tamap any, kstk any, steps any) any {
	if (steps > 0) {
		panic("Type error: type alias expansion limit exceeded")
	} else if symbolp(texpr) {
		low := stringDowncase(alStr(texpr))
		shit := xaAvlGet(low, submap)
		if (!(shit == nil)) {
			return xaTaExpCont(alTail(shit), sdmap, tamap, kstk, steps)
		} else {
			ent := xaSbGetVal(low, tamap)
			if (ent == nil) {
				arity := func() any { if alTruthy(vis) { return xaSbGetVal(low, sdmap) }; return nil }()
				if alEqual(arity, 0) {
					return xaTaExpCont([]any{alSym("struct"), texpr}, sdmap, tamap, kstk, steps)
				} else {
					return xaTaExpCont(texpr, sdmap, tamap, kstk, steps)
				}
			} else {
				_fr := xaTaChkForeignRefined(low, ent)
				ar := alHead(ent)
				tgt := nth(2, ent)
				if (ar > 0) {
					panic(alCat("Type error: Type alias ", alCat(low, alCat(" expects ", alCat(alStr(ar), func() any { if alEqual(ar, 1) { return " type argument, got 0" }; return " type arguments, got 0" }())))))
				} else if (!(xaSbHasP(low, vis) == nil)) {
					panic(alCat("Type error: cyclic type alias ", low))
				} else {
					return xaTaExpEval(tgt, nil, xaAvlPut(low, true, vis), sdmap, tamap, kstk, (steps + 1))
				}
			}
		}
	} else if (pairp(texpr) && alTruthy(xaProperListP(texpr)) && symbolp(alHead(texpr))) {
		hd := alHead(texpr)
		hs := stringDowncase(alStr(hd))
		args := alTail(texpr)
		if (alEqual(hs, "struct") || alEqual(hs, "quote")) {
			return xaTaExpCont(texpr, sdmap, tamap, kstk, steps)
		} else if alEqual(hs, "fn") {
			alen := xaListLen(args)
			if ((alEqual(alen, 2) || alEqual(alen, 3)) && alTruthy(xaProperListP(alHead(args)))) {
				fps := alHead(args)
				fret := nth(1, args)
				haseff := alEqual(alen, 3)
				feff := func() any { if alEqual(alen, 3) { return xaTaSubEff(nth(2, args), submap) }; return nil }()
				if (fps == nil) {
					return xaTaExpEval(
						fret,
						submap,
						vis,
						sdmap,
						tamap,
						alCons([]any{2, hd, nil, haseff, feff}, kstk),
						steps,
					)
				} else {
					return xaTaExpEval(
						alHead(fps),
						submap,
						vis,
						sdmap,
						tamap,
						alCons([]any{1, hd, nil, alTail(fps), fret, submap, vis, haseff, feff}, kstk),
						steps,
					)
				}
			} else {
				return xaTaExpCont(texpr, sdmap, tamap, kstk, steps)
			}
		} else {
			ent := xaSbGetVal(hs, tamap)
			if alTruthy(ent) {
				_fr := xaTaChkForeignRefined(hs, ent)
				ar := alHead(ent)
				tps := nth(1, ent)
				tgt := nth(2, ent)
				got := xaListLen(args)
				if (!(alEqual(ar, got))) {
					panic(alCat("Type error: Type alias ", alCat(hs, alCat(" expects ", alCat(alStr(ar), alCat(func() any { if alEqual(ar, 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(got)))))))
				} else if (!(xaSbHasP(hs, vis) == nil)) {
					panic(alCat("Type error: cyclic type alias ", hs))
				} else if (args == nil) {
					return xaTaExpEval(tgt, nil, xaAvlPut(hs, true, vis), sdmap, tamap, kstk, (steps + 1))
				} else {
					return xaTaExpEval(
						alHead(args),
						submap,
						vis,
						sdmap,
						tamap,
						alCons([]any{3, hs, tps, tgt, nil, alTail(args), submap, vis}, kstk),
						(steps + 1),
					)
				}
			} else if (args == nil) {
				return xaTaExpCont(texpr, sdmap, tamap, kstk, steps)
			} else {
				return xaTaExpEval(
					alHead(args),
					submap,
					vis,
					sdmap,
					tamap,
					alCons([]any{0, hd, nil, alTail(args), submap, vis}, kstk),
					steps,
				)
			}
		}
	} else {
		return xaTaExpCont(texpr, sdmap, tamap, kstk, steps)
	}
}

// Continuation machine for `xa-ta-exp-eval` rebuilding expanded type constructors, `fn` signatures, and alias instantiations
// (a bottom `(4)` frame returns `(value . steps)` so callers can charge the work to a shared budget).
func xaTaExpCont(val any, sdmap any, tamap any, kstk any, steps any) any {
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
				return xaTaExpCont(alCons(nth(1, fr), reverse(ndone)), sdmap, tamap, rem, steps)
			} else {
				return xaTaExpEval(
					alHead(todo),
					nth(4, fr),
					nth(5, fr),
					sdmap,
					tamap,
					alCons([]any{0, nth(1, fr), ndone, alTail(todo), nth(4, fr), nth(5, fr)}, rem),
					steps,
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(2, fr))
			todo := nth(3, fr)
			if (todo == nil) {
				return xaTaExpEval(
					nth(4, fr),
					nth(5, fr),
					nth(6, fr),
					sdmap,
					tamap,
					alCons([]any{2, nth(1, fr), reverse(ndone), nth(7, fr), nth(8, fr)}, rem),
					steps,
				)
			} else {
				return xaTaExpEval(
					alHead(todo),
					nth(5, fr),
					nth(6, fr),
					sdmap,
					tamap,
					alCons([]any{
						1,
						nth(1, fr),
						ndone,
						alTail(todo),
						nth(4, fr),
						nth(5, fr),
						nth(6, fr),
						nth(7, fr),
						nth(8, fr),
					}, rem),
					steps,
				)
			}
		} else if alEqual(kind, 2) {
			if alTruthy(nth(3, fr)) {
				return xaTaExpCont([]any{nth(1, fr), nth(2, fr), val, nth(4, fr)}, sdmap, tamap, rem, steps)
			} else {
				return xaTaExpCont([]any{nth(1, fr), nth(2, fr), val}, sdmap, tamap, rem, steps)
			}
		} else if alEqual(kind, 4) {
			return alCons(val, steps)
		} else {
			ndone := alCons(val, nth(4, fr))
			todo := nth(5, fr)
			if (todo == nil) {
				sub1 := xaTaBindSubmap(nth(2, fr), reverse(ndone), nil)
				return xaTaExpEval(
					nth(3, fr),
					sub1,
					xaAvlPut(nth(1, fr), true, nth(7, fr)),
					sdmap,
					tamap,
					rem,
					(steps + 1),
				)
			} else {
				return xaTaExpEval(
					alHead(todo),
					nth(6, fr),
					nth(7, fr),
					sdmap,
					tamap,
					alCons([]any{3, nth(1, fr), nth(2, fr), nth(3, fr), ndone, alTail(todo), nth(6, fr), nth(7, fr)}, rem),
					steps,
				)
			}
		}
	}
}

// Per-expansion type size/work cap (`tlim`): 2048 nodes in the Tier-1 sandbox (`nodelim` > 0), 100000 otherwise.
func xaTaTypeLim(nodelim any) any {
	if (nodelim > 0) {
		return 2048
	} else {
		return 100000
	}
}

// Total budget for eagerly expanding every declared alias (used or not): the sandbox node limit, else 1000000.
func xaTaTotalLim(nodelim any) any {
	if (nodelim > 0) {
		return nodelim
	} else {
		return 1000000
	}
}

// Rejects an expanded type whose tree size (shared alias arguments counted once per occurrence) exceeds `lim`
// nodes, so every later tree walk over it stays bounded; returns the node count otherwise.
func xaTaChkSize(etgt any, lim any) any {
	n := func() any { if pairp(etgt) { return xaMacCountNodesLim([]any{etgt}, 0, lim) }; return 1 }()
	if (n > lim) {
		panic("Type error: type alias expansion exceeds the type size budget")
	} else {
		return n
	}
}

// Expands all type aliases inside a single surface type expression under active type-parameter shadowing `submap`,
// bounding both the expansion work and the expanded tree size by `tlim`.
func xaTaRwType(texpr any, submap any, sdmap any, tamap any, tlim any) any {
	et := xaTaExpEval(texpr, submap, nil, sdmap, tamap, nil, (0 - tlim))
	_n := xaTaChkSize(et, tlim)
	nts := xaSbGetVal(" ?nts", sdmap)
	if (nts == nil) {
		return et
	} else {
		return xaTaUnwrapNt(et, submap, nts)
	}
}

// Gives back the nominal `N` for every `(struct N)` reference the expansion wrote for a newtype `N` of the name set
// `nts`, unless a type variable of `submap` shadows `N` (there the reference keeps the newtype apart from the variable):
// an alias naming a newtype stands for the newtype, as the bare name does, and not for its carrier struct.
func xaTaUnwrapNt(ty any, submap any, nts any) any {
	if (pairp(ty) == nil) {
		return ty
	} else if (symbolp(alHead(ty)) && alEqual(alStr(alHead(ty)), "quote")) {
		return ty
	} else if (symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "struct") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(nth(1, ty)) &&
		(!(nth(1, ty) == nil))) {
		low := stringDowncase(alStr(nth(1, ty)))
		if (alTruthy(xaSbHasP(low, nts)) && (xaAvlGet(low, submap) == nil)) {
			return nth(1, ty)
		} else {
			return ty
		}
	} else {
		return xaTaUnwrapNtList(ty, submap, nts, nil)
	}
}

// Spine walk of `xa-ta-unwrap-nt`, preserving a dotted tail.
func xaTaUnwrapNtList(xs any, submap any, nts any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaTaUnwrapNtList(alTail(xs), submap, nts, alCons(xaTaUnwrapNt(alHead(xs), submap, nts), acc))
	}
}

// Validates a fully expanded type-alias target expression against declared types and the alias's own `tpset`.
func xaTaCheckTarget(etgt any, declstbl any, tpset any) any {
	_v := xaNormTypeValidateLoop([]any{alCons(etgt, nil)}, declstbl, nil, tpset, nil)
	if symbolp(etgt) {
		s := stringDowncase(alStr(etgt))
		if ((alLen(s) > 0) && alEqual(alAt(s, 0), 33)) {
			return true
		} else if alTruthy(xaPrimTypeNameInP(s, declstbl, nil)) {
			if (alEqual(s, "values") ||
				alEqual(s, "struct") ||
				alEqual(s, "data") ||
				alEqual(s, "type") ||
				alEqual(s, "module") ||
				alEqual(s, "import") ||
				alEqual(s, "t") ||
				alEqual(s, "nil") ||
				alEqual(s, "_") ||
				alEqual(s, "?") ||
				alEqual(s, "tuple")) {
				panic(alCat("Type error: invalid type alias target ", s))
			} else {
				return true
			}
		} else if ((!(tpset == nil)) && (!(xaSbHasP(s, tpset) == nil))) {
			return true
		} else if (!(xaLookupTdeclInfo(s, declstbl, nil) == nil)) {
			return true
		} else {
			panic(alCat("Type error: unknown type ", s))
		}
	} else if pairp(etgt) {
		return true
	} else {
		panic(alCat("Type error: invalid type alias target ", alStr(etgt)))
	}
}

// Eagerly expands every declared alias body to catch unused cycles/arity/unknown-type errors and builds `__xa_type_meta`
// records. Expansion work plus expanded size of all aliases share one `budget` (each also capped by `tlim`), so even
// unused declarations (`(type (D1 a) (D0 (D0 a)))` chains) fail fast before any tree walk over their targets.
func xaTaValidateAll(order any, sdmap any, declstbl any, tamap any, strict any, tlim any, budget any, acc any) any {
	if (order == nil) {
		return reverse(acc)
	} else {
		nm := alHead(order)
		ent := xaSbGetVal(nm, tamap)
		ar := nth(0, ent)
		tps := nth(1, ent)
		tgt := nth(2, ent)
		tpset := xaStrListToAvl(tps, nil)
		sub0 := xaTaTpsetSubmap(tps, nil)
		vis0 := xaAvlPut(nm, true, nil)
		cap_2 := func() any { if (budget < tlim) { return budget }; return tlim }()
		r := xaTaExpEval(tgt, sub0, vis0, sdmap, tamap, []any{[]any{4}}, (0 - cap_2))
		etgt := alHead(r)
		used := (cap_2 + alTail(r))
		rest := (budget - used)
		n := xaTaChkSize(etgt, func() any { if (rest < tlim) { return rest }; return tlim }())
		_chk := func() any { if alTruthy(strict) { return xaTaCheckTarget(etgt, declstbl, tpset) }; return true }()
		return xaTaValidateAll(
			alTail(order),
			sdmap,
			declstbl,
			tamap,
			strict,
			tlim,
			(rest - n),
			alCons([]any{alSym("__xa_type_meta"), nm, ar, tps, etgt}, acc),
		)
	}
}

// Explicit-stack helper expanding alias types inside a list of expressions.
func xaTaRwExprList(xs any, submap any, sdmap any, tamap any, tlim any, kstk any) any {
	if (xs == nil) {
		return xaTaRwExprCont(nil, submap, sdmap, tamap, tlim, kstk)
	} else {
		return xaTaRwExprEval(alHead(xs), submap, sdmap, tamap, tlim, alCons([]any{0, nil, alTail(xs)}, kstk))
	}
}

// Explicit-stack helper expanding alias types inside `case`/`match`/`recv-match` clause bodies while keeping keys/patterns intact.
func xaTaRwExprClauses(cls any, isrecv any, submap any, sdmap any, tamap any, tlim any, kstk any) any {
	if (cls == nil) {
		return xaTaRwExprCont(nil, submap, sdmap, tamap, tlim, kstk)
	} else {
		cl0 := alHead(cls)
		if (pairp(cl0) == nil) {
			return xaTaRwExprClauses(alTail(cls), isrecv, submap, sdmap, tamap, tlim, kstk)
		} else if (alTruthy(isrecv) &&
			pairp(alHead(cl0)) &&
			symbolp(alHead(alHead(cl0))) &&
			alEqual(stringDowncase(alStr(alHead(alHead(cl0)))), ":after") &&
			pairp(alTail(alHead(cl0)))) {
			return xaTaRwExprEval(
				nth(1, alHead(cl0)),
				submap,
				sdmap,
				tamap,
				tlim,
				alCons([]any{5, nil, alTail(cls), alTail(cl0), isrecv}, kstk),
			)
		} else {
			return xaTaRwExprList(
				alTail(cl0),
				submap,
				sdmap,
				tamap,
				tlim,
				alCons([]any{4, nil, alTail(cls), xaTaRwPat(alHead(cl0), submap, sdmap, tamap, tlim), isrecv}, kstk),
			)
		}
	}
}

// Expands aliases in the typed binders and initializers of an `if-some` / `when-some` binding spec.
func xaTaRwSomeSpec(spec any, submap any, sdmap any, tamap any, tlim any) any {
	if (pairp(spec) && symbolp(alHead(spec))) {
		return alCons(alHead(spec), xaTaRwSomeInits(alTail(spec), submap, sdmap, tamap, tlim, nil))
	} else {
		return xaTaRwSomeEnts(spec, submap, sdmap, tamap, tlim, nil)
	}
}

// Rewrites initializer expressions of one binding entry.
func xaTaRwSomeInits(es any, submap any, sdmap any, tamap any, tlim any, acc any) any {
	if (pairp(es) == nil) {
		return xaRevPrepend(acc, es)
	} else {
		return xaTaRwSomeInits(
			alTail(es),
			submap,
			sdmap,
			tamap,
			tlim,
			alCons(xaTaRwExprEval(alHead(es), submap, sdmap, tamap, tlim, nil), acc),
		)
	}
}

// Rewrites binding-list entries: typed binder types as types, initializers as expressions.
func xaTaRwSomeEnts(bs any, submap any, sdmap any, tamap any, tlim any, acc any) any {
	if (pairp(bs) == nil) {
		return xaRevPrepend(acc, bs)
	} else {
		b := alHead(bs)
		nb := func() any { if pairp(b) { return alCons(xaTaRwBndLhs(b, submap, sdmap, tamap, tlim), xaTaRwSomeInits(alTail(b), submap, sdmap, tamap, tlim, nil)) }; return b }()
		return xaTaRwSomeEnts(alTail(bs), submap, sdmap, tamap, tlim, alCons(nb, acc))
	}
}

// Expands aliases in the types of a clause pattern's type patterns and walks its record defaults as expressions.
func xaTaRwPat(pat any, submap any, sdmap any, tamap any, tlim any) any {
	if (xaMpatPslotsP(pat) == nil) {
		return pat
	} else {
		return xaMpatPfill(pat, xaTaRwPslots(xaMpatPslots(pat), submap, sdmap, tamap, tlim, nil))
	}
}

// Rewrites pattern slots: types through `xa-ta-rw-type`, defaults through `xa-ta-rw-expr-eval`.
func xaTaRwPslots(slots any, submap any, sdmap any, tamap any, tlim any, acc any) any {
	if (slots == nil) {
		return reverse(acc)
	} else {
		s := alHead(slots)
		return xaTaRwPslots(
			alTail(slots),
			submap,
			sdmap,
			tamap,
			tlim,
			alCons(func() any { if alEqual(alHead(s), "T") { return xaTaRwType(nth(1, s), submap, sdmap, tamap, tlim) }; return xaTaRwExprEval(nth(1, s), submap, sdmap, tamap, tlim, nil) }(), acc),
		)
	}
}

// Rewrites a single `let`/`let*`/`par-let` binding LHS to expand any type alias in `((x T) init)`; a malformed typed
// binder keeps its extra elements or dotted tail so `xa-mac-rw-bnd-type-in` still rejects it.
func xaTaRwBndLhs(b any, submap any, sdmap any, tamap any, tlim any) any {
	if (pairp(b) && pairp(alHead(b)) && pairp(alTail(alHead(b)))) {
		return alCons(alHead(alHead(b)), alCons(xaTaRwType(nth(1, alHead(b)), submap, sdmap, tamap, tlim), alTail(alTail(alHead(b)))))
	} else if pairp(b) {
		return alHead(b)
	} else {
		return b
	}
}

// Tests whether a binding list holds only proper untyped `(name init)` pairs, which `xa-ta-rw-expr-eval` rebuilds
// unchanged (a typed `((x T) init)` binder or any other shape may be rewritten or rejected).
func xaTaRwBndsPlainP(bnds any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if (pairp(b) &&
			pairp(alTail(b)) &&
			(alTail(alTail(b)) == nil) &&
			(!(pairp(alHead(b)) && pairp(alTail(alHead(b)))))) {
			return xaTaRwBndsPlainP(alTail(bnds))
		} else {
			return nil
		}
	}
}

// Compound-expression step of `xa-rw-need-loop` mode 1, dispatching on the head exactly as `xa-ta-rw-expr-eval` does
// (symbols are interned case-folded); every form that can carry a type (typed binders, `lambda`, `mv-let`, `bind`,
// `recv-match`) counts as needing the rewrite.
func xaTaRwNeedExpr(x any, kind any, rest any, stk any) any {
	hd := alHead(x)
	args := alTail(x)
	if (symbolp(hd) == nil) {
		return xaRwNeedLoop(0, x, xaRwNeedPush(kind, rest, stk), 1)
	} else {
		__xar_case_k := hd
		switch __xar_case_k {
		case alSym("quote"), alSym("quasiquote"):
			return xaRwNeedLoop(kind, rest, stk, 1)
		case alSym("let"), alSym("let*"):
			return xaTaRwNeedLet(args, kind, rest, stk)
		case alSym("par-let"):
			if (pairp(args) && alTruthy(xaModBndsPairListP(alHead(args)))) {
				return xaTaRwNeedLet(args, kind, rest, stk)
			} else {
				return xaRwNeedLoop(0, args, xaRwNeedPush(kind, rest, stk), 1)
			}
		case alSym("lambda"), alSym("mv-let"), alSym("bind"):
			if pairp(args) {
				return true
			} else {
				return xaRwNeedLoop(kind, rest, stk, 1)
			}
		case alSym("cond"):
			if (args == nil) {
				return xaRwNeedLoop(kind, rest, stk, 1)
			} else {
				return xaRwNeedLoop(2, args, xaRwNeedPush(kind, rest, stk), 1)
			}
		case alSym("case"), alSym("match"):
			if pairp(args) {
				return xaRwNeedLoop(4, args, xaRwNeedPush(kind, rest, stk), 1)
			} else {
				return xaRwNeedLoop(kind, rest, stk, 1)
			}
		case alSym("recv-match"):
			return true
		default:
			hn := alStr(hd)
			if alTruthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match")) {
				return true
			} else if alEqual(hn, "__xa_vec_lit") {
				return xaRwNeedLoop(kind, rest, stk, 1)
			} else if alEqual(hn, "__xa_setq") {
				if pairp(args) {
					return xaRwNeedLoop(0, alTail(args), xaRwNeedPush(kind, rest, stk), 1)
				} else {
					return xaRwNeedLoop(kind, rest, stk, 1)
				}
			} else {
				return xaRwNeedLoop(0, args, xaRwNeedPush(kind, rest, stk), 1)
			}
		}
	}
}

// `let`/`let*`/`par-let` step of `xa-ta-rw-need-expr`: plain bindings are scanned (initializers, then the body),
// anything else needs the rewrite.
func xaTaRwNeedLet(args any, kind any, rest any, stk any) any {
	if (pairp(args) && alTruthy(xaTaRwBndsPlainP(alHead(args)))) {
		return xaRwNeedLoop(1, alHead(args), xaRwNeedPush(0, alTail(args), xaRwNeedPush(kind, rest, stk)), 1)
	} else {
		return true
	}
}

// Explicit-stack expression walker expanding type aliases in typed `let`/`let*`/`par-let` bindings across function bodies.
func xaTaRwExprEval(expr any, submap any, sdmap any, tamap any, tlim any, kstk any) any {
	if (pairp(expr) == nil) {
		return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaTaRwExprList(expr, submap, sdmap, tamap, tlim, kstk)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "quasiquote")) {
				return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
			} else if (alEqual(hn, "let") ||
				alEqual(hn, "let*") ||
				(alEqual(hn, "par-let") && pairp(args) && alTruthy(xaModBndsPairListP(alHead(args))))) {
				bnds := alHead(args)
				body := alTail(args)
				if (bnds == nil) {
					return xaTaRwExprList(body, submap, sdmap, tamap, tlim, alCons([]any{1, []any{hd, nil}}, kstk))
				} else {
					b0 := alHead(bnds)
					nlhs := xaTaRwBndLhs(b0, submap, sdmap, tamap, tlim)
					return xaTaRwExprEval(
						nth(1, b0),
						submap,
						sdmap,
						tamap,
						tlim,
						alCons([]any{2, hd, nil, alTail(bnds), body, nlhs}, kstk),
					)
				}
			} else if alEqual(hn, "lambda") {
				if pairp(args) {
					lh := xaParseLambdaHdr(args)
					nps := xaTaRwParams(nth(0, lh), submap, sdmap, tamap, tlim, nil)
					pfx := func() any { if alTruthy(nth(2, lh)) { return []any{hd, nps, alSym("->"), xaTaRwType(nth(3, lh), submap, sdmap, tamap, tlim)} }; return []any{hd, nps} }()
					return xaTaRwExprList(nth(4, lh), submap, sdmap, tamap, tlim, alCons([]any{1, pfx}, kstk))
				} else {
					return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
				}
			} else if (alTruthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args)) {
				return xaTaRwExprList(
					alTail(args),
					submap,
					sdmap,
					tamap,
					tlim,
					alCons([]any{1, []any{hd, xaTaRwSomeSpec(alHead(args), submap, sdmap, tamap, tlim)}}, kstk),
				)
			} else if (alTruthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args)) {
				return xaTaRwExprList(
					alTail(args),
					submap,
					sdmap,
					tamap,
					tlim,
					alCons([]any{1, []any{hd, xaTaRwPat(alHead(args), submap, sdmap, tamap, tlim)}}, kstk),
				)
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if pairp(args) {
					nps := xaTaRwParams(alHead(args), submap, sdmap, tamap, tlim, nil)
					return xaTaRwExprList(alTail(args), submap, sdmap, tamap, tlim, alCons([]any{1, []any{hd, nps}}, kstk))
				} else {
					return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
				}
			} else if alEqual(hn, "__xa_setq") {
				if pairp(args) {
					return xaTaRwExprList(
						alTail(args),
						submap,
						sdmap,
						tamap,
						tlim,
						alCons([]any{1, []any{hd, alHead(args)}}, kstk),
					)
				} else {
					return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
				}
			} else if alEqual(hn, "cond") {
				if (args == nil) {
					return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
				} else {
					return xaTaRwExprList(
						alHead(args),
						submap,
						sdmap,
						tamap,
						tlim,
						alCons([]any{3, nil, alTail(args)}, alCons([]any{1, []any{hd}}, kstk)),
					)
				}
			} else if (alEqual(hn, "case") || alEqual(hn, "match")) {
				if pairp(args) {
					return xaTaRwExprEval(
						alHead(args),
						submap,
						sdmap,
						tamap,
						tlim,
						alCons([]any{6, hd, alTail(args)}, kstk),
					)
				} else {
					return xaTaRwExprCont(expr, submap, sdmap, tamap, tlim, kstk)
				}
			} else if alEqual(hn, "recv-match") {
				return xaTaRwExprClauses(args, true, submap, sdmap, tamap, tlim, alCons([]any{1, []any{hd}}, kstk))
			} else {
				return xaTaRwExprList(args, submap, sdmap, tamap, tlim, alCons([]any{1, []any{hd}}, kstk))
			}
		}
	}
}

// Continuation machine for `xa-ta-rw-expr-eval` reconstructing rewritten expression trees.
func xaTaRwExprCont(val any, submap any, sdmap any, tamap any, tlim any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaTaRwExprCont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
			} else {
				return xaTaRwExprEval(
					alHead(todo),
					submap,
					sdmap,
					tamap,
					tlim,
					alCons([]any{0, ndone, alTail(todo)}, rem),
				)
			}
		} else if alEqual(kind, 1) {
			return xaTaRwExprCont(xaAppendFast(nth(1, fr), val), submap, sdmap, tamap, tlim, rem)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			ndone := alCons([]any{nth(5, fr), val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			if (btodo == nil) {
				return xaTaRwExprList(
					body,
					submap,
					sdmap,
					tamap,
					tlim,
					alCons([]any{1, []any{hd, reverse(ndone)}}, rem),
				)
			} else {
				bn := alHead(btodo)
				nlhs := xaTaRwBndLhs(bn, submap, sdmap, tamap, tlim)
				return xaTaRwExprEval(
					nth(1, bn),
					submap,
					sdmap,
					tamap,
					tlim,
					alCons([]any{2, hd, ndone, alTail(btodo), body, nlhs}, rem),
				)
			}
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaTaRwExprCont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
			} else {
				return xaTaRwExprList(
					alHead(todo),
					submap,
					sdmap,
					tamap,
					tlim,
					alCons([]any{3, ndone, alTail(todo)}, rem),
				)
			}
		} else if alEqual(kind, 4) {
			ndone := alCons(alCons(nth(3, fr), val), nth(1, fr))
			todo := nth(2, fr)
			isrecv := nth(4, fr)
			if (todo == nil) {
				return xaTaRwExprCont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
			} else {
				nxt := alHead(todo)
				if (alTruthy(isrecv) &&
					pairp(alHead(nxt)) &&
					symbolp(alHead(alHead(nxt))) &&
					alEqual(stringDowncase(alStr(alHead(alHead(nxt)))), ":after") &&
					pairp(alTail(alHead(nxt)))) {
					return xaTaRwExprEval(
						nth(1, alHead(nxt)),
						submap,
						sdmap,
						tamap,
						tlim,
						alCons([]any{5, ndone, alTail(todo), alTail(nxt), isrecv}, rem),
					)
				} else {
					return xaTaRwExprList(
						alTail(nxt),
						submap,
						sdmap,
						tamap,
						tlim,
						alCons([]any{4, ndone, alTail(todo), xaTaRwPat(alHead(nxt), submap, sdmap, tamap, tlim), isrecv}, rem),
					)
				}
			}
		} else if alEqual(kind, 5) {
			return xaTaRwExprList(
				nth(3, fr),
				submap,
				sdmap,
				tamap,
				tlim,
				alCons([]any{4, nth(1, fr), nth(2, fr), []any{alSym(":after"), val}, nth(4, fr)}, rem),
			)
		} else {
			return xaTaRwExprClauses(
				nth(2, fr),
				nil,
				submap,
				sdmap,
				tamap,
				tlim,
				alCons([]any{1, []any{nth(1, fr), val}}, rem),
			)
		}
	}
}

// Expands type aliases across a function's formal parameter types and any inline refinement predicates; any other
// shape (extra elements, a dotted entry, a bare-symbol or dotted list tail) is kept verbatim for the later checks.
func xaTaRwParams(ps any, submap any, sdmap any, tamap any, tlim any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (!pairp(ps)) {
		return xaRevPrepend(acc, ps)
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p))) {
			nt := xaTaRwType(nth(1, p), submap, sdmap, tamap, tlim)
			tl := alTail(alTail(p))
			return xaTaRwParams(
				alTail(ps),
				submap,
				sdmap,
				tamap,
				tlim,
				alCons(func() any { if pairp(tl) { return alCons(alHead(p), alCons(nt, alCons(xaTaRwExprEval(alHead(tl), submap, sdmap, tamap, tlim, nil), alTail(tl)))) }; return alCons(alHead(p), alCons(nt, tl)) }(), acc),
			)
		} else {
			return xaTaRwParams(alTail(ps), submap, sdmap, tamap, tlim, alCons(p, acc))
		}
	}
}

// Expands type aliases in a `->` return annotation, separating `(Type (pred result ...))` refinements from parameterized types.
// A quoted datum is a singleton type, never a predicate (`xa-split-ret-refinement-tp`), so `(Port 'foo)` stays the type
// application the alias arity check rejects instead of expanding to `(i64 'foo)`.
func xaTaRwRet(rawret any, submap any, sdmap any, tamap any, tlim any) any {
	if (pairp(rawret) &&
		alTruthy(xaProperListP(rawret)) &&
		pairp(alTail(rawret)) &&
		(alTail(alTail(rawret)) == nil) &&
		pairp(nth(1, rawret)) &&
		(xaSymTypeQuoteP(nth(1, rawret)) == nil)) {
		t0 := alHead(rawret)
		p0 := nth(1, rawret)
		resIsTp := ((!(submap == nil)) && (!(xaSbHasP("result", submap) == nil)))
		mentRes := alAnd((resIsTp == nil), func() any { return xaRetMentionsResultP(p0) })
		if symbolp(t0) {
			ts := stringDowncase(alStr(t0))
			if (alTruthy(xaXifLenvecRetP(rawret)) ||
				alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple")) {
				return xaTaRwType(rawret, submap, sdmap, tamap, tlim)
			} else if (!(xaAvlGet(ts, tamap) == nil)) {
				ar := nth(0, alTail(xaAvlGet(ts, tamap)))
				if (alEqual(ar, 1) && (mentRes == nil)) {
					return xaTaRwType(rawret, submap, sdmap, tamap, tlim)
				} else {
					return []any{
						xaTaRwType(t0, submap, sdmap, tamap, tlim),
						xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, nil),
					}
				}
			} else if (!(xaAvlGet(ts, sdmap) == nil)) {
				ar := alTail(xaAvlGet(ts, sdmap))
				if (alEqual(ar, 1) && (mentRes == nil)) {
					return xaTaRwType(rawret, submap, sdmap, tamap, tlim)
				} else {
					return []any{
						xaTaRwType(t0, submap, sdmap, tamap, tlim),
						xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, nil),
					}
				}
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "future") ||
				alEqual(ts, "pid")) {
				if (alTruthy(mentRes) || alTruthy(xaRetPredHeadCtxP(p0, []any{alSym("ta"), sdmap, tamap}))) {
					return []any{
						xaTaRwType(t0, submap, sdmap, tamap, tlim),
						xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, nil),
					}
				} else {
					return xaTaRwType(rawret, submap, sdmap, tamap, tlim)
				}
			} else {
				return []any{
					xaTaRwType(t0, submap, sdmap, tamap, tlim),
					xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, nil),
				}
			}
		} else {
			return []any{
				xaTaRwType(t0, submap, sdmap, tamap, tlim),
				xaTaRwExprEval(p0, submap, sdmap, tamap, tlim, nil),
			}
		}
	} else {
		return xaTaRwType(rawret, submap, sdmap, tamap, tlim)
	}
}

// Expands type aliases across `struct`/`defstruct` or ADT variant field type annotations and, as `xa-ta-rw-params` does
// for a parameter, inside a `(field T pred)` invariant, whose nested `(lambda ((a Pos)) ...)` otherwise reached the
// generated constructor and accessor contracts with `Pos` unexpanded ("got struct:pos" under `--check-contracts`).
// Extra spec elements and an improper tail stay verbatim so `xa-mac-validate-fields` still rejects them after this pass.
func xaTaRwStructFields(fields any, submap any, sdmap any, tamap any, tlim any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if (!pairp(fields)) {
		return xaRevPrepend(acc, fields)
	} else {
		sp := alHead(fields)
		if (pairp(sp) && pairp(alTail(sp))) {
			nt := xaTaRwType(nth(1, sp), submap, sdmap, tamap, tlim)
			tl := alTail(alTail(sp))
			return xaTaRwStructFields(
				alTail(fields),
				submap,
				sdmap,
				tamap,
				tlim,
				alCons(func() any { if pairp(tl) { return alCons(alHead(sp), alCons(nt, alCons(xaTaRwExprEval(alHead(tl), submap, sdmap, tamap, tlim, nil), alTail(tl)))) }; return alCons(alHead(sp), alCons(nt, tl)) }(), acc),
			)
		} else {
			return xaTaRwStructFields(alTail(fields), submap, sdmap, tamap, tlim, alCons(sp, acc))
		}
	}
}

// Expands type aliases across all variant field lists of a `data` declaration, auto-promoting bare 0-arity
// declared/alias/builtin/type-param fields first (an improper variant or field tail is kept verbatim).
func xaTaRwDataVars(vars any, declstbl any, tpset any, submap any, sdmap any, tamap any, tlim any, acc any) any {
	if (vars == nil) {
		return reverse(acc)
	} else if (!pairp(vars)) {
		return xaRevPrepend(acc, vars)
	} else {
		v := alHead(vars)
		if pairp(v) {
			fspecs := xaMacRewriteFieldsTypePromote(alTail(v), declstbl, tpset, nil)
			return xaTaRwDataVars(
				alTail(vars),
				declstbl,
				tpset,
				submap,
				sdmap,
				tamap,
				tlim,
				alCons(alCons(alHead(v), xaTaRwStructFields(fspecs, submap, sdmap, tamap, tlim, nil)), acc),
			)
		} else {
			return xaTaRwDataVars(alTail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, alCons(v, acc))
		}
	}
}

// Populates a temporary `__typ_decl:` lookup table from struct/data/alias maps for single-field struct parsing.
func xaTaPutDecls(ks any, src any, ista any, stbl any) any {
	if (ks == nil) {
		return stbl
	} else if alEqual(alHead(ks), " ?nts") {
		return xaTaPutDecls(alTail(ks), src, ista, stbl)
	} else {
		k := alHead(ks)
		v := alTail(xaAvlGet(k, src))
		ar := func() any { if alTruthy(ista) { return nth(0, v) }; return v }()
		return xaTaPutDecls(
			alTail(ks),
			src,
			ista,
			xaAvlPut(alCat("__typ_decl:", k), []any{true, ar, nil}, stbl),
		)
	}
}

// Top-level type-alias expansion driver: strips `(type ...)` forms and expands aliases in all type positions.
func xaTaRwTopLoop(forms any, sdmap any, declstbl any, tamap any, tlim any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "type") {
				return xaTaRwTopLoop(alTail(forms), sdmap, declstbl, tamap, tlim, acc)
			} else if (alEqual(hn, "export") ||
				alEqual(hn, "extern-c") ||
				alEqual(hn, "export-c") ||
				alEqual(hn, "__xa_mod_priv_meta") ||
				alEqual(hn, "__xa_struct_meta") ||
				alEqual(hn, "__xa_data_meta") ||
				alEqual(hn, "__xa_type_meta") ||
				alEqual(hn, "__xa_newtype_meta")) {
				return xaTaRwTopLoop(alTail(forms), sdmap, declstbl, tamap, tlim, alCons(f, acc))
			} else if alEqual(hn, "__xa_mod_top") {
				ni := xaTaRwExprEval(nth(2, f), nil, sdmap, tamap, tlim, nil)
				return xaTaRwTopLoop(
					alTail(forms),
					sdmap,
					declstbl,
					tamap,
					tlim,
					alCons([]any{alSym("__xa_mod_top"), nth(1, f), ni}, acc),
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hdr := nth(1, f)
				hinfo := xaParseTypeHdr(hdr, "Struct error")
				tps := nth(2, hinfo)
				tpset := xaStrListToAvl(tps, nil)
				sub0 := xaTaTpsetSubmap(tps, nil)
				fields0 := xaMacStructFieldsInWith(f, declstbl, tpset)
				fields := xaMacRewriteFieldsTypePromote(fields0, declstbl, tpset, nil)
				nfields := xaTaRwStructFields(fields, sub0, sdmap, tamap, tlim, nil)
				return xaTaRwTopLoop(
					alTail(forms),
					sdmap,
					declstbl,
					tamap,
					tlim,
					alCons(alCons(alHead(f), alCons(hdr, nfields)), acc),
				)
			} else if alEqual(hn, "data") {
				hdr := nth(1, f)
				hinfo := xaParseTypeHdr(hdr, "Data error")
				tps := nth(2, hinfo)
				tpset := xaStrListToAvl(tps, nil)
				sub0 := xaTaTpsetSubmap(tps, nil)
				nvs := xaTaRwDataVars(alTail(alTail(f)), declstbl, tpset, sub0, sdmap, tamap, tlim, nil)
				return xaTaRwTopLoop(
					alTail(forms),
					sdmap,
					declstbl,
					tamap,
					tlim,
					alCons(alCons(alHead(f), alCons(hdr, nvs)), acc),
				)
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				hdr := nth(1, f)
				tps := func() any { if pairp(hdr) { return nth(2, xaParseFnHdr(hdr, "Function error")) }; return nil }()
				sub0 := xaTaTpsetSubmap(tps, nil)
				nps := xaTaRwParams(nth(2, f), sub0, sdmap, tamap, tlim, nil)
				sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
				hasret := nth(0, sig)
				nret := func() any { if alTruthy(hasret) { return xaTaRwRet(nth(1, sig), sub0, sdmap, tamap, tlim) }; return nil }()
				hascap := nth(2, sig)
				rawcap := nth(3, sig)
				body := nth(4, sig)
				nbody := func() any { if alTruthy(xaRwNeedLoop(0, body, nil, 1)) { return xaTaRwExprList(body, sub0, sdmap, tamap, tlim, nil) }; return body }()
				withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, nbody) }; return nbody }()
				nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
				return xaTaRwTopLoop(
					alTail(forms),
					sdmap,
					declstbl,
					tamap,
					tlim,
					alCons(alCons(alHead(f), alCons(hdr, alCons(nps, nrest))), acc),
				)
			} else {
				return xaTaRwTopLoop(
					alTail(forms),
					sdmap,
					declstbl,
					tamap,
					tlim,
					alCons(xaTaRwExprEval(f, nil, sdmap, tamap, tlim, nil), acc),
				)
			}
		} else {
			return xaTaRwTopLoop(alTail(forms), sdmap, declstbl, tamap, tlim, alCons(f, acc))
		}
	}
}

// Expands all local and XIF-seeded type aliases across `forms` before struct/data collection and macro expansion.
func xaExpandTypeAliasesIf(forms any, ifm any) any {
	return xaExpandTypeAliasesLim(forms, ifm, 0)
}

// Alias expansion under the size/work budgets selected by `nodelim` (> 0 in the Tier-1 sandbox, 0 for trusted builds),
// after refinement desugaring has turned every refined alias into a plain alias plus inline refinements.
func xaExpandTypeAliasesLim(forms any, ifm any, nodelim any) any {
	return xaTaExpandLimD(xaRefDesugarIf(forms, ifm), ifm, nodelim)
}

// Desugared worker of `xa-expand-type-aliases-lim`: collects, validates and expands the unit's plain aliases.
func xaTaExpandLimD(forms any, ifm any, nodelim any) any {
	if (xaTaHasAliasP(forms, ifm) == nil) {
		return forms
	} else {
		sdmap := xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, nil))
		ta0 := xaTaSeedMetas(ifm, sdmap, nil)
		col := xaTaCollectAliases(forms, sdmap, ta0, nil)
		tamap := alHead(col)
		order := alTail(col)
		tlim := xaTaTypeLim(nodelim)
		dst0 := xaTaPutDecls(xaAvlKeysStk([]any{sdmap}, nil), sdmap, nil, nil)
		dst1 := xaTaPutDecls(xaAvlKeysStk([]any{tamap}, nil), tamap, true, dst0)
		tmetas := xaTaValidateAll(order, sdmap, dst0, tamap, true, tlim, xaTaTotalLim(nodelim), nil)
		return xaAppendFast(tmetas, xaTaRwTopLoop(forms, sdmap, dst1, tamap, tlim, nil))
	}
}

// Fails closed when a type alias seeded from ANOTHER compilation unit carries the legacy bare `t` refinement
// marker in slot 5 of its `__xa_type_meta` record (an interface that names a refined alias without serializing
// its predicate). A `(refine ...)` / `(ctr ...)` mark carries the predicate itself; the refinement pass seeded with
// the same metas (`xa-ref-desugar-if`) has validated it and lowered every use, so expansion proceeds.
func xaTaChkForeignRefined(low any, ent any) any {
	if (pairp(ent) &&
		alEqual(xaListLen(ent), 4) &&
		(!(nth(3, ent) == nil)) &&
		(xaRefMarkShapeP(nth(3, ent)) == nil)) {
		panic(alCat("Type error: refined type alias ", alCat(low, " is declared in another compilation unit; its refinement predicate does not cross a unit boundary")))
	} else {
		return true
	}
}

// Appends to each `__xa_type_meta` whose alias name has a refinement mark in `names` (`xa-ref-export-marks`) that
// mark as slot 5, so a sibling unit importing the alias keeps its predicate instead of reading the bare base type.
func xaTaMarkRefinedMetas(metas any, names any, acc any) any {
	if (metas == nil) {
		return reverse(acc)
	} else {
		m := alHead(metas)
		return xaTaMarkRefinedMetas(
			alTail(metas),
			names,
			alCons(func() any {
				if (pairp(m) &&
					alTruthy(xaProperListP(m)) &&
					alEqual(xaListLen(m), 5) &&
					stringp(nth(1, m)) &&
					(!(xaSbGetVal(stringDowncase(nth(1, m)), names) == nil))) {
					return xaAppendFast(m, []any{xaSbGetVal(stringDowncase(nth(1, m)), names)})
				} else {
					return m
				}
			}(), acc),
		)
	}
}

// The unit's own `(type ...)` aliases as validated `__xa_type_meta` records (expanded through sibling metas `ifm`),
// or nil, without rewriting the forms: sibling signature stubs that name a caller-defined alias expand with them.
func xaTaOwnMetas(forms0 any, ifm any) any {
	if (xaTaHasAliasP(forms0, nil) == nil) {
		return nil
	} else {
		return xaTaMarkRefinedMetas(
			xaTaOwnMetasD(xaRefDesugarIf(forms0, ifm), ifm),
			xaRefExportMarks(forms0, ifm),
			nil,
		)
	}
}

// Desugared worker of `xa-ta-own-metas`.
func xaTaOwnMetasD(forms any, ifm any) any {
	if (xaTaHasAliasP(forms, nil) == nil) {
		return nil
	} else {
		sdmap := xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, nil))
		col := xaTaCollectAliases(forms, sdmap, xaTaSeedMetas(ifm, sdmap, nil), nil)
		tamap := alHead(col)
		dst0 := xaTaPutDecls(xaAvlKeysStk([]any{sdmap}, nil), sdmap, nil, nil)
		return xaTaValidateAll(alTail(col), sdmap, dst0, tamap, nil, xaTaTypeLim(0), xaTaTotalLim(0), nil)
	}
}

// `xa-ta-xif-expand-if` seeded with sibling XIF metas `ifm` (interface phase 2): foreign aliases and struct/data names
// take part in expansion and single-field struct parsing, while only the unit's own aliases are returned as metas,
// each refined one carrying its serialized refinement mark.
func xaTaXifExpandIf(forms0 any, ifm any) any {
	r := xaTaXifExpandD(xaRefDesugarIf(forms0, ifm), ifm)
	return alCons(alHead(r), xaTaMarkRefinedMetas(alTail(r), xaRefExportMarks(forms0, ifm), nil))
}

// Desugared worker of `xa-ta-xif-expand-if`.
func xaTaXifExpandD(forms any, ifm any) any {
	if (xaTaHasAliasP(forms, ifm) == nil) {
		return alCons(forms, nil)
	} else {
		sdmap := xaTaCollectSdLoop(ifm, xaTaCollectSdLoop(forms, nil))
		col := xaTaCollectAliases(forms, sdmap, xaTaSeedMetas(ifm, sdmap, nil), nil)
		tamap := alHead(col)
		order := alTail(col)
		tlim := xaTaTypeLim(0)
		dst0 := xaTaPutDecls(xaAvlKeysStk([]any{sdmap}, nil), sdmap, nil, nil)
		dst1 := xaTaPutDecls(xaAvlKeysStk([]any{tamap}, nil), tamap, true, dst0)
		tmetas := xaTaValidateAll(order, sdmap, dst0, tamap, nil, tlim, xaTaTotalLim(0), nil)
		return alCons(xaTaRwTopLoop(forms, sdmap, dst1, tamap, tlim, nil), tmetas)
	}
}

// Collects structs/ADTs, expands all top-level sugar/match/struct forms under an optional node budget, and
// enforces privacy.
func xaExpandMacrosBody(forms00 any, nodelim any) any {
	return xaExpandMacrosPostB(xaExpandMacrosPreB(forms00, nodelim), nodelim)
}

// Whole-program expansion up to (not including) trait Pass B: `(res0 pa stbl)`, with `pa` the Pass A result
// `(forms . ctx)` or nil when the program uses no trait syntax. The Wave-T14 template planner reads `res0`, the one
// point where every constrained generic is still a template written in fully expanded, module-qualified code.
func xaExpandMacrosPreB(forms00 any, nodelim any) any {
	forms0 := xaRefDesugar(forms00)
	_pre := xaModChkPrivsPre(forms0)
	need := xaTrNeedsP(forms0)
	pa := func() any { if alTruthy(need) { return xaTrPassA(forms0, xaTratRefinedSeed(forms00)) }; return nil }()
	forms := xaExpandTypeAliasesLim(
		func() any { if alTruthy(need) { return alHead(pa) }; return forms0 }(),
		nil,
		nodelim,
	)
	stbl0 := xaTratMacAssocMap(pa, xaMacCollectStructs(forms, nil))
	stbl := func() any { if (nodelim > 0) { return xaAvlPut("__sbx_nodelim", nodelim, stbl0) }; return stbl0 }()
	res0 := func() any {
		rf := xaNtRwForms(forms, stbl0)
		return xaMacExpandTopLoop(rf, stbl, alCons(1, alCons(alSym("lazy"), rf)), nil)
	}()
	return []any{res0, pa, stbl}
}

// Finishes a `xa-expand-macros-pre-b` result: Pass B, the sandbox node-budget check and privacy enforcement.
func xaExpandMacrosPostB(pre any, nodelim any) any {
	res0 := nth(0, pre)
	pa := nth(1, pre)
	res := func() any { if (pa == nil) { return res0 }; return xaTrPassB(res0, alTail(pa)) }()
	_chk := func() any { if (nodelim > 0) { return xaMacSbxChk(res, nth(2, pre)) }; return true }()
	return xaModEnforcePrivsOpts(res, nil)
}

// Bounded macro-expansion entry point that skips the pass only when `xa-mac-top-needs-p` finds no expandable forms
// and `xa-tr-needs-p` finds neither trait syntax nor a binder taking the reserved `__xat_` namespace: a unit of
// plain `defun` / `defun-local` / `extern-c` forms still reaches Pass A's reserved-name check, so it can never
// define an impl helper or specialization name another unit links against.
func xaExpandMacrosLim(forms any, nodelim any) any {
	if ((xaMacTopNeedsP(forms) == nil) && (xaTrNeedsP(forms) == nil)) {
		return forms
	} else {
		return xaExpandMacrosBody(forms, nodelim)
	}
}

// Unbounded macro-expansion entry point used by whole-program AOT and JIT compilation.
func xaExpandMacros(forms any) any {
	return xaExpandMacrosLim(forms, 0)
}

// Returns the module's AIR quote-label table (metadata slot 22): `vec` data label -> list of `(payload . quote-id)`.
func xaCmodXcmqlbls(item any) any {
	return alAt(alTail(alTail(alTail(item))), 22)
}

// Returns the `-g` debug-info request (nil, or t when the ELF finisher must hand back its layout for DWARF).
func xaCmodXcmdbg(item any) any {
	return alAt(alTail(alTail(alTail(item))), 23)
}

// Finds the quote id recorded for the data entry whose payload object is `payload` (identity, not contents).
func xaCmodQlblFind(ents any, payload any) any {
	if (ents == nil) {
		return nil
	} else if alEq(alHead(alHead(ents)), payload) {
		return alTail(alHead(ents))
	} else {
		return xaCmodQlblFind(alTail(ents), payload)
	}
}

// Quote id already registered for `vec` data label `lbl` with this payload, or nil; matching the payload object too
// keeps two data namespaces that reuse one label name inside a module apart.
func xaCmodQuoteLblGet(lbl any, payload any, mod any) any {
	tbl := xaCmodXcmqlbls(mod)
	if (tbl == nil) {
		return nil
	} else {
		return xaCmodQlblFind(xaSbGetVal(alStr(lbl), tbl), payload)
	}
}

// Registers normalized datum `qval` of `vec` data label `lbl` once per module, returning `(quote-id . mod)`: inlined
// copies, the out-of-line copy and other functions' references to the label share one `xq_` object, so `eq` holds.
func xaCmodAddQuoteLbl(lbl any, payload any, qval any, mod any) any {
	hit := xaCmodQuoteLblGet(lbl, payload, mod)
	if (!(hit == nil)) {
		return alCons(hit, mod)
	} else {
		key := alStr(lbl)
		pr := xaCmodAddQuote(qval, mod)
		mod2 := alTail(pr)
		v := alTail(alTail(alTail(mod2)))
		tbl := alAt(v, 22)
		return alCons(alHead(pr), xaCmodWithV(
			mod2,
			alPut(v, 22, xaSbPut(key, alCons(alCons(payload, alHead(pr)), xaSbGetVal(key, tbl)), tbl)),
		))
	}
}

// Pre-registers the quote of one `vec` or finite `f64` data entry so inlined and parallel references share one object.
func xaCmodPreregQuote(lbl any, kind any, payload any, mod any) any {
	if ((alEqual(kind, "vec") ||
			(alEqual(kind, "f64") && f64p(payload) && (xaBeX64FloatSpecialBits(alStr(payload)) == nil))) &&
		(xaCmodQuoteLblGet(lbl, payload, mod) == nil)) {
		return alTail(xaCmodAddQuoteLbl(lbl, payload, xaBeX64NormQval(payload), mod))
	} else {
		return mod
	}
}

// `xa-cmod-prereg-quote` for one AIR module data item `(label kind payload)`, run on the parent module before
// parallel codegen workers fork so every worker resolves the label to the parent's single quote.
func xaCmodPreregQuoteItem(it any, mod any) any {
	return xaCmodPreregQuote(nth(0, it), alStr(nth(1, it)), nth(2, it), mod)
}

// Pre-registers the `vec` entries among labels `ks` of `data-map` (label -> `(kind payload)`) in list order.
func xaCmodPreregQuoteKeys(ks any, dataMap any, mod any) any {
	if (ks == nil) {
		return mod
	} else {
		e := alGet(dataMap, alHead(ks))
		return xaCmodPreregQuoteKeys(
			alTail(ks),
			dataMap,
			func() any { if pairp(e) { return xaCmodPreregQuote(alHead(ks), alStr(nth(0, e)), nth(1, e), mod) }; return mod }(),
		)
	}
}

// Data-map form of `xa-cmod-prereg-quote-item` (canonical `map-keys` order) for parallel codegen paths whose caller
// holds no module data list.
func xaCmodPreregQuoteDm(dataMap any, mod any) any {
	if (dataMap == nil) {
		return mod
	} else {
		return xaCmodPreregQuoteKeys(mapKeys(dataMap), dataMap, mod)
	}
}

