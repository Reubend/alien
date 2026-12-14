// [Alien pure view (go) | 163 fns, 0 structs | 0 effectful]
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

// Recognizes an applied packed vector head (`(f64-vec N)`, `(!u8-vec N)`), the only shape in which a packed
// vector carries a compile-time length index and therefore needs its raw signature kept.
func xaVecnPackedHeadP(hs any) any {
	if ((alLen(hs) > 1) && alEqual(alAt(hs, 0), 33)) {
		return xaVecnPackedKindP(alSub(hs, 1, alLen(hs)))
	} else {
		return xaVecnPackedKindP(hs)
	}
}

// Explicit-stack scan testing whether a raw type expression tree contains any parameterized container
// constructor (`vec`, `list`, `pvec`, `map`, `pair`, `!vec`, `!map`) that requires `xa-gtyp-check-mod-lim`.
func xaRawTypeHasParamLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (pairp(x) && symbolp(alHead(x))) {
			hs := stringDowncase(alStr(alHead(x)))
			if (alEqual(hs, "vec") ||
				alEqual(hs, "list") ||
				alEqual(hs, "pvec") ||
				alEqual(hs, "map") ||
				alEqual(hs, "pair") ||
				alEqual(hs, "!vec") ||
				alEqual(hs, "!map") ||
				alEqual(hs, "fn") ||
				alEqual(hs, "values") ||
				alEqual(hs, "?") ||
				alEqual(hs, "tuple") ||
				alEqual(hs, "pid") ||
				alEqual(hs, "or") ||
				alEqual(hs, "record") ||
				alEqual(hs, "!record") ||
				alTruthy(xaVecnPackedHeadP(hs)) ||
				alEqual(hs, "future")) {
				return true
			} else {
				return xaRawTypeHasParamLoop(xaFfiPushAny(alTail(x), rem))
			}
		} else if pairp(x) {
			return xaRawTypeHasParamLoop(alCons(alHead(x), alCons(alTail(x), rem)))
		} else {
			return xaRawTypeHasParamLoop(rem)
		}
	}
}

// Predicate checking whether a single raw type expression mentions a parameterized container type.
func xaRawTypeHasParamP(rawt any) any {
	return xaRawTypeHasParamLoop([]any{rawt})
}

// Checks whether any ADT variant's raw field type list uses a parameterized container type.
func xaRawDataVarsHasParamP(rawvars any) any {
	if (rawvars == nil) {
		return nil
	} else if (pairp(alHead(rawvars)) && alTruthy(xaRawTypeHasParamLoop(alTail(alHead(rawvars))))) {
		return true
	} else {
		return xaRawDataVarsHasParamP(alTail(rawvars))
	}
}

// Checks whether any parameter in a `defun` parameter list carries a parameterized container annotation.
func xaScanPreParamsHasParamP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && alTruthy(xaRawTypeHasParamP(nth(1, p)))) {
			return true
		} else {
			return xaScanPreParamsHasParamP(alTail(ps))
		}
	}
}

// Checks whether a `defun`/`defun-local` signature uses function-level type parameters or any parameterized
// container/function type so `" ?has_gen"` can be set before `xa-scan-top-raw` scans any function.
func xaScanPreDefunHasParamP(f any, stypes any) any {
	if (!(pairp(alTail(f)) && pairp(alTail(alTail(f))))) {
		return nil
	} else if pairp(nth(1, f)) {
		return true
	} else if alTruthy(xaScanPreParamsHasParamP(nth(2, f))) {
		return true
	} else {
		sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
		if (alTruthy(alHead(sig)) && pairp(nth(1, sig))) {
			retsp := xaSplitRetRefinementIn(nth(1, sig), stypes, true)
			return xaRawTypeHasParamP(alHead(retsp))
		} else {
			return nil
		}
	}
}

// Idempotently sets the `" ?has_gen"` flag in `mod`'s `stypes` table to enable `xa-gtyp-check-mod-lim`.
func xaScanPreMarkGen(mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((!(st == nil)) && alTruthy(xaSbHasP(" ?has_gen", st))) {
		return mod
	} else {
		return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(" ?has_gen", true, st)})
	}
}

// Registers a `__xa_struct_meta` form into `xa-cmod`'s `stypes` table, interning its tag symbol and generic metadata.
func xaScanPreStructMeta(f any, mod any) any {
	nstr := nth(1, f)
	nf := nth(2, f)
	ftypes := nth(3, f)
	ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
	rawftypes := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) { return nth(5, f) }; return nil }()
	tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
	sname := alCat("struct:", nstr)
	sp := xaCmodInternSym(alCat("__struct_", nstr), mod)
	mod1 := alTail(sp)
	tt := xaCmodTyptbl(mod1)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	st1 := xaSbPut(sname, alCons(nf, ftypes), st)
	_effok := xaValidateTdeclEffs(rawftypes, xaHdrEffparamsOnly(tparams, nil))
	hasgen := alOr((ntparams > 0), func() any { return xaRawTypeHasParamLoop(rawftypes) })
	st2a := xaSbPut(alCat(" ?typmeta:", nstr), []any{ntparams, tparams, rawftypes, nil}, st1)
	st2 := func() any { if alTruthy(hasgen) { return xaSbPut(" ?has_gen", true, st2a) }; return st2a }()
	oldall := func() any {
		ah := xaSbGet(" ?all_tparams", st2)
		if (ah == nil) {
			return nil
		} else {
			return alTail(ah)
		}
	}()
	newall := xaStrListToAvl(tparams, oldall)
	st3 := xaSbPut(" ?all_tparams", newall, st2)
	return xaCmodSetTyptbl(mod1, []any{ft, st3})
}

// Flattens an ADT's `(VariantName FieldType ...)` list into one list of raw field type expressions.
func xaDataVarsRawTypes(rawvars any, acc any) any {
	if (rawvars == nil) {
		return acc
	} else {
		return xaDataVarsRawTypes(
			alTail(rawvars),
			func() any { if pairp(alHead(rawvars)) { return xaRevPrepend(alTail(alHead(rawvars)), acc) }; return acc }(),
		)
	}
}

// Registers a `__xa_data_meta` ADT into `stypes` (data record, negative-arity struct entry, variant tags,
// and generic metadata).
func xaScanPreDataMeta(f any, mod any) any {
	tname := nth(1, f)
	base := nth(2, f)
	vmeta := nth(3, f)
	ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
	tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) { return nth(5, f) }; return nil }()
	rawvars := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
	dkey := alCat("data:", tname)
	skey := alCat("struct:", tname)
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	rec := []any{base, vmeta}
	st1 := xaSbPut(dkey, rec, st)
	st2 := xaSbPut(skey, alCons(-1, rec), st1)
	st3 := xaScanDataPutTags(vmeta, skey, st2)
	_effok := xaValidateTdeclEffs(xaDataVarsRawTypes(rawvars, nil), xaHdrEffparamsOnly(tparams, nil))
	hasgen := alOr((ntparams > 0), func() any { return xaRawDataVarsHasParamP(rawvars) })
	st4a := xaSbPut(alCat(" ?typmeta:", tname), []any{ntparams, tparams, rawvars, true}, st3)
	st4 := func() any { if alTruthy(hasgen) { return xaSbPut(" ?has_gen", true, st4a) }; return st4a }()
	oldall := func() any {
		ah := xaSbGet(" ?all_tparams", st4)
		if (ah == nil) {
			return nil
		} else {
			return alTail(ah)
		}
	}()
	newall := xaStrListToAvl(tparams, oldall)
	st5 := xaSbPut(" ?all_tparams", newall, st4)
	return xaCmodSetTyptbl(mod, []any{ft, st5})
}

// Records that user code defined a function shadowing a public stdlib name so polymorphic stdlib typing
// does not override the user's definition.
func xaScanPreMarkUserStd(fname any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(alCat(" ?user_std:", fname), true, st)})
}

// Explicit-stack scan testing whether any nested expression (e.g. inside `xa-try`) contains a typed
// `lambda` or typed `mv-let` binder without triggering `has_ho` / `has_ho_strong` on untyped `xa-try` thunks.
func xaScanPreHasTypedP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaScanPreHasTypedP(rem)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if (symbolp(hd) == nil) {
				return xaScanPreHasTypedP(xaRevPrepend(e, rem))
			} else {
				hn := xaBiName(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaScanPreHasTypedP(rem)
				} else if alTruthy(xaRecKwPutP(hn, args)) {
					return true
				} else if (alEqual(hn, "lambda") && pairp(args)) {
					lh := xaParseLambdaHdr(args)
					if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) {
						return true
					} else {
						return xaScanPreHasTypedP(xaRevPrepend(nth(4, lh), rem))
					}
				} else if (alEqual(hn, "mv-let") && pairp(args) && pairp(alTail(args))) {
					if alTruthy(xaPureTypedBinderP(alHead(args))) {
						return true
					} else {
						return xaScanPreHasTypedP(alCons(nth(1, args), xaRevPrepend(alTail(alTail(args)), rem)))
					}
				} else {
					return xaScanPreHasTypedP(xaRevPrepend(args, rem))
				}
			}
		}
	}
}

// Pushes reachable short-circuit operands of `and` (`stop-t` = `nil`) or `or` (`stop-t` = `t`) inside a refinement
// predicate onto `rem`, returning `(t . nil)` if any pruned dead tail holds a typed binder or `(nil . new-stk)` else.
func xaScanPreHoSc(args any, lex any, stopT any, rem any) any {
	if (pairp(args) == nil) {
		return alCons(nil, rem)
	} else {
		a := alHead(args)
		tl := alTail(args)
		if alTruthy(func() any { if alTruthy(stopT) { return (alEqual(a, true) && (xaSbHasP("t", lex) == nil)) }; return (a == nil) }()) {
			if (pairp(tl) && alTruthy(xaAsmProperListP(tl)) && alTruthy(xaScanPreHasTypedP(tl))) {
				return alCons(true, nil)
			} else {
				return alCons(nil, rem)
			}
		} else {
			return xaScanPreHoSc(tl, lex, stopT, alCons(alCons(a, lex), rem))
		}
	}
}

// Explicit-stack scan classifying user higher-order constructs: `3` for typed lambda/mv-let, `2` for strong HO,
// `1` for soft HO, `0` for none; keeps scanning past `2` so nested typed binders still trigger `" ?has_gen"`.
// When `refp` is true (scanning refinement predicates), dead constant branches of `and`/`or`/`if` do not promote HO
// while still scanning for nested typed binders that require annotation stripping.
func xaScanPreHoLoop(stk any, best any, refp any) any {
	if (stk == nil) {
		return best
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		lex := alTail(it)
		if (pairp(e) == nil) {
			return xaScanPreHoLoop(rem, best, refp)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if (symbolp(hd) == nil) {
				nb := func() any {
					if (pairp(hd) && symbolp(alHead(hd)) && alEqual(alStr(alHead(hd)), "lambda")) {
						if (best < 2) {
							return 2
						} else {
							return best
						}
					} else if (best < 1) {
						return 1
					} else {
						return best
					}
				}()
				return xaScanPreHoLoop(alCons(alCons(hd, lex), xaNtGrefPushPol(args, lex, rem)), nb, refp)
			} else {
				hn := xaBiName(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaScanPreHoLoop(rem, best, refp)
				} else if alTruthy(xaRecKwPutP(hn, args)) {
					return 3
				} else if alEqual(hn, "xa-try") {
					if alTruthy(xaScanPreHasTypedP(args)) {
						return 3
					} else {
						return xaScanPreHoLoop(rem, best, refp)
					}
				} else if (alEqual(hn, "funcall") ||
					alEqual(hn, "pfold") ||
					alEqual(hn, "pmap") ||
					alEqual(hn, "pmap-vec") ||
					alEqual(hn, "map-fold")) {
					return xaScanPreHoLoop(
						xaNtGrefPushPol(args, lex, rem),
						func() any { if (best < 2) { return 2 }; return best }(),
						refp,
					)
				} else if (!(xaSbHasP(alStr(hd), lex) == nil)) {
					return xaScanPreHoLoop(
						xaNtGrefPushPol(args, lex, rem),
						func() any { if (best < 2) { return 2 }; return best }(),
						refp,
					)
				} else if (alTruthy(refp) && (alEqual(hn, "and") || alEqual(hn, "or"))) {
					sr := xaScanPreHoSc(args, lex, alEqual(hn, "or"), rem)
					if alTruthy(alHead(sr)) {
						return 3
					} else {
						return xaScanPreHoLoop(alTail(sr), best, refp)
					}
				} else if (alTruthy(refp) &&
					alEqual(hn, "if") &&
					pairp(args) &&
					pairp(alTail(args)) &&
					((alHead(args) == nil) || (alEqual(alHead(args), true) && (xaSbHasP("t", lex) == nil)))) {
					hasEls := pairp(alTail(alTail(args)))
					live := func() any { if (alHead(args) == nil) { return func() any { if alTruthy(hasEls) { return nth(2, args) }; return nil }() }; return nth(1, args) }()
					dead := func() any {
						if (alHead(args) == nil) {
							return nth(1, args)
						} else if alTruthy(hasEls) {
							return nth(2, args)
						} else {
							return nil
						}
					}()
					hasDead := func() any { if (alHead(args) == nil) { return true }; return hasEls }()
					nb := func() any { if ((hasEls == nil) && (best < 1)) { return 1 }; return best }()
					if (alTruthy(hasDead) && alTruthy(xaScanPreHasTypedP([]any{dead}))) {
						return 3
					} else {
						return xaScanPreHoLoop(
							func() any { if ((!(alHead(args) == nil)) || alTruthy(hasEls)) { return alCons(alCons(live, lex), rem) }; return rem }(),
							nb,
							refp,
						)
					}
				} else if alEqual(hn, "lambda") {
					if pairp(args) {
						lh := xaParseLambdaHdr(args)
						if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) {
							return 3
						} else {
							nlex := xaScanPreAddSyms(nth(1, lh), lex)
							return xaScanPreHoLoop(
								xaNtGrefPushPol(nth(4, lh), nlex, rem),
								func() any { if (best < 1) { return 1 }; return best }(),
								refp,
							)
						}
					} else {
						return xaScanPreHoLoop(rem, func() any { if (best < 1) { return 1 }; return best }(), refp)
					}
				} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
					if (pairp(args) == nil) {
						return xaScanPreHoLoop(rem, best, refp)
					} else {
						return xaScanPreHoLet(alHead(args), alEqual(hn, "let*"), lex, lex, alTail(args), rem, best, refp)
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaScanPreHoLoop(rem, best, refp)
					} else if alTruthy(xaPureTypedBinderP(alHead(args))) {
						return 3
					} else {
						nlex := xaScanPreAddSyms(alHead(args), lex)
						return xaScanPreHoLoop(
							alCons(alCons(nth(1, args), lex), xaNtGrefPushPol(alTail(alTail(args)), nlex, rem)),
							best,
							refp,
						)
					}
				} else if alEqual(hn, "case") {
					if (pairp(args) == nil) {
						return xaScanPreHoLoop(rem, best, refp)
					} else {
						return xaScanPreHoLoop(
							alCons(alCons(alHead(args), lex), xaScanPrePushCase(alTail(args), lex, rem)),
							best,
							refp,
						)
					}
				} else if alEqual(hn, "cond") {
					return xaScanPreHoLoop(xaScanPrePushCond(args, lex, rem), best, refp)
				} else if (alEqual(hn, "if") && pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
					return xaScanPreHoLoop(
						xaNtGrefPushPol(args, lex, rem),
						func() any { if (best < 1) { return 1 }; return best }(),
						refp,
					)
				} else if alEqual(hn, "__xa_uniq") {
					if pairp(alTail(args)) {
						return xaScanPreHoLoop(alCons(alCons(nth(1, args), lex), rem), best, refp)
					} else {
						return xaScanPreHoLoop(rem, best, refp)
					}
				} else if alEqual(hn, "__xa_setq") {
					if pairp(alTail(args)) {
						return xaScanPreHoLoop(alCons(alCons(nth(1, args), lex), rem), best, refp)
					} else {
						return xaScanPreHoLoop(rem, best, refp)
					}
				} else {
					return xaScanPreHoLoop(xaNtGrefPushPol(args, lex, rem), best, refp)
				}
			}
		}
	}
}

// Adds bare or typed parameter names into an AVL lexical set for `xa-scan-pre-ho-loop`.
func xaScanPreAddSyms(ps any, lex any) any {
	if (pairp(ps) == nil) {
		return lex
	} else {
		p := alHead(ps)
		s := func() any { if pairp(p) { return alHead(p) }; return p }()
		return xaScanPreAddSyms(
			alTail(ps),
			func() any { if symbolp(s) { return xaAvlPut(alStr(s), true, lex) }; return lex }(),
		)
	}
}

// Pushes `case` clause bodies (skipping key datums) onto the higher-order pre-scan stack.
func xaScanPrePushCase(cls any, lex any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		return xaScanPrePushCase(
			alTail(cls),
			lex,
			func() any { if pairp(cl) { return xaNtGrefPushPol(alTail(cl), lex, stk) }; return stk }(),
		)
	}
}

// Pushes `cond` clause tests and bodies onto the higher-order pre-scan stack.
func xaScanPrePushCond(cls any, lex any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		return xaScanPrePushCond(
			alTail(cls),
			lex,
			func() any { if pairp(cl) { return xaNtGrefPushPol(cl, lex, stk) }; return stk }(),
		)
	}
}

// Pushes `let`/`let*` initializers and body onto the higher-order pre-scan stack with accurate local scoping.
func xaScanPreHoLet(bnds any, isstar any, olex any, clex any, body any, stk any, best any, refp any) any {
	if (pairp(bnds) == nil) {
		return xaScanPreHoLoop(xaNtGrefPushPol(body, clex, stk), best, refp)
	} else {
		b := alHead(bnds)
		vn := func() any { if pairp(b) { return xaMacBndVar(b) }; return nil }()
		nlex := func() any { if symbolp(vn) { return xaAvlPut(alStr(vn), true, clex) }; return clex }()
		evallex := func() any { if alTruthy(isstar) { return clex }; return olex }()
		nstk := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), evallex), stk) }; return stk }()
		return xaScanPreHoLet(alTail(bnds), isstar, olex, nlex, body, nstk, best, refp)
	}
}

// Pushes 3-element inline parameter refinement predicates `(name T pred)` under `lex` onto `stk`.
func xaScanPrePushParamPreds(ps any, lex any, stk any) any {
	if (pairp(ps) == nil) {
		return stk
	} else {
		p := alHead(ps)
		return xaScanPrePushParamPreds(
			alTail(ps),
			lex,
			func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return alCons(alCons(nth(2, p), lex), stk) }; return stk }(),
		)
	}
}

// Pushes an inline return refinement predicate `(T pred)` under `lex` + `result` onto `stk`.
func xaScanPrePushRetPred(hdr any, sig any, st any, lex any, stk any) any {
	if (alHead(sig) == nil) {
		return stk
	} else {
		tps := func() any { if pairp(hdr) { return nth(2, xaParseFnHdr(hdr, "Function error")) }; return nil }()
		tpset := func() any { if (tps == nil) { return nil }; return xaStrListToAvl(tps, nil) }()
		sp := xaSplitRetRefinementTp(nth(1, sig), st, true, tpset)
		if (alTail(sp) == nil) {
			return stk
		} else {
			return alCons(alCons(alTail(sp), xaAvlPut("result", true, lex)), stk)
		}
	}
}

// Classifies higher-order constructs inside a `defun`/`defun-local` body and (when `ccp` holds) its inline refinements.
func xaScanPreDefunHoIn(f any, st any, ccp any) any {
	if (!(pairp(alTail(f)) && pairp(alTail(alTail(f))) && pairp(alTail(alTail(alTail(f)))))) {
		return 0
	} else {
		sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
		lex0 := xaScanPreAddSyms(nth(2, f), nil)
		b0 := xaScanPreHoLoop(xaNtGrefPushPol(nth(4, sig), lex0, nil), 0, nil)
		if ((ccp == nil) || alEqual(b0, 3)) {
			return b0
		} else {
			rstk := xaScanPrePushRetPred(nth(1, f), sig, st, lex0, xaScanPrePushParamPreds(nth(2, f), lex0, nil))
			if (rstk == nil) {
				return b0
			} else {
				return xaScanPreHoLoop(rstk, b0, true)
			}
		}
	}
}

// Classifies higher-order constructs inside a `defun`/`defun-local` body (`2` strong, `1` soft, `0` none).
func xaScanPreDefunHo(f any) any {
	return xaScanPreDefunHoIn(f, nil, nil)
}

// Records `" ?has_ho"` in the module's struct table so typed modules with lambdas/non-sym calls run `xa-gtyp-check-mod-lim`.
func xaScanPreMarkHo(mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((!(st == nil)) && (alTruthy(xaSbHasP(" ?has_gen", st)) || alTruthy(xaSbHasP(" ?has_ho", st)))) {
		return mod
	} else {
		return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(" ?has_ho", true, st)})
	}
}

// Records `" ?has_ho_strong"` (without setting `" ?has_gen"`) for modules using `funcall`, `pmap`, `pfold`, or local-var calls.
func xaScanPreMarkHoStrong(mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((!(st == nil)) &&
		(alTruthy(xaSbHasP(" ?has_gen", st)) || alTruthy(xaSbHasP(" ?has_ho_strong", st)))) {
		return mod
	} else {
		return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(" ?has_ho_strong", true, st)})
	}
}

// Records `" ?has_gen"` and `" ?has_let_ann"` in `stypes` so typed `lambda`/`bind`/`mv-let` always run generic checking and stripping.
func xaScanPreMarkLetAnn(mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(" ?has_let_ann", true, xaSbPut(" ?has_gen", true, st))})
}

// Records one key->val metadata flag in `mod`'s `stypes` table during pre-scanning.
func xaScanPreStPut(k any, v any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(k, v, st)})
}

// Appends one entry onto a list-valued metadata key in `mod`'s `stypes` table.
func xaScanPreStCons(k any, item any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	old := func() any { if (st == nil) { return nil }; return xaSbGetVal(k, st) }()
	return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(k, alCons(item, old), st)})
}

// Counts the total compiler-generated `defun`s emitted after a `__xa_data_meta` (type predicate plus per-variant ctors/preds/accessors).
func xaDataGenfnCount(vmeta any, acc any) any {
	if (vmeta == nil) {
		return acc
	} else {
		return xaDataGenfnCount(alTail(vmeta), (acc + (2 + xaListLen(nth(2, alHead(vmeta))))))
	}
}

// Tail-recursive pre-pass registering `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta`, tracking stdlib/generated defs
// under `--strict-types`, and setting `" ?has_gen"` / `" ?has_let_ann"` / `" ?has_ho"` / `" ?has_ho_strong"`.
func xaScanPreMetasLoop(forms any, mod any, instd any, genleft any, strictP any) any {
	if (forms == nil) {
		return mod
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		if (pairp(f) && alEqual(alHead(f), alSym("__xa_std_begin"))) {
			return xaScanPreMetasLoop(alTail(forms), mod, true, 0, strictP)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_std_end"))) {
			return xaScanPreMetasLoop(alTail(forms), mod, nil, 0, strictP)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_type_meta"))) {
			m1 := func() any { if (alTruthy(strictP) && (instd == nil) && pairp(alTail(alTail(alTail(alTail(f)))))) { return xaScanPreStCons(" ?user_taliases", alCons(nth(1, f), nth(4, f)), mod) }; return mod }()
			return xaScanPreMetasLoop(alTail(forms), m1, instd, 0, strictP)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_struct_meta"))) {
			m1 := xaScanPreStructMeta(f, mod)
			m2 := func() any { if (alTruthy(strictP) && (instd == nil)) { return xaScanPreStCons(" ?user_types", nth(1, f), m1) }; return m1 }()
			nf := func() any { if (pairp(alTail(alTail(f))) && numberp(nth(2, f))) { return nth(2, f) }; return 0 }()
			return xaScanPreMetasLoop(
				alTail(forms),
				m2,
				instd,
				func() any { if alTruthy(strictP) { return (2 + (2 * nf)) }; return 0 }(),
				strictP,
			)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_newtype_meta"))) {
			m2 := func() any { if (alTruthy(strictP) && (instd == nil)) { return xaScanPreStCons(" ?user_types", nth(1, f), mod) }; return mod }()
			return xaScanPreMetasLoop(
				alTail(forms),
				m2,
				instd,
				func() any { if alTruthy(strictP) { return xaNtGenfnCount(f, mod) }; return 0 }(),
				strictP,
			)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_data_meta"))) {
			m1 := xaScanPreDataMeta(f, mod)
			m2 := func() any { if (alTruthy(strictP) && (instd == nil)) { return xaScanPreStCons(" ?user_types", nth(1, f), m1) }; return m1 }()
			vm := func() any { if pairp(alTail(alTail(alTail(f)))) { return nth(3, f) }; return nil }()
			return xaScanPreMetasLoop(
				alTail(forms),
				m2,
				instd,
				func() any { if alTruthy(strictP) { return (1 + xaDataGenfnCount(vm, 0)) }; return 0 }(),
				strictP,
			)
		} else if (pairp(f) && (alEqual(alHead(f), alSym("defun")) || alEqual(alHead(f), alSym("defun-local")))) {
			fn0 := func() any { if pairp(alTail(f)) { return xaDefHdrName(nth(1, f)) }; return nil }()
			mod0a := func() any {
				if (alTruthy(strictP) && alTruthy(instd) && (!(fn0 == nil))) {
					return xaScanPreStPut(alCat(" ?std_fn:", alStr(fn0)), true, mod)
				} else if (alTruthy(strictP) && (instd == nil) && alEqual(genleft, 0) && (!(fn0 == nil))) {
					return xaScanPreStPut(alCat(" ?std_fn:", alStr(fn0)), nil, mod)
				} else {
					return mod
				}
			}()
			mod0b := func() any {
				if (alTruthy(strictP) && (genleft > 0) && (!(fn0 == nil))) {
					return xaScanPreStPut(alCat(" ?genfn:", alStr(fn0)), true, mod0a)
				} else if (alTruthy(strictP) && (instd == nil) && alEqual(genleft, 0) && (!(fn0 == nil))) {
					return xaScanPreStPut(alCat(" ?genfn:", alStr(fn0)), nil, mod0a)
				} else {
					return mod0a
				}
			}()
			ngl := func() any { if (genleft > 0) { return (genleft - 1) }; return 0 }()
			mod1 := func() any { if ((instd == nil) && (!(fn0 == nil)) && alTruthy(xaPubStdNameP(alStr(fn0)))) { return xaScanPreMarkUserStd(alStr(fn0), mod0b) }; return mod0b }()
			tt := xaCmodTyptbl(mod1)
			st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
			hasg := alAnd((!(st == nil)), func() any { return xaSbHasP(" ?has_gen", st) })
			hasla := alAnd((!(st == nil)), func() any { return xaSbHasP(" ?has_let_ann", st) })
			if (alTruthy(hasg) && alTruthy(hasla)) {
				return xaScanPreMetasLoop(alTail(forms), mod1, instd, ngl, strictP)
			} else if ((hasg == nil) && alTruthy(xaScanPreDefunHasParamP(f, st))) {
				mod2 := xaScanPreMarkGen(mod1)
				mod3 := func() any {
					if ((instd == nil) &&
						(hasla == nil) &&
						alEqual(xaScanPreDefunHoIn(f, st, xaCmodContractsP(mod1)), 3)) {
						return xaScanPreMarkLetAnn(mod2)
					} else {
						return mod2
					}
				}()
				return xaScanPreMetasLoop(alTail(forms), mod3, instd, ngl, strictP)
			} else if (instd == nil) {
				hk := xaScanPreDefunHoIn(f, st, xaCmodContractsP(mod1))
				if alEqual(hk, 3) {
					return xaScanPreMetasLoop(alTail(forms), xaScanPreMarkLetAnn(mod1), instd, ngl, strictP)
				} else if alTruthy(hasg) {
					return xaScanPreMetasLoop(alTail(forms), mod1, instd, ngl, strictP)
				} else if alEqual(hk, 2) {
					return xaScanPreMetasLoop(alTail(forms), xaScanPreMarkHoStrong(mod1), instd, ngl, strictP)
				} else if alEqual(hk, 1) {
					return xaScanPreMetasLoop(alTail(forms), xaScanPreMarkHo(mod1), instd, ngl, strictP)
				} else {
					return xaScanPreMetasLoop(alTail(forms), mod1, instd, ngl, strictP)
				}
			} else {
				return xaScanPreMetasLoop(alTail(forms), mod1, instd, ngl, strictP)
			}
		} else {
			tt := xaCmodTyptbl(mod)
			st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
			hasg := alAnd((!(st == nil)), func() any { return xaSbHasP(" ?has_gen", st) })
			hasla := alAnd((!(st == nil)), func() any { return xaSbHasP(" ?has_let_ann", st) })
			if ((instd == nil) && ((hasg == nil) || (hasla == nil))) {
				hk := xaScanPreHoLoop([]any{alCons(f, nil)}, 0, nil)
				if alEqual(hk, 3) {
					return xaScanPreMetasLoop(alTail(forms), xaScanPreMarkLetAnn(mod), instd, 0, strictP)
				} else if alTruthy(hasg) {
					return xaScanPreMetasLoop(alTail(forms), mod, instd, 0, strictP)
				} else if alEqual(hk, 2) {
					return xaScanPreMetasLoop(alTail(forms), xaScanPreMarkHoStrong(mod), instd, 0, strictP)
				} else if alEqual(hk, 1) {
					return xaScanPreMetasLoop(alTail(forms), xaScanPreMarkHo(mod), instd, 0, strictP)
				} else {
					return xaScanPreMetasLoop(alTail(forms), mod, instd, 0, strictP)
				}
			} else {
				return xaScanPreMetasLoop(alTail(forms), mod, instd, 0, strictP)
			}
		}
	}
}

// Pre-pass populating struct/data metas, user-shadowed stdlib names, and `" ?has_gen"` before scanning signatures; the
// defmacro expander's scratch sandbox compile (`xa-macro-scratch-caps`) drops the host's `--strict-types`.
func xaScanPreMetas(forms any, mod00 any) any {
	_chk := xaCheckStrictNotcConflict(mod00)
	cspec := xaCmodCaps(mod00)
	mod := func() any {
		if (alTruthy(xaCmodStrictTypesP(mod00)) &&
			alTruthy(xaCmodSandboxP(mod00)) &&
			pairp(cspec) &&
			alEq(alHead(cspec), alSym("xa-macro-scratch"))) {
			return xaCmodSetCflags(mod00, xaCflagsDropStrict(xaCmodCflags(mod00)))
		} else {
			return mod00
		}
	}()
	strictP := xaCmodStrictTypesP(mod)
	mod0 := func() any { if alTruthy(strictP) { return xaScanPreMarkGen(mod) }; return mod }()
	return xaScanPreMetasLoop(forms, xaNtScanSeed(forms, mod0), nil, 0, strictP)
}

// Returns `cflags` with slot 8 (`strict-tc`) cleared, preserving slots 0..7 and slots 9..11 (`mt-opts`, `acr-preempt`, fp-contract key).
func xaCflagsDropStrict(cf any) any {
	mt := xaNthSafe(9, cf)
	acr := xaNthSafe(10, cf)
	return xaCflagsKeep11(
		func() any {
			if (!(acr == nil)) {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					xaNthSafe(4, cf),
					xaNthSafe(5, cf),
					xaNthSafe(6, cf),
					xaNthSafe(7, cf),
					nil,
					mt,
					acr,
				}
			} else if (!(mt == nil)) {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					xaNthSafe(4, cf),
					xaNthSafe(5, cf),
					xaNthSafe(6, cf),
					xaNthSafe(7, cf),
					nil,
					mt,
				}
			} else {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					xaNthSafe(4, cf),
					xaNthSafe(5, cf),
					xaNthSafe(6, cf),
					xaNthSafe(7, cf),
				}
			}
		}(),
		cf,
	)
}

// Full compiler scan entry point running pure/module/seeded-macro expansion before collecting functions and metadata.
func xaScanTopLoopIf(forms any, mod any, ifm any) any {
	_pchk := xaCheckPureSyntax(forms)
	_nchk := xaModChkNestedModimp(forms)
	mforms := func() any { if alTruthy(xaModHasFormsP(forms)) { return xaExpandModulesIf(forms, ifm) }; return forms }()
	xforms := xaExpandMacrosSeeded(mforms, ifm)
	return xaScanTopRaw(xforms, xaScanPreMetas(xforms, mod))
}

// Whole-program compiler scan entry point expanding modules/macros and building the `xa-cmod` symbol/function tables.
func xaScanTopLoop(forms any, mod any) any {
	return xaScanTopLoopIf(forms, mod, nil)
}

// Fast entry when FORMS is already the exact output of xa-prep-forms-opts /
// xa-prep-forms-with (pure-syntax, nested-modimp,
// module expansion, and macro expansion have already run).
func xaScanTopLoopPre(forms any, mod any) any {
	return xaScanTopRaw(forms, xaScanPreMetas(forms, mod))
}

// Walks already-expanded top-level forms to register functions, exports, FFI declarations, and top-level expressions in `xa-cmod`.
func xaScanTopRaw(forms any, mod any) any {
	if (forms == nil) {
		v := alTail(alTail(alTail(mod)))
		ffi0 := xaCmodFfi(mod)
		mod0 := xaCmodWithV(
			mod,
			alPut(alPut(alPut(v, 1, reverse(alAt(v, 1))), 4, reverse(alAt(v, 4))), 16, reverse(alAt(v, 16))),
		)
		mod1 := func() any { if pairp(ffi0) { return xaCmodSetFfi(mod0, alCons(reverse(alHead(ffi0)), reverse(alTail(ffi0)))) }; return mod0 }()
		return xaScanFinishPendingContracts(mod1)
	} else {
		rw := xaScanCbRewriteTop(alHead(forms))
		if (!(alTail(rw) == nil)) {
			return xaScanTopRaw(alCons(alHead(rw), alTail(forms)), xaScanCbNote(alTail(rw), mod))
		} else {
			f := alHead(forms)
			rem := alTail(forms)
			if (pairp(f) &&
				(alEqual(alHead(f), alSym("__xa_struct_meta")) ||
					alEqual(alHead(f), alSym("__xa_type_meta")) ||
					alEqual(alHead(f), alSym("__xa_mod_priv_meta")) ||
					alEqual(alHead(f), alSym("__xa_std_begin")) ||
					alEqual(alHead(f), alSym("__xa_std_end")) ||
					alEqual(alHead(f), alSym("__xa_newtype_meta")))) {
				return xaScanTopRaw(rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_data_meta"))) {
				return xaScanTopRaw(rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_mod_top"))) {
				return xaScanTopRaw(alCons(nth(2, f), rem), mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("defun"))) {
				return xaScanDefun(f, nil, rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("defun-local"))) {
				return xaScanDefun(f, true, rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("export"))) {
				return xaScanExport(alTail(f), rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("extern-c"))) {
				return xaScanExternC(f, rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("export-c"))) {
				return xaScanExportC(f, rem, mod)
			} else if (pairp(f) && alEqual(alHead(f), alSym("defvar"))) {
				return xaScanDefvar(f, rem, mod)
			} else {
				f1 := xaRefLowerAsserts(f, xaCmodContractsP(mod))
				v := alTail(alTail(alTail(mod)))
				mod2 := xaCmodWithV(mod, alPut(v, 4, alCons(f1, alAt(v, 4))))
				return xaScanTopRaw(rem, mod2)
			}
		}
	}
}

// Zero-allocation spine-walking step for `xa-scan-has-ffi-cb-p`, pushing only nested compound subforms.
func xaScanFfiCbSpine(e any, stk any) any {
	if pairp(e) {
		a := alHead(e)
		return xaScanFfiCbSpine(alTail(e), func() any { if pairp(a) { return alCons(a, stk) }; return stk }())
	} else {
		return xaScanHasFfiCbP(stk)
	}
}

// Fast explicit-stack predicate testing whether any raw `(ffi-callback ...)` form occurs outside quoted data.
func xaScanHasFfiCbP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaScanHasFfiCbP(rem)
		} else {
			hd := alHead(e)
			if symbolp(hd) {
				if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
					return xaScanHasFfiCbP(rem)
				} else if alEq(hd, alSym("ffi-callback")) {
					return true
				} else {
					s := alStr(hd)
					n := alLen(s)
					if ((n > 0) && alTruthy(xaStrHasUpperP(s, 0, n))) {
						low := stringDowncase(s)
						if (alEqual(low, "quote") || alEqual(low, "__xa_vec_lit")) {
							return xaScanHasFfiCbP(rem)
						} else if alEqual(low, "ffi-callback") {
							return true
						} else {
							return xaScanFfiCbSpine(alTail(e), rem)
						}
					} else {
						return xaScanFfiCbSpine(alTail(e), rem)
					}
				}
			} else if pairp(hd) {
				return xaScanFfiCbSpine(alTail(e), alCons(hd, rem))
			} else {
				return xaScanFfiCbSpine(alTail(e), rem)
			}
		}
	}
}

// Rewrites raw `(ffi-callback ...)` forms in the code of top-level form `f` into opaque `__xa_ffi_cb` forms,
// returning `(new-form . callback-target-names)` (names nil when nothing was rewritten).
func xaScanCbRewriteTop(f any) any {
	if (pairp(f) == nil) {
		return alCons(f, nil)
	} else if ((alEq(alHead(f), alSym("defun")) || alEq(alHead(f), alSym("defun-local"))) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f)))) {
		bd := alTail(alTail(alTail(f)))
		if (xaScanHasFfiCbP(bd) == nil) {
			return alCons(f, nil)
		} else {
			r := xaFfiCbRewriteBody(bd)
			if (alTail(r) == nil) {
				return alCons(f, nil)
			} else {
				return alCons(alCons(alHead(f), alCons(nth(1, f), alCons(nth(2, f), alHead(r)))), alTail(r))
			}
		}
	} else if (alEq(alHead(f), alSym("extern-c")) ||
		alEq(alHead(f), alSym("export-c")) ||
		alEq(alHead(f), alSym("export")) ||
		alEq(alHead(f), alSym("__xa_struct_meta")) ||
		alEq(alHead(f), alSym("__xa_type_meta")) ||
		alEq(alHead(f), alSym("__xa_data_meta")) ||
		alEq(alHead(f), alSym("__xa_newtype_meta")) ||
		alEq(alHead(f), alSym("__xa_mod_priv_meta")) ||
		alEq(alHead(f), alSym("__xa_std_begin")) ||
		alEq(alHead(f), alSym("__xa_std_end"))) {
		return alCons(f, nil)
	} else if alEq(alHead(f), alSym("__xa_mod_top")) {
		return alCons(f, nil)
	} else {
		if (xaScanHasFfiCbP([]any{f}) == nil) {
			return alCons(f, nil)
		} else {
			r := xaFfiCbRewriteBody([]any{f})
			if (alTail(r) == nil) {
				return alCons(f, nil)
			} else {
				return alCons(alHead(alHead(r)), alTail(r))
			}
		}
	}
}

// Records callback target functions as export roots (kept by tree shaking, excluded from closed-world rewrites)
// and sets the `" ?ffi_cb_used"` marker in `stypes` so callback collection can skip callback-free modules.
func xaScanCbNote(afns any, mod any) any {
	v := alTail(alTail(alTail(mod)))
	mod1 := xaCmodWithV(mod, alPut(v, 16, xaRevPrepend(afns, alAt(v, 16))))
	tt := xaCmodTyptbl(mod1)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	return xaCmodSetTyptbl(mod1, []any{ft, xaSbPut(" ?ffi_cb_used", true, st)})
}

// Maps FFI parameter descriptors `((name . ffi-ty) ...)` into normalized gradual parameter types for `ftypes`.
func xaScanFfiParamNorms(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaScanFfiParamNorms(alTail(ps), alCons(xaFfiTypeToAlienNorm(alTail(alHead(ps))), acc))
	}
}

// Parses and registers a top-level `(extern-c ...)` declaration in `xa-cmod`'s FFI list, `ftypes`, and `stypes`.
func xaScanExternC(f any, rem any, mod any) any {
	decl := xaFfiParseExtern(f)
	anm := xaFfiExtAlienName(decl)
	ps := xaFfiExtParams(decl)
	rty := xaFfiExtRet(decl)
	ffi0 := xaCmodFfi(mod)
	exts0 := func() any { if pairp(ffi0) { return alHead(ffi0) }; return nil }()
	exps0 := func() any { if pairp(ffi0) { return alTail(ffi0) }; return nil }()
	mod1 := xaCmodSetFfi(mod, alCons(alCons(decl, exts0), exps0))
	pnorms := xaScanFfiParamNorms(ps, nil)
	rnorm := xaFfiTypeToAlienNorm(rty)
	mod2 := xaScanRecordFntype(anm, pnorms, rnorm, true, mod1)
	tt := xaCmodTyptbl(mod2)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	__th_1 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	__th_2 := xaSbPut(" ?has_extern_c", true, __th_1)
	__th_3 := xaSbPut(alCat(" ?extern_c:", anm), true, __th_2)
	__th_4 := []any{ft, __th_3}
	__th_5 := xaCmodSetTyptbl(mod2, __th_4)
	return xaScanTopRaw(rem, __th_5)
}

// Parses and registers a top-level `(export-c ...)` declaration in `xa-cmod`'s FFI list and export roots.
func xaScanExportC(f any, rem any, mod any) any {
	decl := xaFfiParseExport(f)
	afn := xaFfiExpAlienFn(decl)
	ffi0 := xaCmodFfi(mod)
	exts0 := func() any { if pairp(ffi0) { return alHead(ffi0) }; return nil }()
	exps0 := func() any { if pairp(ffi0) { return alTail(ffi0) }; return nil }()
	mod1 := xaCmodSetFfi(mod, alCons(exts0, alCons(decl, exps0)))
	v := alTail(alTail(alTail(mod1)))
	mod2 := xaCmodWithV(mod1, alPut(v, 16, alCons(afn, alAt(v, 16))))
	return xaScanTopRaw(rem, mod2)
}

// Maps each ADT variant's integer discriminant tag under `"datatag:<tag>"` in `stypes` for type inference.
func xaScanDataPutTags(vmeta any, tkey any, st any) any {
	if (vmeta == nil) {
		return st
	} else {
		tagk := nth(1, alHead(vmeta))
		return xaScanDataPutTags(alTail(vmeta), tkey, xaSbPut(alCat("datatag:", alStr(tagk)), tkey, st))
	}
}

// Appends symbols from an `(export ...)` form into `xa-cmod`'s export list (slot 16).
func xaScanExport(syms any, rem any, mod any) any {
	if (syms == nil) {
		return xaScanTopRaw(rem, mod)
	} else {
		sname := alStr(alHead(syms))
		v := alTail(alTail(alTail(mod)))
		mod2 := xaCmodWithV(mod, alPut(v, 16, alCons(sname, alAt(v, 16))))
		return xaScanExport(alTail(syms), rem, mod2)
	}
}

// Parses bare, typed `(x T)`, and refined `(x T pred)` `defun` parameters under an optional function `tpset`
// into names, normalized types, preds, and raw types.
func xaParseTypedParamsTp(ps any, stypes any, tpset any, nacc any, tacc any, reqacc any, rawacc any, hastyp any) any {
	if (ps == nil) {
		return []any{reverse(nacc), reverse(tacc), hastyp, reverse(reqacc), reverse(rawacc)}
	} else {
		p := alHead(ps)
		if pairp(p) {
			if ((xaAsmProperListP(p) == nil) || (symbolp(alHead(p)) == nil) || (pairp(alTail(p)) == nil)) {
				panic("Invalid parameter specification")
			} else {
				nm := alHead(p)
				rawt := nth(1, p)
				_vchk := xaChkNotValuesType(rawt)
				tp := xaNormTypeValIn(rawt, stypes, true, tpset, true)
				tl2 := alTail(alTail(p))
				if (tl2 == nil) {
					return xaParseTypedParamsTp(
						alTail(ps),
						stypes,
						tpset,
						alCons(nm, nacc),
						alCons(tp, tacc),
						reqacc,
						alCons(rawt, rawacc),
						alOr(hastyp, func() any { return (!(alEqual(tp, 0))) }),
					)
				} else if (pairp(tl2) && (alTail(tl2) == nil)) {
					return xaParseTypedParamsTp(
						alTail(ps),
						stypes,
						tpset,
						alCons(nm, nacc),
						alCons(tp, tacc),
						alCons(alHead(tl2), reqacc),
						alCons(rawt, rawacc),
						alOr(hastyp, func() any { return (!(alEqual(tp, 0))) }),
					)
				} else {
					panic("Invalid parameter specification")
				}
			}
		} else if alTruthy(xaRestMarkerP(p)) {
			_rok := xaChkRestTailType(alTail(ps))
			return xaParseTypedParamsTp(alTail(ps), stypes, tpset, nacc, tacc, reqacc, rawacc, hastyp)
		} else {
			return xaParseTypedParamsTp(
				alTail(ps),
				stypes,
				tpset,
				alCons(p, nacc),
				alCons(0, tacc),
				reqacc,
				alCons(nil, rawacc),
				hastyp,
			)
		}
	}
}

// Stores or clears a function's normalized `(param-types . ret-type)` signature in `xa-cmod`'s gradual type table.
func xaScanRecordFntype(fname any, ptypes any, rtype any, hastyp any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if (alTruthy(hastyp) || (!(alEqual(rtype, 0)))) {
		return xaCmodSetTyptbl(mod, []any{xaSbPut(fname, alCons(ptypes, rtype), ft), st})
	} else if ((!(ft == nil)) && (!(xaSbGet(fname, ft) == nil))) {
		return xaCmodSetTyptbl(mod, []any{xaSbPut(fname, alCons(ptypes, 0), ft), st})
	} else {
		return mod
	}
}

// Records the 0-based `&rest` marker position of a variadic function under `" ?rest:<name>"` and marks
// `" ?has_gen"` so its raw signature is kept and the precise checker drives its call sites, plus
// `" ?has_rest"` so `xa-rest-any-p` lets every later `&rest` lookup run. A later non-variadic
// redefinition of the same name clears the entry instead of leaving the stale one behind, so the
// redefinition's call sites stop packing a rest list the new parameter list has no slot for.
func xaScanRecordRest(fname any, rawps any, mod any) any {
	ridx := xaRestMarkerIdx(rawps, 0)
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if (ridx >= 0) {
		__th_1 := st
		__th_2 := xaSbPut(alCat(" ?rest:", fname), ridx, __th_1)
		__th_3 := xaSbPut(" ?has_gen", true, __th_2)
		__th_4 := xaSbPut(" ?has_rest", true, __th_3)
		__th_5 := []any{ft, __th_4}
		return xaCmodSetTyptbl(mod, __th_5)
	} else if (alTruthy(xaRestAnyP(st)) && alTruthy(xaSbHasP(alCat(" ?rest:", fname), st))) {
		return xaCmodSetTyptbl(mod, []any{ft, alDel(st, alCat(" ?rest:", fname))})
	} else {
		return mod
	}
}

// True when a module's struct table may hold a `" ?rest:<name>"` entry: the scanner recorded a variadic
// definition (`" ?has_rest"`) or an imported variadic sibling was registered (`" ?rest_ext"`). Without either,
// the `&rest` lookups are skipped, so a module without `&rest` builds no `" ?rest:"` key strings at all.
func xaRestAnyP(st any) any {
	return alOr(xaSbHasP(" ?has_rest", st), func() any { return xaSbHasP(" ?rest_ext", st) })
}

// Records un-erased raw parameter/return types under `" ?gfn:<name>"` when the module defines generic structs, ADTs, or functions.
func xaScanRecordRawFntype(fname any, rawptypes any, rawrtype any, hasret any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((st == nil) || (xaSbGet(" ?has_gen", st) == nil)) {
		return mod
	} else {
		nst := xaSbPut(
			alCat(" ?gfn:", fname),
			alCons(rawptypes, func() any { if alTruthy(hasret) { return rawrtype }; return nil }()),
			st,
		)
		return xaCmodSetTyptbl(mod, []any{ft, nst})
	}
}

// Records explicit function-level type parameters under `" ?gfntp:<name>"` and marks `" ?has_gen"` in `stypes`.
func xaScanRecordFntparams(fname any, fntparams any, mod any) any {
	if (fntparams == nil) {
		return mod
	} else {
		tt := xaCmodTyptbl(mod)
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		__th_1 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		__th_2 := xaSbPut(alCat(" ?gfntp:", fname), fntparams, __th_1)
		__th_3 := xaSbPut(" ?has_gen", true, __th_2)
		__th_4 := []any{ft, __th_3}
		return xaCmodSetTyptbl(mod, __th_4)
	}
}

// Extracts per-parameter uniqueness slots from a `defun` parameter list for affine ownership checking: a base string
// for `!T`, `(bor . base)` for a `&T` borrow (Wave-T18), else nil.
func xaParseParamUniques(ps any, uacc any, hasu any) any {
	if (ps == nil) {
		return alCons(reverse(uacc), hasu)
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p))) {
			rawt := nth(1, p)
			slot := xaBorParamSlot(rawt)
			return xaParseParamUniques(
				alTail(ps),
				alCons(slot, uacc),
				alOr(hasu, func() any { return (!(slot == nil)) }),
			)
		} else {
			return xaParseParamUniques(alTail(ps), alCons(nil, uacc), hasu)
		}
	}
}

// Records a function's uniqueness signature in `utbl` (marking `?has_uniq` when used) and its capability
// spec in `fncaps`.
func xaScanRecordFnmeta(fname any, paramu any, runiq any, cspec any, mod any) any {
	haspu := alHead(paramu)
	hasu := alOr(haspu, func() any { return (!(runiq == nil)) })
	uval := func() any { if alTruthy(hasu) { return alCons(alTail(paramu), runiq) }; return nil }()
	ut0 := xaSbPut(fname, uval, xaCmodUtbl(mod))
	low := stringDowncase(fname)
	ut1 := func() any { if alEqual(low, fname) { return ut0 }; return xaSbPut(low, uval, ut0) }()
	ut2 := func() any { if alTruthy(xaSbHasP(" ?saw_fnmeta", ut1)) { return ut1 }; return xaSbPut(" ?saw_fnmeta", true, ut1) }()
	ut3 := func() any { if (alTruthy(hasu) && (xaSbHasP(" ?has_uniq", ut2) == nil)) { return xaSbPut(" ?has_uniq", true, ut2) }; return ut2 }()
	ut4 := func() any { if alTruthy(haspu) { return xaSbPut(" ?uq_pfns", alCons(fname, xaSbGetVal(" ?uq_pfns", ut3)), ut3) }; return ut3 }()
	mod1 := xaCmodSetUtbl(mod, ut4)
	return xaCmodSetFncaps(mod1, xaSbPut(fname, cspec, xaCmodFncaps(mod1)))
}

// The inferred type describes the primary value independently of its arity.
// Returns the declared multi-value return count for a function from `cflags` slot 5, or nil if single/undeclared.
func xaCmodDeclaredRetcnt(fname any, mod any) any {
	return xaSbGetVal(fname, xaNthSafe(5, xaCmodCflags(mod)))
}

// Explicit-stack validator checking that every `(fn (A ...) R eff)` and effect-list type argument inside `stk`
// only references effect variables declared in `effset`.
func xaValidateFnTypeEffs(stk any, effset any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (pairp(x) && alTruthy(xaAsmProperListP(x)) && symbolp(alHead(x))) {
			hs := stringDowncase(alStr(alHead(x)))
			args := alTail(x)
			if (alEqual(hs, "fn") && alEqual(xaListLen(args), 3) && alTruthy(xaAsmProperListP(alHead(args)))) {
				_eok := xaParseFnTypeEff(nth(2, args), effset, true)
				return xaValidateFnTypeEffs(xaRevPrepend(alHead(args), alCons(nth(1, args), rem)), effset)
			} else if (alEqual(hs, "fn") && alEqual(xaListLen(args), 2) && alTruthy(xaAsmProperListP(alHead(args)))) {
				return xaValidateFnTypeEffs(xaRevPrepend(alHead(args), alCons(nth(1, args), rem)), effset)
			} else if alTruthy(xaEffListTargP(x)) {
				_eok := xaParseFnTypeEff(x, effset, true)
				return xaValidateFnTypeEffs(rem, effset)
			} else {
				return xaValidateFnTypeEffs(xaRevPrepend(args, rem), effset)
			}
		} else {
			ev := xaEffTokenName(x)
			if (stringp(ev) && ((effset == nil) || (xaSbHasP(ev, effset) == nil))) {
				panic(alCat("Capability error: undeclared effect variable !", ev))
			} else {
				return xaValidateFnTypeEffs(rem, effset)
			}
		}
	}
}

// Validates that a `struct`/`data`/`type` body only mentions effect variables its header declares,
// rejecting a stray `!e` in a field, variant, or alias type with the same error a `def` signature raises.
func xaValidateTdeclEffs(rawts any, effparams any) any {
	return xaValidateFnTypeEffs(
		rawts,
		func() any { if (effparams == nil) { return nil }; return xaStrListToAvl(effparams, nil) }(),
	)
}

// Records function-level effect parameters (` ?gfneff:`) and declared effect-var caps (` ?fneffdecl:`) in `stypes`.
func xaScanRecordFneff(fname any, fneffparams any, fneffdecl any, mod any) any {
	if ((fneffparams == nil) && (fneffdecl == nil)) {
		return mod
	} else {
		tt := xaCmodTyptbl(mod)
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		st0 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		st1 := func() any { if (fneffparams == nil) { return st0 }; return xaSbPut(" ?has_gen", true, xaSbPut(alCat(" ?gfneff:", fname), fneffparams, st0)) }()
		st2 := func() any { if (fneffdecl == nil) { return st1 }; return xaSbPut(" ?has_fneffdecl", true, xaSbPut(alCat(" ?fneffdecl:", fname), fneffdecl, st1)) }()
		return xaCmodSetTyptbl(mod, []any{ft, st2})
	}
}

// Records raw parameter and return type annotations under `" ?ffi_raw:<name>"` in `stypes` for exact `export-c` checking.
func xaScanRecordFfiRawFntype(fname any, rawptypes any, rawrtype any, hasret any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	__th_1 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	__th_2 := xaSbPut(
		alCat(" ?ffi_raw:", fname),
		alCons(rawptypes, func() any { if alTruthy(hasret) { return rawrtype }; return nil }()),
		__th_1,
	)
	__th_3 := []any{ft, __th_2}
	return xaCmodSetTyptbl(mod, __th_3)
}

// Records a function's declared `values` return arity in `cflags` slot 5 while preserving slots 6..9 (`no-tc`, `pend`, `strict-tc`, `mt-opts`) and slot 11.
func xaScanRecordDeclaredRetcnt(fname any, hasret any, rawret any, mod any) any {
	cf := xaCmodCflags(mod)
	declared := xaNthSafe(5, cf)
	pend := xaNthSafe(7, cf)
	strict := xaNthSafe(8, cf)
	mt := xaNthSafe(9, cf)
	if ((hasret == nil) && (!(alTruthy(xaSbHasP(fname, declared))))) {
		return mod
	} else {
		arity := func() any { if alTruthy(hasret) { return xaAirLRetCountFromType(rawret) }; return nil }()
		updated := xaSbPut(fname, arity, declared)
		ncf := func() any {
			if (!(mt == nil)) {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					nil,
					updated,
					xaNthSafe(6, cf),
					pend,
					strict,
					mt,
				}
			} else if (!(strict == nil)) {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					nil,
					updated,
					xaNthSafe(6, cf),
					pend,
					strict,
				}
			} else if (!(pend == nil)) {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					nil,
					updated,
					xaNthSafe(6, cf),
					pend,
				}
			} else {
				return []any{
					xaNthSafe(0, cf),
					xaNthSafe(1, cf),
					xaNthSafe(2, cf),
					xaNthSafe(3, cf),
					nil,
					updated,
					xaNthSafe(6, cf),
				}
			}
		}()
		return xaCmodSetCflags(mod, xaCflagsKeep11(ncf, cf))
	}
}

// Records or clears a deferred multi-value `ensures` contract spec in `cflags` slot 7 while preserving slots 8..9 (`strict-tc`, `mt-opts`) and slot 11.
func xaScanRecordPendingContract(fname any, spec any, mod any) any {
	cf := xaCmodCflags(mod)
	pend := xaNthSafe(7, cf)
	strict := xaNthSafe(8, cf)
	mt := xaNthSafe(9, cf)
	if ((spec == nil) && ((pend == nil) || (!(alTruthy(xaSbHasP(fname, pend)))))) {
		return mod
	} else {
		updated := xaSbPut(fname, spec, pend)
		return xaCmodSetCflags(
			mod,
			xaCflagsKeep11(
				func() any {
					if (!(mt == nil)) {
						return []any{
							xaNthSafe(0, cf),
							xaNthSafe(1, cf),
							xaNthSafe(2, cf),
							xaNthSafe(3, cf),
							xaNthSafe(4, cf),
							xaNthSafe(5, cf),
							xaNthSafe(6, cf),
							updated,
							strict,
							mt,
						}
					} else if (!(strict == nil)) {
						return []any{
							xaNthSafe(0, cf),
							xaNthSafe(1, cf),
							xaNthSafe(2, cf),
							xaNthSafe(3, cf),
							xaNthSafe(4, cf),
							xaNthSafe(5, cf),
							xaNthSafe(6, cf),
							updated,
							strict,
						}
					} else {
						return []any{
							xaNthSafe(0, cf),
							xaNthSafe(1, cf),
							xaNthSafe(2, cf),
							xaNthSafe(3, cf),
							xaNthSafe(4, cf),
							xaNthSafe(5, cf),
							xaNthSafe(6, cf),
							updated,
						}
					}
				}(),
				cf,
			),
		)
	}
}

// Builds AIR return-arity definition records from scanned module functions for deferred multi-value contract wrapping.
func xaContractRetcntDefs(names any, funs any, declarations any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		fn := xaSbGetVal(name, funs)
		body := nth(3, fn)
		externP := (body == nil)
		params := xaBeLeafSpTyList(nth(2, fn), nil)
		scalarP := alEqual(xaSbGetVal(name, declarations), 1)
		arity := func() any { if (alTruthy(externP) && (!alTruthy(scalarP))) { return -1 }; return 1 }()
		item := []any{
			name,
			nil,
			arity,
			0,
			body,
			nil,
			nil,
			nil,
			alOr(externP, func() any { return scalarP }),
			params,
		}
		return xaContractRetcntDefs(alTail(names), funs, declarations, alCons(item, acc))
	}
}

// Wrap deferred `ensures` after all ownership signatures and return counts are known.
func xaWrapPendingContractsLoop(names any, pend any, counts any, declarations any, state any, funs any) any {
	if (names == nil) {
		return funs
	} else {
		fname := alHead(names)
		spec := xaSbGetVal(fname, pend)
		if (spec == nil) {
			return xaWrapPendingContractsLoop(alTail(names), pend, counts, declarations, state, funs)
		} else {
			frec := xaSbGetVal(fname, funs)
			params := nth(2, frec)
			realBody := nth(3, frec)
			decl := xaSbGetVal(fname, declarations)
			infRc := xaAirLRetcntCapacity(xaAirLInferFnRetcnt(realBody, xaBeLeafSpTyList(params, nil), counts))
			retcnt := func() any {
				if alEqual(decl, 1) {
					return 1
				} else if ((!(decl == nil)) && (decl > infRc)) {
					return decl
				} else {
					return infRc
				}
			}()
			enss := nth(1, spec)
			results := xaContractResultNames(func() any { if (retcnt > 8) { return 8 }; return retcnt }(), 0, nil)
			copies := xaCcCopyBinds(fname, params, nth(3, spec), enss, realBody, results, state)
			wbody := xaWrapContractsMvUq(
				fname,
				nth(0, spec),
				enss,
				nth(2, spec),
				realBody,
				retcnt,
				copies,
				nth(4, spec),
			)
			nfrec := []any{nth(0, frec), nth(1, frec), params, wbody}
			return xaWrapPendingContractsLoop(
				alTail(names),
				pend,
				counts,
				declarations,
				state,
				xaSbPut(fname, nfrec, funs),
			)
		}
	}
}

// Wraps deferred `ensures` contracts once all module functions and return declarations are scanned, clearing slot 7 and preserving slot 8 (`strict-tc`) and slot 11.
func xaScanFinishPendingContracts(mod any) any {
	cf := xaCmodCflags(mod)
	pend := xaNthSafe(7, cf)
	strict := xaNthSafe(8, cf)
	if (pend == nil) {
		return mod
	} else {
		funs := xaCmodXcmfuns(mod)
		names := xaCmodXcmfunord(mod)
		declarations := xaNthSafe(5, cf)
		defs := xaContractRetcntDefs(names, funs, declarations, nil)
		seed := xaAirLFnsigsToRetmapDefs(defs, map[any]any{})
		counts := xaAirLRetcntFpLoop(defs, seed, alWrap((xaListLen(defs) + 2)))
		globs := xaCmodXcmglobs(mod)
		utbl := xaUqBuildTbl(funs, xaCmodUtbl(mod), globs)
		stypes := nth(1, xaCmodTyptbl(mod))
		nfuns := xaWrapPendingContractsLoop(
			names,
			pend,
			counts,
			declarations,
			[]any{funs, utbl, globs, stypes},
			funs,
		)
		v := alTail(alTail(alTail(mod)))
		mod1 := xaCmodWithV(mod, alPut(v, 0, nfuns))
		return xaCmodSetCflags(
			mod1,
			xaCflagsKeep11(
				func() any {
					if (!(strict == nil)) {
						return []any{
							xaNthSafe(0, cf),
							xaNthSafe(1, cf),
							xaNthSafe(2, cf),
							xaNthSafe(3, cf),
							xaNthSafe(4, cf),
							declarations,
							xaNthSafe(6, cf),
							nil,
							strict,
						}
					} else {
						return []any{
							xaNthSafe(0, cf),
							xaNthSafe(1, cf),
							xaNthSafe(2, cf),
							xaNthSafe(3, cf),
							xaNthSafe(4, cf),
							declarations,
							xaNthSafe(6, cf),
						}
					}
				}(),
				cf,
			),
		)
	}
}

// Records pre-`-O2` compiler-generated raw-i64 struct accessors and constructors/updaters in `stypes` so
// downstream `-O2` body rewrites on user wrapper functions never drop 61-bit `i64` runtime guards.
func xaScanRecordRawI64Fn(fname any, body any, rtype any, mod any) any {
	isref := xaTypBodyIsRawI64RefP(body)
	isctor := alAnd(
		(!alTruthy(isref)),
		func() any {
			return alAnd(xaTypStructAllI64P(rtype, mod), func() any { return xaTypBodyIsRawI64CtorP(body) })
		},
	)
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st0 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	rk := alCat(" ?ri64ref:", fname)
	ck := alCat(" ?ri64ctor:", fname)
	if (alTruthy(isref) || alTruthy(isctor)) {
		__th_1 := st0
		__th_2 := xaSbPut(" ?ri64_tracked", true, __th_1)
		__th_3 := xaSbPut(rk, func() any { if alTruthy(isref) { return true }; return nil }(), __th_2)
		__th_4 := xaSbPut(ck, func() any { if alTruthy(isctor) { return true }; return nil }(), __th_3)
		__th_5 := []any{ft, __th_4}
		return xaCmodSetTyptbl(mod, __th_5)
	} else if ((!(st0 == nil)) && (alTruthy(xaSbHasP(rk, st0)) || alTruthy(xaSbHasP(ck, st0)))) {
		st1 := func() any { if alTruthy(xaSbHasP(rk, st0)) { return xaSbPut(rk, nil, st0) }; return st0 }()
		st2 := func() any { if alTruthy(xaSbHasP(ck, st1)) { return xaSbPut(ck, nil, st1) }; return st1 }()
		return xaCmodSetTyptbl(mod, []any{ft, st2})
	} else {
		return mod
	}
}

// Register a function after validating its name, parameters, contracts, and capabilities.
func xaScanDefun(f any, isloc any, rem any, mod any) any {
	hdr := nth(1, f)
	isgenfn := pairp(hdr)
	hinfo := func() any { if alTruthy(isgenfn) { return xaParseFnHdr(hdr, "Function error") }; return nil }()
	fname := func() any { if alTruthy(isgenfn) { return alStr(alHead(hdr)) }; return alStr(hdr) }()
	_fok := func() any { if ((alLen(fname) == 12) && alEqual(stringDowncase(fname), "ffi-callback")) { return func() any { panic("Cannot define ffi-callback: it is a reserved form") }() }; return true }()
	fntparams := func() any { if alTruthy(isgenfn) { return nth(2, hinfo) }; return nil }()
	fneffparams := func() any { if alTruthy(isgenfn) { return nth(3, hinfo) }; return nil }()
	fntpset := func() any { if (fntparams == nil) { return nil }; return xaStrListToAvl(fntparams, nil) }()
	fneffset := func() any { if (fneffparams == nil) { return nil }; return xaStrListToAvl(fneffparams, nil) }()
	_sbok := func() any {
		if alTruthy(xaCmodSandboxP(mod)) {
			low := stringDowncase(fname)
			if ((alLen(low) >= 5) && alEqual(alSub(low, 0, 5), "__xa_")) {
				panic("Sandbox forbids redefining stdlib/internal functions")
			} else if ((alLen(low) >= 7) &&
				(alEqual(alSub(low, 0, 7), "xa-std-") ||
					((alLen(low) >= 8) && alEqual(alSub(low, 0, 8), "xa-pvec-"))) &&
				(!(xaSbGet(fname, xaCmodXcmfuns(mod)) == nil))) {
				panic("Sandbox forbids redefining stdlib/internal functions")
			} else {
				return true
			}
		} else {
			return true
		}
	}()
	tt0 := xaCmodTyptbl(mod)
	stypes := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	pr := xaParseTypedParamsTp(nth(2, f), stypes, fntpset, nil, nil, nil, nil, nil)
	pu := xaParseParamUniques(nth(2, f), nil, nil)
	params := alHead(pr)
	ptypes := nth(1, pr)
	hastyp := nth(2, pr)
	preqs := nth(3, pr)
	rawptypes := nth(4, pr)
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	retsp := func() any { if alTruthy(alHead(sig)) { return xaSplitRetRefinementTp(nth(1, sig), stypes, true, fntpset) }; return alCons(nil, nil) }()
	rawret := alHead(retsp)
	retpred := alTail(retsp)
	rtype := func() any { if alTruthy(alHead(sig)) { return xaNormTypeValIn(rawret, stypes, true, fntpset, true) }; return 0 }()
	_lin := xaVlinCheckSignature(params, ptypes, rtype, rawptypes, rawret)
	_effok := func() any {
		if (alTruthy(hastyp) || alTruthy(alHead(sig)) || alTruthy(xaAirLHasNonnilP(rawptypes))) {
			return xaValidateFnTypeEffs(
				func() any { if alTruthy(alHead(sig)) { return alCons(rawret, rawptypes) }; return rawptypes }(),
				fneffset,
			)
		} else {
			return true
		}
	}()
	runiq := func() any { if (alTruthy(alHead(sig)) && alTruthy(xaTypeIsUniqueP(rawret))) { return xaTypeUniqueBase(rawret) }; return nil }()
	_bret := func() any { if alTruthy(alHead(sig)) { return xaBorChkNotHere(rawret) }; return true }()
	cres := func() any { if alTruthy(nth(2, sig)) { return xaParseFnCapSpecIn(nth(3, sig), fneffset) }; return nil }()
	cspec := func() any { if (cres == nil) { return nil }; return nth(0, cres) }()
	fneffdecl := func() any { if (cres == nil) { return nil }; return nth(1, cres) }()
	cr := xaSplitDefunContracts(nth(4, sig), nil, nil, nil)
	ccp := xaCmodContractsP(mod)
	reqs := xaRefLowerAssertList(xaAppendFast(preqs, alHead(cr)), ccp, nil)
	enss := xaRefLowerAssertList(
		func() any { if (retpred == nil) { return nth(1, cr) }; return alCons(retpred, nth(1, cr)) }(),
		ccp,
		nil,
	)
	decs := xaRefLowerAssertList(nth(2, cr), ccp, nil)
	realBody := xaRefLowerAsserts(nth(3, cr), ccp)
	hascon := ((!(reqs == nil)) || (!(enss == nil)) || (!(decs == nil)))
	declRc := func() any { if alTruthy(alHead(sig)) { return xaAirLRetCountFromType(rawret) }; return nil }()
	puniq := func() any { if alTruthy(alTail(pu)) { return alHead(pu) }; return nil }()
	deferEns := alAnd(
		xaCmodContractsP(mod),
		func() any {
			return alAnd(
				(!(enss == nil)),
				func() any {
					return alOr(puniq, func() any { return (!(alEqual(declRc, 1))) })
				},
			)
		},
	)
	body := func() any { if (alTruthy(xaCmodContractsP(mod)) && alTruthy(hascon) && (deferEns == nil)) { return xaWrapContractsMvUq(fname, reqs, enss, decs, realBody, 1, nil, runiq) }; return realBody }()
	arity := func() any { if (xaRestMarkerIdx(params, 0) < 0) { return xaListLen(params) }; return -1 }()
	v0 := alTail(alTail(alTail(mod)))
	isnew := (xaSbGet(fname, alAt(v0, 0)) == nil)
	nlocs := xaScanDefunLocflag(fname, isloc, alAt(v0, 15))
	mod0a0 := xaCmodWithV(mod, alPut(v0, 15, nlocs))
	mod0a := func() any { if ((isnew == nil) || alTruthy(hastyp) || (!(alEqual(rtype, 0)))) { return xaScanRecordFntype(fname, ptypes, rtype, hastyp, mod0a0) }; return mod0a0 }()
	mod0r := func() any { if (alTruthy(isnew) && alEqual(rtype, 0)) { return mod0a }; return xaScanRecordRawI64Fn(fname, realBody, rtype, mod0a) }()
	mod0gt := func() any { if (alTruthy(isnew) && (fntparams == nil)) { return mod0r }; return xaScanRecordFntparams(fname, fntparams, mod0r) }()
	mod0g := func() any { if (alTruthy(isnew) && (fneffparams == nil) && (fneffdecl == nil)) { return mod0gt }; return xaScanRecordFneff(fname, fneffparams, fneffdecl, mod0gt) }()
	mod0gr := xaScanRecordRest(fname, nth(2, f), mod0g)
	mod0b := xaScanRecordRawFntype(fname, rawptypes, rawret, alHead(sig), mod0gr)
	mod0f := func() any { if (alTruthy(hastyp) || alTruthy(alHead(sig))) { return xaScanRecordFfiRawFntype(fname, rawptypes, rawret, alHead(sig), mod0b) }; return mod0b }()
	mod0t := func() any { if (alTruthy(isnew) && (alHead(sig) == nil)) { return mod0f }; return xaScanRecordDeclaredRetcnt(fname, alHead(sig), rawret, mod0f) }()
	mod0p := func() any {
		if (alTruthy(isnew) && (deferEns == nil)) {
			return mod0t
		} else {
			return xaScanRecordPendingContract(
				fname,
				func() any { if alTruthy(deferEns) { return []any{reqs, enss, decs, puniq, runiq} }; return nil }(),
				mod0t,
			)
		}
	}()
	mod0 := xaScanRecordFnmeta(fname, alCons(alTail(pu), alHead(pu)), runiq, cspec, mod0p)
	hit := xaSbGet(fname, xaCmodXcmfuns(mod0))
	if ((hit == nil) == nil) {
		return xaScanDefunUpdate(fname, alTail(hit), arity, params, body, rem, mod0)
	} else {
		pair := xaCmodNextId(mod0)
		fid := alHead(pair)
		mod2 := alTail(pair)
		rec := []any{fid, arity, params, body}
		v2 := alTail(alTail(alTail(mod2)))
		nfuns := xaSbPut(fname, rec, alAt(v2, 0))
		__th_1 := 1
		__th_2 := alAt(v2, __th_1)
		__th_3 := alCons(fname, __th_2)
		__th_4 := alPut(alPut(v2, 0, nfuns), 1, __th_3)
		__th_5 := xaCmodWithV(mod2, __th_4)
		return xaScanTopRaw(rem, __th_5)
	}
}

// Updates the module's local-function visibility table (`xcmlocals`) for `defun` vs `defun-local`.
func xaScanDefunLocflag(fname any, isloc any, locs any) any {
	if alTruthy(isloc) {
		return xaSbPut(fname, true, locs)
	} else {
		return xaSbPut(fname, nil, locs)
	}
}

// Updates an already-registered function's arity, params, and body in place while preserving its assigned function id.
func xaScanDefunUpdate(fname any, oldrec any, arity any, params any, body any, rem any, mod any) any {
	fid := alHead(oldrec)
	rec := []any{fid, arity, params, body}
	v := alTail(alTail(alTail(mod)))
	__th_1 := 0
	__th_2 := alAt(v, __th_1)
	__th_3 := xaSbPut(fname, rec, __th_2)
	__th_4 := alPut(v, 0, __th_3)
	__th_5 := xaCmodWithV(mod, __th_4)
	return xaScanTopRaw(rem, __th_5)
}

// Rejects `defvar` during top-level scanning because Alien enforces strict purity.
func xaScanDefvar(f any, rem any, mod any) any {
	panic("Pure error: Alien is strictly pure; defvar is not supported")
}

// Inserts a list of symbols (by string name) into a lexical-binding AVL set.
func xaSymSetAddList(syms any, set any) any {
	if (syms == nil) {
		return set
	} else {
		nm := alStr(alHead(syms))
		return xaSymSetAddList(alTail(syms), xaAvlPut(nm, true, set))
	}
}

// Extracts the ordered list of variable symbols from a `let`/`let*` binding list.
func xaLetBindNames(bnds any, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else {
		b := alHead(bnds)
		return xaLetBindNames(alTail(bnds), alCons(alHead(b), acc))
	}
}

// Pushes expressions paired with their active lexical bound-var set onto an explicit analysis stack.
func xaPushExprsWith(bnd any, stk any, xs any) any {
	if (xs == nil) {
		return stk
	} else {
		item := alCons(alHead(xs), bnd)
		return xaPushExprsWith(bnd, alCons(item, stk), alTail(xs))
	}
}

// Pushes `let` initializer RHS expressions paired with the outer lexical scope onto an analysis stack.
func xaPushLetRhss(bnds any, bnd any, stk any) any {
	if (bnds == nil) {
		return stk
	} else {
		b := alHead(bnds)
		item := alCons(nth(1, b), bnd)
		return xaPushLetRhss(alTail(bnds), bnd, alCons(item, stk))
	}
}

// Pushes `let*` initializer RHSs with incrementally extended lexical scope and returns `(final-bnd . stack)`.
func xaPushLetstar(bnds any, bnd any, stk any) any {
	if (bnds == nil) {
		return alCons(bnd, stk)
	} else {
		b := alHead(bnds)
		item := alCons(nth(1, b), bnd)
		nbnd := xaAvlPut(alStr(alHead(b)), true, bnd)
		return xaPushLetstar(alTail(bnds), nbnd, alCons(item, stk))
	}
}

// Pushes all test and body expressions of `cond` clauses onto an analysis stack under `bnd`.
func xaPushCondClauses(cls any, bnd any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		__th_1 := cls
		__th_2 := alHead(__th_1)
		__th_3 := xaPushExprsWith(bnd, stk, __th_2)
		return xaPushCondClauses(alTail(cls), bnd, __th_3)
	}
}

// Explicit-stack free-variable collector returning `(free-set . ordered-free-names)` for closure capture analysis.
func xaFreeVarsLoop(stk any, outer any, fset any, forder any) any {
	if (stk == nil) {
		return alCons(fset, reverse(forder))
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		bnd := alTail(top)
		if symbolp(expr) {
			return xaFreeVarSym(alStr(expr), bnd, rem, outer, fset, forder)
		} else if (pairp(expr) == nil) {
			return xaFreeVarsLoop(rem, outer, fset, forder)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if symbolp(hd) {
				return xaFreeVarForm(alStr(hd), args, bnd, rem, outer, fset, forder)
			} else {
				s1 := xaPushExprsWith(bnd, rem, expr)
				return xaFreeVarsLoop(s1, outer, fset, forder)
			}
		}
	}
}

// Records a symbol as free if unbound locally (ignoring unshadowed `t`/`nil` constants) and not yet collected.
func xaFreeVarSym(nm any, bnd any, rem any, outer any, fset any, forder any) any {
	if ((xaSbHasP(nm, bnd) == nil) == nil) {
		return xaFreeVarsLoop(rem, outer, fset, forder)
	} else if ((alEqual(nm, "t") || alEqual(nm, "nil")) && (xaSbHasP(nm, outer) == nil)) {
		return xaFreeVarsLoop(rem, outer, fset, forder)
	} else if ((xaSbHasP(nm, fset) == nil) == nil) {
		return xaFreeVarsLoop(rem, outer, fset, forder)
	} else {
		nfset := xaAvlPut(nm, true, fset)
		return xaFreeVarsLoop(rem, outer, nfset, alCons(nm, forder))
	}
}

// Pushes `case` clause bodies onto the free-variable analysis stack while skipping literal keys.
func xaPushCaseClauses(cls any, bnd any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		__th_1 := cls
		__th_2 := alHead(__th_1)
		__th_3 := alTail(__th_2)
		__th_4 := xaPushExprsWith(bnd, stk, __th_3)
		return xaPushCaseClauses(alTail(cls), bnd, __th_4)
	}
}

// Special-form dispatcher for explicit-stack free-variable analysis across `let*`, `mv-let`, `lambda`,
// `case`, and calls.
func xaFreeVarForm(hname any, args any, bnd any, rem any, outer any, fset any, forder any) any {
	if (alEqual(hname, "quote") || alEqual(hname, "__xa_vec_lit")) {
		return xaFreeVarsLoop(rem, outer, fset, forder)
	} else if alEqual(hname, "let") {
		return xaFreeVarLet(args, bnd, rem, outer, fset, forder)
	} else if alEqual(hname, "let*") {
		return xaFreeVarLetstar(args, bnd, rem, outer, fset, forder)
	} else if alEqual(hname, "mv-let") {
		return xaFreeVarMvlet(args, bnd, rem, outer, fset, forder)
	} else if alEqual(hname, "lambda") {
		return xaFreeVarLambda(args, bnd, rem, outer, fset, forder)
	} else if alEqual(hname, "cond") {
		return xaFreeVarsLoop(xaPushCondClauses(args, bnd, rem), outer, fset, forder)
	} else if alEqual(hname, "case") {
		return xaFreeVarCase(args, bnd, rem, outer, fset, forder)
	} else if alEqual(hname, "__xa_setq") {
		return xaFreeVarSetq(args, bnd, rem, outer, fset, forder)
	} else if alEqual(hname, "__xa_uniq") {
		return xaFreeVarsLoop(
			xaPushExprsWith(
				bnd,
				rem,
				func() any { if pairp(alTail(args)) { return []any{nth(1, args)} }; return nil }(),
			),
			outer,
			fset,
			forder,
		)
	} else if (alEqual(hname, "if") ||
		alEqual(hname, "and") ||
		alEqual(hname, "or") ||
		alEqual(hname, "progn") ||
		alEqual(hname, "__xa_while") ||
		alEqual(hname, "catch-return") ||
		alEqual(hname, "return-val") ||
		alEqual(hname, "values") ||
		alEqual(hname, "with-arena")) {
		return xaFreeVarsLoop(xaPushExprsWith(bnd, rem, args), outer, fset, forder)
	} else {
		s1 := xaPushExprsWith(bnd, rem, args)
		hsym := alSym(hname)
		hpair := alCons(hsym, bnd)
		s2 := alCons(hpair, s1)
		return xaFreeVarsLoop(s2, outer, fset, forder)
	}
}

// Free-variable step for `mv-let`: analyzes producer in outer scope and body with bound multi-value vars added.
func xaFreeVarMvlet(args any, bnd any, rem any, outer any, fset any, forder any) any {
	vars := xaPureParamNames(alHead(args), nil)
	prod := nth(1, args)
	body := alTail(alTail(args))
	s1 := alCons(alCons(prod, bnd), rem)
	nbnd := xaSymSetAddList(vars, bnd)
	s2 := xaPushExprsWith(nbnd, s1, body)
	return xaFreeVarsLoop(s2, outer, fset, forder)
}

// Free-variable step for `case`: queues scrutinee and all clause bodies under `bnd`.
func xaFreeVarCase(args any, bnd any, rem any, outer any, fset any, forder any) any {
	keye := alHead(args)
	cls := alTail(args)
	s1 := alCons(alCons(keye, bnd), rem)
	s2 := xaPushCaseClauses(cls, bnd, s1)
	return xaFreeVarsLoop(s2, outer, fset, forder)
}

// Free-variable step for `let`: analyzes initializers in outer scope and body with all bound names added.
func xaFreeVarLet(args any, bnd any, rem any, outer any, fset any, forder any) any {
	bnds := alHead(args)
	body := alTail(args)
	s1 := xaPushLetRhss(bnds, bnd, rem)
	bnames := xaLetBindNames(bnds, nil)
	nbnd := xaSymSetAddList(bnames, bnd)
	s2 := xaPushExprsWith(nbnd, s1, body)
	return xaFreeVarsLoop(s2, outer, fset, forder)
}

// Free-variable step for `let*`: analyzes initializers sequentially and body in the final extended scope.
func xaFreeVarLetstar(args any, bnd any, rem any, outer any, fset any, forder any) any {
	bnds := alHead(args)
	body := alTail(args)
	res := xaPushLetstar(bnds, bnd, rem)
	nbnd := alHead(res)
	s1 := alTail(res)
	s2 := xaPushExprsWith(nbnd, s1, body)
	return xaFreeVarsLoop(s2, outer, fset, forder)
}

// Free-variable step for nested `lambda`: extends `bnd` with its parameters before queueing its body.
func xaFreeVarLambda(args any, bnd any, rem any, outer any, fset any, forder any) any {
	lh := xaParseLambdaHdr(args)
	ps := nth(1, lh)
	body := nth(4, lh)
	nbnd := xaSymSetAddList(ps, bnd)
	s1 := xaPushExprsWith(nbnd, rem, body)
	return xaFreeVarsLoop(s1, outer, fset, forder)
}

// Free-variable step for `__xa_setq`: treats both target variable and RHS expression as variable references.
func xaFreeVarSetq(args any, bnd any, rem any, outer any, fset any, forder any) any {
	v := alHead(args)
	rhs := nth(1, args)
	s1 := alCons(alCons(rhs, bnd), rem)
	s2 := alCons(alCons(v, bnd), s1)
	return xaFreeVarsLoop(s2, outer, fset, forder)
}

// Explicit-stack scan collecting mutated (`__xa_setq`) and closure-captured variable sets within a function body.
func xaScanMutcapLoop(stk any, mset any, cset any) any {
	if (stk == nil) {
		return alCons(mset, cset)
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		outer := alTail(top)
		if (pairp(expr) == nil) {
			return xaScanMutcapLoop(rem, mset, cset)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaScanMutcapLoop(xaPushExprsWith(outer, rem, expr), mset, cset)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaScanMutcapLoop(rem, mset, cset)
				case alSym("lambda"):
					return xaScanMcLam(args, outer, rem, mset, cset)
				case alSym("let"):
					return xaScanMcLet(args, outer, rem, mset, cset)
				case alSym("let*"):
					return xaScanMcLetstar(args, outer, rem, mset, cset)
				case alSym("mv-let"):
					nouter := xaSymSetAddList(xaPureParamNames(alHead(args), nil), outer)
					s1 := xaPushExprsWith(nouter, rem, alTail(alTail(args)))
					return xaScanMutcapLoop(alCons(alCons(nth(1, args), outer), s1), mset, cset)
				case alSym("cond"):
					return xaScanMcCond(args, outer, rem, mset, cset)
				case alSym("case"):
					return xaScanMcCase(args, outer, rem, mset, cset)
				default:
					hname := alStr(hd)
					if ((alLen(hname) > 0) && (alAt(hname, 0) == 95)) {
						if alEqual(hname, "__xa_vec_lit") {
							return xaScanMutcapLoop(rem, mset, cset)
						} else if alEqual(hname, "__xa_setq") {
							return xaScanMcSetq(args, outer, rem, mset, cset)
						} else {
							return xaScanMutcapLoop(xaPushExprsWith(outer, rem, args), mset, cset)
						}
					} else {
						return xaScanMutcapLoop(xaPushExprsWith(outer, rem, args), mset, cset)
					}
				}
			}
		}
	}
}

// Mutated/captured scan step for `case`, queueing scrutinee and clause bodies.
func xaScanMcCase(args any, outer any, rem any, mset any, cset any) any {
	s1 := alCons(alCons(alHead(args), outer), rem)
	return xaScanMcCaseCls(alTail(args), outer, s1, mset, cset)
}

// Queues every `case` clause body onto the mutated/captured scan worklist.
func xaScanMcCaseCls(cls any, outer any, rem any, mset any, cset any) any {
	if (cls == nil) {
		return xaScanMutcapLoop(rem, mset, cset)
	} else {
		cl := alHead(cls)
		s1 := xaPushExprsWith(outer, rem, alTail(cl))
		return xaScanMcCaseCls(alTail(cls), outer, s1, mset, cset)
	}
}

// Records an `__xa_setq` target variable in the mutated-variables set and queues its RHS.
func xaScanMcSetq(args any, outer any, rem any, mset any, cset any) any {
	vname := alStr(alHead(args))
	nmset := xaAvlPut(vname, true, mset)
	return xaScanMutcapLoop(alCons(alCons(nth(1, args), outer), rem), nmset, cset)
}

// Records a nested `lambda`'s outer free variables in the captured set and continues scanning its body.
func xaScanMcLam(args any, outer any, rem any, mset any, cset any) any {
	lh := xaParseLambdaHdr(args)
	ps := nth(1, lh)
	body := nth(4, lh)
	bnd := xaSymSetAddList(ps, nil)
	fstk := xaPushExprsWith(bnd, nil, body)
	fres := xaFreeVarsLoop(fstk, outer, nil, nil)
	ncset := xaStrListToAvl(alTail(fres), cset)
	nouter := xaSymSetAddList(ps, outer)
	return xaScanMutcapLoop(xaPushExprsWith(nouter, rem, body), mset, ncset)
}

// Mutated/captured scan step for `let` tracking outer lexical scope across RHSs and body.
func xaScanMcLet(args any, outer any, rem any, mset any, cset any) any {
	bnds := alHead(args)
	body := alTail(args)
	s1 := xaPushLetRhss(bnds, outer, rem)
	nouter := xaSymSetAddList(xaLetBindNames(bnds, nil), outer)
	return xaScanMutcapLoop(xaPushExprsWith(nouter, s1, body), mset, cset)
}

// Mutated/captured scan step for `let*` extending outer scope sequentially across bindings.
func xaScanMcLetstar(args any, outer any, rem any, mset any, cset any) any {
	bnds := alHead(args)
	body := alTail(args)
	res := xaPushLetstar(bnds, outer, rem)
	return xaScanMutcapLoop(xaPushExprsWith(alHead(res), alTail(res), body), mset, cset)
}

// Pushes all binding RHS expressions of a well-formed `let` onto a flat analysis stack.
func xaPushMcRhss(bnds any, stk any) any {
	if (bnds == nil) {
		return stk
	} else {
		b := alHead(bnds)
		return xaPushMcRhss(alTail(bnds), alCons(nth(1, b), stk))
	}
}

// Malformed-tolerant helper pushing binding RHSs of `(var init)` pairs onto a flat analysis stack.
func xaPushMcRhssSafe(bnds any, stk any) any {
	if (pairp(bnds) == nil) {
		return stk
	} else {
		b := alHead(bnds)
		ns := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(nth(1, b), stk) }; return stk }()
		return xaPushMcRhssSafe(alTail(bnds), ns)
	}
}

// Queues all expressions in `cond` clauses onto the mutated/captured scan stack.
func xaScanMcCond(cls any, outer any, rem any, mset any, cset any) any {
	if (cls == nil) {
		return xaScanMutcapLoop(rem, mset, cset)
	} else {
		cl := alHead(cls)
		s1 := xaPushExprsWith(outer, rem, cl)
		return xaScanMcCond(alTail(cls), outer, s1, mset, cset)
	}
}

// Computes the AVL intersection of a key list against a second AVL set (used to detect mutated captures).
func xaIntersectSets(names any, s2 any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		if ((xaSbHasP(nm, s2) == nil) == nil) {
			return xaIntersectSets(alTail(names), s2, xaAvlPut(nm, true, acc))
		} else {
			return xaIntersectSets(alTail(names), s2, acc)
		}
	}
}

// Explicit-stack traversal collecting all keys from an AVL tree without recursion depth risk.
func xaAvlKeysStk(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		tr := alHead(stk)
		rem := alTail(stk)
		if (tr == nil) {
			return xaAvlKeysStk(rem, acc)
		} else {
			return xaAvlKeysStk(rem, xaRevPrepend(mapKeys(tr), acc))
		}
	}
}

// Analyzes a function body for mutations and captures, rejecting any mutated-and-captured variable
// (`TAG_CELL` forbidden).
func xaAnalyzeFnBodyWith(params any, body any) any {
	outer0 := xaSymSetAddList(params, nil)
	res := xaScanMutcapLoop(xaPushExprsWith(outer0, nil, body), nil, nil)
	mset := alHead(res)
	cset := alTail(res)
	if ((mset == nil) || (cset == nil)) {
		return []any{nil, cset, mset}
	} else {
		ckeys := mapKeys(cset)
		boxed := xaIntersectSets(ckeys, mset, nil)
		if (boxed == nil) {
			return []any{nil, cset, mset}
		} else {
			panic("Pure error: TAG_CELL mutable closure box is not supported")
		}
	}
}

// Linear string membership test used by capability allowlists and stdlib shadow detection.
func xaStrInListP(s string, xs XaCompAnaStrList) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xaStrInListP(s, alTail(xs))
	}
}

// Maps a builtin (or `__xa_b_` alias) to its required static capability (`io`, `fs-ro`, `fs-rw`, `net`,
// `exec`, `actors`, `jit`, `try`).
func xaOpRequiredCap(hname0 any) any {
	nm := xaBiName(hname0)
	n := alLen(nm)
	if (n < 4) {
		return nil
	} else {
		__xar_case_k := alAt(nm, 0)
		switch __xar_case_k {
		case 95:
			if (alEqual(nm, "__xa_recv_stash_take") ||
				alEqual(nm, "__xa_recv_stash_put") ||
				alEqual(nm, "__xa_recv_deadline") ||
				alEqual(nm, "__xa_recv_mbox_raw")) {
				return "actors"
			} else if alEqual(nm, "__xa_ffi_cb") {
				return "ffi"
			} else {
				return nil
			}
		case 97:
			if alEqual(nm, "append-file") {
				return "fs-rw"
			} else {
				return nil
			}
		case 98:
			if alEqual(nm, "bytes-write-file") {
				return "fs-rw"
			} else {
				return nil
			}
		case 99:
			if alEqual(nm, "cli-args") {
				return "io"
			} else {
				return nil
			}
		case 102:
			if (alEqual(nm, "ffi-ptr-add") ||
				alEqual(nm, "ffi-read-bytes") ||
				alEqual(nm, "ffi-write-bytes") ||
				alEqual(nm, "ffi-read-str") ||
				alEqual(nm, "ffi-read-cstr") ||
				alEqual(nm, "ffi-read-i64") ||
				alEqual(nm, "ffi-read-i64-fx") ||
				alEqual(nm, "ffi-write-i64") ||
				alEqual(nm, "ffi-read-i32") ||
				alEqual(nm, "ffi-read-u32") ||
				alEqual(nm, "ffi-write-i32") ||
				alEqual(nm, "ffi-read-f64") ||
				alEqual(nm, "ffi-write-f64") ||
				alEqual(nm, "ffi-read-f32") ||
				alEqual(nm, "ffi-write-f32") ||
				alEqual(nm, "ffi-read-u32-be") ||
				alEqual(nm, "ffi-write-u32-be") ||
				alEqual(nm, "ffi-read-u64-be") ||
				alEqual(nm, "ffi-write-u64-be") ||
				alEqual(nm, "ffi-alloc-buf") ||
				alEqual(nm, "ffi-free-buf") ||
				alEqual(nm, "ffi-read-u8") ||
				alEqual(nm, "ffi-state-get") ||
				alEqual(nm, "ffi-state-set") ||
				alEqual(nm, "ffi-handle-new") ||
				alEqual(nm, "ffi-handle-get") ||
				alEqual(nm, "ffi-handle-set") ||
				alEqual(nm, "ffi-handle-take") ||
				alEqual(nm, "ffi-handle-put") ||
				alEqual(nm, "ffi-handle-poison") ||
				alEqual(nm, "ffi-handle-free") ||
				alEqual(nm, "ffi-handle-valid-p") ||
				alEqual(nm, "ffi-ext-bytes-wrap") ||
				alEqual(nm, "ffi-secret-alloc") ||
				alEqual(nm, "ffi-zeroize!") ||
				alEqual(nm, "ffi-write-u8") ||
				alEqual(nm, "ffi-memcpy") ||
				alEqual(nm, "ffi-copy-at") ||
				alEqual(nm, "ffi-memset") ||
				alEqual(nm, "ffi-find-json-special") ||
				alEqual(nm, "ffi-skip-json-ws") ||
				alEqual(nm, "ffi-span-eq") ||
				alEqual(nm, "ffi-memeq") ||
				alEqual(nm, "ffi-scan-copy-json-str") ||
				alEqual(nm, "ffi-parse-i64-to") ||
				alEqual(nm, "ffi-parse-f64-to") ||
				alEqual(nm, "ffi-read-leb128-to") ||
				alEqual(nm, "ffi-read-zigzag-to") ||
				alEqual(nm, "ffi-read-zigzag-array") ||
				alEqual(nm, "ffi-write-leb128") ||
				alEqual(nm, "ffi-write-zigzag") ||
				alEqual(nm, "ffi-write-zigzag-from") ||
				alEqual(nm, "ffi-write-zigzag-array") ||
				alEqual(nm, "ffi-write-i64-dec") ||
				alEqual(nm, "ffi-read-f64-vec") ||
				alEqual(nm, "ffi-read-f64-vec-into!") ||
				alEqual(nm, "ffi-write-f64-vec") ||
				alEqual(nm, "ffi-read-i64-vec") ||
				alEqual(nm, "ffi-write-i64-vec") ||
				alEqual(nm, "ffi-f64-dot-ptr") ||
				alEqual(nm, "ffi-f64-dot-norm-ptr")) {
				return "ffi"
			} else if (alEqual(nm, "fd-pread") ||
				alEqual(nm, "fd-pread-u8") ||
				alEqual(nm, "fd-size") ||
				alEqual(nm, "fd-mmap-ro") ||
				alEqual(nm, "fd-munmap") ||
				alEqual(nm, "fd-mmap-len") ||
				alEqual(nm, "fd-mmap-read-u8") ||
				alEqual(nm, "fd-mmap-read-i64") ||
				alEqual(nm, "fd-mmap-read-i64-vec") ||
				alEqual(nm, "fd-mmap-read-f64-vec") ||
				alEqual(nm, "fd-mmap-read-i32-vec") ||
				alEqual(nm, "fd-mmap-read-f32-vec")) {
				return "fs-ro"
			} else if (alEqual(nm, "fd-open") ||
				alEqual(nm, "fd-close") ||
				alEqual(nm, "fd-pwrite") ||
				alEqual(nm, "fd-write-append") ||
				alEqual(nm, "fd-pwrite-u8") ||
				alEqual(nm, "fd-pwrite-u8-slice") ||
				alEqual(nm, "fd-fdatasync") ||
				alEqual(nm, "fd-ftruncate") ||
				alEqual(nm, "fd-fallocate") ||
				alEqual(nm, "fd-fallocate-keep-size") ||
				alEqual(nm, "fd-fsync-dir") ||
				alEqual(nm, "fd-flock")) {
				return "fs-rw"
			} else {
				return nil
			}
		case 109:
			if alEqual(nm, "mmap-file") {
				return "fs-ro"
			} else if alEqual(nm, "make-pid") {
				return "net"
			} else if alEqual(nm, "monitor") {
				return "actors"
			} else {
				return nil
			}
		case 110:
			if (alEqual(nm, "node-listen") || alEqual(nm, "node-connect")) {
				return "net"
			} else {
				return nil
			}
		case 112:
			if (alEqual(nm, "print") || alEqual(nm, "print-err")) {
				return "io"
			} else if alEqual(nm, "pmap") {
				return "actors"
			} else if (alEqual(nm, "proc-spawn") ||
				alEqual(nm, "proc-write") ||
				alEqual(nm, "proc-read-line") ||
				alEqual(nm, "proc-wait")) {
				return "exec"
			} else {
				return nil
			}
		case 114:
			if alEqual(nm, "read-line") {
				return "io"
			} else if alEqual(nm, "read-file") {
				return "fs-ro"
			} else if (alEqual(nm, "recv") || alEqual(nm, "recv-timeout")) {
				return "actors"
			} else {
				return nil
			}
		case 115:
			if (alEqual(nm, "sys-argv") || alEqual(nm, "sys-time-ns") || alEqual(nm, "sys-wall-seconds")) {
				return "io"
			} else if alEqual(nm, "sys-fd-read-bytes") {
				return "io+fs-ro"
			} else if alEqual(nm, "sys-fd-write-bytes") {
				return "io+fs-rw"
			} else if (alEqual(nm, "sys-fd-read-ptr") ||
				alEqual(nm, "sys-fd-read-exact-ptr") ||
				alEqual(nm, "sys-fd-write-ptr")) {
				return "io+ffi"
			} else if (alEqual(nm, "sys-stat") ||
				alEqual(nm, "sys-readdir") ||
				alEqual(nm, "sys-lstat") ||
				alEqual(nm, "sys-readlink") ||
				alEqual(nm, "sys-getcwd") ||
				alEqual(nm, "sys-random-bytes") ||
				alEqual(nm, "secret-slot-random")) {
				return "fs-ro"
			} else if alEqual(nm, "secret-slot-from-ffi") {
				return "ffi"
			} else if (alEqual(nm, "sys-mkdir") || alEqual(nm, "sys-rename") || alEqual(nm, "sys-unlink")) {
				return "fs-rw"
			} else if alEqual(nm, "sys-exec") {
				return "exec"
			} else if (alEqual(nm, "spawn") || alEqual(nm, "self") || alEqual(nm, "send")) {
				return "actors"
			} else if (alEqual(nm, "shm-ring-attach") ||
				alEqual(nm, "shm-ring-call") ||
				alEqual(nm, "shm-ring-close")) {
				return "net"
			} else {
				return nil
			}
		case 117:
			if (alEqual(nm, "unix-listen") ||
				alEqual(nm, "unix-accept") ||
				alEqual(nm, "unix-connect") ||
				alEqual(nm, "unix-read-line") ||
				alEqual(nm, "unix-read-line-bounded") ||
				alEqual(nm, "unix-write") ||
				alEqual(nm, "unix-write-bounded") ||
				alEqual(nm, "unix-close")) {
				return "net"
			} else if (alEqual(nm, "uring-probe") ||
				alEqual(nm, "uring-batch-pread-u8") ||
				alEqual(nm, "uring-open") ||
				alEqual(nm, "uring-close") ||
				alEqual(nm, "uring-ring-pread-u8")) {
				return "fs-ro"
			} else if (alEqual(nm, "uring-batch-pwrite-sync") || alEqual(nm, "uring-ring-pwrite-sync")) {
				return "fs-rw"
			} else {
				return nil
			}
		case 119:
			if alEqual(nm, "write-file") {
				return "fs-rw"
			} else if alEqual(nm, "write-stdout") {
				return "io"
			} else {
				return nil
			}
		case 120:
			if alEqual(nm, "xa-try") {
				return "try"
			} else if alEqual(nm, "xa-write-elf-raw") {
				return "fs-rw"
			} else if (alEqual(nm, "xa-jit-call") ||
				alEqual(nm, "xa-jit-sandbox") ||
				alEqual(nm, "xa-jit-sandbox-stats") ||
				alEqual(nm, "xa-jit-sandbox-isolated")) {
				return "jit"
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// Literal stdio fd test for a raw-fd byte builtin call: the first argument is the fixnum 0, 1 or 2.
func xaOpStdioFdLitP(args any) any {
	return alAnd(
		pairp(args),
		func() any {
			return func() any {
				a := alHead(args)
				return (numberp(a) && (!f64p(a)) && (alEqual(a, 0) || alEqual(a, 1) || alEqual(a, 2)))
			}()
		},
	)
}

// Whether `(nm . args)` is a `sys-fd-read-bytes` / `sys-fd-write-bytes` call on a literal stdin, stdout or stderr fd.
func xaOpStdioFdCallP(nm any, args any) any {
	return alAnd(
		(alEqual(nm, "sys-fd-read-bytes") || alEqual(nm, "sys-fd-write-bytes")),
		func() any {
			return xaOpStdioFdLitP(args)
		},
	)
}

// Call-site capability of builtin `hname0` on `args`: a raw-fd byte call on a literal stdio fd needs only `io`; any other
// call or first-class reference keeps `xa-op-required-cap` (`io+fs-ro` / `io+fs-rw` contain `io`, so -O2 only weakens it).
func xaOpCallRequiredCap(hname0 any, args any) any {
	if alTruthy(xaOpStdioFdCallP(xaBiName(hname0), args)) {
		return "io"
	} else {
		return xaOpRequiredCap(hname0)
	}
}

// A sandbox can never be granted "jit" or "ffi" (both escape sandbox containment), nor an unknown or internal composite
// token (`io+ffi`): only the single capability names the Tier-1 runtime parser (rt_sb_parse_cap_tok) grants survive.
func xaCapsDropJit(xs XaCompAnaStrList, acc XaCompAnaStrList) XaCompAnaStrList {
	if (xs == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(xs), "jit") ||
		alEqual(alHead(xs), "ffi") ||
		(!alTruthy(xaCapNameValidP(alHead(xs))))) {
		return xaCapsDropJit(alTail(xs), acc)
	} else {
		return xaCapsDropJit(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Checks whether a required capability is granted by an allowlist, including hierarchy rules (`fs` implies
// `fs-ro`/`fs-rw`). A composite requirement (`io+ffi`, `io+fs-ro`, `io+fs-rw`) is always split into its parts first, so a
// literal composite token in a caller-supplied allowlist (an `xa-jit-sandbox` caps string) never grants it.
func xaCapAllowedP(reqcap string, allowedList XaCompAnaStrList) bool {
	if alEqual(reqcap, "io+ffi") {
		return (alTruthy(xaStrInListP("io", allowedList)) && alTruthy(xaStrInListP("ffi", allowedList)))
	} else if alEqual(reqcap, "io+fs-ro") {
		return (alTruthy(xaStrInListP("io", allowedList)) &&
			(alTruthy(xaStrInListP("fs-ro", allowedList)) ||
				alTruthy(xaStrInListP("fs", allowedList)) ||
				alTruthy(xaStrInListP("fs-rw", allowedList))))
	} else if alEqual(reqcap, "io+fs-rw") {
		return (alTruthy(xaStrInListP("io", allowedList)) &&
			(alTruthy(xaStrInListP("fs-rw", allowedList)) || alTruthy(xaStrInListP("fs", allowedList))))
	} else if alTruthy(xaStrInListP(reqcap, allowedList)) {
		return true
	} else if alEqual(reqcap, "fs-ro") {
		return (alTruthy(xaStrInListP("fs", allowedList)) || alTruthy(xaStrInListP("fs-rw", allowedList)))
	} else if alEqual(reqcap, "fs-rw") {
		return xaStrInListP("fs", allowedList)
	} else {
		return (alEqual(reqcap, "fs") &&
			alTruthy(xaStrInListP("fs-ro", allowedList)) &&
			alTruthy(xaStrInListP("fs-rw", allowedList)))
	}
}

// Tail-recursive splitter breaking a comma-delimited `--caps` string into non-empty capability tokens.
func xaSplitCommaLoop(s string, n int64, start int64, i int64, acc XaCompAnaStrList) XaCompAnaStrList {
	if (i >= n) {
		part := alSub(s, start, n)
		if (alLen(part) > 0) {
			return reverse(alCons(part, acc))
		} else {
			return reverse(acc)
		}
	} else if (alAt(s, i) == 44) {
		part := alSub(s, start, i)
		nacc := func() any { if (alLen(part) > 0) { return alCons(part, acc) }; return acc }()
		return xaSplitCommaLoop(s, n, (i + 1), (i + 1), nacc)
	} else {
		return xaSplitCommaLoop(s, n, start, (i + 1), acc)
	}
}

// Splits a comma-separated capability specification string into a list of capability names.
func xaSplitComma(s string) XaCompAnaStrList {
	return xaSplitCommaLoop(s, alLen(s), 0, 0, nil)
}

// Converts a list of capability symbols or strings into plain strings.
func xaCapsToStrs(xs any, acc XaCompAnaStrList) XaCompAnaStrList {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		s := func() any { if stringp(x) { return x }; return alStr(x) }()
		return xaCapsToStrs(alTail(xs), alCons(s, acc))
	}
}

// Parses a `--caps` flag (`all`/`*` -> nil unchecked, `none`/`""` -> `(t)`, or allowlist `(t . caps)`).
func xaParseCapsSpec(caps any) any {
	if (caps == nil) {
		return alCons(true, nil)
	} else if (stringp(caps) || symbolp(caps)) {
		s := func() any { if stringp(caps) { return caps }; return alStr(caps) }()
		if (alEqual(s, "all") || alEqual(s, "*")) {
			return nil
		} else if (alEqual(s, "") || alEqual(s, "none")) {
			return alCons(true, nil)
		} else {
			return alCons(true, xaSplitComma(s))
		}
	} else if pairp(caps) {
		lst := xaCapsToStrs(caps, nil)
		if (pairp(lst) && (alTail(lst) == nil)) {
			s0 := alHead(lst)
			if (alEqual(s0, "all") || alEqual(s0, "*")) {
				return nil
			} else if (alEqual(s0, "") || alEqual(s0, "none")) {
				return alCons(true, nil)
			} else {
				return alCons(true, lst)
			}
		} else {
			return alCons(true, lst)
		}
	} else {
		return alCons(true, nil)
	}
}

// "all" / "*" parse to nil (= no static checks); for a sandbox they become an explicit allow-list that
// still omits "jit", so the static check rejects xa-jit-call / xa-jit-sandbox(-stats) under every caps value.
// The defmacro expander's `xa-macro-scratch-caps` also grants nothing but tags the spec (car `'xa-macro-scratch`).
func xaSandboxCapsSpec(caps any) any {
	if alTruthy(xaMacroScratchCapsP(caps)) {
		return []any{alSym("xa-macro-scratch")}
	} else {
		cspec := xaParseCapsSpec(caps)
		if (cspec == nil) {
			return alCons(true, []any{"io", "fs-ro", "fs", "net", "exec", "actors", "try"})
		} else {
			return alCons(true, xaCapsDropJit(alTail(cspec), nil))
		}
	}
}

// Unforgeable compiler-private sentinel closure for defmacro scratch sandbox compiles (never exported).
// local
func xaMacroScratchSentinel() any {
	return nil
}

// Returns the unforgeable compiler-private sentinel closure for defmacro scratch sandboxes: the runtime treats
// non-string/non-list caps as "none" (zero capabilities), and untrusted callers cannot forge `eq` identity with it.
func xaMacroScratchCaps() any {
	return xaMacroScratchSentinel
}

// Recognizes `xa-macro-scratch-caps` by exact static closure pointer identity (`eq`).
func xaMacroScratchCapsP(caps any) any {
	return alEq(caps, xaMacroScratchSentinel)
}

// Extracts bound variable symbols from `let` bindings for lexical shadowing during static capability checking.
func xaCapLetNames(bnds any, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else {
		return xaCapLetNames(alTail(bnds), alCons(xaMacBndVar(alHead(bnds)), acc))
	}
}

// Queues `let*` initializer RHSs with incrementally shadowed lexical scope for static capability checking.
func xaCapPushLetstar(bnds any, bnd any, stk any) any {
	if (bnds == nil) {
		return alCons(bnd, stk)
	} else {
		b := alHead(bnds)
		item := alCons(nth(1, b), bnd)
		nbnd := xaAvlPut(alStr(xaMacBndVar(b)), true, bnd)
		return xaCapPushLetstar(alTail(bnds), nbnd, alCons(item, stk))
	}
}

// True when symbol `nm` is shadowed by a lexical binding, module function, or `extern-c` declaration.
// Internal builtin aliases (`__xa_b_*`) are never shadowed and always check their underlying builtin capability.
// local
func xaCapShadowedP(nm any, bnd any, exts any, funs any) any {
	return ((!alTruthy(xaBiAliasP(nm))) &&
		((!(xaSbHasP(nm, bnd) == nil)) ||
			(!(xaSbHasP(nm, funs) == nil)) ||
			(!(xaExternCP(nm, exts) == nil))))
}

// Static `--caps` checker step for `let`: checks RHSs in outer scope and body with bound names shadowing builtins.
func xaCapCheckLet(args any, bnd any, rem any, allowed any, exts any, funs any, fnname any) any {
	if (pairp(args) == nil) {
		return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
	} else {
		bnds := alHead(args)
		body := alTail(args)
		s1 := xaPushLetRhss(bnds, bnd, rem)
		bnames := xaCapLetNames(bnds, nil)
		nbnd := xaSymSetAddList(bnames, bnd)
		s2 := xaPushExprsWith(nbnd, s1, body)
		return xaCapCheckLoop(s2, allowed, exts, funs, fnname)
	}
}

// Static `--caps` checker step for `let*` propagating lexical shadowing across sequential bindings.
func xaCapCheckLetstar(args any, bnd any, rem any, allowed any, exts any, funs any, fnname any) any {
	if (pairp(args) == nil) {
		return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
	} else {
		bnds := alHead(args)
		body := alTail(args)
		res := xaCapPushLetstar(bnds, bnd, rem)
		nbnd := alHead(res)
		s1 := alTail(res)
		s2 := xaPushExprsWith(nbnd, s1, body)
		return xaCapCheckLoop(s2, allowed, exts, funs, fnname)
	}
}

// Static `--caps` checker step for `mv-let`, shadowing bound variables inside the body.
func xaCapCheckMvlet(args any, bnd any, rem any, allowed any, exts any, funs any, fnname any) any {
	if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
		return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
	} else {
		vars := xaPureParamNames(alHead(args), nil)
		prod := nth(1, args)
		body := alTail(alTail(args))
		s1 := alCons(alCons(prod, bnd), rem)
		nbnd := xaSymSetAddList(vars, bnd)
		s2 := xaPushExprsWith(nbnd, s1, body)
		return xaCapCheckLoop(s2, allowed, exts, funs, fnname)
	}
}

// Static `--caps` checker step for `lambda`, shadowing parameter names inside the body.
func xaCapCheckLambda(args any, bnd any, rem any, allowed any, exts any, funs any, fnname any) any {
	if (pairp(args) == nil) {
		return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
	} else {
		lh := xaParseLambdaHdr(args)
		ps := nth(1, lh)
		body := nth(4, lh)
		nbnd := xaSymSetAddList(ps, bnd)
		s1 := xaPushExprsWith(nbnd, rem, body)
		return xaCapCheckLoop(s1, allowed, exts, funs, fnname)
	}
}

// Per-special-form dispatcher for static `--caps` verification; checks call heads as value/op references.
func xaCapCheckForm(hd any, hname any, args any, bnd any, rem any, allowed any, exts any, funs any, fnname any) any {
	if (alEqual(hname, "quote") || alEqual(hname, "__xa_vec_lit")) {
		return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
	} else if alEqual(hname, "let") {
		return xaCapCheckLet(args, bnd, rem, allowed, exts, funs, fnname)
	} else if alEqual(hname, "let*") {
		return xaCapCheckLetstar(args, bnd, rem, allowed, exts, funs, fnname)
	} else if alEqual(hname, "mv-let") {
		return xaCapCheckMvlet(args, bnd, rem, allowed, exts, funs, fnname)
	} else if alEqual(hname, "lambda") {
		return xaCapCheckLambda(args, bnd, rem, allowed, exts, funs, fnname)
	} else if alEqual(hname, "cond") {
		return xaCapCheckLoop(xaPushCondClauses(args, bnd, rem), allowed, exts, funs, fnname)
	} else if alEqual(hname, "case") {
		if (pairp(args) == nil) {
			return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
		} else {
			s1 := alCons(alCons(alHead(args), bnd), rem)
			return xaCapCheckLoop(xaPushCaseClauses(alTail(args), bnd, s1), allowed, exts, funs, fnname)
		}
	} else if alEqual(hname, "__xa_setq") {
		if pairp(alTail(args)) {
			return xaCapCheckLoop(alCons(alCons(nth(1, args), bnd), rem), allowed, exts, funs, fnname)
		} else {
			return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
		}
	} else if alEqual(hname, "__xa_uniq") {
		return xaCapCheckLoop(
			xaPushExprsWith(
				bnd,
				rem,
				func() any { if pairp(alTail(args)) { return []any{nth(1, args)} }; return nil }(),
			),
			allowed,
			exts,
			funs,
			fnname,
		)
	} else if (alEqual(hname, "if") ||
		alEqual(hname, "and") ||
		alEqual(hname, "or") ||
		alEqual(hname, "progn") ||
		alEqual(hname, "__xa_while") ||
		alEqual(hname, "catch-return") ||
		alEqual(hname, "return-val") ||
		alEqual(hname, "values") ||
		alEqual(hname, "with-arena")) {
		return xaCapCheckLoop(xaPushExprsWith(bnd, rem, args), allowed, exts, funs, fnname)
	} else if (alTruthy(xaOpStdioFdCallP(xaBiName(hname), args)) &&
		(!(alTruthy(xaCapShadowedP(hname, bnd, exts, funs))))) {
		if alTruthy(xaCapAllowedP("io", allowed)) {
			return xaCapCheckLoop(xaPushExprsWith(bnd, rem, args), allowed, exts, funs, fnname)
		} else {
			panic(alCat("Capability error in ", alCat(fnname, alCat(": ", alCat(hname, " requires capability io")))))
		}
	} else {
		s1 := xaPushExprsWith(bnd, rem, args)
		return xaCapCheckLoop(alCons(alCons(hd, bnd), s1), allowed, exts, funs, fnname)
	}
}

// Explicit-stack static `--caps` verifier rejecting any unshadowed reference to a builtin lacking its capability.
// A name bound by a lexical binding (`bnd`), a module function (`funs`), or an `(extern-c ...)` of this module (`exts`)
// shadows the builtin of the same name (except `__xa_b_*` aliases): `xa-check-caps-mod` already gates `extern-c` on `ffi`.
func xaCapCheckLoop(stk any, allowed any, exts any, funs any, fnname any) any {
	if (stk == nil) {
		return true
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		bnd := alTail(top)
		if symbolp(expr) {
			nm := alStr(expr)
			if (!(alTruthy(xaCapShadowedP(nm, bnd, exts, funs)))) {
				rc := xaOpRequiredCap(nm)
				if ((!(rc == nil)) && (xaCapAllowedP(rc, allowed) == nil)) {
					panic(alCat("Capability error in ", alCat(fnname, alCat(": ", alCat(nm, alCat(" requires capability ", rc))))))
				} else {
					return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
				}
			} else {
				return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
			}
		} else if (pairp(expr) == nil) {
			return xaCapCheckLoop(rem, allowed, exts, funs, fnname)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if symbolp(hd) {
				return xaCapCheckForm(hd, alStr(hd), args, bnd, rem, allowed, exts, funs, fnname)
			} else {
				return xaCapCheckLoop(xaPushExprsWith(bnd, rem, expr), allowed, exts, funs, fnname)
			}
		}
	}
}

// Runs static `--caps` verification across every compiled function body in the module.
func xaCapCheckFuns(names any, funs any, allowed any, exts any) any {
	if (names == nil) {
		return true
	} else {
		fname := alHead(names)
		hit := xaSbGet(fname, funs)
		if (hit == nil) {
			return xaCapCheckFuns(alTail(names), funs, allowed, exts)
		} else {
			frec := alTail(hit)
			params := nth(2, frec)
			body := nth(3, frec)
			bnd0 := xaSymSetAddList(params, nil)
			stk0 := xaPushExprsWith(bnd0, nil, body)
			ok := xaCapCheckLoop(stk0, allowed, exts, funs, fname)
			if alTruthy(ok) {
				return xaCapCheckFuns(alTail(names), funs, allowed, exts)
			} else {
				return nil
			}
		}
	}
}

// Compute an allowlist of all non-denied capabilities from a target `deny-mask` (10-bit mask 0..1023).
func xaCapsFromDenyMask(denyMask any) any {
	return xaMaskToCaps((1023 & (1023 ^ denyMask)))
}

// Return the target-level capability deny mask enforced on mod. Static zero-libc ELF builds allow PAL-backed
// `!ffi` raw-buffer/FD builtins (while `extern-c` / `export-c` remain strictly gated on `--out-obj` / `--lib`).
func xaCapsEffDenyMask(mod any) any {
	return xaTgtCapsDeny(xaCmodTargetDesc(mod))
}

// Module-level static `--caps`, target-denied capability, and FFI validation gate. Target denial walks every function
// body and the top-level forms for builtin references the target denies: declared capabilities alone are not enough,
// since a denied builtin passed as a value to a callee that never invokes it (an effect-polymorphic `!e` or typed
// `!ffi` callback parameter) adds no capability to the caller yet still links its runtime closure.
func xaCheckCapsMod(mod any) any {
	_fok := xaFfiValidateMod(mod)
	effDeny := xaCapsEffDenyMask(mod)
	tt0 := xaCmodTyptbl(mod)
	exts := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	_tok := func() any {
		if (effDeny == 0) {
			return true
		} else {
			tallow := xaCapsFromDenyMask(effDeny)
			_t1 := xaCapCheckFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), tallow, exts)
			_t2 := xaCapCheckLoop(
				xaPushExprsWith(nil, nil, xaCmodXcmtops(mod)),
				tallow,
				exts,
				xaCmodXcmfuns(mod),
				"<top-level>",
			)
			return true
		}
	}()
	cspec := xaCmodCaps(mod)
	if (cspec == nil) {
		return mod
	} else {
		allowed := alTail(cspec)
		tfn := xaCmodTraceFn(mod)
		ffi := xaCmodFfi(mod)
		hasExts := (pairp(ffi) && (!(alHead(ffi) == nil)))
		if ((!(tfn == nil)) && (xaCapAllowedP("io", allowed) == nil)) {
			panic("Capability error: --trace requires capability io")
		} else if (alTruthy(hasExts) && (xaCapAllowedP("ffi", allowed) == nil)) {
			panic("Capability error: extern-c requires capability ffi")
		} else {
			ok1 := xaCapCheckFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), allowed, exts)
			ok2 := xaCapCheckLoop(
				xaPushExprsWith(nil, nil, xaCmodXcmtops(mod)),
				allowed,
				exts,
				xaCmodXcmfuns(mod),
				"<top-level>",
			)
			if (alTruthy(ok1) && alTruthy(ok2)) {
				return mod
			} else {
				return mod
			}
		}
	}
}

// Pushes all test and body forms of `cond` clauses onto a flat analysis stack.
func xaLeafCondPush(cls any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		return xaLeafCondPush(alTail(cls), xaRevPrepend(cl, stk))
	}
}

// Detects quoted pairs/vectors/maps whose static construction disqualifies a function from simple AST inlining.
func xaInlineCompoundQuoteP(args any) any {
	return (pairp(args) && (pairp(alHead(args)) || vecp(alHead(args)) || mapp(alHead(args))))
}

// Pushes `case` clause bodies onto the reachability/reference scan stack while skipping datum keys.
func xaRefScanPushCase(cls any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		return xaRefScanPushCase(alTail(cls), xaRevPrepend(alTail(cl), stk))
	}
}

// Explicit-stack reachability scanner finding all defined functions referenced by an expression or function body.
func xaRefScanLoop(stk any, funs any, vis any, work any) any {
	if (stk == nil) {
		return alCons(vis, work)
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			return xaRefScanSym(alStr(expr), rem, funs, vis, work)
		} else if (pairp(expr) == nil) {
			return xaRefScanLoop(rem, funs, vis, work)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaRefScanLoop(xaRevPrepend(expr, rem), funs, vis, work)
			} else {
				hname := alStr(hd)
				if (alEqual(hname, "quote") || alEqual(hname, "__xa_vec_lit")) {
					return xaRefScanLoop(rem, funs, vis, work)
				} else if (alEqual(hname, "__xa_ffi_cb") && pairp(args) && stringp(alHead(args))) {
					return xaRefScanSym(alHead(args), rem, funs, vis, work)
				} else if alEqual(hname, "__xa_uniq") {
					return xaRefScanLoop(
						func() any { if pairp(alTail(args)) { return alCons(nth(1, args), rem) }; return rem }(),
						funs,
						vis,
						work,
					)
				} else if alEqual(hname, "case") {
					return xaRefScanLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)), funs, vis, work)
				} else if (alEqual(hname, "let") || alEqual(hname, "let*")) {
					return xaRefScanLet(args, rem, funs, vis, work)
				} else if alEqual(hname, "mv-let") {
					return xaRefScanLoop(xaRevPrepend(alTail(args), rem), funs, vis, work)
				} else if alEqual(hname, "lambda") {
					return xaRefScanLoop(xaRevPrepend(nth(4, xaParseLambdaHdr(args)), rem), funs, vis, work)
				} else if alEqual(hname, "cond") {
					return xaRefScanLoop(xaLeafCondPush(args, rem), funs, vis, work)
				} else {
					s1 := xaRevPrepend(args, rem)
					return xaRefScanSym(hname, s1, funs, vis, work)
				}
			}
		}
	}
}

// Queues `let`/`let*` RHSs and body forms during tree-shaking reference scanning.
func xaRefScanLet(args any, rem any, funs any, vis any, work any) any {
	bnds := alHead(args)
	body := alTail(args)
	s1 := xaPushMcRhss(bnds, rem)
	return xaRefScanLoop(xaRevPrepend(body, s1), funs, vis, work)
}

// Marks a referenced defined function visited and enqueues it onto the tree-shaking BFS worklist.
func xaRefScanSym(nm any, rem any, funs any, vis any, work any) any {
	if (xaSbHasP(nm, funs) == nil) {
		return xaRefScanLoop(rem, funs, vis, work)
	} else if alTruthy(xaSbHasP(nm, vis)) {
		return xaRefScanLoop(rem, funs, vis, work)
	} else {
		nvis := xaSbPut(nm, true, vis)
		return xaRefScanLoop(rem, funs, nvis, alCons(nm, work))
	}
}

// BFS reachability closure over the module call graph for dead-function elimination (tree shaking).
func xaShakeBfsLoop(work any, funs any, vis any) any {
	if (work == nil) {
		return vis
	} else {
		fname := alHead(work)
		rem := alTail(work)
		frec := xaSbGetVal(fname, funs)
		if (frec == nil) {
			return xaShakeBfsLoop(rem, funs, vis)
		} else {
			body := nth(3, frec)
			res := xaRefScanLoop(body, funs, vis, rem)
			return xaShakeBfsLoop(alTail(res), funs, alHead(res))
		}
	}
}

// Seeds the tree-shaking visited set and BFS queue with root function names present in `funs`.
func xaShakeSeedNames(names any, funs any, vis any, work any) any {
	if (names == nil) {
		return alCons(vis, work)
	} else {
		nm := alHead(names)
		if (xaSbHasP(nm, funs) == nil) {
			return xaShakeSeedNames(alTail(names), funs, vis, work)
		} else if alTruthy(xaSbHasP(nm, vis)) {
			return xaShakeSeedNames(alTail(names), funs, vis, work)
		} else {
			nvis := xaSbPut(nm, true, vis)
			return xaShakeSeedNames(alTail(names), funs, nvis, alCons(nm, work))
		}
	}
}

// Collects all non-`defun-local` functions as default roots when no explicit `(export ...)` list is given.
func xaShakeCollectPub(names any, locs any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		hit := xaSbGet(nm, locs)
		if (((hit == nil) == nil) && alTruthy(alTail(hit))) {
			return xaShakeCollectPub(alTail(names), locs, acc)
		} else {
			return xaShakeCollectPub(alTail(names), locs, alCons(nm, acc))
		}
	}
}

// Filters `xcmfunord` down to reachable functions while preserving original deterministic emission order.
func xaShakeFilterOrd(names any, vis any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		if alTruthy(xaSbHasP(nm, vis)) {
			return xaShakeFilterOrd(alTail(names), vis, alCons(nm, acc))
		} else {
			return xaShakeFilterOrd(alTail(names), vis, acc)
		}
	}
}

// Tree-shaking pass pruning unreachable functions from `xcmfunord` while keeping exports, top-levels, and
// runtime/trace stdlib hooks.
func xaShakeModOpts(mod any, force any, includeStdRoots any) any {
	exps := xaCmodXcmexports(mod)
	if ((exps == nil) && (force == nil)) {
		return mod
	} else {
		funs := xaCmodXcmfuns(mod)
		stds0 := func() any {
			if alTruthy(includeStdRoots) {
				return []any{
					"xa-std-parse-lisp",
					"xa-std-format-sexp",
					"xa-std-format-program",
					"xa-std-sort-keys",
					"xa-std-f64-parse",
				}
			} else {
				return nil
			}
		}()
		tfn := xaCmodTraceFn(mod)
		stds1 := func() any { if ((!(tfn == nil)) && (alLen(tfn) > 0)) { return alCons("xa-std-json-str", stds0) }; return stds0 }()
		stds := xaAppendFast(xaTgxKeep(mod), stds1)
		r0 := xaShakeSeedNames(stds, funs, nil, nil)
		roots := exps
		if (roots == nil) {
			return xaShakeModPub(mod, r0)
		} else {
			return xaShakeModFinish(mod, roots, r0)
		}
	}
}

// Default tree-shaking entry point including mandatory stdlib runtime hooks (`parse-lisp`, `format-*`,
// `sort-keys`, `f64-parse`).
func xaShakeMod(mod any, force any) any {
	return xaShakeModOpts(mod, force, true)
}

// Finishes tree shaking using all public (non-local) functions as roots when no explicit exports exist.
func xaShakeModPub(mod any, r0 any) any {
	pubs := xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), nil)
	return xaShakeModFinish(mod, pubs, r0)
}

// Runs BFS reachability from root names plus top-level forms and installs the pruned `xcmfunord` in `xa-cmod`.
func xaShakeModFinish(mod any, roots any, r0 any) any {
	funs := xaCmodXcmfuns(mod)
	r1 := xaShakeSeedNames(roots, funs, alHead(r0), alTail(r0))
	r2 := xaRefScanLoop(xaCmodXcmtops(mod), funs, alHead(r1), alTail(r1))
	vis := xaShakeBfsLoop(alTail(r2), funs, alHead(r2))
	kept := xaShakeFilterOrd(xaCmodXcmfunord(mod), vis, nil)
	v := alTail(alTail(alTail(mod)))
	return xaCmodWithV(mod, alPut(v, 1, kept))
}

// Identifies expressions statically guaranteed to evaluate to a 61-bit tagged fixnum (literals and
// unshadowed fixnum builtins).
func xaStaticFixExprP(expr any, pfix any, funs any) any {
	if numberp(expr) {
		return xaFixnumFits(expr)
	} else if (pairp(expr) == nil) {
		return nil
	} else {
		hd := alHead(expr)
		if (symbolp(hd) == nil) {
			return nil
		} else {
			hn := alStr(hd)
			if ((!(xaSbHasP(hn, pfix) == nil)) || alTruthy(xaSbHasP(hn, funs))) {
				return nil
			} else {
				return alOr(
					xaWordPure2P(hn),
					func() any {
						return xaStrIn(
							hn,
							"fx+",
							"fx-",
							"fx*",
							"fx/",
							"fxmod",
							"fxand",
							"fxor",
							"fxxor",
							"fxshl",
							"fxshr",
							"string-length",
							"char-code",
							"char-code-at",
							"byte",
							"length",
							"len",
							"vec-len",
							"map-len",
							"string-find",
							"bytes-skip-ws",
							"bytes-scan-atom",
							"bytes-find-byte",
							"bytes-crc32c",
							"bytes-find-html-special",
							"crc32c-str",
							"crc32c-u8-vec",
							"crc32-ieee-str",
							"crc32-ieee-u8-vec",
							"adler32-update",
							"adler32-combine",
							"slice-len",
							"slice-ref",
							"f64-vec-len",
							"i64-vec-len",
							"f32-vec-len",
							"i64-popcnt",
							"i64-ctz",
							"i64-clz",
							"i32-vec-len",
							"i32-vec-ref",
							"u8-vec-len",
							"u8-vec-ref",
							"u8-vec-sum",
						)
					},
				)
			}
		}
	}
}

// Identifies runtime-invoked stdlib hook functions excluded from internal fixnum-parameter specialization.
func xaFpStdHookP(fn any) any {
	return (alEqual(fn, "xa-std-parse-lisp") ||
		alEqual(fn, "xa-std-format-sexp") ||
		alEqual(fn, "xa-std-sort-keys") ||
		alEqual(fn, "xa-std-format-program") ||
		alEqual(fn, "xa-std-f64-parse"))
}

// Decides whether a function has closed call sites (local or unexported in whole-program build) eligible
// for fixparam inference.
func xaFpCanSeedP(fn any, mod any, hasexps any, expset any) any {
	if (alTruthy(hasexps) && ((xaSbHasP(fn, expset) == nil) == nil)) {
		return nil
	} else {
		lhit := xaSbGet(fn, xaCmodXcmlocals(mod))
		if (((lhit == nil) == nil) && alTruthy(alTail(lhit))) {
			return true
		} else if (alTruthy(hasexps) && alEqual(alLen(xaCmodXcmobjpfx(mod)), 0)) {
			if alTruthy(xaFpStdHookP(fn)) {
				return nil
			} else {
				return true
			}
		} else {
			return nil
		}
	}
}

// Seeds candidate internal functions into the fixparam table with initial per-parameter flags (1 if
// unmutated, 0 if mutated).
func xaFpSeedLocals(names any, mod any, hasexps any, expset any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		fn := alHead(names)
		if (xaFpCanSeedP(fn, mod, hasexps, expset) == nil) {
			return xaFpSeedLocals(alTail(names), mod, hasexps, expset, tbl)
		} else {
			frec := xaSbGetVal(fn, xaCmodXcmfuns(mod))
			arity := nth(1, frec)
			if alEqual(arity, 0) {
				return xaFpSeedLocals(alTail(names), mod, hasexps, expset, tbl)
			} else {
				body := nth(3, frec)
				mres := xaAnalyzeFnBodyWith(nth(2, frec), body)
				mset := nth(2, mres)
				flags := xaFpInitFlags(nth(2, frec), mset, nil)
				ent := []any{0, 0, flags}
				return xaFpSeedLocals(alTail(names), mod, hasexps, expset, xaSbPut(fn, ent, tbl))
			}
		}
	}
}

// Initializes per-parameter fixnum candidate flags to `1` for unmutated parameters and `0` for mutated ones.
func xaFpInitFlags(params any, mset any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		pn := alStr(alHead(params))
		if (xaSbHasP(pn, mset) == nil) {
			return xaFpInitFlags(alTail(params), mset, alCons(1, acc))
		} else {
			return xaFpInitFlags(alTail(params), mset, alCons(0, acc))
		}
	}
}

// Checks whether a variable name is currently proven fixnum in the local `pfix` AVL map.
func xaFpPfixHasP(nm any, pfix any) any {
	hit := xaAvlGet(nm, pfix)
	return alAnd(((hit == nil) == nil), func() any { return alTail(hit) })
}

// Tests whether a call argument is statically a fixnum expression or a known fixnum local variable.
func xaFpArgFixP(expr any, pfix any, funs any) any {
	if alTruthy(xaStaticFixExprP(expr, pfix, funs)) {
		return true
	} else if symbolp(expr) {
		return xaFpPfixHasP(alStr(expr), pfix)
	} else {
		return nil
	}
}

// Intersects a call site's argument fixnum-ness with the callee's parameter flags (preserving self-passing
// params in self-recursion).
func xaFpMergeArgs(args any, pnames any, flags any, isself any, pfix any, funs any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		if alEqual(flg, 0) {
			return xaFpMergeArgs(alTail(args), alTail(pnames), alTail(flags), isself, pfix, funs, alCons(0, acc))
		} else {
			a0 := alHead(args)
			pn := alHead(pnames)
			if (alTruthy(isself) && symbolp(a0) && alEqual(alStr(a0), pn)) {
				return xaFpMergeArgs(alTail(args), alTail(pnames), alTail(flags), isself, pfix, funs, alCons(1, acc))
			} else if alTruthy(xaFpArgFixP(a0, pfix, funs)) {
				return xaFpMergeArgs(alTail(args), alTail(pnames), alTail(flags), isself, pfix, funs, alCons(1, acc))
			} else {
				return xaFpMergeArgs(alTail(args), alTail(pnames), alTail(flags), isself, pfix, funs, alCons(0, acc))
			}
		}
	}
}

// Marks a function as escaped (first-class value or arity mismatch) so none of its parameters are assumed fixnum.
func xaFpMarkEscape(nm any, tbl any) any {
	ent := xaSbGetVal(nm, tbl)
	if (ent == nil) {
		return tbl
	} else {
		nent := []any{alHead(ent), 1, nth(2, ent)}
		return xaSbPut(nm, nent, tbl)
	}
}

// Records a direct call site against the fixparam table, intersecting argument fixnum proofs or marking
// escape on arity mismatch.
func xaFpRecordCall(hname any, args any, curfn any, pfix any, mod any, tbl any) any {
	ent := xaSbGetVal(hname, tbl)
	if (ent == nil) {
		return tbl
	} else if alEqual(nth(1, ent), 1) {
		return tbl
	} else {
		funs := xaCmodXcmfuns(mod)
		frec := xaSbGetVal(hname, funs)
		if (!(alEqual(xaListLen(args), nth(1, frec)))) {
			return xaFpMarkEscape(hname, tbl)
		} else {
			pnames := xaBeLeafSpTyList(nth(2, frec), nil)
			isself := alEqual(hname, curfn)
			nflags := xaFpMergeArgs(args, pnames, nth(2, ent), isself, pfix, funs, nil)
			if (alEqual(alHead(ent), 1) && alEqual(nflags, nth(2, ent))) {
				return tbl
			} else {
				return xaSbPut(hname, []any{1, 0, nflags}, tbl)
			}
		}
	}
}

// Seeds a function's local `pfix` map from the previous pass's proven fixnum-parameter flags.
func xaFpSeedPfix(params any, flags any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		pn := alStr(alHead(params))
		is1 := (pairp(flags) && alEqual(alHead(flags), 1))
		rflags := func() any { if pairp(flags) { return alTail(flags) }; return nil }()
		return xaFpSeedPfix(alTail(params), rflags, xaAvlPut(pn, is1, acc))
	}
}

// Extends `pfix` for a `let` body with unmutated bindings whose RHS expressions are proven fixnums.
func xaFpLetBodyPfix(bnds any, outerpfix any, mset any, funs any, npfix any) any {
	if (bnds == nil) {
		return npfix
	} else {
		b := alHead(bnds)
		vn := alStr(alHead(b))
		rhs := nth(1, b)
		if ((xaSbHasP(vn, mset) == nil) && alTruthy(xaFpArgFixP(rhs, outerpfix, funs))) {
			return xaFpLetBodyPfix(alTail(bnds), outerpfix, mset, funs, xaAvlPut(vn, true, npfix))
		} else {
			return xaFpLetBodyPfix(alTail(bnds), outerpfix, mset, funs, xaAvlPut(vn, nil, npfix))
		}
	}
}

// Queues `let*` RHSs and incrementally propagates proven fixnum bindings into `pfix`.
func xaFpPushLetstar(bnds any, curpfix any, mset any, funs any, stk any) any {
	if (bnds == nil) {
		return alCons(curpfix, stk)
	} else {
		b := alHead(bnds)
		vn := alStr(alHead(b))
		rhs := nth(1, b)
		s1 := alCons(alCons(rhs, curpfix), stk)
		npfix := func() any { if ((xaSbHasP(vn, mset) == nil) && alTruthy(xaFpArgFixP(rhs, curpfix, funs))) { return xaAvlPut(vn, true, curpfix) }; return xaAvlPut(vn, nil, curpfix) }()
		return xaFpPushLetstar(alTail(bnds), npfix, mset, funs, s1)
	}
}

// Pushes only compound forms and symbols present in `tbl` paired with `pfix` onto the fixparam scan stack.
func xaFpPushExprsTbl(pfix any, tbl any, acc any, xs any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		return xaFpPushExprsTbl(
			pfix,
			tbl,
			func() any { if (pairp(x) || (symbolp(x) && alTruthy(xaSbHasP(alStr(x), tbl)))) { return alCons(alCons(x, pfix), acc) }; return acc }(),
			alTail(xs),
		)
	}
}

// Explicit-stack call-site and escape scanner driving inter-procedural fixnum-parameter inference.
func xaFpScanLoop(stk any, curfn any, mset any, mod any, tbl any) any {
	if (stk == nil) {
		return tbl
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		pfix := alTail(top)
		if symbolp(expr) {
			nm := alStr(expr)
			return xaFpScanLoop(
				rem,
				curfn,
				mset,
				mod,
				func() any { if alTruthy(xaSbHasP(nm, tbl)) { return xaFpMarkEscape(nm, tbl) }; return tbl }(),
			)
		} else if (pairp(expr) == nil) {
			return xaFpScanLoop(rem, curfn, mset, mod, tbl)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaFpScanLoop(xaFpPushExprsTbl(pfix, tbl, rem, expr), curfn, mset, mod, tbl)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaFpScanLoop(rem, curfn, mset, mod, tbl)
				case alSym("case"):
					return xaFpScanLoop(
						alCons(alCons(alHead(args), pfix), xaPushCaseClauses(alTail(args), pfix, rem)),
						curfn,
						mset,
						mod,
						tbl,
					)
				case alSym("let"):
					return xaFpScanLet(args, pfix, rem, curfn, mset, mod, tbl)
				case alSym("let*"):
					return xaFpScanLetstar(args, pfix, rem, curfn, mset, mod, tbl)
				case alSym("mv-let"):
					return xaFpScanMvlet(args, pfix, rem, curfn, mset, mod, tbl)
				case alSym("lambda"):
					return xaFpScanLam(args, pfix, rem, curfn, mset, mod, tbl)
				case alSym("cond"):
					return xaFpScanLoop(xaPushCondClauses(args, pfix, rem), curfn, mset, mod, tbl)
				default:
					hname := alStr(hd)
					if ((alLen(hname) > 0) && (alAt(hname, 0) == 95)) {
						if alEqual(hname, "__xa_vec_lit") {
							return xaFpScanLoop(rem, curfn, mset, mod, tbl)
						} else if alEqual(hname, "__xa_uniq") {
							return xaFpScanLoop(
								func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), pfix), rem) }; return rem }(),
								curfn,
								mset,
								mod,
								tbl,
							)
						} else {
							tbl2 := func() any { if (alTruthy(xaSbHasP(hname, tbl)) && (xaSbHasP(hname, pfix) == nil)) { return xaFpRecordCall(hname, args, curfn, pfix, mod, tbl) }; return tbl }()
							return xaFpScanLoop(xaFpPushExprsTbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2)
						}
					} else {
						tbl2 := func() any { if (alTruthy(xaSbHasP(hname, tbl)) && (xaSbHasP(hname, pfix) == nil)) { return xaFpRecordCall(hname, args, curfn, pfix, mod, tbl) }; return tbl }()
						return xaFpScanLoop(xaFpPushExprsTbl(pfix, tbl2, rem, args), curfn, mset, mod, tbl2)
					}
				}
			}
		}
	}
}

// Fixparam scan step for `let`: scans RHSs in outer `pfix` and body with inferred fixnum bindings.
func xaFpScanLet(args any, pfix any, rem any, curfn any, mset any, mod any, tbl any) any {
	bnds := alHead(args)
	body := alTail(args)
	s1 := xaPushLetRhss(bnds, pfix, rem)
	bpfix := xaFpLetBodyPfix(bnds, pfix, mset, xaCmodXcmfuns(mod), pfix)
	return xaFpScanLoop(xaPushExprsWith(bpfix, s1, body), curfn, mset, mod, tbl)
}

// Fixparam scan step for `let*` threading sequential fixnum binding facts through RHSs and body.
func xaFpScanLetstar(args any, pfix any, rem any, curfn any, mset any, mod any, tbl any) any {
	bnds := alHead(args)
	body := alTail(args)
	res := xaFpPushLetstar(bnds, pfix, mset, xaCmodXcmfuns(mod), rem)
	return xaFpScanLoop(xaPushExprsWith(alHead(res), alTail(res), body), curfn, mset, mod, tbl)
}

// Fixparam scan step for `mv-let`, shadowing multi-value bound names to unknown in the body.
func xaFpScanMvlet(args any, pfix any, rem any, curfn any, mset any, mod any, tbl any) any {
	vars := xaPureParamNames(alHead(args), nil)
	prod := nth(1, args)
	body := alTail(alTail(args))
	s1 := alCons(alCons(prod, pfix), rem)
	npfix := xaCcMutShadowSyms(vars, pfix)
	return xaFpScanLoop(xaPushExprsWith(npfix, s1, body), curfn, mset, mod, tbl)
}

// Fixparam scan step for `lambda`, shadowing parameter names to unknown in the body.
func xaFpScanLam(args any, pfix any, rem any, curfn any, mset any, mod any, tbl any) any {
	lh := xaParseLambdaHdr(args)
	ps := nth(1, lh)
	body := nth(4, lh)
	npfix := xaCcMutShadowSyms(ps, pfix)
	return xaFpScanLoop(xaPushExprsWith(npfix, rem, body), curfn, mset, mod, tbl)
}

// Precomputes `(fn params body mset)` records for functions mentioning any candidate in `raw0`, reusing `mres-tbl`.
func xaFpPrepareDefunsWith(names any, funs any, raw0 any, mresTbl any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		body := nth(3, frec)
		if ((body == nil) || (xaO2BodyMentionsTblLoop(body, raw0) == nil)) {
			return xaFpPrepareDefunsWith(alTail(names), funs, raw0, mresTbl, acc)
		} else {
			params := nth(2, frec)
			mhit := xaSbGetVal(fn, mresTbl)
			mset := func() any { if (!(mhit == nil)) { return nth(2, mhit) }; return nth(2, xaAnalyzeFnBodyWith(params, body)) }()
			return xaFpPrepareDefunsWith(
				alTail(names),
				funs,
				raw0,
				mresTbl,
				alCons([]any{fn, params, body, mset}, acc),
			)
		}
	}
}

// Scans all prepared function bodies using the current known fixparam table to refine callee parameter flags.
func xaFpScanDefuns(defs any, known any, mod any, tbl any) any {
	if (defs == nil) {
		return tbl
	} else {
		rec := alHead(defs)
		fn := alHead(rec)
		params := nth(1, rec)
		body := nth(2, rec)
		mset := nth(3, rec)
		pfix0 := xaFpSeedPfix(params, xaSbGetVal(fn, known), nil)
		stk0 := xaPushExprsWith(pfix0, nil, body)
		return xaFpScanDefuns(alTail(defs), known, mod, xaFpScanLoop(stk0, fn, mset, mod, tbl))
	}
}

// Extracts proven fixparam flag lists for non-escaped functions that were called at least once.
func xaFpFinalize(names any, rawtbl any, out any) any {
	if (names == nil) {
		return out
	} else {
		fn := alHead(names)
		ent := xaSbGetVal(fn, rawtbl)
		if (ent == nil) {
			return xaFpFinalize(alTail(names), rawtbl, out)
		} else if (alEqual(alHead(ent), 1) && alEqual(nth(1, ent), 0)) {
			return xaFpFinalize(alTail(names), rawtbl, xaSbPut(fn, nth(2, ent), out))
		} else {
			return xaFpFinalize(alTail(names), rawtbl, out)
		}
	}
}

// Executes one full fixparam analysis sweep over all functions and top-level forms and finalizes proven flags.
func xaFpRunPass(names any, defs any, tops any, known any, mod any, raw0 any) any {
	r1 := xaFpScanDefuns(defs, known, mod, raw0)
	r2 := func() any { if ((tops == nil) || (xaO2BodyMentionsTblLoop(tops, r1) == nil)) { return r1 }; return xaFpScanLoop(xaPushExprsWith(nil, nil, tops), "", nil, mod, r1) }()
	return xaFpFinalize(names, r2, nil)
}

// Up-to-3-pass inter-procedural fixnum-parameter inference reusing precomputed `mres-tbl` entries.
func xaInferFixparamsWith(mod any, mresTbl any) any {
	exps := xaCmodXcmexports(mod)
	hasexps := ((exps == nil) == nil)
	expset := xaStrListToAvl(exps, nil)
	names := xaCmodXcmfunord(mod)
	raw0 := xaFpSeedLocals(names, mod, hasexps, expset, nil)
	if (raw0 == nil) {
		return mod
	} else {
		tops := xaCmodXcmtops(mod)
		defs := xaFpPrepareDefunsWith(names, xaCmodXcmfuns(mod), raw0, mresTbl, nil)
		fix1 := xaFpRunPass(names, defs, tops, nil, mod, raw0)
		fix2 := func() any { if (fix1 == nil) { return nil }; return xaFpRunPass(names, defs, tops, fix1, mod, raw0) }()
		fix3 := func() any { if alEqual(fix1, fix2) { return fix2 }; return xaFpRunPass(names, defs, tops, fix2, mod, raw0) }()
		v := alTail(alTail(alTail(mod)))
		return xaCmodWithV(mod, alPut(v, 17, fix3))
	}
}

// Up-to-3-pass inter-procedural fixnum-parameter inference populating `xcmfixparams` (slot 17) to skip
// fixnum tag checks.
func xaInferFixparams(mod any) any {
	return xaInferFixparamsWith(mod, nil)
}

