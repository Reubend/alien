// [Alien pure view (go) | 51 fns, 0 structs | 0 effectful]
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

// Declared parameter-type lists of plain defs and struct/data operations, keyed by lowercase name.
func xanT9cGtPmap(gt any) any {
	return alAt(gt, 10)
}

// Insert every symbol in `syms` (lowercased) into map `acc` mapped to `val`.
func xanT9cPutSymKeys(syms any, val any, acc any) any {
	if (!pairp(syms)) {
		return acc
	} else {
		return xanT9cPutSymKeys(alTail(syms), val, alPut(acc, xanT9cLc(alHead(syms)), val))
	}
}

// True when any element of `xs` satisfies `xan-t9c-dynamic-ann-p`.
func xanT9cAnyListP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanT9cDynamicAnnP(alHead(xs))) {
		return true
	} else {
		return xanT9cAnyListP(alTail(xs))
	}
}

// Identifies dynamic slots for the tag-only fallback. xat9-audit checks structural compatibility first.
func xanT9cDynamicAnnP(ann any) any {
	if (symbolp(ann) && (!(ann == nil)) && alEqual(xanT9cLc(ann), "any")) {
		return true
	} else if (!(pairp(ann) && alTruthy(xanProperListP(ann)) && symbolp(alHead(ann)) && (!(alHead(ann) == nil)))) {
		return nil
	} else {
		h := xanT9cLc(alHead(ann))
		n := xanProperListLen(ann)
		if ((n == 2) && (alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec") || alEqual(h, "?"))) {
			return xanT9cDynamicAnnP(nth(1, ann))
		} else if ((n == 3) && alEqual(h, "vec") && numberp(nth(2, ann))) {
			return xanT9cDynamicAnnP(nth(1, ann))
		} else if ((n == 3) && (alEqual(h, "pair") || alEqual(h, "map"))) {
			return alAnd(xanT9cDynamicAnnP(nth(1, ann)), func() any { return xanT9cDynamicAnnP(nth(2, ann)) })
		} else if ((n >= 3) && (alEqual(h, "fn") || alEqual(h, "function"))) {
			return xanT9cDynamicAnnP(nth(2, ann))
		} else if alEqual(h, "or") {
			return xanT9cAnyListP(alTail(ann))
		} else {
			return nil
		}
	}
}

// True when every caller type variable in `tvs` appears in `allowed`.
func xanT9cTvsSubsetP(tvs any, allowed any) any {
	if (tvs == nil) {
		return true
	} else if (!(alTruthy(xanTypeMemberP(alHead(tvs), allowed)))) {
		return nil
	} else {
		return xanT9cTvsSubsetP(alTail(tvs), allowed)
	}
}

// Lowercase name list of type-variable symbols `gtvs`.
func xanT9cTvsLc(gtvs any, acc any) any {
	if (!pairp(gtvs)) {
		return acc
	} else {
		return xanT9cTvsLc(alTail(gtvs), alCons(xanT9cLc(alHead(gtvs)), acc))
	}
}

// True when symbol `s` matches one of the type-variable symbols in `gtvs` (case-insensitively).
func xanT9cSymMemLcP(s any, gtvs any) any {
	return xanTypeMemberP(xanT9cLc(s), xanT9cTvsLc(gtvs, nil))
}

// Checks a list of join-branch expressions `es`, returning `t` if they mix a caller-TV branch with a non-nil concrete branch.
func xanT9cMixedArmsP(es any, tvenv any, gt any, hasTv any, hasConc any) any {
	if (alTruthy(hasTv) && alTruthy(hasConc)) {
		return true
	} else if (!pairp(es)) {
		return nil
	} else {
		arm := alHead(es)
		if alTruthy(xanT9cMixedJoinP(arm, tvenv, gt)) {
			return true
		} else {
			tvs := xanT9cTvsOf(arm, tvenv, gt)
			nt := alOr(hasTv, func() any { return (!(tvs == nil)) })
			nc := alOr(hasConc, func() any { return ((tvs == nil) && (!(arm == nil))) })
			return xanT9cMixedArmsP(alTail(es), tvenv, gt, nt, nc)
		}
	}
}

// Extracts result expressions from `cond` clauses for gradual-join and return checks.
func xanT9cCondResults(cls any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		c := alHead(cls)
		r := func() any { if (pairp(c) && alTruthy(xanProperListP(c))) { return xanT9cLastExpr(c) }; return nil }()
		return xanT9cCondResults(
			alTail(cls),
			func() any { if pairp(c) { return alCons(r, acc) }; return acc }(),
		)
	}
}

// Extracts body result expressions from `case` clauses for gradual-join and return checks.
func xanT9cCaseResults(cls any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		c := alHead(cls)
		r := func() any { if (pairp(c) && alTruthy(xanProperListP(c)) && pairp(alTail(c))) { return xanT9cLastExpr(alTail(c)) }; return nil }()
		return xanT9cCaseResults(
			alTail(cls),
			func() any { if (pairp(c) && pairp(alTail(c))) { return alCons(r, acc) }; return acc }(),
		)
	}
}

// Detects a gradual match join using each arm's own pattern bindings.
func xanT9cMixedMatchP(cls any, stags any, tvenv any, gt any, hasTv any, hasConc any) any {
	if (alTruthy(hasTv) && alTruthy(hasConc)) {
		return true
	} else if (!pairp(cls)) {
		return nil
	} else {
		c := alHead(cls)
		if (!(pairp(c) && pairp(alTail(c)))) {
			return xanT9cMixedMatchP(alTail(cls), stags, tvenv, gt, hasTv, hasConc)
		} else {
			ntv := xanT9cTagPat(alHead(c), stags, tvenv)
			r := xanT9cLastExpr(alTail(c))
			tagged := (!(xanT9cTvsOf(r, ntv, gt) == nil))
			return alOr(
				xanT9cMixedJoinP(r, ntv, gt),
				func() any {
					return xanT9cMixedMatchP(
						alTail(cls),
						stags,
						tvenv,
						gt,
						alOr(hasTv, func() any { return tagged }),
						alOr(hasConc, func() any { return (!alTruthy(tagged)) }),
					)
				},
			)
		}
	}
}

// True when a `cond` clause list includes a `t`, `else`, or `otherwise` catch-all arm.
func xanT9cCondHasDefP(cls any) any {
	if (!pairp(cls)) {
		return nil
	} else {
		c := alHead(cls)
		if (pairp(c) &&
			symbolp(alHead(c)) &&
			(alEq(alHead(c), true) || alEq(alHead(c), alSym("else")) || alEq(alHead(c), alSym("otherwise")))) {
			return true
		} else {
			return xanT9cCondHasDefP(alTail(cls))
		}
	}
}

// True when a `case` clause list includes an `else` or `t` default arm with a body.
func xanT9cCaseHasDefP(cls any) any {
	if (!pairp(cls)) {
		return nil
	} else {
		c := alHead(cls)
		if (pairp(c) &&
			pairp(alTail(c)) &&
			symbolp(alHead(c)) &&
			(alEq(alHead(c), alSym("else")) || alEq(alHead(c), true))) {
			return true
		} else {
			return xanT9cCaseHasDefP(alTail(cls))
		}
	}
}

// True when expanded parameter annotation `epty` is a function type or nullable function type.
func xanT9cFnSlotP(epty any) any {
	return alOr(
		xat9FnTypeP(epty),
		func() any {
			return alAnd(
				pairp(epty),
				func() any {
					return alAnd(
						alEq(alHead(epty), alSym("?")),
						func() any {
							return alAnd(pairp(alTail(epty)), func() any { return xat9FnTypeP(alHead(alTail(epty))) })
						},
					)
				},
			)
		},
	)
}

// True when `arg` is a gradual join that the compiler accepts at `epty` (never a tail-lambda join at a fn slot).
func xanT9cArgMixedOkP(epty any, arg any, tvenv any, gt any) any {
	return alAnd(
		xanT9cMixedJoinP(arg, tvenv, gt),
		func() any {
			return (!(alTruthy(xanT9cFnSlotP(epty)) && alTruthy(xat9TailLambdaP(arg))))
		},
	)
}

// True when `xat9-type` infers a definite, caller-TV-free type for `e` under `xenv`.
func xanT9cGradualP(e any, xenv any, xctx any) any {
	return xat9GradualFreeP(e, xenv, alAt(xctx, 1), alAt(xctx, 0))
}

// True when `arg` is a gradual-join form (`if`, `cond`, `case`, `or`, nested `if`, or wrapper) mixing a caller-TV
// branch with a non-nil concrete branch, so the compiler infers `any` at a plain callee parameter.
func xanT9cMixedJoinP(arg any, tvenv any, gt any) any {
	if (!(pairp(arg) && alTruthy(xanProperListP(arg)) && symbolp(alHead(arg)) && (!(alHead(arg) == nil)))) {
		return nil
	} else {
		hn := xanT9cLc(alHead(arg))
		n := xanProperListLen(arg)
		if (alEqual(hn, "if") && (n == 4)) {
			a := nth(2, arg)
			b := nth(3, arg)
			if ((a == nil) || (b == nil)) {
				return (!(xanT9cTvsOf(alOr(a, func() any { return b }), tvenv, gt) == nil))
			} else {
				return xanT9cMixedArmsP([]any{a, b}, tvenv, gt, nil, nil)
			}
		} else if alEqual(hn, "cond") {
			return alOr(
				(!alTruthy(xanT9cCondHasDefP(alTail(arg)))),
				func() any {
					return xanT9cMixedArmsP(xanT9cCondResults(alTail(arg), nil), tvenv, gt, nil, nil)
				},
			)
		} else if (alEqual(hn, "case") && (n >= 2)) {
			return alOr(
				(!alTruthy(xanT9cCaseHasDefP(alTail(alTail(arg))))),
				func() any {
					return xanT9cMixedArmsP(xanT9cCaseResults(alTail(alTail(arg)), nil), tvenv, gt, nil, nil)
				},
			)
		} else if (alEqual(hn, "match") && (n >= 2)) {
			return xanT9cMixedMatchP(
				alTail(alTail(arg)),
				xanT9cTvsOf(alHead(alTail(arg)), tvenv, gt),
				tvenv,
				gt,
				nil,
				nil,
			)
		} else if alEqual(hn, "or") {
			return xanT9cMixedArmsP(alTail(arg), tvenv, gt, nil, nil)
		} else if ((alEqual(hn, "progn") || alEqual(hn, "with-arena")) && pairp(alTail(arg))) {
			return xanT9cMixedJoinP(xanT9cLastExpr(alTail(arg)), tvenv, gt)
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
			(n >= 3) &&
			alTruthy(xanProperListP(alHead(alTail(arg))))) {
			return xanT9cMixedJoinP(
				xanT9cLastExpr(alTail(alTail(arg))),
				xanT9cTvsBinds(alHead(alTail(arg)), alEqual(hn, "let*"), tvenv, tvenv, gt),
				gt,
			)
		} else {
			return nil
		}
	}
}

// Builtins whose operands require a concrete numeric or string type and reject a caller type variable.
func xanT9cOperandOpP(hlc any) any {
	return alOr(
		alEqual(hlc, "fx+"),
		func() any {
			return alOr(
				alEqual(hlc, "fx-"),
				func() any {
					return alOr(
						alEqual(hlc, "fx*"),
						func() any {
							return alOr(
								alEqual(hlc, "fxand"),
								func() any {
									return alOr(
										alEqual(hlc, "fxor"),
										func() any {
											return alOr(
												alEqual(hlc, "fxxor"),
												func() any {
													return alOr(
														alEqual(hlc, "fxshl"),
														func() any {
															return alOr(
																alEqual(hlc, "fxshr"),
																func() any {
																	return alOr(
																		alEqual(hlc, "fx="),
																		func() any {
																			return alOr(
																				alEqual(hlc, "fx<"),
																				func() any {
																					return alOr(
																						alEqual(hlc, "fx>"),
																						func() any {
																							return alOr(
																								alEqual(hlc, "fx<="),
																								func() any {
																									return alOr(
																										alEqual(hlc, "fx>="),
																										func() any {
																											return alOr(
																												alEqual(hlc, "+"),
																												func() any {
																													return alOr(
																														alEqual(hlc, "-"),
																														func() any {
																															return alOr(
																																alEqual(hlc, "*"),
																																func() any {
																																	return alOr(
																																		alEqual(hlc, "<"),
																																		func() any {
																																			return alOr(
																																				alEqual(hlc, ">"),
																																				func() any {
																																					return alOr(
																																						alEqual(hlc, "<="),
																																						func() any {
																																							return alOr(
																																								alEqual(hlc, ">="),
																																								func() any {
																																									return alOr(
																																										alEqual(hlc, "cat"),
																																										func() any {
																																											return alOr(
																																												alEqual(hlc, "string-append"),
																																												func() any {
																																													return alOr(alEqual(hlc, "string-length"), func() any { return xat9NumericOpP(hlc) })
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

// Parameter-type list of one plain def or struct/data field list, preserving each declared type (or nil if untyped).
func xanT9cPmapParams(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xanT9cPmapParams(alTail(ps), alCons(xanT9cParamType(alHead(ps)), acc))
	}
}

// Record struct constructor/accessor/updater parameter types into `acc`.
func xanT9cPmapSfields(nlc any, self any, fs any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else {
		fd := alHead(fs)
		ok := (pairp(fd) && pairp(alTail(fd)) && symbolp(alHead(fd)) && (!(alHead(fd) == nil)))
		fnm := func() any { if alTruthy(ok) { return xanT9cLc(alHead(fd)) }; return "" }()
		return xanT9cPmapSfields(
			nlc,
			self,
			alTail(fs),
			func() any { if (!alTruthy(ok)) { return acc }; return alPut(alPut(acc, alCat(nlc, "-", fnm), []any{self}), alCat(nlc, "-with-", fnm), []any{self, nth(1, fd)}) }(),
		)
	}
}

// Record data variant constructor and field-accessor parameter types into `acc`.
func xanT9cPmapVfields(vlc any, self any, fs any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else {
		fd := alHead(fs)
		ok := (pairp(fd) && pairp(alTail(fd)) && symbolp(alHead(fd)) && (!(alHead(fd) == nil)))
		return xanT9cPmapVfields(
			vlc,
			self,
			alTail(fs),
			func() any { if (!alTruthy(ok)) { return acc }; return alPut(acc, alCat(vlc, "-", xanT9cLc(alHead(fd))), []any{self}) }(),
		)
	}
}

// Walk all variants of a `data` declaration into the plain parameter-type table.
func xanT9cPmapVars(self any, vars any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		return xanT9cPmapVars(
			self,
			alTail(vars),
			func() any {
				if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
					vlc := xanT9cLc(alHead(v))
					return xanT9cPmapVfields(vlc, self, alTail(v), alPut(acc, vlc, xanT9cPmapParams(alTail(v), nil)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collect declared parameter-type lists of plain (non-parameterized) defs and struct/data operations (including
// module-flattened `mod__make-S` constructors) so a generic body cannot pass a caller TV to a concrete parameter.
func xanT9cPmap(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		ok := alAnd(
			pairp(f),
			func() any {
				return alAnd(xanProperListP(f), func() any { return (symbolp(alHead(f)) && pairp(alTail(f))) })
			},
		)
		hd := func() any { if alTruthy(ok) { return alHead(f) }; return nil }()
		hdr := func() any { if alTruthy(ok) { return alHead(alTail(f)) }; return nil }()
		if (!alTruthy(ok)) {
			return xanT9cPmap(alTail(forms), acc)
		} else if (alTruthy(xanDefHeadP(hd)) &&
			symbolp(hdr) &&
			(!(hdr == nil)) &&
			(!(alEq(hdr, true))) &&
			(xanProperListLen(f) >= 4) &&
			alTruthy(xanProperListP(nth(2, f)))) {
			return xanT9cPmap(alTail(forms), alPut(acc, xanT9cLc(hdr), xanT9cPmapParams(nth(2, f), nil)))
		} else if ((alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) &&
			symbolp(hdr) &&
			(!(hdr == nil)) &&
			(!(alEq(hdr, true)))) {
			nlc := xanT9cLc(hdr)
			fps := xanT9cPmapParams(alTail(alTail(f)), nil)
			return xanT9cPmap(
				alTail(forms),
				xanT9cPmapSfields(
					nlc,
					hdr,
					alTail(alTail(f)),
					xanT9cPutSymKeys(xanStructMakeSyms(hdr), fps, acc),
				),
			)
		} else if (alEq(hd, alSym("data")) && symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
			return xanT9cPmap(alTail(forms), xanT9cPmapVars(hdr, alTail(alTail(f)), acc))
		} else {
			return xanT9cPmap(alTail(forms), acc)
		}
	}
}

// Record lowercase local binder names from parameter list `ps` into `locs`.
func xanT9cAddLocals(ps any, locs any) any {
	if (!pairp(ps)) {
		return locs
	} else {
		p := alHead(ps)
		nm := func() any {
			if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
				return alHead(p)
			} else if (symbolp(p) && (!(p == nil))) {
				return p
			} else {
				return nil
			}
		}()
		return xanT9cAddLocals(
			alTail(ps),
			func() any { if (nm == nil) { return locs }; return alPut(locs, xanT9cLc(nm), true) }(),
		)
	}
}

// Record lowercase symbol names from pattern tree `pat` into `locs`.
func xanT9cAddPatLocals(pat any, locs any) any {
	if (symbolp(pat) && (!(pat == nil)) && (!(alEq(pat, true)))) {
		return alPut(locs, xanT9cLc(pat), true)
	} else if pairp(pat) {
		return xanT9cAddPatLocals(alTail(pat), xanT9cAddPatLocals(alHead(pat), locs))
	} else {
		return locs
	}
}

// Remove pattern variable names in `pat` from map `env`.
func xanT9cDropPatEnv(pat any, env any) any {
	if (symbolp(pat) && (!(pat == nil)) && (!(alEq(pat, true)))) {
		return alDel(env, xanT9cLc(pat))
	} else if pairp(pat) {
		return xanT9cDropPatEnv(alTail(pat), xanT9cDropPatEnv(alHead(pat), env))
	} else {
		return env
	}
}

// Check arguments of a call to a plain def/lambda/struct/data op against concrete params.
func xanT9cRawCheckPargs(hn any, ps any, args any, tvenv any, xenv any, xctx any, gt any, ctx any) any {
	if ((ps == nil) || (args == nil)) {
		return alCons(true, nil)
	} else {
		epty := xat9ExpandAnn(alHead(ps), alAt(gt, 11), map[any]any{})
		if alEq(epty, alSym("__xat9_budget_err")) {
			return alCons(nil, "Type alias expansion size limit exceeded")
		} else if ((!(alHead(ps) == nil)) &&
			(!alTruthy(xanT9cDynamicAnnP(epty))) &&
			(!(xanT9cTvsOf(alHead(args), tvenv, gt) == nil)) &&
			(!(alTruthy(xat9SlotOkP(epty, alHead(args), xenv, alAt(xctx, 0))) &&
				(!(alTruthy(xanT9cFnSlotP(epty)) && alTruthy(xat9TailLambdaP(alHead(args))))))) &&
			(!(alTruthy(xanT9cArgMixedOkP(epty, alHead(args), tvenv, gt))))) {
			return alCons(nil, alCat("Unconstrained caller type variable passed to concrete parameter of ", alCat(hn, alCat(" in ", ctx))))
		} else {
			return xanT9cRawCheckPargs(hn, alTail(ps), alTail(args), tvenv, xenv, xctx, gt, ctx)
		}
	}
}

// Reject any operand carrying a caller type variable at an operand-typed numeric or string builtin.
func xanT9cRawCheckOpArgs(hn any, args any, tvenv any, xenv any, xctx any, gt any, ctx any) any {
	if (args == nil) {
		return alCons(true, nil)
	} else if ((!(xanT9cTvsOf(alHead(args), tvenv, gt) == nil)) &&
		(!(alTruthy(xanT9cGradualP(alHead(args), xenv, xctx))))) {
		return alCons(nil, alCat("Unconstrained caller type variable passed to ", alCat(hn, alCat(" in ", ctx))))
	} else {
		return xanT9cRawCheckOpArgs(hn, alTail(args), tvenv, xenv, xctx, gt, ctx)
	}
}

// Check typed binders of `bind` / `mv-let` against their producer values, refusing concrete relabeling.
func xanT9cRawCheckBindPs(ps any, vs any, prod any, ptvs any, gtvs any, tvenv any, xenv any, xctx any, gt any, ctx any) any {
	if (!pairp(ps)) {
		return alCons(true, nil)
	} else {
		p := alHead(ps)
		typed := alAnd(
			pairp(p),
			func() any {
				return alAnd(
					xanProperListP(p),
					func() any {
						return ((xanProperListLen(p) == 2) && symbolp(alHead(p)))
					},
				)
			},
		)
		dty := func() any { if alTruthy(typed) { return xat9ExpandAnn(nth(1, p), alAt(gt, 11), alAt(xctx, 1)) }; return nil }()
		vexpr := func() any { if pairp(vs) { return alHead(vs) }; return prod }()
		itvs := func() any {
			if (vs == nil) {
				return ptvs
			} else if pairp(vs) {
				return xanT9cTvsOf(alHead(vs), tvenv, gt)
			} else {
				return nil
			}
		}()
		if alEq(dty, alSym("__xat9_budget_err")) {
			return alCons(nil, "Type alias expansion size limit exceeded")
		} else if (alTruthy(typed) &&
			(!alTruthy(xanT9cDynamicAnnP(dty))) &&
			(!(alTruthy(xanT9cTvsSubsetP(itvs, xanT9cTyTvs(dty, gtvs, nil))))) &&
			(!(alTruthy(xat9SlotOkP(dty, vexpr, xenv, alAt(xctx, 0))) &&
				(!(alTruthy(xanT9cFnSlotP(dty)) && alTruthy(xat9TailLambdaP(vexpr))))))) {
			return alCons(nil, alCat("Unconstrained typed bind relabels caller type variable in ", ctx))
		} else {
			return xanT9cRawCheckBindPs(
				alTail(ps),
				func() any { if pairp(vs) { return alTail(vs) }; return nil }(),
				prod,
				ptvs,
				gtvs,
				tvenv,
				xenv,
				xctx,
				gt,
				ctx,
			)
		}
	}
}

// Walk raw (pre-substitution) let/let*/par-let bindings inside a constrained generic body, refusing typed binders
// that relabel a caller type variable to an incompatible type.
func xanT9cRawCheckBinds(bs any, seq any, itv any, ctv any, iloc any, cloc any, ix any, cx any, xctx any, gtvs any, gt any, ctx any) any {
	if (bs == nil) {
		return alCons(true, []any{ctv, cloc, cx})
	} else {
		b := alHead(bs)
		ut := func() any { if alTruthy(seq) { return ctv }; return itv }()
		ul := func() any { if alTruthy(seq) { return cloc }; return iloc }()
		ux := func() any { if alTruthy(seq) { return cx }; return ix }()
		if (!(pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) == 2))) {
			return xanT9cRawCheckBinds(alTail(bs), seq, itv, ctv, iloc, cloc, ix, cx, xctx, gtvs, gt, ctx)
		} else {
			ir := xanT9cRawCheckExpr(nth(1, b), ut, ul, ux, xctx, gtvs, gt, ctx)
			if (alHead(ir) == nil) {
				return ir
			} else {
				bv := alHead(b)
				typed := alAnd(
					pairp(bv),
					func() any {
						return alAnd(
							xanProperListP(bv),
							func() any {
								return ((xanProperListLen(bv) == 2) && symbolp(alHead(bv)))
							},
						)
					},
				)
				nm := func() any { if alTruthy(typed) { return alHead(bv) }; return bv }()
				dty := func() any { if alTruthy(typed) { return xat9ExpandAnn(nth(1, bv), alAt(gt, 11), alAt(xctx, 1)) }; return nil }()
				itvs := xanT9cTvsOf(nth(1, b), ut, gt)
				if alEq(dty, alSym("__xat9_budget_err")) {
					return alCons(nil, "Type alias expansion size limit exceeded")
				} else if (alTruthy(typed) &&
					(!alTruthy(xanT9cDynamicAnnP(dty))) &&
					(!(alTruthy(xanT9cTvsSubsetP(itvs, xanT9cTyTvs(dty, gtvs, nil))))) &&
					(!(alTruthy(xat9SlotOkP(dty, nth(1, b), ux, alAt(xctx, 0))) &&
						(!(alTruthy(xanT9cFnSlotP(dty)) && alTruthy(xat9TailLambdaP(nth(1, b)))))))) {
					return alCons(nil, alCat("Unconstrained typed let binding relabels caller type variable in ", ctx))
				} else {
					rty := xat9Type(nth(1, b), ux, alAt(xctx, 0))
					if alTruthy(xat9BudgetErrMsg(rty)) {
						return alCons(nil, xat9BudgetErrMsg(rty))
					} else {
						ntv := func() any {
							if (!symbolp(nm)) {
								return ctv
							} else if (itvs == nil) {
								return alDel(ctv, xanT9cLc(nm))
							} else {
								return alPut(ctv, xanT9cLc(nm), itvs)
							}
						}()
						nloc := func() any { if symbolp(nm) { return alPut(cloc, xanT9cLc(nm), true) }; return cloc }()
						nx := xat9LetBindOne(bv, rty, cx, alAt(xctx, 0), alAt(xctx, 1))
						return xanT9cRawCheckBinds(alTail(bs), seq, itv, ntv, iloc, nloc, ix, nx, xctx, gtvs, gt, ctx)
					}
				}
			}
		}
	}
}

// Walk a list of raw expressions inside a constrained generic body.
func xanT9cRawCheckItems(es any, tvenv any, locs any, xenv any, xctx any, gtvs any, gt any, ctx any) any {
	if (es == nil) {
		return alCons(true, nil)
	} else {
		r := xanT9cRawCheckExpr(alHead(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		if (alHead(r) == nil) {
			return r
		} else {
			return xanT9cRawCheckItems(alTail(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		}
	}
}

// Walk raw match clauses inside a constrained generic body, tagging pattern binders with the scrutinee's TVs.
func xanT9cRawCheckMatch(cls any, stags any, sty any, tvenv any, locs any, xenv any, xctx any, gtvs any, gt any, ctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		c := alHead(cls)
		if (!(pairp(c) && alTruthy(xanProperListP(c)) && pairp(alTail(c)))) {
			return xanT9cRawCheckMatch(alTail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		} else {
			r := xanT9cRawCheckItems(
				alTail(c),
				xanT9cTagPat(alHead(c), stags, tvenv),
				xanT9cAddPatLocals(alHead(c), locs),
				xat9PatternTypes(alHead(c), sty, xenv, alAt(xctx, 0)),
				xctx,
				gtvs,
				gt,
				ctx,
			)
			if (alHead(r) == nil) {
				return r
			} else {
				return xanT9cRawCheckMatch(alTail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
			}
		}
	}
}

// Walk raw case clauses inside a constrained generic body, skipping literal keys.
func xanT9cRawCheckCase(cls any, tvenv any, locs any, xenv any, xctx any, gtvs any, gt any, ctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		c := alHead(cls)
		if (!(pairp(c) && alTruthy(xanProperListP(c)) && pairp(alTail(c)))) {
			return xanT9cRawCheckCase(alTail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		} else {
			r := xanT9cRawCheckItems(alTail(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
			if (alHead(r) == nil) {
				return r
			} else {
				return xanT9cRawCheckCase(alTail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
			}
		}
	}
}

// Walk raw cond clauses while threading flow narrowing into `xenv`.
func xanT9cRawCheckCond(cls any, tvenv any, locs any, xenv any, xctx any, gtvs any, gt any, ctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		c := alHead(cls)
		if (!(pairp(c) && alTruthy(xanProperListP(c)))) {
			return xanT9cRawCheckCond(alTail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		} else {
			tr := xanT9cRawCheckExpr(alHead(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
			if (alHead(tr) == nil) {
				return tr
			} else {
				br := xanT9cRawCheckItems(
					alTail(c),
					tvenv,
					locs,
					xat9Narrow(alHead(c), true, xenv, alAt(xctx, 0)),
					xctx,
					gtvs,
					gt,
					ctx,
				)
				if (alHead(br) == nil) {
					return br
				} else {
					return xanT9cRawCheckCond(
						alTail(cls),
						tvenv,
						locs,
						xat9Narrow(alHead(c), nil, xenv, alAt(xctx, 0)),
						xctx,
						gtvs,
						gt,
						ctx,
					)
				}
			}
		}
	}
}

// Check a direct lambda call `((lambda ps ...) args...)` or ordinary non-symbol-headed form.
func xanT9cRawCheckNonSym(e any, tvenv any, locs any, xenv any, xctx any, gtvs any, gt any, ctx any) any {
	hd := alHead(e)
	isLam := alAnd(
		pairp(hd),
		func() any {
			return alAnd(
				xanProperListP(hd),
				func() any {
					return alAnd(
						(xanProperListLen(hd) >= 3),
						func() any {
							return alAnd(
								alEq(alHead(hd), alSym("lambda")),
								func() any {
									return xanProperListP(alHead(alTail(hd)))
								},
							)
						},
					)
				},
			)
		},
	)
	lr := func() any {
		if alTruthy(isLam) {
			return xanT9cRawCheckPargs(
				"lambda",
				xanT9cPmapParams(alHead(alTail(hd)), nil),
				alTail(e),
				tvenv,
				xenv,
				xctx,
				gt,
				ctx,
			)
		} else {
			return alCons(true, nil)
		}
	}()
	if (alHead(lr) == nil) {
		return lr
	} else {
		return xanT9cRawCheckItems(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
	}
}

// Pre-substitution audit of one raw expression inside a constrained generic body: refuses typed let/bind
// relabeling, operand-typed builtin misuse, and concrete-parameter calls on caller type variables.
func xanT9cRawCheckExpr(e any, tvenv any, locs any, xenv any, xctx any, gtvs any, gt any, ctx any) any {
	if (!pairp(e)) {
		return alCons(true, nil)
	} else if (!alTruthy(xanProperListP(e))) {
		return alCons(true, nil)
	} else if (!symbolp(alHead(e))) {
		return xanT9cRawCheckNonSym(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
	} else if (alEq(alHead(e), alSym("quote")) ||
		alEq(alHead(e), alSym("__xa_vec_lit")) ||
		alEq(alHead(e), alSym("__xan_float"))) {
		return alCons(true, nil)
	} else if (alEq(alHead(e), alSym("if")) && (xanProperListLen(e) >= 3)) {
		cr := xanT9cRawCheckExpr(alHead(alTail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		if (alHead(cr) == nil) {
			return cr
		} else {
			tr := xanT9cRawCheckExpr(
				nth(2, e),
				tvenv,
				locs,
				xat9Narrow(alHead(alTail(e)), true, xenv, alAt(xctx, 0)),
				xctx,
				gtvs,
				gt,
				ctx,
			)
			if ((alHead(tr) == nil) || (xanProperListLen(e) < 4)) {
				return tr
			} else {
				return xanT9cRawCheckExpr(
					nth(3, e),
					tvenv,
					locs,
					xat9Narrow(alHead(alTail(e)), nil, xenv, alAt(xctx, 0)),
					xctx,
					gtvs,
					gt,
					ctx,
				)
			}
		}
	} else if ((alEq(alHead(e), alSym("when")) || alEq(alHead(e), alSym("unless"))) &&
		(xanProperListLen(e) >= 2)) {
		cr := xanT9cRawCheckExpr(alHead(alTail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		if (alHead(cr) == nil) {
			return cr
		} else {
			return xanT9cRawCheckItems(
				alTail(alTail(e)),
				tvenv,
				locs,
				xat9Narrow(alHead(alTail(e)), alEq(alHead(e), alSym("when")), xenv, alAt(xctx, 0)),
				xctx,
				gtvs,
				gt,
				ctx,
			)
		}
	} else if alEq(alHead(e), alSym("cond")) {
		return xanT9cRawCheckCond(alTail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
	} else if ((alEq(alHead(e), alSym("let")) ||
			alEq(alHead(e), alSym("let*")) ||
			alEq(alHead(e), alSym("par-let"))) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		br := xanT9cRawCheckBinds(
			alHead(alTail(e)),
			alEq(alHead(e), alSym("let*")),
			tvenv,
			tvenv,
			locs,
			locs,
			xenv,
			xenv,
			xctx,
			gtvs,
			gt,
			ctx,
		)
		if (alHead(br) == nil) {
			return br
		} else {
			return xanT9cRawCheckItems(
				alTail(alTail(e)),
				alAt(alTail(br), 0),
				alAt(alTail(br), 1),
				alAt(alTail(br), 2),
				xctx,
				gtvs,
				gt,
				ctx,
			)
		}
	} else if ((alEq(alHead(e), alSym("bind")) || alEq(alHead(e), alSym("mv-let"))) &&
		(xanProperListLen(e) >= 4) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		ps := alHead(alTail(e))
		prod := nth(2, e)
		vs := func() any { if (pairp(prod) && alTruthy(xanProperListP(prod)) && alEq(alHead(prod), alSym("values"))) { return alTail(prod) }; return nil }()
		ptvs := xanT9cTvsOf(prod, tvenv, gt)
		base := xanT9cDropParams(ps, tvenv)
		ntv := func() any { if (vs == nil) { return xanT9cTvsBindAll(ps, ptvs, base) }; return xanT9cTvsBindVals(ps, vs, tvenv, base, gt) }()
		nloc := xanT9cAddLocals(ps, locs)
		vts := xat9ValuesTypes(prod, xenv, alAt(xctx, 0))
		pr := func() any { if alTruthy(xat9BudgetErrMsg(vts)) { return alCons(nil, xat9BudgetErrMsg(vts)) }; return xanT9cRawCheckExpr(prod, tvenv, locs, xenv, xctx, gtvs, gt, ctx) }()
		if (alHead(pr) == nil) {
			return pr
		} else {
			cr := xanT9cRawCheckBindPs(ps, vs, prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx)
			if (alHead(cr) == nil) {
				return cr
			} else {
				return xanT9cRawCheckItems(
					alTail(alTail(alTail(e))),
					ntv,
					nloc,
					xat9BindTypes(ps, vts, xenv, alAt(xctx, 0), alAt(xctx, 1)),
					xctx,
					gtvs,
					gt,
					ctx,
				)
			}
		}
	} else if (alEq(alHead(e), alSym("lambda")) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanT9cRawCheckItems(
			alTail(alTail(e)),
			xanT9cDropParams(alHead(alTail(e)), tvenv),
			xanT9cAddLocals(alHead(alTail(e)), locs),
			xat9BindTypes(alHead(alTail(e)), nil, xenv, alAt(xctx, 0), alAt(xctx, 1)),
			xctx,
			gtvs,
			gt,
			ctx,
		)
	} else if ((alEq(alHead(e), alSym("match")) || alEq(alHead(e), alSym("recv-match"))) &&
		(xanProperListLen(e) >= 2)) {
		sr := xanT9cRawCheckExpr(alHead(alTail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		if (alHead(sr) == nil) {
			return sr
		} else {
			sty := func() any { if alEq(alHead(e), alSym("match")) { return xat9Type(alHead(alTail(e)), xenv, alAt(xctx, 0)) }; return nil }()
			if alTruthy(xat9BudgetErrMsg(sty)) {
				return alCons(nil, xat9BudgetErrMsg(sty))
			} else {
				return xanT9cRawCheckMatch(
					alTail(alTail(e)),
					func() any { if alEq(alHead(e), alSym("match")) { return xanT9cTvsOf(alHead(alTail(e)), tvenv, gt) }; return nil }(),
					sty,
					tvenv,
					locs,
					xenv,
					xctx,
					gtvs,
					gt,
					ctx,
				)
			}
		}
	} else if (alEq(alHead(e), alSym("case")) && (xanProperListLen(e) >= 2)) {
		sr := xanT9cRawCheckExpr(alHead(alTail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		if (alHead(sr) == nil) {
			return sr
		} else {
			return xanT9cRawCheckCase(alTail(alTail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		}
	} else {
		hlc := xanT9cLc(alHead(e))
		pr := func() any {
			if alHas(locs, hlc) {
				return alCons(true, nil)
			} else if alHas(xanT9cGtPmap(gt), hlc) {
				return xanT9cRawCheckPargs(hlc, alGet(xanT9cGtPmap(gt), hlc), alTail(e), tvenv, xenv, xctx, gt, ctx)
			} else if alTruthy(xanT9cOperandOpP(hlc)) {
				return xanT9cRawCheckOpArgs(hlc, alTail(e), tvenv, xenv, xctx, gt, ctx)
			} else {
				return alCons(true, nil)
			}
		}()
		if (alHead(pr) == nil) {
			return pr
		} else {
			return xanT9cRawCheckItems(alTail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
		}
	}
}

// Skip leading capability and contract clauses in a def tail to locate the body expression forms.
func xanT9cBodyExprs(es any) any {
	if (es == nil) {
		return nil
	} else if alTruthy(func() any {
		e := alHead(es)
		return alOr(
			alAnd(symbolp(e), func() any { return xanSymBangP(e) }),
			func() any {
				return alAnd(
					pairp(e),
					func() any {
						return alAnd(
							xanProperListP(e),
							func() any {
								return alAnd(
									symbolp(alHead(e)),
									func() any {
										return alOr(
											xanSymBangP(alHead(e)),
											func() any {
												return func() any {
													h := xanT9cLc(alHead(e))
													return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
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
	}()) {
		return xanT9cBodyExprs(alTail(es))
	} else {
		return es
	}
}

// Seed known-concrete (non-TV, non-`any`) parameter names from generic parameter list `ps`.
func xanT9cParamCenv(ps any, gtvs any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		nm := func() any {
			if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
				return alHead(p)
			} else if (symbolp(p) && (!(p == nil))) {
				return p
			} else {
				return nil
			}
		}()
		pty := xanT9cParamType(p)
		conc := ((!(nm == nil)) &&
			(!(pty == nil)) &&
			(!alTruthy(xanT9cDynamicAnnP(pty))) &&
			(xanT9cTyTvs(pty, gtvs, nil) == nil))
		return xanT9cParamCenv(
			alTail(ps),
			gtvs,
			func() any { if alTruthy(conc) { return alPut(acc, xanT9cLc(nm), true) }; return acc }(),
		)
	}
}

// Classify a TV-mentioning return type as `'bare`, `'opt`, `'list`, `'vec`, or nil if concrete arms are permitted.
func xanT9cRetTvKind(rawRet any, gtvs any) any {
	if (symbolp(rawRet) && (!(rawRet == nil)) && alTruthy(xanT9cSymMemLcP(rawRet, gtvs))) {
		return alSym("bare")
	} else if (!(pairp(rawRet) &&
		alTruthy(xanProperListP(rawRet)) &&
		symbolp(alHead(rawRet)) &&
		(!(alHead(rawRet) == nil)))) {
		return nil
	} else {
		h := xanT9cLc(alHead(rawRet))
		n := xanProperListLen(rawRet)
		if ((n == 2) && alEqual(h, "?")) {
			if (!(xanT9cRetTvKind(nth(1, rawRet), gtvs) == nil)) {
				return alSym("opt")
			} else {
				return nil
			}
		} else if ((n == 2) && alEqual(h, "list")) {
			if (!(xanT9cRetTvKind(nth(1, rawRet), gtvs) == nil)) {
				return alSym("list")
			} else {
				return nil
			}
		} else if (((n == 2) || (n == 3)) && (alEqual(h, "vec") || alEqual(h, "pvec"))) {
			if (!(xanT9cRetTvKind(nth(1, rawRet), gtvs) == nil)) {
				return alSym("vec")
			} else {
				return nil
			}
		} else if ((n == 3) && alEqual(h, "pair")) {
			if ((!(xanT9cRetTvKind(nth(1, rawRet), gtvs) == nil)) ||
				(!(xanT9cRetTvKind(nth(2, rawRet), gtvs) == nil))) {
				return alSym("bare")
			} else {
				return nil
			}
		} else if ((n == 2) && pairp(nth(1, rawRet))) {
			return xanT9cRetTvKind(alHead(rawRet), gtvs)
		} else {
			return nil
		}
	}
}

// True for builtins that always return a concrete scalar type (i64/bool/str), never `any` or a caller TV.
func xanT9cConcBuiltinP(hlc any) any {
	return alOr(
		xanT9cPolyScalarBuiltinP(hlc),
		func() any {
			return alOr(
				xanT9cOperandOpP(hlc),
				func() any {
					return (alEqual(hlc, "/") || alEqual(hlc, "mod") || alEqual(hlc, "=") || alEqual(hlc, "char-code"))
				},
			)
		},
	)
}

// True when expression `e` (with no caller TVs) definitely has a concrete non-`any` static type.
func xanT9cExprConcreteP(e any, tvenv any, cenv any, locs any, gt any) any {
	if (e == nil) {
		return nil
	} else if (numberp(e) || stringp(e) || alEq(e, true)) {
		return true
	} else if symbolp(e) {
		return alMapGetOr(cenv, xanT9cLc(e), nil)
	} else if (!(pairp(e) && alTruthy(xanProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return nil
	} else {
		hlc := xanT9cLc(alHead(e))
		if (alEqual(hlc, "quote") || alEqual(hlc, "__xa_vec_lit") || alEqual(hlc, "__xan_float")) {
			return true
		} else if (alEqual(hlc, "list") || alEqual(hlc, "vec")) {
			return pairp(alTail(e))
		} else if (alEqual(hlc, "cons") ||
			alEqual(hlc, "tuple") ||
			alEqual(hlc, "map") ||
			alEqual(hlc, "make-map")) {
			return true
		} else if ((alEqual(hlc, "car") || alEqual(hlc, "cdr") || alEqual(hlc, "at") || alEqual(hlc, "vec-ref")) &&
			pairp(alTail(e))) {
			return xanT9cExprConcreteP(alHead(alTail(e)), tvenv, cenv, locs, gt)
		} else if (alEqual(hlc, "nth") && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			return xanT9cExprConcreteP(nth(2, e), tvenv, cenv, locs, gt)
		} else if ((alEqual(hlc, "progn") || alEqual(hlc, "with-arena")) && pairp(alTail(e))) {
			return xanT9cExprConcreteP(xanT9cLastExpr(alTail(e)), tvenv, cenv, locs, gt)
		} else if alHas(locs, hlc) {
			return nil
		} else if alTruthy(xanT9cConcBuiltinP(hlc)) {
			return true
		} else if alHas(xanT9cGtMmap(gt), hlc) {
			trec := alGet(xanT9cGtTraits(gt), alGet(xanT9cGtMmap(gt), hlc))
			mrec := xanT9cFindMethod(alAt(trec, 2), hlc)
			return ((!(mrec == nil)) &&
				(!(alTruthy(xanT9cDynamicAnnP(alAt(mrec, 2))))) &&
				(xanT9cTyTvs(alAt(mrec, 2), []any{alAt(trec, 1)}, nil) == nil))
		} else if alHas(xanT9cGtGmap(gt), hlc) {
			g := alGet(xanT9cGtGmap(gt), hlc)
			gr := xanT9cGret(g, xanT9cGtMts(gt))
			return ((!(gr == nil)) &&
				(!alTruthy(xanT9cDynamicAnnP(gr))) &&
				(xanT9cTyTvs(gr, alAt(g, 2), nil) == nil))
		} else if alHas(xanT9cGtRmap(gt), hlc) {
			rt := alGet(xanT9cGtRmap(gt), hlc)
			return ((!(rt == nil)) && (!alTruthy(xanT9cDynamicAnnP(rt))))
		} else {
			return nil
		}
	}
}

// Thread `tvenv`, `cenv`, and `locs` through `let`/`let*`/`par-let` bindings for return-position checks.
func xanT9cRetBinds(bs any, seq any, itv any, ctv any, ic any, cc any, iloc any, cloc any, gtvs any, gt any) any {
	if (!pairp(bs)) {
		return []any{ctv, cc, cloc}
	} else {
		b := alHead(bs)
		ut := func() any { if alTruthy(seq) { return ctv }; return itv }()
		uc := func() any { if alTruthy(seq) { return cc }; return ic }()
		ul := func() any { if alTruthy(seq) { return cloc }; return iloc }()
		if (!(pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) == 2))) {
			return xanT9cRetBinds(alTail(bs), seq, itv, ctv, ic, cc, iloc, cloc, gtvs, gt)
		} else {
			bv := alHead(b)
			typed := alAnd(
				pairp(bv),
				func() any {
					return alAnd(
						xanProperListP(bv),
						func() any {
							return ((xanProperListLen(bv) == 2) && symbolp(alHead(bv)))
						},
					)
				},
			)
			nm := func() any { if alTruthy(typed) { return alHead(bv) }; return bv }()
			dty := func() any { if alTruthy(typed) { return xat9ExpandAnn(nth(1, bv), alAt(gt, 11), xat9Vars(gtvs, map[any]any{})) }; return nil }()
			itvs := xanT9cTvsOf(nth(1, b), ut, gt)
			iconc := func() any { if (alTruthy(typed) && (!(dty == nil)) && (!(alEq(dty, alSym("any"))))) { return ((!alTruthy(xanT9cDynamicAnnP(dty))) && (xanT9cTyTvs(dty, gtvs, nil) == nil)) }; return alAnd((itvs == nil), func() any { return xanT9cExprConcreteP(nth(1, b), ut, uc, ul, gt) }) }()
			ntv := func() any {
				if (!symbolp(nm)) {
					return ctv
				} else if (itvs == nil) {
					return alDel(ctv, xanT9cLc(nm))
				} else {
					return alPut(ctv, xanT9cLc(nm), itvs)
				}
			}()
			nc := func() any {
				if (!symbolp(nm)) {
					return cc
				} else if alTruthy(iconc) {
					return alPut(cc, xanT9cLc(nm), true)
				} else {
					return alDel(cc, xanT9cLc(nm))
				}
			}()
			nloc := func() any { if symbolp(nm) { return alPut(cloc, xanT9cLc(nm), true) }; return cloc }()
			return xanT9cRetBinds(alTail(bs), seq, itv, ntv, ic, nc, iloc, nloc, gtvs, gt)
		}
	}
}

// Check every expression in `es` at a TV-typed return position.
func xanT9cCheckRetList(es any, rkind any, tvenv any, cenv any, locs any, gtvs any, gt any, ctx any) any {
	if (!pairp(es)) {
		return alCons(true, nil)
	} else {
		r := xanT9cCheckRetTv(alHead(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		if (alHead(r) == nil) {
			return r
		} else {
			return xanT9cCheckRetList(alTail(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		}
	}
}

// Check every `match` clause body result at a TV-typed return position.
func xanT9cCheckRetMatch(cls any, stags any, rkind any, tvenv any, cenv any, locs any, gtvs any, gt any, ctx any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		c := alHead(cls)
		if ((!(pairp(c) && alTruthy(xanProperListP(c)) && pairp(alTail(c)))) ||
			alEq(alHead(c), alSym("__xt18a_end"))) {
			return xanT9cCheckRetMatch(alTail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		} else {
			r := xanT9cCheckRetTv(
				xanT9cLastExpr(alTail(c)),
				rkind,
				xanT9cTagPat(alHead(c), stags, tvenv),
				xanT9cDropPatEnv(alHead(c), cenv),
				xanT9cAddPatLocals(alHead(c), locs),
				gtvs,
				gt,
				ctx,
			)
			if (alHead(r) == nil) {
				return r
			} else {
				return xanT9cCheckRetMatch(alTail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
			}
		}
	}
}

// Walk every result position of `e` when a constrained generic declares a TV-typed return (`rkind`),
// rejecting concrete values (and `nil` at non-nullable returns) that cannot inhabit the caller type variable.
func xanT9cCheckRetTv(e any, rkind any, tvenv any, cenv any, locs any, gtvs any, gt any, ctx any) any {
	err := alCons(nil, alCat("Unconstrained concrete return value at caller type variable in ", ctx))
	if (e == nil) {
		if (alEq(rkind, alSym("opt")) || alEq(rkind, alSym("list"))) {
			return alCons(true, nil)
		} else {
			return err
		}
	} else if (!(pairp(e) && alTruthy(xanProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		etvs := xanT9cTvsOf(e, tvenv, gt)
		if ((etvs == nil) && alTruthy(xanT9cExprConcreteP(e, tvenv, cenv, locs, gt))) {
			return err
		} else {
			return alCons(true, nil)
		}
	} else {
		hlc := xanT9cLc(alHead(e))
		n := xanProperListLen(e)
		if (alEqual(hlc, "list") && (n == 1)) {
			if alEq(rkind, alSym("list")) {
				return alCons(true, nil)
			} else {
				return err
			}
		} else if (alEqual(hlc, "vec") && (n == 1)) {
			if alEq(rkind, alSym("vec")) {
				return alCons(true, nil)
			} else {
				return err
			}
		} else if ((alEqual(hlc, "progn") || alEqual(hlc, "with-arena")) && pairp(alTail(e))) {
			return xanT9cCheckRetTv(xanT9cLastExpr(alTail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		} else if (alEqual(hlc, "if") && (n == 4)) {
			return xanT9cCheckRetList([]any{nth(2, e), nth(3, e)}, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		} else if (alEqual(hlc, "if") && (n == 3)) {
			return xanT9cCheckRetList([]any{nth(2, e), nil}, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		} else if ((alEqual(hlc, "when") || alEqual(hlc, "unless")) && pairp(alTail(e))) {
			return xanT9cCheckRetList(
				[]any{xanT9cLastExpr(alTail(e)), nil},
				rkind,
				tvenv,
				cenv,
				locs,
				gtvs,
				gt,
				ctx,
			)
		} else if alEqual(hlc, "cond") {
			return xanT9cCheckRetList(xanT9cCondResults(alTail(e), nil), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		} else if (alEqual(hlc, "case") && (n >= 2)) {
			return xanT9cCheckRetList(
				xanT9cCaseResults(alTail(alTail(e)), nil),
				rkind,
				tvenv,
				cenv,
				locs,
				gtvs,
				gt,
				ctx,
			)
		} else if ((alEqual(hlc, "match") || alEqual(hlc, "recv-match")) && (n >= 2)) {
			return xanT9cCheckRetMatch(
				alTail(alTail(e)),
				func() any { if alEqual(hlc, "match") { return xanT9cTvsOf(alHead(alTail(e)), tvenv, gt) }; return nil }(),
				rkind,
				tvenv,
				cenv,
				locs,
				gtvs,
				gt,
				ctx,
			)
		} else if alEqual(hlc, "or") {
			if (alTail(e) == nil) {
				return xanT9cCheckRetTv(nil, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
			} else if (alTail(alTail(e)) == nil) {
				return xanT9cCheckRetTv(alHead(alTail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
			} else {
				etvs := xanT9cTvsOf(e, tvenv, gt)
				if ((etvs == nil) &&
					alTruthy(xanT9cExprConcreteP(xanT9cLastExpr(alTail(e)), tvenv, cenv, locs, gt))) {
					return err
				} else {
					return alCons(true, nil)
				}
			}
		} else if (alEqual(hlc, "and") && pairp(alTail(e))) {
			return xanT9cCheckRetList(
				func() any { if (n > 2) { return []any{xanT9cLastExpr(alTail(e)), nil} }; return alTail(e) }(),
				rkind,
				tvenv,
				cenv,
				locs,
				gtvs,
				gt,
				ctx,
			)
		} else if ((alEqual(hlc, "let") || alEqual(hlc, "let*") || alEqual(hlc, "par-let")) &&
			(n >= 3) &&
			alTruthy(xanProperListP(alHead(alTail(e))))) {
			br := xanT9cRetBinds(
				alHead(alTail(e)),
				alEqual(hlc, "let*"),
				tvenv,
				tvenv,
				cenv,
				cenv,
				locs,
				locs,
				gtvs,
				gt,
			)
			return xanT9cCheckRetTv(
				xanT9cLastExpr(alTail(alTail(e))),
				rkind,
				alAt(br, 0),
				alAt(br, 1),
				alAt(br, 2),
				gtvs,
				gt,
				ctx,
			)
		} else if ((alEqual(hlc, "bind") || alEqual(hlc, "mv-let")) &&
			(n >= 4) &&
			alTruthy(xanProperListP(alHead(alTail(e))))) {
			ps := alHead(alTail(e))
			prod := nth(2, e)
			vs := func() any { if (pairp(prod) && alTruthy(xanProperListP(prod)) && alEq(alHead(prod), alSym("values"))) { return alTail(prod) }; return nil }()
			base := xanT9cDropParams(ps, tvenv)
			ntv := func() any { if (vs == nil) { return xanT9cTvsBindAll(ps, xanT9cTvsOf(prod, tvenv, gt), base) }; return xanT9cTvsBindVals(ps, vs, tvenv, base, gt) }()
			return xanT9cCheckRetTv(
				xanT9cLastExpr(alTail(alTail(alTail(e)))),
				rkind,
				ntv,
				xanT9cDropParams(ps, cenv),
				xanT9cAddLocals(ps, locs),
				gtvs,
				gt,
				ctx,
			)
		} else {
			etvs := xanT9cTvsOf(e, tvenv, gt)
			if ((etvs == nil) && alTruthy(xanT9cExprConcreteP(e, tvenv, cenv, locs, gt))) {
				return err
			} else {
				return alCons(true, nil)
			}
		}
	}
}

// Caller TVs of a generic's return expression `e`: a call to a plain def whose declared return type in `rmap`
// is concrete (not `any`) produces that concrete type (its arguments were already audited by `xan-t9c-raw-check-expr`).
func xanT9cRetTvsOf(e any, tvenv any, locs any, gt any) any {
	if (pairp(e) && alTruthy(xanProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
		hlc := xanT9cLc(alHead(e))
		rty := alMapGetOr(xanT9cGtRmap(gt), hlc, nil)
		if ((!(alHas(locs, hlc))) &&
			alHas(xanT9cGtPmap(gt), hlc) &&
			(!(rty == nil)) &&
			(!alTruthy(xanT9cDynamicAnnP(rty)))) {
			return nil
		} else {
			return xanT9cTvsOf(e, tvenv, gt)
		}
	} else {
		return xanT9cTvsOf(e, tvenv, gt)
	}
}

// Pre-substitution type-variable check of one constrained generic before monomorphization: refuses typed let/bind
// relabeling, concrete-parameter plain calls, and return values incompatible with declared return types.
func xanT9cCheckGenericRaw(g any, gt any) any {
	gtvs := alAt(g, 2)
	tvenv := xanT9cParamTvenv(alAt(g, 5), gtvs, map[any]any{})
	cenv := xanT9cParamCenv(alAt(g, 5), gtvs, map[any]any{})
	locs := xanT9cAddLocals(alAt(g, 5), map[any]any{})
	tail := alAt(g, 6)
	hasRet := alAnd(
		pairp(tail),
		func() any {
			return alAnd(xanArrowSymP(alHead(tail)), func() any { return pairp(alTail(tail)) })
		},
	)
	rawRet := func() any { if alTruthy(hasRet) { return alHead(alTail(tail)) }; return nil }()
	rest := func() any { if alTruthy(hasRet) { return alTail(alTail(tail)) }; return tail }()
	bexprs := xanT9cBodyExprs(rest)
	blast := xanT9cLastExpr(bexprs)
	gret := xanT9cGret(g, xanT9cGtMts(gt))
	retTvs := xanT9cTyTvs(func() any { if (gret == nil) { return rawRet }; return gret }(), gtvs, nil)
	ctx := alCat("constrained generic ", alStr(alAt(g, 1)))
	vars := xat9Vars(gtvs, map[any]any{})
	esigs := alPut(alAt(gt, 11), alSym("__xat9_vars"), vars)
	xctx := []any{esigs, vars}
	xenv := xat9BindTypes(alAt(g, 5), nil, map[any]any{}, esigs, vars)
	shapeError := xat9Audit(alStr(alAt(g, 1)), vars, alAt(g, 5), bexprs, rawRet, alAt(gt, 11))
	br := func() any { if alTruthy(shapeError) { return alCons(nil, alCat("Unconstrained caller type variable: ", shapeError)) }; return xanT9cRawCheckItems(bexprs, tvenv, locs, xenv, xctx, gtvs, gt, ctx) }()
	if (alHead(br) == nil) {
		return br
	} else {
		expRet := func() any { if alTruthy(hasRet) { return xat9ExpandAnn(rawRet, alAt(gt, 11), vars) }; return nil }()
		btvs := func() any { if (blast == nil) { return nil }; return xanT9cRetTvsOf(blast, tvenv, locs, gt) }()
		rkind := func() any { if (alTruthy(hasRet) && (!(retTvs == nil)) && (!alTruthy(xanT9cDynamicAnnP(expRet)))) { return xanT9cRetTvKind(expRet, gtvs) }; return nil }()
		if alEq(expRet, alSym("__xat9_budget_err")) {
			return alCons(nil, "Type alias expansion size limit exceeded")
		} else if (alTruthy(hasRet) &&
			(!alTruthy(xanT9cDynamicAnnP(expRet))) &&
			(!(blast == nil)) &&
			(!(alTruthy(xanT9cTvsSubsetP(btvs, retTvs)))) &&
			(!(alTruthy(xat9SlotOkP(expRet, blast, xenv, alAt(xctx, 0))) &&
				(!(alTruthy(xanT9cFnSlotP(expRet)) && alTruthy(xat9TailLambdaP(blast))))))) {
			return alCons(nil, alCat("Unconstrained return value of caller type variable in ", ctx))
		} else if ((!(rkind == nil)) && pairp(bexprs)) {
			return xanT9cCheckRetTv(blast, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
		} else {
			return alCons(true, nil)
		}
	}
}

// Round 53/55/57 T9C soundness negative cases for alien-verify self-test (kept in shard under file/fn ratchet caps).
func xanStT9cR55LaunderSrcs(sink any) any {
	return []any{
		alCat(sink, " (trait (Ord2 a) (cmp2 ((x a) (k i64)) -> i64))", " (impl (Ord2 i64) (def cmp2 ((x i64) (k i64)) -> i64 k))", " (def (bad (b Sh)) ((x b)) -> i64 (cmp2 1 x)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (gk (a Ord)) ((x a) (k i64)) -> i64 (cmp x x))", " (def (bad (b Sh)) ((x b)) -> i64 (gk 1 x)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (h x))", " (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) x)) u))", " (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 x) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (if c x 0)) (def top () -> i64 (bad 5 t))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> b 0) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (if (fx< x 1) 1 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> b (progn 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> b (fx+ 0 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> (list b) (list 0)) (def top () -> i64 (len (bad 5)))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> b (if c x 0)) (def top () -> i64 (bad 5 t))"),
		alCat(sink, " (module mm (export h) (def h ((v i64)) -> i64 v)) (import mm)", " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/h x) 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (module mm (export Pt make-Pt Pt-x) (struct Pt (x i64))) (import mm)", " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/make-Pt x) 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def hf ((f (fn () i64))) -> i64 0)", " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5 t))"),
		alCat(sink, " (def hf ((f (fn (i64) i64))) -> i64 0)", " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda ((y b)) 0) (lambda ((y i64)) 0)))) (def top () -> i64 (bad 5 t))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> (fn () b) (lambda () (if c x 0)))", " (def top () -> i64 (progn (bad 5 t) 0))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (k i64)) -> b (case k (1 x))) (def top () -> i64 (bad 5 1))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (progn (list-head-or x 0) 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u any) x)) (h u))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u (? any)) x)) (h u))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (type AnyT any) (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u AnyT) x)) (h u))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> b (let (((u any) 0)) u)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hlf (list (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def hvf ((fs (vec (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hvf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def htf ((p (tuple (fn () i64) (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (htf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list x) (get m \"k\")))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
		alCat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list 0) (get m \"k\") (list x)))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
		alCat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hli (list x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> (list i64) (list x (vec-ref tp 0))) (def top ((tp (tuple i64 str))) -> i64 (len (bad 5 tp)))"),
		alCat(sink, " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple (fn () i64) str))) -> i64 (hlf (list (lambda () x) (vec-ref tp 0)))) (def top ((tp (tuple (fn () i64) str))) -> i64 (bad 5 tp))"),
		alCat(sink, " (def hvi ((xs (vec i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hvi (vec x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
		alCat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (list x) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((tp (tuple b i64)) (vec x 0))) (h (vec-get-or tp 0 0)))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (cons ((lambda (z) z) x) (list 0)))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def hm ((m (map str i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (let* ((m (map)) (m2 (put m \"k\" x))) (hm m))) (def top () -> i64 (bad 5))"),
	}
}

// Round 63 (Opus R62 LOW-1) alias-bomb DoS test source for alien-verify self-test.
func xanStT9cR63BombSrcs(sink any) any {
	return []any{alCat(sink, " (type (D0 a) (pair a a)) (type (D1 a) (D0 (D0 a))) (type (D2 a) (D1 (D1 a)))", " (type (D3 a) (D2 (D2 a))) (type (D4 a) (D3 (D3 a))) (type (D5 a) (D4 (D4 a)))", " (def (bad (b Sh)) ((x b) (y (D5 i64))) -> i64 0) (def top () -> i64 0)")}
}

// Round 65 (Opus R64 LOW-1) nested generic call-substitution and let*-cons bomb DoS sources for alien-verify self-test.
func xanStT9cR65CallsubBombSrcs(sink any) any {
	return []any{
		alCat(sink, " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)", " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup 1)))))))))))))))) (def top () -> i64 0)"),
		alCat(sink, " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)", " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup x)))))))))))))))) (def top () -> i64 0)"),
		alCat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64", " (let* ((x0 x) (x1 (cons x0 x0)) (x2 (cons x1 x1)) (x3 (cons x2 x2)) (x4 (cons x3 x3))", " (x5 (cons x4 x4)) (x6 (cons x5 x5)) (x7 (cons x6 x6)) (x8 (cons x7 x7)) (x9 (cons x8 x8))", " (x10 (cons x9 x9)) (x11 (cons x10 x10)) (x12 (cons x11 x11))) (h x12))) (def top () -> i64 0)"),
	}
}

// Round 55/57/63/65 T9C positive controls for alien-verify self-test (gradual joins, narrowing, T12 refinement alias).
func xanStT9cR55OkSrcs(sink any) any {
	return []any{
		alCat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (if c x 0))) (def top () -> i64 (good 5 t))"),
		alCat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (cond (c x) (t 0)))) (def top () -> i64 (good 5 t))"),
		alCat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (k i64)) -> i64 (h (case k (1 x) (else 0)))) (def top () -> i64 (good 5 1))"),
		alCat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool) (d bool)) -> i64 (h (if c x (if d x 0)))) (def top () -> i64 (good 5 t t))"),
		alCat(sink, " (def hf ((f (fn () i64))) -> i64 0)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let ((f (if c (lambda () x) (lambda () 0)))) (hf f))) (def top () -> i64 (good 5 t))"),
		alCat(sink, " (def (good (b Sh)) ((x b) (c bool)) -> b (let (((u (or b str)) (if c x \"s\"))) (if (stringp u) x u)))", " (def top () -> i64 (good 5 t))"),
		alCat(sink, " (type Pz (i64 b (> b 0))) (def h ((v Pz)) -> i64 v)", " (def (good (b Sh)) ((x b)) -> i64 (h 1)) (def top () -> i64 (good 5))"),
		alCat(sink, " (def h ((v i64)) -> i64 v) (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((u any) (if c x 0))) (h u))) (def top () -> i64 (good 5 t))"),
		alCat(sink, " (def (good (b Sh)) ((x b)) -> (list (list i64)) (list (list x) (list 0))) (def top () -> i64 (len (good 5)))"),
		alCat(sink, " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((f (fn () i64)) (with-arena (if c (lambda () x) (lambda () 0))))) 0)) (def top () -> i64 (good 5 t))"),
		alCat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (good (b Sh)) ((x b)) -> i64 (hli (list x (mod 5 2)))) (def top () -> i64 (good 5))"),
	}
}

