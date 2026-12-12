// [Alien pure view (go) | 175 fns, 0 structs | 0 effectful]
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

// Tests whether an ASCII byte is a valid leading character for a module name segment (`A-Z`, `a-z`, `_`).
func xaModAlphaP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || alEqual(c, 95))
}

// Tests whether an ASCII byte is valid after the first character of a module name segment (alphanumeric, `_`, `-`).
func xaModRestP(c any) any {
	return alOr(xaModAlphaP(c), func() any { return (((c >= 48) && (c <= 57)) || alEqual(c, 45)) })
}

// Tail-recursive character check over positions `1..n-1` of a single module name or alias segment.
func xaModValidSegLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaModRestP(alAt(s, i))) {
		return xaModValidSegLoop(s, (i + 1), n)
	} else {
		return nil
	}
}

// Validates a single module alias segment (1–64 chars, leading alpha/underscore, rest alphanumeric/`_`/`-`).
func xaModValidSegP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd(
						(alLen(s) <= 64),
						func() any {
							return alAnd(xaModAlphaP(alAt(s, 0)), func() any { return xaModValidSegLoop(s, 1, alLen(s)) })
						},
					)
				},
			)
		},
	)
}

// Tail-recursive validator for dotted module names ensuring 1–8 non-empty valid segments separated by `.`.
func xaModValidNameLoop(s any, i any, n any, dotstart any, segCnt any) any {
	if (i >= n) {
		return ((i > dotstart) && (segCnt <= 8))
	} else {
		c := alAt(s, i)
		if alEqual(c, 46) {
			if (alEqual(i, dotstart) || (segCnt >= 8)) {
				return nil
			} else {
				return xaModValidNameLoop(s, (i + 1), n, (i + 1), (segCnt + 1))
			}
		} else if alEqual(i, dotstart) {
			if alTruthy(xaModAlphaP(c)) {
				return xaModValidNameLoop(s, (i + 1), n, dotstart, segCnt)
			} else {
				return nil
			}
		} else if alTruthy(xaModRestP(c)) {
			return xaModValidNameLoop(s, (i + 1), n, dotstart, segCnt)
		} else {
			return nil
		}
	}
}

// Validates a module name string (1–64 chars, 1–8 dot-separated identifier segments).
func xaModValidNameP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd((alLen(s) <= 64), func() any { return xaModValidNameLoop(s, 0, alLen(s), 0, 1) })
				},
			)
		},
	)
}

// Tail-recursively locates the last `/` byte index in a symbol name (or `-1` if unqualified).
func xaModLastSlash(s any, i any, last any) any {
	if (i >= alLen(s)) {
		return last
	} else {
		return xaModLastSlash(
			s,
			(i + 1),
			func() any { if alEqual(alAt(s, i), 47) { return i }; return last }(),
		)
	}
}

// Fast-path scan checking whether top-level forms contain any `module` or `import` declarations.
func xaModHasFormsP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") || alEqual(hn, "import")) {
				return true
			} else {
				return xaModHasFormsP(alTail(forms))
			}
		} else {
			return xaModHasFormsP(alTail(forms))
		}
	}
}

// Validates that a declared or exported identifier is a symbol without `/` and returns its lowercased name.
func xaModCheckNoSlashSym(sym any, what any) any {
	if (symbolp(sym) == nil) {
		panic(alCat("Module error: expected identifier for ", what))
	} else {
		s := alStr(sym)
		if (stringFind(s, "/", 0) >= 0) {
			panic(alCat("Module error: identifier cannot contain '/': ", s))
		} else {
			return stringDowncase(s)
		}
	}
}

// Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
func xaModTraitDeclName(f any, mname any) any {
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	if (pairp(hdr) && symbolp(alHead(hdr))) {
		return xaModCheckNoSlashSym(alHead(hdr), alCat("trait in module ", mname))
	} else {
		panic(alCat("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...) in module ", mname))
	}
}

// Recognizes a Wave-T11 default method entry of a trait body, `(def le ((x a) (y a)) -> bool ...)` (also
// spelled `defun`), whose member name is its second element and not its head. A trait method is always a
// member of the trait, so the private `def-` and `defun-local` heads are not default method entries and
// `xa-tr-chk-trait-entry` rejects a trait that uses one.
func xaModTraitDefEntryP(m any) any {
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				symbolp(alHead(m)),
				func() any {
					return alAnd(
						(!(alHead(m) == nil)),
						func() any {
							return alAnd(
								xaTrTraitDefHeadP(stringDowncase(alStr(alHead(m)))),
								func() any {
									return (pairp(alTail(m)) && symbolp(nth(1, m)) && (!(nth(1, m) == nil)))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Lowercase method names a module trait declares, each a member of the module callable as `m/<method>`; a
// default method contributes its own name (`le`), never the `def` head that introduces it, so a defaulted
// method is exported, kept private and imported exactly as a declared one is. The `:super` clause and its
// operand name no method and are skipped; a malformed method is left for the trait validator to report.
func xaModTraitMethodNames(ms any, mname any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrSuperKwP(alHead(ms))) {
		return xaModTraitMethodNames(
			func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
			mname,
			acc,
		)
	} else {
		m := alHead(ms)
		_pv := xaTrChkTraitEntry(m, alCat("in module ", mname))
		mh := func() any {
			if alTruthy(xaModTraitDefEntryP(m)) {
				return nth(1, m)
			} else if alTruthy(xaTrmpAssocEntryP(m)) {
				return xaNthSafe(1, m)
			} else if pairp(m) {
				return alHead(m)
			} else {
				return nil
			}
		}()
		return xaModTraitMethodNames(
			alTail(ms),
			mname,
			func() any { if (symbolp(mh) && (!(mh == nil))) { return alCons(xaModCheckNoSlashSym(mh, alCat("trait method in module ", mname)), acc) }; return acc }(),
		)
	}
}

// Registers a module trait and its methods in the module definition table, so they are qualified, exported,
// kept private and imported exactly as the module's functions and types are.
func xaModAddTraitDefs(names any, defmap any) any {
	if (names == nil) {
		return defmap
	} else {
		return xaModAddTraitDefs(alTail(names), xaAvlPut(alHead(names), true, defmap))
	}
}

// Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
func xaModTraitExpMap(body any, mname any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "trait") &&
			pairp(alTail(f))) {
			return xaModTraitExpMap(
				alTail(body),
				mname,
				xaAvlPut(
					xaModTraitDeclName(f, mname),
					xaModTraitMethodNames(alTail(alTail(f)), mname, nil),
					acc,
				),
			)
		} else {
			return xaModTraitExpMap(alTail(body), mname, acc)
		}
	}
}

// Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
// declares, while an unexported trait and its methods stay private to the module.
func xaModAddTraitExports(exps any, tmap any, acc any) any {
	if (exps == nil) {
		return reverse(acc)
	} else {
		e := alHead(exps)
		hit := xaAvlGet(e, tmap)
		nacc := func() any { if (hit == nil) { return alCons(e, acc) }; return xaRevPrepend(alTail(hit), alCons(e, acc)) }()
		return xaModAddTraitExports(alTail(exps), tmap, nacc)
	}
}

// Registers generated `<struct>-<field>` and `<struct>-with-<field>` names in a module's definition table, stopping
// at an improper tail so the field validator (not a car of a non-pair) reports a malformed field list.
func xaModAddStructDefs(nstr any, fields any, defmap any) any {
	if (!pairp(fields)) {
		return defmap
	} else {
		fnm := stringDowncase(alStr(xaMacFieldName(alHead(fields))))
		__th_1 := defmap
		__th_2 := xaAvlPut(alCat(nstr, alCat("-", fnm)), true, __th_1)
		__th_3 := xaAvlPut(alCat(nstr, alCat("-with-", fnm)), true, __th_2)
		return xaModAddStructDefs(nstr, alTail(fields), __th_3)
	}
}

// Registers generated `<variant>-<field>` accessor names in a module's definition table, stopping at an improper
// tail so the post-expansion variant validator reports the malformed spec.
func xaModAddDataVarDefs(vname any, fspecs any, defmap any) any {
	if (!pairp(fspecs)) {
		return defmap
	} else {
		fnm := stringDowncase(alStr(xaMacFieldName(alHead(fspecs))))
		return xaModAddDataVarDefs(
			vname,
			alTail(fspecs),
			xaAvlPut(alCat(vname, alCat("-", fnm)), true, defmap),
		)
	}
}

// Registers ADT variant constructors, `<variant>-p` predicates, field accessors, and nullary/ctor tags for a module,
// rejecting a `/` in a variant or field name (an improper variant list is left to the post-expansion `data` validator).
func xaModAddDataVars(tname any, vars any, defmap any, adtset any, mname any) any {
	if (!pairp(vars)) {
		return alCons(defmap, adtset)
	} else {
		v := alHead(vars)
		vsym := func() any {
			if symbolp(v) {
				return v
			} else if pairp(v) {
				return alHead(v)
			} else {
				return nil
			}
		}()
		vn := xaModCheckNoSlashSym(vsym, alCat("variant of ", tname))
		fspecs := func() any { if symbolp(v) { return nil }; return alTail(v) }()
		_fchk := xaModChkNoSlashNames(fspecs)
		d1 := xaAvlPut(vn, true, xaAvlPut(alCat(vn, "-p"), true, defmap))
		d2 := xaModAddDataVarDefs(vn, fspecs, d1)
		a1 := xaAvlPut(
			vn,
			func() any { if (fspecs == nil) { return alSym("nullary") }; return alSym("ctor") }(),
			adtset,
		)
		return xaModAddDataVars(tname, alTail(vars), d2, a1, mname)
	}
}

// Collects and validates bare symbol names from an `(export ...)` declaration inside a module.
func xaModAddExportsLoop(syms any, mname any, exps any) any {
	if (syms == nil) {
		return exps
	} else {
		nm := xaModCheckNoSlashSym(alHead(syms), alCat("export in module ", mname))
		return xaModAddExportsLoop(alTail(syms), mname, alCons(nm, exps))
	}
}

// Prescans a module body to seed `typmap` with all declared struct, data, and type alias arities so single-field structs resolve forward type references.
func xaModPrescanTypes(body any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				hinfo := xaParseTypeHdr(nth(1, f), "Type error")
				tn := nth(0, hinfo)
				return xaModPrescanTypes(alTail(body), xaAvlPut(tn, nth(1, hinfo), acc))
			} else {
				return xaModPrescanTypes(alTail(body), acc)
			}
		} else {
			return xaModPrescanTypes(alTail(body), acc)
		}
	}
}

// Rejects a module-level `type`/`struct`/`data` name that is empty, starts with `!`, or is a builtin type name
// (`i64`, `str`, `t`, `any`, ...): flattening would rebind it to `<mod>/<name>` in every importer's annotations.
func xaModChkTypeName(tname any, mname any) any {
	if (alEqual(alLen(tname), 0) || alEqual(alAt(tname, 0), 33) || alTruthy(xaBuiltinTypeNameP(tname))) {
		panic(alCat("Module error: cannot define builtin type name ", alCat(tname, alCat(" in module ", mname))))
	} else {
		return true
	}
}

// Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
func xaModSymListLen(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if (pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!(alEq(alHead(xs), true)))) {
		return xaModSymListLen(alTail(xs), (acc + 1))
	} else {
		return -1
	}
}

// Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
func xaModTryTypeHdr(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
		return alCons(stringDowncase(alStr(hdr)), 0)
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil)) && (!(alEq(alHead(hdr), true)))) {
		n := xaModSymListLen(alTail(hdr), 0)
		if (n >= 0) {
			return alCons(stringDowncase(alStr(alHead(hdr))), n)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
func xaModPrescanTypesSafe(body any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				hi := xaModTryTypeHdr(nth(1, f))
				if (hi == nil) {
					return xaModPrescanTypesSafe(alTail(body), acc)
				} else {
					return xaModPrescanTypesSafe(alTail(body), xaAvlPut(alHead(hi), alTail(hi), acc))
				}
			} else {
				return xaModPrescanTypesSafe(alTail(body), acc)
			}
		} else {
			return xaModPrescanTypesSafe(alTail(body), acc)
		}
	}
}

// Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
func xaModPrescanExpSyms(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else if (pairp(syms) && symbolp(alHead(syms))) {
		return xaModPrescanExpSyms(alTail(syms), xaAvlPut(stringDowncase(alStr(alHead(syms))), true, acc))
	} else if pairp(syms) {
		return xaModPrescanExpSyms(alTail(syms), acc)
	} else {
		return acc
	}
}

// Walks a module body collecting all declared export names into an AVL set.
func xaModPrescanModExports(body any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "export")) {
			return xaModPrescanModExports(alTail(body), xaModPrescanExpSyms(alTail(f), acc))
		} else {
			return xaModPrescanModExports(alTail(body), acc)
		}
	}
}

// Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
func xaModFilterExpTypes(ks any, typmap any, expset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (!(xaSbHasP(k, expset) == nil)) {
			return xaModFilterExpTypes(alTail(ks), typmap, expset, xaAvlPut(k, alTail(xaAvlGet(k, typmap)), acc))
		} else {
			return xaModFilterExpTypes(alTail(ks), typmap, expset, acc)
		}
	}
}

// Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
func xaModPrescanModExptyps(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			alTruthy(xaProperListP(f))) {
			mname := stringDowncase(alStr(nth(1, f)))
			if (alTruthy(xaModValidNameP(mname)) && (xaAvlGet(mname, acc) == nil)) {
				body := alTail(alTail(f))
				typs := xaModPrescanTypesSafe(body, nil)
				exps := xaModPrescanModExports(body, nil)
				exptyps := xaModFilterExpTypes(xaAvlKeysStk([]any{typs}, nil), typs, exps, nil)
				return xaModPrescanModExptyps(alTail(forms), xaAvlPut(mname, exptyps, acc))
			} else {
				return xaModPrescanModExptyps(alTail(forms), acc)
			}
		} else {
			return xaModPrescanModExptyps(alTail(forms), acc)
		}
	}
}

// Non-throwing option scan for `(import mod ...)` returning `(has-as has-only onlyset)` for field-type hints.
func xaModScanImpOpts(opts any, hasas any, hasonly any, onlyset any) any {
	if (pairp(opts) == nil) {
		return []any{hasas, hasonly, onlyset}
	} else {
		kw := alHead(opts)
		if (!symbolp(kw)) {
			return []any{true, nil, nil}
		} else {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				if pairp(alTail(opts)) {
					return xaModScanImpOpts(alTail(alTail(opts)), true, hasonly, onlyset)
				} else {
					return []any{true, nil, nil}
				}
			} else if alEqual(ks, ":only") {
				if (pairp(alTail(opts)) && alTruthy(xaProperListP(nth(1, opts)))) {
					return xaModScanImpOpts(alTail(alTail(opts)), hasas, true, xaModPrescanExpSyms(nth(1, opts), onlyset))
				} else {
					return []any{true, nil, nil}
				}
			} else {
				return []any{true, nil, nil}
			}
		}
	}
}

// Copies exported type declarations from an unqualified imported module (optionally filtered by `:only`) into `stbl`.
func xaModPutImpTdecls(ks any, typmap any, hasonly any, onlyset any, stbl any) any {
	if (ks == nil) {
		return stbl
	} else {
		k := alHead(ks)
		if (alTruthy(hasonly) && (xaSbHasP(k, onlyset) == nil)) {
			return xaModPutImpTdecls(alTail(ks), typmap, hasonly, onlyset, stbl)
		} else {
			ar := alTail(xaAvlGet(k, typmap))
			return xaModPutImpTdecls(
				alTail(ks),
				typmap,
				hasonly,
				onlyset,
				xaAvlPut(alCat("__typ_decl:", k), []any{true, ar, nil}, stbl),
			)
		}
	}
}

// Updates a module body's field-type declaration table when an unqualified `(import mod ...)` brings types in scope.
func xaModScanImpDecls(impform any, modExptyps any, decls any) any {
	if (alTruthy(xaProperListP(impform)) && pairp(alTail(impform)) && symbolp(nth(1, impform))) {
		tname := stringDowncase(alStr(nth(1, impform)))
		mhit := xaAvlGet(tname, modExptyps)
		if (mhit == nil) {
			return decls
		} else {
			opts := xaModScanImpOpts(alTail(alTail(impform)), nil, nil, nil)
			hasas := nth(0, opts)
			hasonly := nth(1, opts)
			onlyset := nth(2, opts)
			exptyps := alTail(mhit)
			if alTruthy(hasas) {
				return decls
			} else {
				return xaModPutImpTdecls(xaAvlKeysStk([]any{exptyps}, nil), exptyps, hasonly, onlyset, decls)
			}
		}
	} else {
		return decls
	}
}

// Scans a `module` body to collect exports, local defs, type arities, and ADT constructors while forbidding
// nested modules and a `/` in a definition, type, trait, variant or field name.
func xaModScanBody(body any, mname any, exps any, defmap any, typmap any, adtset any, fieldDecls any, modExptyps any) any {
	if (body == nil) {
		return []any{reverse(exps), defmap, typmap, adtset}
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				panic("Module error: nested modules are not allowed")
			} else if alEqual(hn, "import") {
				return xaModScanBody(
					alTail(body),
					mname,
					exps,
					defmap,
					typmap,
					adtset,
					xaModScanImpDecls(f, modExptyps, fieldDecls),
					modExptyps,
				)
			} else if alEqual(hn, "export") {
				if (xaProperListP(f) == nil) {
					panic(alCat("Module error: invalid export form in module ", mname))
				} else {
					return xaModScanBody(
						alTail(body),
						mname,
						xaModAddExportsLoop(alTail(f), mname, exps),
						defmap,
						typmap,
						adtset,
						fieldDecls,
						modExptyps,
					)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				hdr := nth(1, f)
				nm := func() any {
					if pairp(hdr) {
						hi := xaParseFnHdr(hdr, "Function error")
						return xaModCheckNoSlashSym(alHead(hdr), alCat(hn, " in module ", mname))
					} else {
						return xaModCheckNoSlashSym(hdr, alCat(hn, " in module ", mname))
					}
				}()
				return xaModScanBody(
					alTail(body),
					mname,
					exps,
					xaAvlPut(nm, true, defmap),
					typmap,
					adtset,
					fieldDecls,
					modExptyps,
				)
			} else if alEqual(hn, "defmacro") {
				nm := xaModCheckNoSlashSym(nth(1, f), alCat(hn, " in module ", mname))
				return xaModScanBody(
					alTail(body),
					mname,
					exps,
					xaAvlPut(nm, true, defmap),
					typmap,
					adtset,
					fieldDecls,
					modExptyps,
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				if (pairp(alTail(f)) == nil) {
					panic(alCat("Module error: invalid struct in module ", mname))
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
					sname := nth(0, hinfo)
					_chk := func() any { if (stringFind(sname, "/", 0) >= 0) { return func() any { panic(alCat("Module error: struct name cannot contain '/': ", sname)) }() }; return true }()
					_bchk := xaModChkTypeName(sname, mname)
					_pchk := func() any { if alTruthy(xaProperListP(f)) { return true }; return func() any { panic("Struct error: malformed struct form") }() }()
					mp := xaSplitModPrefix(sname)
					tpset := xaStrListToAvl(nth(2, hinfo), nil)
					stbl := xaModPutTdecls(xaAvlKeysStk([]any{typmap}, nil), typmap, fieldDecls)
					fields := xaMacStructFieldsInWith(f, stbl, tpset)
					_fchk := xaModChkNoSlashNames(fields)
					d0 := xaAvlPut(
						sname,
						true,
						xaAvlPut(alCat("make-", sname), true, xaAvlPut(alCat(sname, "-p"), true, defmap)),
					)
					d1 := xaModAddStructDefs(sname, fields, d0)
					return xaModScanBody(
						alTail(body),
						mname,
						exps,
						d1,
						xaAvlPut(sname, nth(1, hinfo), typmap),
						adtset,
						fieldDecls,
						modExptyps,
					)
				}
			} else if alEqual(hn, "data") {
				if (pairp(alTail(f)) == nil) {
					panic(alCat("Module error: invalid data type in module ", mname))
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Data error")
					tname := nth(0, hinfo)
					_chk := func() any { if (stringFind(tname, "/", 0) >= 0) { return func() any { panic(alCat("Module error: data name cannot contain '/': ", tname)) }() }; return true }()
					_bchk := xaModChkTypeName(tname, mname)
					d0 := xaAvlPut(tname, true, xaAvlPut(alCat(tname, "-p"), true, defmap))
					res := xaModAddDataVars(tname, alTail(alTail(f)), d0, adtset, mname)
					return xaModScanBody(
						alTail(body),
						mname,
						exps,
						alHead(res),
						xaAvlPut(tname, nth(1, hinfo), typmap),
						alTail(res),
						fieldDecls,
						modExptyps,
					)
				}
			} else if alEqual(hn, "type") {
				if ((xaProperListP(f) == nil) || (!(alEqual(xaListLen(f), 3)))) {
					panic("Type error: expected (type Name Target)")
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Type error")
					tname := nth(0, hinfo)
					_chk := func() any { if (stringFind(tname, "/", 0) >= 0) { return func() any { panic(alCat("Module error: type alias name cannot contain '/': ", tname)) }() }; return true }()
					_bchk := xaModChkTypeName(tname, mname)
					return xaModScanBody(
						alTail(body),
						mname,
						exps,
						xaAvlPut(tname, true, defmap),
						xaAvlPut(tname, nth(1, hinfo), typmap),
						adtset,
						fieldDecls,
						modExptyps,
					)
				}
			} else if alEqual(hn, "trait") {
				return xaModScanBody(
					alTail(body),
					mname,
					exps,
					xaModAddTraitDefs(
						alCons(xaModTraitDeclName(f, mname), xaModTraitMethodNames(alTail(alTail(f)), mname, nil)),
						defmap,
					),
					xaTratModAssocTypes(f, typmap),
					adtset,
					fieldDecls,
					modExptyps,
				)
			} else {
				return xaModScanBody(alTail(body), mname, exps, defmap, typmap, adtset, fieldDecls, modExptyps)
			}
		} else {
			return xaModScanBody(alTail(body), mname, exps, defmap, typmap, adtset, fieldDecls, modExptyps)
		}
	}
}

// Verifies every symbol listed in `(export ...)` is actually defined in the module and builds its export AVL set.
func xaModVerifyExports(exps any, defmap any, mname any, acc any) any {
	if (exps == nil) {
		return acc
	} else {
		e := alHead(exps)
		if (xaSbHasP(e, defmap) == nil) {
			panic(alCat("Module error: exported symbol ", alCat(e, alCat(" is not defined in module ", mname))))
		} else {
			return xaModVerifyExports(alTail(exps), defmap, mname, xaAvlPut(e, true, acc))
		}
	}
}

// Collects the set of `defmacro` names defined inside a module body for import-clash and hygiene checks.
func xaModMacroNames(body any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "defmacro") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f))) {
			return xaModMacroNames(alTail(body), xaAvlPut(stringDowncase(alStr(nth(1, f))), true, acc))
		} else {
			return xaModMacroNames(alTail(body), acc)
		}
	}
}

// Pass 1 of module expansion: registers all module interfaces (exports/defs/types/ADTs/macros) and top-level symbols.
func xaModCollectLoop(forms any, modmap any, topdefs any, toptypes any, topadt any, globalDecls any, modExptyps any) any {
	if (forms == nil) {
		return []any{modmap, topdefs, toptypes, topadt}
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				if ((xaProperListP(f) == nil) || (pairp(alTail(f)) == nil) || (symbolp(nth(1, f)) == nil)) {
					panic("Module error: expected (module name ...)")
				} else {
					mname := stringDowncase(alStr(nth(1, f)))
					if (xaModValidNameP(mname) == nil) {
						panic(alCat("Module error: invalid module name ", alStr(nth(1, f))))
					} else if (!(xaSbHasP(mname, modmap) == nil)) {
						panic(alCat("Module error: duplicate module ", mname))
					} else {
						pretyps := xaModPrescanTypes(alTail(alTail(f)), nil)
						sc := xaModScanBody(alTail(alTail(f)), mname, nil, nil, pretyps, nil, globalDecls, modExptyps)
						exps := xaModAddTraitExports(nth(0, sc), xaModTraitExpMap(alTail(alTail(f)), mname, nil), nil)
						defmap := nth(1, sc)
						typmap := nth(2, sc)
						adtset := nth(3, sc)
						expmap := xaModVerifyExports(exps, defmap, mname, nil)
						mrec := []any{expmap, defmap, typmap, adtset, xaModMacroNames(alTail(alTail(f)), nil)}
						return xaModCollectLoop(
							alTail(forms),
							xaAvlPut(mname, mrec, modmap),
							topdefs,
							toptypes,
							topadt,
							globalDecls,
							modExptyps,
						)
					}
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				hdr := nth(1, f)
				nm := func() any {
					if pairp(hdr) {
						hi := xaParseFnHdr(hdr, "Function error")
						return xaModCheckNoSlashSym(alHead(hdr), hn)
					} else {
						return xaModCheckNoSlashSym(hdr, hn)
					}
				}()
				return xaModCollectLoop(
					alTail(forms),
					modmap,
					xaAvlPut(nm, true, topdefs),
					toptypes,
					topadt,
					globalDecls,
					modExptyps,
				)
			} else if alEqual(hn, "defmacro") {
				nm := xaModCheckNoSlashSym(nth(1, f), hn)
				return xaModCollectLoop(
					alTail(forms),
					modmap,
					xaAvlPut(nm, true, topdefs),
					toptypes,
					topadt,
					globalDecls,
					modExptyps,
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sname := nth(0, hinfo)
				_chk := func() any { if (stringFind(sname, "/", 0) >= 0) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", sname)) }() }; return true }()
				return xaModCollectLoop(
					alTail(forms),
					modmap,
					topdefs,
					xaAvlPut(sname, nth(1, hinfo), toptypes),
					topadt,
					globalDecls,
					modExptyps,
				)
			} else if alEqual(hn, "data") {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tname := nth(0, hinfo)
				_chk := func() any { if (stringFind(tname, "/", 0) >= 0) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", tname)) }() }; return true }()
				res := xaModAddDataVars(tname, alTail(alTail(f)), topdefs, topadt, "")
				return xaModCollectLoop(
					alTail(forms),
					modmap,
					alHead(res),
					xaAvlPut(tname, nth(1, hinfo), toptypes),
					alTail(res),
					globalDecls,
					modExptyps,
				)
			} else if alEqual(hn, "type") {
				if ((xaProperListP(f) == nil) || (!(alEqual(xaListLen(f), 3)))) {
					panic("Type error: expected (type Name Target)")
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Type error")
					tname := nth(0, hinfo)
					_chk := func() any { if (stringFind(tname, "/", 0) >= 0) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", tname)) }() }; return true }()
					return xaModCollectLoop(
						alTail(forms),
						modmap,
						topdefs,
						xaAvlPut(tname, nth(1, hinfo), toptypes),
						topadt,
						globalDecls,
						modExptyps,
					)
				}
			} else {
				return xaModCollectLoop(alTail(forms), modmap, topdefs, toptypes, topadt, globalDecls, modExptyps)
			}
		} else {
			return xaModCollectLoop(alTail(forms), modmap, topdefs, toptypes, topadt, globalDecls, modExptyps)
		}
	}
}

// Validates an `:only (...)` import list against the target module's export table.
func xaModParseOnlyList(syms any, tname any, expmap any, onlyset any) any {
	if (syms == nil) {
		return onlyset
	} else {
		s := xaModCheckNoSlashSym(alHead(syms), alCat(":only import of ", tname))
		if (xaSbHasP(s, expmap) == nil) {
			panic(alCat("Module error: symbol ", alCat(s, alCat(" is not exported by module ", tname))))
		} else {
			return xaModParseOnlyList(alTail(syms), tname, expmap, xaAvlPut(s, true, onlyset))
		}
	}
}

// Parses `:as <alias>` and `:only (...)` clauses on an `(import ...)` declaration, rejecting duplicates or
// unknown options.
func xaModParseImpOpts(opts any, tname any, expmap any, alias any, onlyset any, hasonly any) any {
	if (opts == nil) {
		return []any{alias, onlyset, hasonly}
	} else {
		kw := alHead(opts)
		if (symbolp(kw) == nil) {
			panic(alCat("Module error: invalid import option in import of ", tname))
		} else {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				if (!(alias == nil)) {
					panic(alCat("Module error: duplicate :as option in import of ", tname))
				} else if ((pairp(alTail(opts)) == nil) || (symbolp(nth(1, opts)) == nil)) {
					panic(alCat("Module error: invalid :as option in import of ", tname))
				} else {
					al := stringDowncase(alStr(nth(1, opts)))
					if (xaModValidSegP(al) == nil) {
						panic(alCat("Module error: invalid import alias ", alStr(nth(1, opts))))
					} else {
						return xaModParseImpOpts(alTail(alTail(opts)), tname, expmap, al, onlyset, hasonly)
					}
				}
			} else if alEqual(ks, ":only") {
				if (alTruthy(hasonly) || (pairp(alTail(opts)) == nil) || (xaProperListP(nth(1, opts)) == nil)) {
					panic(alCat("Module error: invalid :only option in import of ", tname))
				} else {
					os := xaModParseOnlyList(nth(1, opts), tname, expmap, nil)
					return xaModParseImpOpts(alTail(alTail(opts)), tname, expmap, alias, os, true)
				}
			} else {
				panic(alCat("Module error: unknown import option ", ks))
			}
		}
	}
}

// Binds unqualified imported names, rejecting conflicts with module-local or top-level definitions (deferred in
// isolated Phase-1 XIF discovery where an unknown sibling type may still be provisional), imported macros, or
// other imports.
func xaModBindUnqualKeys(keys any, tname any, curmod any, localdefs any, unqual any, macset any, partial any) any {
	if (keys == nil) {
		return unqual
	} else {
		k := alHead(keys)
		if ((partial == nil) && (!(curmod == nil)) && (!(xaSbHasP(k, localdefs) == nil))) {
			panic(alCat("Module error: ambiguous import of ", alCat(k, alCat(" conflicts with local definition in ", curmod))))
		} else {
			_mclash := func() any {
				if ((!(partial == nil)) || (!(curmod == nil)) || (xaSbHasP(k, localdefs) == nil)) {
					return true
				} else if (!(xaSbHasP(k, macset) == nil)) {
					panic(alCat("Module error: local definition of ", alCat(k, alCat(" conflicts with imported macro ", alCat(tname, alCat("/", k))))))
				} else {
					panic(alCat("Module error: top-level definition of ", alCat(k, alCat(" conflicts with imported ", alCat(tname, alCat("/", k))))))
				}
			}()
			prev := xaAvlGet(k, unqual)
			nq := alCat(tname, alCat("/", k))
			if ((!(prev == nil)) && (!(alEqual(alTail(alTail(prev)), nq)))) {
				panic(alCat("Module error: ambiguous unqualified import of ", alCat(k, alCat(" from ", alCat(alHead(alTail(prev)), alCat(" and ", tname))))))
			} else {
				return xaModBindUnqualKeys(
					alTail(keys),
					tname,
					curmod,
					localdefs,
					xaAvlPut(k, alCons(tname, nq), unqual),
					macset,
					partial,
				)
			}
		}
	}
}

// Copies all keys from an AVL set `ks` into `dst` (used to union repeated `:as` `:only` import sets).
func xaModAvlUnion(ks any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaModAvlUnion(alTail(ks), xaAvlPut(alHead(ks), true, dst))
	}
}

// Parses `:as <alias>` and `:only (...)` options on a deferred Phase-1 sibling `(import ...)` without validating export membership yet.
func xaModParseDeferredImpOpts(opts any, tname any, alias any, hasonly any) any {
	if (opts == nil) {
		return alias
	} else {
		kw := alHead(opts)
		if (symbolp(kw) == nil) {
			panic(alCat("Module error: invalid import option in import of ", tname))
		} else {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				if (!(alias == nil)) {
					panic(alCat("Module error: duplicate :as option in import of ", tname))
				} else if ((pairp(alTail(opts)) == nil) || (symbolp(nth(1, opts)) == nil)) {
					panic(alCat("Module error: invalid :as option in import of ", tname))
				} else {
					al := stringDowncase(alStr(nth(1, opts)))
					if (xaModValidSegP(al) == nil) {
						panic(alCat("Module error: invalid import alias ", alStr(nth(1, opts))))
					} else {
						return xaModParseDeferredImpOpts(alTail(alTail(opts)), tname, al, hasonly)
					}
				}
			} else if alEqual(ks, ":only") {
				if (alTruthy(hasonly) || (pairp(alTail(opts)) == nil) || (xaProperListP(nth(1, opts)) == nil)) {
					panic(alCat("Module error: invalid :only option in import of ", tname))
				} else {
					return xaModParseDeferredImpOpts(alTail(alTail(opts)), tname, alias, true)
				}
			} else {
				panic(alCat("Module error: unknown import option ", ks))
			}
		}
	}
}

// Processes one `(import mod [:as alias] [:only ...])` form, validating module existence and updating
// alias/unqualified maps.
func xaModProcessImport(impform any, curmod any, localdefs any, unqual any, aliases any, modmap any, partial any) any {
	if ((xaProperListP(impform) == nil) ||
		(pairp(alTail(impform)) == nil) ||
		(symbolp(nth(1, impform)) == nil)) {
		panic("Module error: invalid import declaration")
	} else {
		tname := stringDowncase(alStr(nth(1, impform)))
		if (xaModValidNameP(tname) == nil) {
			panic(alCat("Module error: invalid module name ", alStr(nth(1, impform))))
		} else if ((!(curmod == nil)) && alEqual(tname, curmod)) {
			panic(alCat("Module error: module cannot import itself: ", curmod))
		} else {
			mhit := xaAvlGet(tname, modmap)
			if (mhit == nil) {
				if (partial == nil) {
					panic(alCat("Module error: unknown module ", tname))
				} else {
					alias := xaModParseDeferredImpOpts(alTail(alTail(impform)), tname, nil, nil)
					apfx := func() any { if (alias == nil) { return tname }; return alias }()
					aprev := xaAvlGet(apfx, aliases)
					if ((!(aprev == nil)) && (!(alEqual(alHead(alTail(aprev)), tname)))) {
						panic(alCat("Module error: duplicate import alias ", apfx))
					} else {
						return alCons(unqual, xaAvlPut(apfx, []any{tname, nil, nil, true}, aliases))
					}
				}
			} else {
				mrec := alTail(mhit)
				expmap := nth(0, mrec)
				opts := xaModParseImpOpts(alTail(alTail(impform)), tname, expmap, nil, nil, nil)
				alias := nth(0, opts)
				onlyset := nth(1, opts)
				hasonly := nth(2, opts)
				allowed := func() any { if alTruthy(hasonly) { return onlyset }; return expmap }()
				qallowed := func() any { if (alias == nil) { return expmap }; return allowed }()
				apfx := func() any { if (alias == nil) { return tname }; return alias }()
				aprev := xaAvlGet(apfx, aliases)
				if ((!(aprev == nil)) && (!(alEqual(alHead(alTail(aprev)), tname)))) {
					panic(alCat("Module error: duplicate import alias ", apfx))
				} else {
					mqallowed := func() any { if (aprev == nil) { return qallowed }; return xaModAvlUnion(xaAvlKeysStk([]any{nth(1, alTail(aprev))}, nil), qallowed) }()
					naliases := xaAvlPut(apfx, []any{tname, mqallowed, expmap}, aliases)
					if (alias == nil) {
						keys := xaAvlKeysStk([]any{allowed}, nil)
						nunqual := xaModBindUnqualKeys(keys, tname, curmod, localdefs, unqual, nth(4, mrec), partial)
						return alCons(nunqual, naliases)
					} else {
						return alCons(unqual, naliases)
					}
				}
			}
		}
	}
}

// Tests whether a module exports a declared `struct` or `data` type of the given name.
func xaModIsExportedTypeP(tmod any, nm any, modmap any) any {
	mhit := xaAvlGet(tmod, modmap)
	if (mhit == nil) {
		return nil
	} else {
		mrec := alTail(mhit)
		return ((!(xaSbHasP(nm, nth(0, mrec)) == nil)) && (!(xaSbHasP(nm, nth(2, mrec)) == nil)))
	}
}

// Looks up the generic type-parameter arity of an exported type in another module, or nil if not exported.
func xaModExportedTypeArity(tmod any, nm any, modmap any) any {
	mhit := xaAvlGet(tmod, modmap)
	if (mhit == nil) {
		return nil
	} else {
		mrec := alTail(mhit)
		if (xaSbHasP(nm, nth(0, mrec)) == nil) {
			return nil
		} else {
			thit := xaAvlGet(nm, nth(2, mrec))
			if (thit == nil) {
				return nil
			} else {
				return alTail(thit)
			}
		}
	}
}

// Tests whether a name is recorded as a nullary ADT variant constructor in an `adtset` table.
func xaModIsNullaryAdtP(nm any, adtset any) any {
	hit := xaAvlGet(nm, adtset)
	return ((!(hit == nil)) && alEq(alTail(hit), alSym("nullary")))
}

// Checks whether an unqualified name resolves to a local or imported nullary ADT variant (rather than a
// pattern variable).
func xaModIsAdtCtorP(nm any, unqual any, env any) any {
	curmod := nth(0, env)
	adtset := nth(3, env)
	modmap := nth(6, env)
	if ((!(curmod == nil)) && alTruthy(xaModIsNullaryAdtP(nm, adtset))) {
		return true
	} else {
		uhit := xaAvlGet(nm, unqual)
		if (uhit == nil) {
			return nil
		} else {
			tmod := alHead(alTail(uhit))
			mhit := xaAvlGet(tmod, modmap)
			if (mhit == nil) {
				return nil
			} else {
				mrec := alTail(mhit)
				return alAnd(
					(!(xaSbHasP(nm, nth(0, mrec)) == nil)),
					func() any {
						return xaModIsNullaryAdtP(nm, nth(3, mrec))
					},
				)
			}
		}
	}
}

// Resolves and qualifies a symbol reference (value or type) against lexical scope, aliases, local defs, and imports.
func xaModRwSym(s any, lex any, istype any, env any) any {
	if (symbolp(s) == nil) {
		return s
	} else {
		nm := stringDowncase(alStr(s))
		if (alEqual(nm, "/") || alEqual(nm, "fx/") || alEqual(nm, "f64/")) {
			return s
		} else if ((istype == nil) && (!(xaSbHasP(nm, lex) == nil))) {
			return s
		} else if (alTruthy(istype) && (!(xaSbHasP(nm, lex) == nil))) {
			return s
		} else {
			curmod := nth(0, env)
			defmap := nth(1, env)
			typmap := nth(2, env)
			unqual := nth(4, env)
			aliases := nth(5, env)
			modmap := nth(6, env)
			sl := xaModLastSlash(nm, 0, -1)
			if (sl >= 0) {
				pfx := alSub(nm, 0, sl)
				mem := alSub(nm, (sl + 1), alLen(nm))
				if (alEqual(alLen(pfx), 0) || alEqual(alLen(mem), 0)) {
					panic(alCat("Module error: invalid qualified symbol ", nm))
				} else {
					ahit := xaAvlGet(pfx, aliases)
					if (ahit == nil) {
						mhit := xaAvlGet(pfx, modmap)
						if (mhit == nil) {
							panic(alCat("Module error: undefined alias ", alCat(pfx, alCat(" in ", nm))))
						} else if (xaSbHasP(mem, nth(0, alTail(mhit))) == nil) {
							panic(alCat("Module error: symbol ", alCat(mem, alCat(" is not exported by module ", pfx))))
						} else {
							panic(alCat("Module error: module ", alCat(pfx, alCat(" is not imported for ", nm))))
						}
					} else {
						rec := alTail(ahit)
						tm := nth(0, rec)
						if (pairp(alTail(alTail(alTail(rec)))) && alTruthy(nth(3, rec))) {
							return alSym(alCat(tm, alCat("/", mem)))
						} else if (xaSbHasP(mem, nth(2, rec)) == nil) {
							panic(alCat("Module error: symbol ", alCat(mem, alCat(" is not exported by module ", tm))))
						} else if (xaSbHasP(mem, nth(1, rec)) == nil) {
							panic(alCat("Module error: symbol ", alCat(mem, alCat(" is not imported from module ", tm))))
						} else {
							return alSym(alCat(tm, alCat("/", mem)))
						}
					}
				}
			} else if alTruthy(istype) {
				if ((!(curmod == nil)) && (!(xaSbHasP(nm, typmap) == nil))) {
					return alSym(alCat(curmod, alCat("/", nm)))
				} else {
					uhit := xaAvlGet(nm, unqual)
					if ((!(uhit == nil)) && alTruthy(xaModIsExportedTypeP(alHead(alTail(uhit)), nm, modmap))) {
						return alSym(alTail(alTail(uhit)))
					} else {
						return s
					}
				}
			} else if ((!(curmod == nil)) && (!(xaSbHasP(nm, defmap) == nil))) {
				return alSym(alCat(curmod, alCat("/", nm)))
			} else {
				uhit := xaAvlGet(nm, unqual)
				if (!(uhit == nil)) {
					return alSym(alTail(alTail(uhit)))
				} else {
					return s
				}
			}
		}
	}
}

// Explicit-stack helper qualifying all sub-expressions inside a compound type annotation during module rewriting.
func xaModRwTypeList(xs any, tpset any, env any, kstk any) any {
	if (xs == nil) {
		return xaModRwTypeCont(nil, tpset, env, kstk)
	} else {
		return xaModRwTypeEval(alHead(xs), tpset, env, alCons([]any{0, nil, alTail(xs)}, kstk))
	}
}

// Qualifies user-defined type names inside a type expression while preserving `!T` unique annotations and
// type parameters.
func xaModRwTypeEval(texpr any, tpset any, env any, kstk any) any {
	if symbolp(texpr) {
		s := alStr(texpr)
		if ((alLen(s) > 1) && (alEqual(alAt(s, 0), 33) || alEqual(alAt(s, 0), 38))) {
			return xaModRwTypeCont(xaNtModRwPrefixed(texpr, tpset, env), tpset, env, kstk)
		} else {
			return xaModRwTypeCont(xaModRwSym(texpr, tpset, true, env), tpset, env, kstk)
		}
	} else if (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		alEqual(stringDowncase(alStr(alHead(texpr))), "dyn") &&
		pairp(alTail(texpr)) &&
		(alTail(alTail(texpr)) == nil)) {
		return xaModRwTypeCont(
			[]any{alHead(texpr), xaModRwDynSpec(nth(1, texpr), tpset, env)},
			tpset,
			env,
			kstk,
		)
	} else if (pairp(texpr) && alTruthy(xaProperListP(texpr))) {
		return xaModRwTypeList(texpr, tpset, env, kstk)
	} else {
		return xaModRwTypeCont(texpr, tpset, env, kstk)
	}
}

// Qualifies a `dyn` spec (Wave-T18): the trait name resolves like an impl header's trait, and the argument
// types (effect arguments stay as written) through the type scope.
func xaModRwDynSpec(spec any, tpset any, env any) any {
	if symbolp(spec) {
		return xaModRwSym(spec, nil, nil, env)
	} else if (pairp(spec) && alTruthy(xaProperListP(spec)) && symbolp(alHead(spec))) {
		return alCons(xaModRwSym(alHead(spec), nil, nil, env), xaModRwTypeAll(alTail(spec), tpset, env, nil))
	} else {
		return spec
	}
}

// Continuation step of `xa-mod-rw-type-eval` rebuilding rewritten compound type lists.
func xaModRwTypeCont(val any, tpset any, env any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		ndone := alCons(val, nth(1, fr))
		todo := nth(2, fr)
		if (todo == nil) {
			return xaModRwTypeCont(reverse(ndone), tpset, env, rem)
		} else {
			return xaModRwTypeEval(alHead(todo), tpset, env, alCons([]any{0, ndone, alTail(todo)}, rem))
		}
	}
}

// Entry point qualifying module-scoped type references in a surface type annotation written outside any lexical
// scope (a top-level `type`, an `impl` header); a refinement spec's predicates see only its binder.
func xaModRwType(texpr any, tpset any, env any) any {
	return xaModRwTypeLex(texpr, tpset, env, nil)
}

// `xa-mod-rw-type` for an annotation written inside lexical scope `lex`: a refinement spec's predicates are qualified
// as expressions with `lex` and the spec binder in scope, so a predicate naming a parameter or enclosing local that
// shares a module helper's name keeps reading that local instead of becoming the helper. A spec is read through the
// nullable `(? T)` and multi-value `(values T ...)` wrappers, the field types of a `(record ...)` and the key and element
// types of a container the desugaring reads it through (`xa-mod-rw-wrap-types`, `xa-mod-rw-rec-items`,
// `xa-mod-ctr-type-p`): qualified there as a plain type, `(? (i64 p (pos-p p)))`, `(record (:port (i64 p (pos-p p))))`
// or `(vec (i64 p (pos-p p)))` left the module helper `pos-p` bare, unbound, or silently the top-level `pos-p` of the
// same name.
func xaModRwTypeLex(texpr any, tpset any, env any, lex any) any {
	if alTruthy(xaModWrapTypeP(texpr)) {
		return alCons(alHead(texpr), xaModRwWrapTypes(alTail(texpr), tpset, env, lex, nil))
	} else if alTruthy(xaRecTypeP(texpr)) {
		return alCons(alHead(texpr), xaModRwRecItems(alTail(texpr), tpset, env, lex, nil))
	} else if alTruthy(xaModCtrTypeP(texpr, env)) {
		return alCons(xaModRwTypeEval(alHead(texpr), tpset, env, nil), xaModRwWrapTypes(alTail(texpr), tpset, env, lex, nil))
	} else if alTruthy(xaModRspecShapeP(texpr)) {
		return xaModRwRtype(texpr, tpset, env, lex)
	} else {
		return xaModRwTypeEval(texpr, tpset, env, nil)
	}
}

// True for a container annotation whose key and element types may carry refinement specs (`xa-ref-ctr-parts`): a
// `list`, `vec`, `pvec` or `map` form, unique or length-indexed, whose head names no type the module sees.
func xaModCtrTypeP(texpr any, env any) any {
	return ((!(xaRefCtrParts(texpr, nil) == nil)) && (xaModTypeArity(alHead(texpr), env) == nil))
}

// True for a container annotation (`xa-mod-ctr-type-p`) whose key or element types reach an inline refinement spec
// (`xa-mod-rspec-kind` 2) through `(? T)` wrappers, inline record fields and nested containers, the leaves the element
// checks read (`xa-ref-spec-leaves`): `-> (vec (i64 p (> p (len result))))` is that container type, its spec reading
// `result`, while `-> (vec (non-empty result))` stays a `(T pred)` return.
func xaModCtrSpecP(texpr any, tpset any, env any) any {
	return alAnd(
		xaModCtrTypeP(texpr, env),
		func() any {
			return xaModSpecLeafP(alTail(texpr), tpset, env, 0)
		},
	)
}

// Worklist worker of `xa-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (nil past it).
func xaModSpecLeafP(stk any, tpset any, env any, n any) any {
	if ((pairp(stk) == nil) || (n > 4096)) {
		return nil
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(stk), 0))
		if (alTruthy(xaModRspecShapeP(u)) && alEqual(xaModRspecKind(u, tpset, env), 2)) {
			return true
		} else if alTruthy(xaRecTypeP(u)) {
			return xaModSpecLeafP(xaRefRecLeaves([]any{u}, alTail(stk)), tpset, env, (n + 1))
		} else if alTruthy(xaModCtrTypeP(u, env)) {
			return xaModSpecLeafP(xaAppendFast(alTail(u), alTail(stk)), tpset, env, (n + 1))
		} else {
			return xaModSpecLeafP(alTail(stk), tpset, env, (n + 1))
		}
	}
}

// Qualifies the items of a record type under lexical scope `lex`: the type of a `(:k T)` / `(:k :opt T)` field through
// `xa-mod-rw-type-lex`, and every other part (a key, the `:opt` marker, `&open` and its row, a malformed item) as a
// plain type, as before; an improper tail stays verbatim for the record validator.
func xaModRwRecItems(items any, tpset any, env any, lex any, acc any) any {
	if (pairp(items) == nil) {
		return xaRevPrepend(acc, items)
	} else {
		a := alHead(items)
		n := func() any { if (pairp(a) && alTruthy(xaProperListP(a))) { return xaListLen(a) }; return 0 }()
		return xaModRwRecItems(
			alTail(items),
			tpset,
			env,
			lex,
			alCons(func() any {
				if alEqual(n, 2) {
					return []any{xaModRwTypeEval(alHead(a), tpset, env, nil), xaModRwTypeLex(nth(1, a), tpset, env, lex)}
				} else if alEqual(n, 3) {
					return []any{
						xaModRwTypeEval(alHead(a), tpset, env, nil),
						xaModRwTypeEval(nth(1, a), tpset, env, nil),
						xaModRwTypeLex(nth(2, a), tpset, env, lex),
					}
				} else {
					return xaModRwTypeEval(a, tpset, env, nil)
				}
			}(), acc),
		)
	}
}

// Cheap shape gate for a Wave-T12 refinement spec `(Base binder pred ...)` (a symbol base, a symbol binder and only
// call-shaped predicates), so ordinary type annotations never pay for the module type-arity map.
func xaModRspecShapeP(texpr any) any {
	return alAnd(
		pairp(texpr),
		func() any {
			return alAnd(
				symbolp(alHead(texpr)),
				func() any {
					return alAnd(
						pairp(alTail(texpr)),
						func() any {
							return alAnd(
								symbolp(nth(1, texpr)),
								func() any {
									return alAnd(
										pairp(alTail(alTail(texpr))),
										func() any {
											return alAnd(xaProperListP(texpr), func() any { return xaRefPredsShapeP(alTail(alTail(texpr))) })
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

// Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
// as an EXPRESSION with `lex` and the binder in scope, so a predicate that calls a module function names that
// function's qualified symbol while a parameter or local of the same name stays the local (an empty scope rewrote
// `(def f ((lim i64) (y (i64 p (< p lim))))) ...)` to read the helper `m/lim`). A spec-shaped annotation that is not
// a refinement (a type application) is qualified as a plain type, exactly as before.
func xaModRwRtype(texpr any, tpset any, env any, lex any) any {
	if alEqual(xaModRspecKind(texpr, tpset, env), 2) {
		return alCons(xaModRwTypeEval(alHead(texpr), tpset, env, nil), alCons(nth(1, texpr), xaModRwExprs(alTail(alTail(texpr)), xaAvlPut(xaRefLow(nth(1, texpr)), true, lex), env)))
	} else {
		return xaModRwTypeEval(texpr, tpset, env, nil)
	}
}

// `xa-ref-spec-kind` of a spec-shaped module annotation, classified against every type the module sees: its own
// and unqualified imported types, the top-level types and an alias-qualified head, so `(Box2 Elem (vec Elem))` over
// a top-level or `:as`-imported two-parameter `Box2` stays a type application rather than a refinement of `Box2`.
// A qualified or `:as`-imported head of resolved arity 0 (`a/Even`, `ga/Even`) is put in the map as such: absent, it
// read as a non-atomic base, so a binder sharing any type's name (`p` beside `(struct P ...)`, `str`) turned the spec
// into a type application that qualified the binder or left the module helper unbound.
func xaModRspecKind(texpr any, tpset any, env any) any {
	ar := xaModTypeArity(alHead(texpr), env)
	top := xaNthSafe(12, env)
	if (numberp(ar) && (ar > 0)) {
		return 0
	} else {
		m := xaModMergeArities(xaAvlKeysStk([]any{top}, nil), top, xaModAllTypesEnv(env))
		return xaRefSpecKind(
			texpr,
			func() any { if alEqual(ar, 0) { return xaAvlPut(xaRefLow(alHead(texpr)), 0, m) }; return m }(),
			tpset,
		)
	}
}

// Adds each type arity of `src` that the module map `acc` does not already carry.
func xaModMergeArities(ks any, src any, acc any) any {
	if (ks == nil) {
		return acc
	} else if (!(xaAvlGet(alHead(ks), acc) == nil)) {
		return xaModMergeArities(alTail(ks), src, acc)
	} else {
		return xaModMergeArities(alTail(ks), src, xaAvlPut(alHead(ks), alTail(xaAvlGet(alHead(ks), src)), acc))
	}
}

// Lexical scope a field type's refinement predicates see: the field's own name, which the generated constructor,
// accessor and updater contracts all bind.
func xaModFieldLex(sp any) any {
	if (symbolp(alHead(sp)) && (!(alHead(sp) == nil))) {
		return xaAvlPut(xaRefLow(alHead(sp)), true, nil)
	} else {
		return nil
	}
}

// Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope, the
// binder the generated constructor, updater and accessor contracts read; every other spec tail stays verbatim.
func xaModRwFieldTail(sp any, env any) any {
	tl := alTail(alTail(sp))
	if (pairp(tl) &&
		(alTail(tl) == nil) &&
		pairp(alHead(tl)) &&
		symbolp(alHead(sp)) &&
		(!(alHead(sp) == nil))) {
		return []any{xaModRwExpr(alHead(tl), xaModFieldLex(sp), env)}
	} else {
		return tl
	}
}

// `xa-mtp-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder and
// has every predicate rewritten as template code with `sc` and the binder in scope, so a predicate calling a module
// helper is qualified like any other template call instead of staying a bare, unbound name. A spec is read through the
// `(? T)` and `(values T ...)` wrappers, the field types of a `(record ...)` (`xa-mtp-rec-items`) and a container's
// key and element types (`xa-mod-ctr-type-p`) too, unless a hole stands for part of the element list, and through each
// item after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xa-mtp-hole-items`): read as
// plain types, `(,ty (i64 p (pos-p p)) i64)` with `,ty` = `values`, a parameter, typed `let` or record field
// `(,ty (i64 p (pos-p p)))` called a top-level `pos-p` at the use site.
func xaMtpRtype(texpr any, tpset any, mlex any, env any, sc any) any {
	if (pairp(texpr) &&
		alTruthy(xaProperListP(texpr)) &&
		alTruthy(xaMtpHoleP(alHead(texpr))) &&
		alTruthy(xaMtpNoHoleTailP(alTail(texpr)))) {
		return alCons(xaMtpHole(alHead(texpr), mlex, env), xaMtpHoleItems(alTail(texpr), tpset, mlex, env, sc, nil))
	} else if (alTruthy(xaModWrapTypeP(texpr)) && alTruthy(xaMtpNoHoleTailP(alTail(texpr)))) {
		return alCons(alHead(texpr), xaMtpWrapTypes(alTail(texpr), tpset, mlex, env, sc, nil))
	} else if (alTruthy(xaRecTypeP(texpr)) &&
		alTruthy(xaProperListP(texpr)) &&
		alTruthy(xaMtpNoHoleTailP(alTail(texpr)))) {
		return alCons(alHead(texpr), xaMtpRecItems(alTail(texpr), tpset, mlex, env, sc, nil))
	} else if (alTruthy(xaModCtrTypeP(texpr, env)) && alTruthy(xaMtpNoHoleTailP(alTail(texpr)))) {
		return alCons(xaMtpType(alHead(texpr), tpset, mlex, env), xaMtpWrapTypes(alTail(texpr), tpset, mlex, env, sc, nil))
	} else if (alTruthy(xaModRspecShapeP(texpr)) && alEqual(xaModRspecKind(texpr, tpset, env), 2)) {
		return alCons(xaMtpType(alHead(texpr), tpset, mlex, env), alCons(nth(1, texpr), xaMtpList(alTail(alTail(texpr)), xaMtpBind(nth(1, texpr), sc), mlex, env, tpset)))
	} else {
		return xaMtpType(texpr, tpset, mlex, env)
	}
}

// Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
// `xa-mtp-rec-items` rewrites one (`,ty` may be `record`), any other item through `xa-mtp-rtype` under template scope
// `sc`.
func xaMtpHoleItems(items any, tpset any, mlex any, env any, sc any, acc any) any {
	if (pairp(items) == nil) {
		return reverse(acc)
	} else {
		a := alHead(items)
		return xaMtpHoleItems(
			alTail(items),
			tpset,
			mlex,
			env,
			sc,
			alCons(func() any { if (pairp(a) && alTruthy(xaProperListP(a)) && (!(xaRecKwName(alHead(a)) == nil))) { return alHead(xaMtpRecItems([]any{a}, tpset, mlex, env, sc, nil)) }; return xaMtpRtype(a, tpset, mlex, env, sc) }(), acc),
		)
	}
}

// Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xa-mtp-rtype` under
// template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
// template type, as before.
func xaMtpRecItems(items any, tpset any, mlex any, env any, sc any, acc any) any {
	if (pairp(items) == nil) {
		return reverse(acc)
	} else {
		a := alHead(items)
		n := func() any { if (pairp(a) && (xaMtpHoleP(a) == nil) && alTruthy(xaProperListP(a))) { return xaListLen(a) }; return 0 }()
		return xaMtpRecItems(
			alTail(items),
			tpset,
			mlex,
			env,
			sc,
			alCons(func() any {
				if alEqual(n, 2) {
					return []any{xaMtpType(alHead(a), tpset, mlex, env), xaMtpRtype(nth(1, a), tpset, mlex, env, sc)}
				} else if alEqual(n, 3) {
					return []any{
						xaMtpType(alHead(a), tpset, mlex, env),
						xaMtpType(nth(1, a), tpset, mlex, env),
						xaMtpRtype(nth(2, a), tpset, mlex, env, sc),
					}
				} else {
					return xaMtpType(a, tpset, mlex, env)
				}
			}(), acc),
		)
	}
}

// True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, through which the desugaring reads a
// refinement spec (`xa-ref-unwrap-opt`, `xa-ref-rw-values-slots`), as proper lists.
func xaModWrapTypeP(texpr any) any {
	return alAnd(
		pairp(texpr),
		func() any {
			return alAnd(
				xaProperListP(texpr),
				func() any {
					return alAnd(
						pairp(alTail(texpr)),
						func() any {
							return func() any {
								hs := xaRefLow2(alHead(texpr))
								return ((alEqual(hs, "?") && (alTail(alTail(texpr)) == nil)) || alEqual(hs, "values"))
							}()
						},
					)
				},
			)
		},
	)
}

// `xa-mod-rw-type-lex` over the elements of a type wrapper (`xa-mod-wrap-type-p`) under the same lexical scope.
func xaModRwWrapTypes(ts any, tpset any, env any, lex any, acc any) any {
	if (pairp(ts) == nil) {
		return reverse(acc)
	} else {
		return xaModRwWrapTypes(
			alTail(ts),
			tpset,
			env,
			lex,
			alCons(xaModRwTypeLex(alHead(ts), tpset, env, lex), acc),
		)
	}
}

// `xa-mtp-rtype` over the elements of a template type wrapper under the same template scope.
func xaMtpWrapTypes(ts any, tpset any, mlex any, env any, sc any, acc any) any {
	if (pairp(ts) == nil) {
		return reverse(acc)
	} else {
		return xaMtpWrapTypes(
			alTail(ts),
			tpset,
			mlex,
			env,
			sc,
			alCons(xaMtpRtype(alHead(ts), tpset, mlex, env, sc), acc),
		)
	}
}

// True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape that
// `xa-mtp-type` rewrites as one hole.
func xaMtpNoHoleTailP(xs any) any {
	if (pairp(xs) == nil) {
		return true
	} else if alTruthy(xaMtpHoleP(xs)) {
		return nil
	} else {
		return xaMtpNoHoleTailP(alTail(xs))
	}
}

// Explicit-stack pattern rewriter qualifying struct/ADT heads and nullary variants while collecting bound
// pattern variables (a bare top-level `else` head binds nothing; a nested `else` is a variable).
func xaModPatEval(pat any, headp any, env any, pvars any, kstk any) any {
	if ((headp == nil) && pairp(pat) && alTruthy(xaMpatRichP(pat))) {
		return xaModPatRich(pat, env, pvars, kstk)
	} else if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return xaModPatCont(pat, pvars, env, kstk)
	} else if symbolp(pat) {
		sn := stringDowncase(alStr(pat))
		if (alEqual(sn, "_") ||
			alEqual(sn, "nil") ||
			alEqual(sn, "t") ||
			(alEqual(sn, "else") && (kstk == nil))) {
			return xaModPatCont(pat, pvars, env, kstk)
		} else if alTruthy(headp) {
			return xaModPatCont(xaModRwSym(pat, nil, nil, env), pvars, env, kstk)
		} else if ((xaModLastSlash(sn, 0, -1) >= 0) || alTruthy(xaModIsAdtCtorP(sn, nth(4, env), env))) {
			return xaModPatCont(xaModRwSym(pat, nil, nil, env), pvars, env, kstk)
		} else if ((xaModIsNullaryAdtP(sn, nth(3, env)) == nil) &&
			(xaAvlGet(sn, nth(4, env)) == nil) &&
			alTruthy(xaModIsNullaryAdtP(sn, xaNthSafe(13, env)))) {
			return xaModPatCont(pat, pvars, env, kstk)
		} else {
			return xaModPatCont(pat, xaAvlPut(sn, true, pvars), env, kstk)
		}
	} else if (pairp(pat) == nil) {
		return xaModPatCont(pat, pvars, env, kstk)
	} else {
		hd := alHead(pat)
		if (symbolp(hd) == nil) {
			return xaModPatCont(pat, pvars, env, kstk)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaModPatCont(pat, pvars, env, kstk)
			} else if (xaProperListP(alTail(pat)) == nil) {
				panic(func() any { if alEqual(hn, "or") { return "match: invalid or pattern" }; return "match: invalid pattern list" }())
			} else {
				nhd := func() any { if (alEqual(hn, "cons") || alEqual(hn, "vec") || alEqual(hn, "list") || alEqual(hn, "or")) { return hd }; return xaModRwSym(hd, nil, nil, env) }()
				return xaModPatList(alTail(pat), env, pvars, alCons([]any{0, []any{nhd}}, kstk))
			}
		}
	}
}

// Rewrites a pattern holding record or type patterns: plain sub-patterns through `xa-mod-pat-eval`, types qualified
// as types, defaults as expressions in the enclosing scope `pvars`; keys stay literal and puns bind their key name.
func xaModPatRich(pat any, env any, pvars any, kstk any) any {
	r := xaModPatRichSlots(xaMpatPslotsFull(pat), env, pvars, pvars, nil)
	return xaModPatCont(xaMpatPfillFull(pat, alHead(r)), alTail(r), env, kstk)
}

// Rewrites the full slots of a rich pattern; returns `(values . pvars)`.
func xaModPatRichSlots(slots any, env any, lex any, pvars any, acc any) any {
	if (slots == nil) {
		return alCons(reverse(acc), pvars)
	} else {
		s := alHead(slots)
		k := alHead(s)
		v := nth(1, s)
		if alEqual(k, "P") {
			r := xaModPatEval(v, nil, env, pvars, nil)
			return xaModPatRichSlots(alTail(slots), env, lex, alTail(r), alCons(alHead(r), acc))
		} else if alEqual(k, "B") {
			return xaModPatRichSlots(
				alTail(slots),
				env,
				lex,
				xaAvlPut(stringDowncase(alStr(v)), true, pvars),
				alCons(v, acc),
			)
		} else if alEqual(k, "T") {
			return xaModPatRichSlots(
				alTail(slots),
				env,
				lex,
				pvars,
				alCons(xaModRwType(v, xaNthSafe(11, env), env), acc),
			)
		} else {
			return xaModPatRichSlots(alTail(slots), env, lex, pvars, alCons(xaModRwExpr(v, lex, env), acc))
		}
	}
}

// Module rewrite of `if-some` / `when-some` / `if-match` / `when-match` with their scoping: each binding-list
// initializer sees the earlier binders, the then-branch (body) sees every binder, the else-branch none.
func xaModRwBform(hd any, hn any, args any, lex any, env any) any {
	if alTruthy(xaStrIn(hn, "if-match", "when-match")) {
		if (pairp(args) && pairp(alTail(args))) {
			pr := xaModPatEval(alHead(args), nil, env, lex, nil)
			ne := xaModRwExpr(nth(1, args), lex, env)
			nthen := xaModRwExprs(
				func() any { if alEqual(hn, "if-match") { return xaListHeadN(alTail(alTail(args)), 1) }; return alTail(alTail(args)) }(),
				alTail(pr),
				env,
			)
			nelse := func() any { if alEqual(hn, "if-match") { return xaModRwExprs(xaListTailSafe(args, 3), lex, env) }; return nil }()
			return alCons(hd, alCons(alHead(pr), alCons(ne, xaAppendFast(nthen, nelse))))
		} else {
			return alCons(hd, args)
		}
	} else if pairp(args) {
		sr := xaModRwSomeSpec(alHead(args), lex, env)
		nthen := xaModRwExprs(
			func() any { if alEqual(hn, "if-some") { return xaListHeadN(alTail(args), 1) }; return alTail(args) }(),
			alTail(sr),
			env,
		)
		nelse := func() any { if alEqual(hn, "if-some") { return xaModRwExprs(xaListTailSafe(args, 2), lex, env) }; return nil }()
		return alCons(hd, alCons(alHead(sr), xaAppendFast(nthen, nelse)))
	} else {
		return alCons(hd, args)
	}
}

// First `n` elements of a list.
func xaListHeadN(xs any, n any) any {
	return xaListHeadNAcc(xs, n, nil)
}

// Worker of `xa-list-head-n`.
func xaListHeadNAcc(xs any, n any, acc any) any {
	if ((n <= 0) || (pairp(xs) == nil)) {
		return reverse(acc)
	} else {
		return xaListHeadNAcc(alTail(xs), (n - 1), alCons(alHead(xs), acc))
	}
}

// Rewrites an `if-some` binding spec (single pair or binding list); returns `(spec . lex-with-binders)`.
func xaModRwSomeSpec(spec any, lex any, env any) any {
	if (pairp(spec) && symbolp(alHead(spec)) && (!(alHead(spec) == nil))) {
		return alCons(alCons(alHead(spec), xaModRwExprs(alTail(spec), lex, env)), xaAvlPut(stringDowncase(alStr(alHead(spec))), true, lex))
	} else {
		return xaModRwSomeEnts(spec, lex, env, nil)
	}
}

// Rewrites binding-list entries `(x e)` / `((x T) e)` in order, each initializer under the earlier binders.
func xaModRwSomeEnts(bs any, lex any, env any, acc any) any {
	if (pairp(bs) == nil) {
		return alCons(reverse(acc), lex)
	} else {
		b := alHead(bs)
		lhs := func() any { if pairp(b) { return alHead(b) }; return nil }()
		x := func() any { if pairp(lhs) { return alHead(lhs) }; return lhs }()
		nlhs := xaModRwBndPair(b, lex, nil, env)
		nb := func() any { if pairp(b) { return alCons(nlhs, xaModRwExprs(alTail(b), lex, env)) }; return b }()
		return xaModRwSomeEnts(
			alTail(bs),
			func() any { if (symbolp(x) && (!(x == nil))) { return xaAvlPut(stringDowncase(alStr(x)), true, lex) }; return lex }(),
			env,
			alCons(nb, acc),
		)
	}
}

// Explicit-stack helper rewriting subpattern lists inside compound `match` patterns during module expansion.
func xaModPatList(xs any, env any, pvars any, kstk any) any {
	if (xs == nil) {
		return xaModPatCont(nil, pvars, env, kstk)
	} else {
		return xaModPatEval(alHead(xs), nil, env, pvars, alCons([]any{1, nil, alTail(xs)}, kstk))
	}
}

// Continuation step of `xa-mod-pat-eval` reconstructing rewritten patterns and threading collected pattern variables.
func xaModPatCont(val any, pvars any, env any, kstk any) any {
	if (kstk == nil) {
		return alCons(val, pvars)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		if alEqual(alHead(fr), 0) {
			return xaModPatCont(xaAppendFast(nth(1, fr), val), pvars, env, rem)
		} else {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaModPatCont(reverse(ndone), pvars, env, rem)
			} else {
				return xaModPatEval(alHead(todo), nil, env, pvars, alCons([]any{1, ndone, alTail(todo)}, rem))
			}
		}
	}
}

// Qualifies the type annotation on a typed `let` binder `((x T) init)` while leaving the bound variable name bare; a
// malformed binder (no type, extra elements, or a dotted tail) keeps its shape so `xa-mac-rw-bnd-type-in` rejects it.
// The binder's own name is in scope for its spec, as in the check `xa-ref-rw-let-bnds` / `xa-ref-fold-letstar` emit:
// left out, `(let (((lim (i64 p (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`.
func xaModRwBndPair(b any, lex any, tpset any, env any) any {
	if pairp(b) {
		lhs := alHead(b)
		if (pairp(lhs) && pairp(alTail(lhs))) {
			tps := func() any { if (tpset == nil) { return xaNthSafe(11, env) }; return tpset }()
			slex := func() any { if (symbolp(alHead(lhs)) && (!(alHead(lhs) == nil))) { return xaAvlPut(stringDowncase(alStr(alHead(lhs))), true, lex) }; return lex }()
			return alCons(alHead(lhs), alCons(xaModRwTypeLex(nth(1, lhs), tps, env, slex), alTail(alTail(lhs))))
		} else {
			return lhs
		}
	} else {
		return b
	}
}

// Explicit-stack helper rewriting a list of module expressions under the same lexical scope.
func xaModRwExprList(xs any, lex any, env any, kstk any) any {
	if (xs == nil) {
		return xaModRwExprCont(nil, lex, env, kstk)
	} else {
		return xaModRwExprEval(alHead(xs), lex, env, alCons([]any{0, nil, alTail(xs), lex}, kstk))
	}
}

// Extends a module-rewriting lexical scope AVL set with all variables bound by a `let`/`let*` binding list.
func xaModLexAddBnds(bnds any, set any) any {
	if (bnds == nil) {
		return set
	} else {
		b := alHead(bnds)
		nm := func() any { if pairp(b) { return stringDowncase(alStr(xaMacBndVar(b))) }; return stringDowncase(alStr(b)) }()
		return xaModLexAddBnds(alTail(bnds), xaAvlPut(nm, true, set))
	}
}

// Tests whether a `let` binding list consists strictly of 2-element `(lhs rhs)` pairs before module rewriting.
func xaModBndsPairListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else {
		b := alHead(xs)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			return xaModBndsPairListP(alTail(xs))
		} else {
			return nil
		}
	}
}

// Tests whether `xs` is a proper (nil-terminated) list before module rewriting.
func xaModProperListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else {
		return xaModProperListP(alTail(xs))
	}
}

// Tests whether `xs` is a proper list whose every element is a non-empty proper list (for cond/case/match clauses).
func xaModAllProperPairsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alTruthy(xaModProperListP(alTail(alHead(xs))))) {
		return xaModAllProperPairsP(alTail(xs))
	} else {
		return nil
	}
}

// ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
// whose result reaches a macro result) can become part of an expansion ----
// fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
// not positively know to be consumed as data). The only constructs that stop the flow are listed in
// xa-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
// the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
// templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
// set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
// Builtins that consume arguments as data (predicates, comparisons, arithmetic, string builders), stopping
// macro-template flow.
func xaMflConsumeP(hn any) any {
	return (alEqual(hn, "equal") ||
		alEqual(hn, "eq") ||
		alEqual(hn, "null") ||
		alEqual(hn, "not") ||
		alEqual(hn, "pairp") ||
		alEqual(hn, "symbolp") ||
		alEqual(hn, "numberp") ||
		alEqual(hn, "stringp") ||
		alEqual(hn, "atom") ||
		alEqual(hn, "length") ||
		alEqual(hn, "len") ||
		alEqual(hn, "has") ||
		alEqual(hn, "map-has") ||
		alEqual(hn, "str") ||
		alEqual(hn, "cat") ||
		alEqual(hn, "format-sexp") ||
		alEqual(hn, "error") ||
		alEqual(hn, "=") ||
		alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "/") ||
		alEqual(hn, "mod") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "fx+") ||
		alEqual(hn, "fx-"))
}

// results are (parts of) their arguments: the arguments flow when the call's value does
func xaMflDeriveP(hn any) any {
	return (alEqual(hn, "car") ||
		alEqual(hn, "cdr") ||
		alEqual(hn, "cadr") ||
		alEqual(hn, "cddr") ||
		alEqual(hn, "caar") ||
		alEqual(hn, "nth") ||
		alEqual(hn, "first") ||
		alEqual(hn, "second") ||
		alEqual(hn, "third") ||
		alEqual(hn, "rest") ||
		alEqual(hn, "last"))
}

// Table-lookup primitives (`assoc`, `member`, `map-get`, `get`) whose quoted key probes do not flow into macro output.
func xaMflLookupP(hn any) any {
	return (alEqual(hn, "assoc") || alEqual(hn, "member") || alEqual(hn, "map-get") || alEqual(hn, "get"))
}

// Pointer-identity (`eq`) list membership check matching AST cons nodes collected by macro-hygiene flow analysis.
func xaMflMemq(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEq(x, alHead(xs)) {
		return true
	} else {
		return xaMflMemq(x, alTail(xs))
	}
}

// Checks whether a symbol appears in the current flowing-names AVL set `fv` during macro-hygiene fixpoint iteration.
func xaMflNameInP(v any, fv any) any {
	return (symbolp(v) && (!(v == nil)) && (!(xaSbHasP(stringDowncase(alStr(v)), fv) == nil)))
}

// Tests whether any variable in a `bind`/`mv-let` binder list is in the flowing-names set `fv`.
func xaMflNamesInP(vs any, fv any) any {
	if (pairp(vs) == nil) {
		return nil
	} else if alTruthy(xaMflNameInP(alHead(vs), fv)) {
		return true
	} else {
		return xaMflNamesInP(alTail(vs), fv)
	}
}

// Recognizes `(quote ...)` forms during macro-hygiene flow analysis.
func xaMflQuoteFormP(x any) any {
	return (pairp(x) &&
		symbolp(alHead(x)) &&
		alEqual(stringDowncase(alStr(alHead(x))), "quote") &&
		pairp(alTail(x)))
}

// Recognizes quoted definition heads (`'def`, `'defun`, `'def-`, `'defun-local`, `'defmacro`) in `(list ...)` builders.
func xaMflDefinerQuoteP(x any) any {
	return alAnd(
		xaMflQuoteFormP(x),
		func() any {
			return alAnd(
				symbolp(nth(1, x)),
				func() any {
					return func() any {
						s := stringDowncase(alStr(nth(1, x)))
						return (alEqual(s, "def") ||
							alEqual(s, "defun") ||
							alEqual(s, "def-") ||
							alEqual(s, "defun-local") ||
							alEqual(s, "defmacro"))
					}()
				},
			)
		},
	)
}

// Thin recursive dispatch helper invoking `xa-mfl-expr` on a subexpression during macro-hygiene flow analysis.
func xaMflSub(e any, fl any, fv any, acc any) any {
	return xaMflExpr(e, fl, fv, acc)
}

// Folds `xa-mfl-sub` across an expression list under a uniform flow flag `fl`.
func xaMflList(xs any, fl any, fv any, acc any) any {
	if pairp(xs) {
		return xaMflList(alTail(xs), fl, fv, xaMflSub(alHead(xs), fl, fv, acc))
	} else {
		return acc
	}
}

// lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
// a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
// plain probe, so it is not a template and the helpers building it keep their run-time values
// Recognizes non-quote call expressions so computed lookup tables probed by quoted keys stay unrewritten data.
func xaMflCallFormP(x any) any {
	return (pairp(x) && symbolp(alHead(x)) && (!alTruthy(xaMflQuoteFormP(x))))
}

// Checks whether any argument to a lookup call is a quoted probe literal.
func xaMflAnyQuoteP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaMflQuoteFormP(alHead(xs))) {
		return true
	} else {
		return xaMflAnyQuoteP(alTail(xs))
	}
}

// Propagates macro-hygiene flow to lookup table arguments while excluding quoted probes and computed tables
// probed by quotes.
func xaMflLookupArgsIn(xs any, fl any, qp any, fv any, acc any) any {
	if pairp(xs) {
		return xaMflLookupArgsIn(
			alTail(xs),
			fl,
			qp,
			fv,
			xaMflSub(
				alHead(xs),
				alAnd(
					fl,
					func() any {
						return ((!alTruthy(xaMflQuoteFormP(alHead(xs)))) &&
							(!(alTruthy(qp) && alTruthy(xaMflCallFormP(alHead(xs))))))
					},
				),
				fv,
				acc,
			),
		)
	} else {
		return acc
	}
}

// Entry point propagating macro-hygiene flow across `assoc`/`member`/`map-get`/`get` call arguments.
func xaMflLookupArgs(xs any, fl any, fv any, acc any) any {
	return xaMflLookupArgsIn(xs, fl, xaMflAnyQuoteP(xs), fv, acc)
}

// (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
func xaMflListArgs(xs any, fv any, acc any) any {
	if (pairp(xs) && alTruthy(xaMflDefinerQuoteP(alHead(xs))) && pairp(alTail(xs))) {
		return xaMflList(
			alTail(alTail(xs)),
			true,
			fv,
			xaMflSub(nth(1, xs), (!(alTruthy(xaMflQuoteFormP(nth(1, xs))))), fv, acc),
		)
	} else {
		return xaMflList(xs, true, fv, acc)
	}
}

// Explicit-stack walk over a `quasiquote` body propagating macro-hygiene flow to depth-0 unquotes (except
// quoted `',x` data).
func xaMflQqLoop(stk any, fl any, fv any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		top := alHead(stk)
		q := alHead(top)
		depth := alTail(top)
		rem := alTail(stk)
		if (pairp(q) == nil) {
			return xaMflQqLoop(rem, fl, fv, acc)
		} else {
			hd := alHead(q)
			tl := alTail(q)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return xaMflQqLoop(xaChkPushQqList(tl, depth, rem), fl, fv, acc)
			} else if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "unquote") ||
					alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if alEqual(depth, 0) {
					return xaMflQqLoop(rem, fl, fv, xaMflSub(alHead(tl), fl, fv, acc))
				} else {
					return xaMflQqLoop(alCons(alCons(alHead(tl), (depth - 1)), rem), fl, fv, acc)
				}
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return xaMflQqLoop(alCons(alCons(alHead(tl), (depth + 1)), rem), fl, fv, acc)
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quote") &&
				alEqual(depth, 0) &&
				pairp(tl) &&
				(alTail(tl) == nil) &&
				alTruthy(xaMtpHoleP(alHead(tl)))) {
				return xaMflQqLoop(rem, fl, fv, xaMflSub(nth(1, alHead(tl)), nil, fv, acc))
			} else {
				return xaMflQqLoop(alCons(alCons(hd, depth), alCons(alCons(tl, depth), rem)), fl, fv, acc)
			}
		}
	}
}

// Propagates macro-hygiene flow across `cond` clauses, treating tests as non-flowing data and bodies as flowing.
func xaMflClauses(cls any, fl any, fv any, acc any) any {
	if (pairp(cls) == nil) {
		return acc
	} else {
		cl := alHead(cls)
		return xaMflClauses(
			alTail(cls),
			fl,
			fv,
			func() any {
				if (pairp(cl) == nil) {
					return acc
				} else if (pairp(alTail(cl)) == nil) {
					return xaMflSub(alHead(cl), fl, fv, acc)
				} else {
					return xaMflList(alTail(cl), fl, fv, xaMflSub(alHead(cl), nil, fv, acc))
				}
			}(),
		)
	}
}

// Propagates macro-hygiene flow across `case`/`match`/`recv-match` clause bodies while skipping keys/patterns.
func xaMflBodyClauses(cls any, fl any, fv any, acc any) any {
	if (pairp(cls) == nil) {
		return acc
	} else {
		cl := alHead(cls)
		return xaMflBodyClauses(
			alTail(cls),
			fl,
			fv,
			func() any { if pairp(cl) { return xaMflList(alTail(cl), fl, fv, acc) }; return acc }(),
		)
	}
}

// Propagates macro-hygiene flow into `let`/`let*` initializers only when their bound variable name is in `fv`.
func xaMflLetBnds(bnds any, fv any, acc any) any {
	if (pairp(bnds) == nil) {
		return acc
	} else {
		b := alHead(bnds)
		return xaMflLetBnds(
			alTail(bnds),
			fv,
			func() any {
				if (pairp(b) && pairp(alTail(b))) {
					return xaMflSub(
						nth(1, b),
						xaMflNameInP(
							func() any { if pairp(alHead(b)) { return alHead(alHead(b)) }; return alHead(b) }(),
							fv,
						),
						fv,
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Records flowing call nodes/callees and dispatches argument flow rules for consumer, derive, lookup,
// `list`, and general calls.
func xaMflCall(e any, hd any, hn any, tl any, fl any, fv any, acc any) any {
	acc1 := func() any { if (alTruthy(fl) && (!(hd == nil))) { return alCons(e, alCons(hn, acc)) }; return acc }()
	if alTruthy(xaMflConsumeP(hn)) {
		return xaMflList(tl, nil, fv, acc1)
	} else if alTruthy(xaMflDeriveP(hn)) {
		return xaMflList(tl, fl, fv, acc1)
	} else if alTruthy(xaMflLookupP(hn)) {
		return xaMflLookupArgs(tl, fl, fv, acc1)
	} else if (alEqual(hn, "map-get-or") || alEqual(hn, "get-or")) {
		if (pairp(tl) && pairp(alTail(tl))) {
			acc2 := xaMflLookupArgs([]any{alHead(tl), nth(1, tl)}, fl, fv, acc1)
			return xaMflList(alTail(alTail(tl)), fl, fv, acc2)
		} else {
			return xaMflList(tl, fl, fv, acc1)
		}
	} else if alEqual(hn, "list") {
		return xaMflListArgs(tl, fv, acc1)
	} else {
		return xaMflList(tl, true, fv, acc1)
	}
}

// Core macro-hygiene flow walker collecting template quasiquotes, flowing quoted symbols, and flowing
// variable/helper names.
func xaMflExpr(e any, fl any, fv any, acc any) any {
	if symbolp(e) {
		if (alTruthy(fl) && (!(e == nil))) {
			return alCons(stringDowncase(alStr(e)), acc)
		} else {
			return acc
		}
	} else if (pairp(e) == nil) {
		return acc
	} else {
		hd := alHead(e)
		tl := alTail(e)
		if (symbolp(hd) == nil) {
			return xaMflList(e, true, fv, acc)
		} else {
			hn := stringDowncase(alStr(hd))
			if alEqual(hn, "__xa_vec_lit") {
				return acc
			} else if alEqual(hn, "quote") {
				if (alTruthy(fl) && pairp(tl) && symbolp(alHead(tl)) && (!(alHead(tl) == nil))) {
					return alCons(e, acc)
				} else {
					return acc
				}
			} else if alEqual(hn, "quasiquote") {
				if (pairp(tl) && (alTail(tl) == nil)) {
					return xaMflQqLoop(
						[]any{alCons(alHead(tl), 0)},
						fl,
						fv,
						func() any { if alTruthy(fl) { return alCons(e, acc) }; return acc }(),
					)
				} else {
					return acc
				}
			} else if alEqual(hn, "if") {
				if pairp(tl) {
					return xaMflList(alTail(tl), fl, fv, xaMflSub(alHead(tl), nil, fv, acc))
				} else {
					return acc
				}
			} else if alEqual(hn, "cond") {
				return xaMflClauses(tl, fl, fv, acc)
			} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
				if pairp(tl) {
					return xaMflList(alTail(tl), fl, fv, xaMflLetBnds(alHead(tl), fv, acc))
				} else {
					return acc
				}
			} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
				if (pairp(tl) && pairp(alTail(tl))) {
					return xaMflList(
						alTail(alTail(tl)),
						fl,
						fv,
						xaMflSub(nth(1, tl), xaMflNamesInP(alHead(tl), fv), fv, acc),
					)
				} else {
					return acc
				}
			} else if alEqual(hn, "lambda") {
				if pairp(tl) {
					return xaMflList(alTail(tl), fl, fv, acc)
				} else {
					return acc
				}
			} else if alEqual(hn, "case") {
				if pairp(tl) {
					return xaMflBodyClauses(alTail(tl), fl, fv, xaMflSub(alHead(tl), nil, fv, acc))
				} else {
					return acc
				}
			} else if alEqual(hn, "match") {
				if pairp(tl) {
					return xaMflBodyClauses(alTail(tl), fl, fv, xaMflSub(alHead(tl), true, fv, acc))
				} else {
					return acc
				}
			} else if alEqual(hn, "recv-match") {
				return xaMflBodyClauses(tl, fl, fv, acc)
			} else if (alEqual(hn, "and") ||
				alEqual(hn, "or") ||
				alEqual(hn, "progn") ||
				alEqual(hn, "values") ||
				alEqual(hn, "catch-return") ||
				alEqual(hn, "return-val") ||
				alEqual(hn, "with-arena") ||
				alEqual(hn, "future") ||
				alEqual(hn, "->>")) {
				return xaMflList(tl, fl, fv, acc)
			} else {
				return xaMflCall(e, hd, hn, tl, fl, fv, acc)
			}
		}
	}
}

// Walks a function/macro body sequence so only the final tail expression inherits return flow `t`.
func xaMflBodyLoop(xs any, fv any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else if (pairp(alTail(xs)) == nil) {
		return xaMflSub(alHead(xs), true, fv, acc)
	} else {
		return xaMflBodyLoop(alTail(xs), fv, xaMflSub(alHead(xs), nil, fv, acc))
	}
}

// the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
// helper functions only when some flowing position names them (name in fv)
func xaMflSpecs(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		return xaMflSpecs(
			alTail(forms),
			func() any {
				if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
					hn := stringDowncase(alStr(alHead(f)))
					if (alEqual(hn, "defmacro") && symbolp(nth(1, f))) {
						return alCons([]any{true, "", alTail(alTail(alTail(f)))}, acc)
					} else if ((alEqual(hn, "def") ||
							alEqual(hn, "defun") ||
							alEqual(hn, "def-") ||
							alEqual(hn, "defun-local")) &&
						(!(xaDefHdrName(nth(1, f)) == nil))) {
						return alCons([]any{
							nil,
							stringDowncase(alStr(xaDefHdrName(nth(1, f)))),
							nth(4, xaSplitDefunSig(alTail(alTail(alTail(f))))),
						}, acc)
					} else {
						return acc
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Fast-path check reporting whether a module defines at least one `defmacro` needing hygiene flow analysis.
func xaMflHasMacroP(specs any) any {
	if (specs == nil) {
		return nil
	} else if alTruthy(alHead(alHead(specs))) {
		return true
	} else {
		return xaMflHasMacroP(alTail(specs))
	}
}

// Runs one flow-analysis sweep over all module macros plus any helper functions currently in `fv`.
func xaMflPass(specs any, fv any, acc any) any {
	if (specs == nil) {
		return acc
	} else {
		sp := alHead(specs)
		return xaMflPass(
			alTail(specs),
			fv,
			func() any { if (alTruthy(nth(0, sp)) || (!(xaSbHasP(nth(1, sp), fv) == nil))) { return xaMflBodyLoop(nth(2, sp), fv, acc) }; return acc }(),
		)
	}
}

// Adds newly discovered flowing variable and helper names from a pass accumulator into the `fv` AVL set.
func xaMflGrow(acc any, fv any) any {
	if (acc == nil) {
		return fv
	} else if (stringp(alHead(acc)) && (xaSbHasP(alHead(acc), fv) == nil)) {
		return xaMflGrow(alTail(acc), xaAvlPut(alHead(acc), true, fv))
	} else {
		return xaMflGrow(alTail(acc), fv)
	}
}

// Filters the pass accumulator down to AST pair nodes proven to flow into macro expansions.
func xaMflNodes(acc any, out any) any {
	if (acc == nil) {
		return out
	} else if pairp(alHead(acc)) {
		return xaMflNodes(alTail(acc), alCons(alHead(acc), out))
	} else {
		return xaMflNodes(alTail(acc), out)
	}
}

// Iterates `xa-mfl-pass` to a fixpoint over `fv`, returning `(flowing-names . template-nodes)` for the module.
func xaMflFix(specs any, fv any) any {
	acc := xaMflPass(specs, fv, nil)
	nf := xaMflGrow(acc, fv)
	if alEq(nf, fv) {
		return alCons(fv, xaMflNodes(acc, nil))
	} else {
		return xaMflFix(specs, nf)
	}
}

// (flowing-names . template-nodes) of a module body (list of forms)
func xaMflModule(forms any) any {
	specs := xaMflSpecs(forms, nil)
	if alTruthy(xaMflHasMacroP(specs)) {
		return xaMflFix(specs, nil)
	} else {
		return alCons(nil, nil)
	}
}

// ---- scope-aware template walker ----
// Recognizes 1-argument `unquote` or `unquote-splicing` template holes inside a quasiquote.
func xaMtpHoleP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				symbolp(alHead(x)),
				func() any {
					return alAnd(
						pairp(alTail(x)),
						func() any {
							return alAnd(
								(alTail(alTail(x)) == nil),
								func() any {
									return func() any {
										hn := stringDowncase(alStr(alHead(x)))
										return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Rewrites the expression inside a macro-template `,x` or `,@x` hole in the defining macro's lexical environment.
func xaMtpHole(x any, mlex any, env any) any {
	return []any{alHead(x), xaModRwExpr(nth(1, x), mlex, env)}
}

// template data / unsupported shapes: nothing is renamed, only unquote holes are processed
func xaMtpOpaque(f any, mlex any, env any) any {
	return xaModRwQqEval(f, 0, mlex, env, nil)
}

// Qualifies a free symbol inside a macro template while leaving unrecognized pre-qualified `other/name`
// symbols untouched.
func xaMtpSym(s any, sc any, env any) any {
	nm := stringDowncase(alStr(s))
	sl := xaModLastSlash(nm, 0, -1)
	if ((sl >= 0) && ((sl <= 0) || (xaSbHasP(alSub(nm, 0, sl), nth(5, env)) == nil))) {
		return s
	} else {
		return xaModRwSym(s, sc, nil, env)
	}
}

// Adds a parameter or binder symbol (ignoring `&rest` and holes) to the template walker's local scope set.
func xaMtpBind(x any, sc any) any {
	s := func() any { if (pairp(x) && (xaMtpHoleP(x) == nil)) { return alHead(x) }; return x }()
	if (symbolp(s) && (!(s == nil)) && (!(alEqual(stringDowncase(alStr(s)), "&rest")))) {
		return xaAvlPut(stringDowncase(alStr(s)), true, sc)
	} else {
		return sc
	}
}

// Reverses accumulated prefix elements onto a dotted or unquoted tail during template list rewriting.
func xaMtpRevOnto(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xaMtpRevOnto(alTail(acc), alCons(alHead(acc), tail))
	}
}

// Thin dispatch helper invoking `xa-mtp-expr-tp` on a template subform with the active type-parameter set.
func xaMtpSub(f any, sc any, mlex any, env any, tpset any) any {
	return xaMtpExprTp(f, sc, mlex, env, tpset)
}

// Rewrites a template list element-by-element while preserving improper tails and unquote-tail holes.
func xaMtpListLoop(xs any, sc any, mlex any, env any, tpset any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaMtpRevOnto(acc, xs)
	} else if alTruthy(xaMtpHoleP(xs)) {
		return xaMtpRevOnto(acc, xaMtpHole(xs, mlex, env))
	} else {
		return xaMtpListLoop(
			alTail(xs),
			sc,
			mlex,
			env,
			tpset,
			alCons(xaMtpSub(alHead(xs), sc, mlex, env, tpset), acc),
		)
	}
}

// Entry point rewriting all elements of a code list inside a macro quasiquote template.
func xaMtpList(xs any, sc any, mlex any, env any, tpset any) any {
	return xaMtpListLoop(xs, sc, mlex, env, tpset, nil)
}

// names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
// typed pairs (name type [default]) and unquote holes
func xaMtpParamsOk(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else if alTruthy(xaMtpHoleP(ps)) {
		return true
	} else {
		p := alHead(ps)
		if (symbolp(p) ||
			alTruthy(xaMtpHoleP(p)) ||
			(pairp(p) &&
				(symbolp(alHead(p)) || alTruthy(xaMtpHoleP(alHead(p)))) &&
				pairp(alTail(p)) &&
				alTruthy(xaProperListP(p)) &&
				(xaListLen(p) <= 3))) {
			return xaMtpParamsOk(alTail(ps))
		} else {
			return nil
		}
	}
}

// Qualifies a non-hole type symbol inside a macro template while keeping `!T` unique annotations, `tpset` type
// parameters, and unrecognized pre-qualified `other/T` symbols unprefixed.
func xaMtpTypeSym(s any, tpset any, env any) any {
	raw := alStr(s)
	if ((alLen(raw) > 0) && alEqual(alAt(raw, 0), 33)) {
		return s
	} else {
		nm := stringDowncase(raw)
		sl := xaModLastSlash(nm, 0, -1)
		if ((sl >= 0) && ((sl <= 0) || (xaSbHasP(alSub(nm, 0, sl), nth(5, env)) == nil))) {
			return s
		} else {
			return xaModRwSym(s, tpset, true, env)
		}
	}
}

// Explicit-stack evaluator qualifying compound template type annotations while routing unquote holes at any depth
// through `xa-mtp-hole` in the macro's lexical environment.
func xaMtpTypeEval(texpr any, tpset any, mlex any, env any, kstk any) any {
	if alTruthy(xaMtpHoleP(texpr)) {
		return xaMtpTypeCont(xaMtpHole(texpr, mlex, env), tpset, mlex, env, kstk)
	} else if (symbolp(texpr) && (!(texpr == nil))) {
		return xaMtpTypeCont(xaMtpTypeSym(texpr, tpset, env), tpset, mlex, env, kstk)
	} else if pairp(texpr) {
		return xaMtpTypeEval(alHead(texpr), tpset, mlex, env, alCons([]any{0, nil, alTail(texpr)}, kstk))
	} else {
		return xaMtpTypeCont(texpr, tpset, mlex, env, kstk)
	}
}

// Continuation step of `xa-mtp-type-eval` rebuilding rewritten compound template type lists and unquote tails.
func xaMtpTypeCont(val any, tpset any, mlex any, env any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		ndone := alCons(val, nth(1, fr))
		todo := nth(2, fr)
		if (todo == nil) {
			return xaMtpTypeCont(reverse(ndone), tpset, mlex, env, rem)
		} else if alTruthy(xaMtpHoleP(todo)) {
			return xaMtpTypeCont(xaMtpRevOnto(ndone, xaMtpHole(todo, mlex, env)), tpset, mlex, env, rem)
		} else if (pairp(todo) == nil) {
			return xaMtpTypeCont(xaMtpRevOnto(ndone, todo), tpset, mlex, env, rem)
		} else {
			return xaMtpTypeEval(alHead(todo), tpset, mlex, env, alCons([]any{0, ndone, alTail(todo)}, rem))
		}
	}
}

// Rewrites a template type annotation recursively so unquote holes at any depth run in the macro's lexical
// environment while non-hole type names are module-qualified with `tpset` left unprefixed.
func xaMtpType(texpr any, tpset any, mlex any, env any) any {
	return xaMtpTypeEval(texpr, tpset, mlex, env, nil)
}

// Collects literal parameter binders before any refinement is rewritten, leaving unquote holes opaque.
func xaMtpParamsScope(ps any, sc any) any {
	if ((pairp(ps) == nil) || alTruthy(xaMtpHoleP(ps))) {
		return sc
	} else {
		return xaMtpParamsScope(alTail(ps), xaMtpBind(alHead(ps), sc))
	}
}

// Rewrites parameter type annotations and refinements using the full parameter scope for predicates.
func xaMtpParamsLoop(ps any, sc any, mlex any, env any, tpset any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaMtpRevOnto(acc, ps)
	} else if alTruthy(xaMtpHoleP(ps)) {
		return xaMtpRevOnto(acc, xaMtpHole(ps, mlex, env))
	} else {
		p := alHead(ps)
		return xaMtpParamsLoop(
			alTail(ps),
			sc,
			mlex,
			env,
			tpset,
			alCons(func() any {
				if alTruthy(xaMtpHoleP(p)) {
					return xaMtpHole(p, mlex, env)
				} else if pairp(p) {
					pn := func() any { if alTruthy(xaMtpHoleP(alHead(p))) { return xaMtpHole(alHead(p), mlex, env) }; return alHead(p) }()
					if pairp(alTail(alTail(p))) {
						return []any{
							pn,
							xaMtpRtype(nth(1, p), tpset, mlex, env, sc),
							xaMtpSub(nth(2, p), sc, mlex, env, tpset),
						}
					} else {
						return []any{pn, xaMtpRtype(nth(1, p), tpset, mlex, env, sc)}
					}
				} else {
					return p
				}
			}(), acc),
		)
	}
}

// Returns the rewritten binder list and its full lexical scope for the template's body and contracts.
func xaMtpParams(ps any, sc any, mlex any, env any, tpset any) any {
	psc := xaMtpParamsScope(ps, sc)
	return alCons(xaMtpParamsLoop(ps, psc, mlex, env, tpset, nil), psc)
}

// Rewrites a `(lambda params [-> ret] body...)` form inside a macro template with parameter scoping, falling back to
// opaque on exotic shapes.
func xaMtpLambda(f any, sc any, mlex any, env any, tpset any) any {
	if (pairp(alTail(f)) && alTruthy(xaMtpParamsOk(nth(1, f)))) {
		pr := xaMtpParams(nth(1, f), sc, mlex, env, tpset)
		rest := alTail(alTail(f))
		if alTruthy(xaDefunHasRetP(rest)) {
			return alCons(alHead(f), alCons(alHead(pr), alCons(alSym("->"), alCons(xaMtpRet(nth(1, rest), alTail(pr), mlex, env, tpset), xaMtpList(alTail(alTail(rest)), alTail(pr), mlex, env, tpset)))))
		} else {
			return alCons(alHead(f), alCons(alHead(pr), xaMtpList(rest, alTail(pr), mlex, env, tpset)))
		}
	} else {
		return xaMtpOpaque(f, mlex, env)
	}
}

// Validates a template def header: a symbol, a hole, or a generic `(name tp...)` whose head is a symbol or hole
// and whose type parameters are plain symbols.
func xaMtpDefHdrOk(hdr any) any {
	if symbolp(hdr) {
		return (!(hdr == nil))
	} else if alTruthy(xaMtpHoleP(hdr)) {
		return true
	} else if (pairp(hdr) &&
		alTruthy(xaProperListP(hdr)) &&
		pairp(alTail(hdr)) &&
		((symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) || alTruthy(xaMtpHoleP(alHead(hdr))))) {
		return xaMtpSymsP(alTail(hdr))
	} else {
		return nil
	}
}

// Tests that every element of a proper list is a non-nil symbol (template generic type parameters).
func xaMtpSymsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaMtpSymsP(alTail(xs))
	} else {
		return nil
	}
}

// Explicit-stack predicate detecting whether a template return-annotation subform mentions `result` outside
// quoted data and unquote holes.
func xaMtpMentionsResultP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaMtpHoleP(expr)) {
			return xaMtpMentionsResultP(rem)
		} else if symbolp(expr) {
			if alEqual(stringDowncase(alStr(expr)), "result") {
				return true
			} else {
				return xaMtpMentionsResultP(rem)
			}
		} else if pairp(expr) {
			hd := alHead(expr)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xaMtpMentionsResultP(rem)
			} else {
				return xaMtpMentionsResultP(alCons(alHead(expr), alCons(alTail(expr), rem)))
			}
		} else {
			return xaMtpMentionsResultP(rem)
		}
	}
}

// Mirrors `xa-mod-rw-ret-sig`: decides whether a 2-element `(T P)` template return spec is a refinement
// `(Type (pred result ...))` rather than a generic type application, handling unquote holes cleanly. A compound
// non-hole `T` (an inline spec, `(? spec)`) heads no type application, so a predicate-shaped `P` (a call form, a hole
// or `result` unless a 0-arity type of that name hides it, `xa-ref-ret-pred-form-p`) makes it a refinement; tested
// after the hole arm, an unquoted `P` left the module helper in `-> ((i64 p (pos-p p)) ,pred)` bare. Behind a hole `T`,
// a call-form `P` is a refinement unless it reads as a type argument (`xa-mtp-type-call-p`), as alien-eval reads it:
// `-> (,ty (pos-p x))` qualifies `m/pos-p`, while `(Box Result)`, `(i64 result ...)` or a record field item stay types
// even though they mention `result`. A one-field `(record (:k T))` is no `(T pred)`: its field rewritten as a predicate,
// `(:a Foo)` lost the module type. A bare `result` there is the predicate unless a type of that name can stand for it
// (`xa-mod-ret-result-p`). Nor is a container whose element types reach a spec (`xa-mod-ctr-spec-p`), even when the spec
// reads `result`: as a predicate, `-> (vec (i64 p (> p (len result))))` had its binder `p` qualified like a helper.
func xaMtpRetRefinedP(rawret any, env any, tpset any) any {
	t0 := alHead(rawret)
	p0 := nth(1, rawret)
	resIsTp := ((!(tpset == nil)) && (!(xaSbHasP("result", tpset) == nil)))
	mentRes := alAnd((resIsTp == nil), func() any { return xaMtpMentionsResultP([]any{p0}) })
	if (pairp(t0) && (xaMtpHoleP(t0) == nil)) {
		return xaRefRetPredFormP(p0, xaModResultTn(env), tpset)
	} else if alTruthy(xaModRetResultP(t0, p0, env, tpset)) {
		return true
	} else if alTruthy(xaMtpHoleP(p0)) {
		return nil
	} else if (pairp(p0) == nil) {
		return nil
	} else if alTruthy(xaMtpHoleP(t0)) {
		return alOr(
			xaRetPredHeadCtxP(p0, []any{alSym("env"), env}),
			func() any {
				return (xaMtpTypeCallP(p0, env, tpset) == nil)
			},
		)
	} else if symbolp(t0) {
		ts := stringDowncase(alStr(t0))
		if alTruthy(xaStrIn(ts, "values", "fn", "struct", "?", "tuple", "record", "!record")) {
			return nil
		} else if (alEqual(xaModTypeArity(t0, env), 1) && (mentRes == nil)) {
			return nil
		} else if ((alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "future") ||
				alEqual(ts, "pid")) &&
			(mentRes == nil) &&
			(xaRetPredHeadCtxP(p0, []any{alSym("env"), env}) == nil)) {
			return nil
		} else if alTruthy(xaModCtrSpecP(rawret, tpset, env)) {
			return nil
		} else {
			return true
		}
	} else {
		return true
	}
}

// True when the call form `p0` behind a hole return head `(,ty p0)` reads as a type argument, so `(,ty p0)` is the
// type application it spells: its head is no symbol (a hole included), an `(or ...)` the predicate test declined (a
// union of types), a builtin or `!` unique type name, `record`, a keyword (a `(:k T)` field item of `,ty` = `record`),
// a quoted singleton, a type parameter, or a type the module sees.
func xaMtpTypeCallP(p0 any, env any, tpset any) any {
	h := alHead(p0)
	return alOr(
		(symbolp(h) == nil),
		func() any {
			return alOr(
				(h == nil),
				func() any {
					return alOr(
						xaRetPredHeadSymP(h),
						func() any {
							return alOr(
								xaSymBangP(h),
								func() any {
									return alOr(
										xaPrimTypeNameP(stringDowncase(alStr(h))),
										func() any {
											return alOr(
												xaStrIn(stringDowncase(alStr(h)), "quote", "opt", "record"),
												func() any {
													return ((!(xaRecKwName(h) == nil)) ||
														(!(xaSbHasP(stringDowncase(alStr(h)), tpset) == nil)) ||
														(!(xaModTypeArity(h, env) == nil)))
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

// Rewrites a template def's `->` return spec: a hole in the macro's lexical environment, a refinement as a
// rewritten type plus a predicate scoped over params and `result`, otherwise a rewritten compound type. The type
// heading a refinement goes through `xa-mtp-rtype` with that scope as well: rewritten as a plain type, the module
// helper in `-> ((i64 p (pos-p p)) (< result 10))` stayed bare and called a top-level `pos-p` at the use site. So
// does every type after a hole head, `(,ty T ...)` (`xa-mtp-rtype`), which `,ty` may make the `(? T)`, `(values T ...)`
// or `(record ...)` wrapper a spec is read through: `-> (,ty (i64 p (pos-p p)))` left `pos-p` bare for `,ty` = `?`.
func xaMtpRet(rawret any, sc any, mlex any, env any, tpset any) any {
	two := alAnd(
		pairp(rawret),
		func() any {
			return alAnd(
				xaProperListP(rawret),
				func() any {
					return (pairp(alTail(rawret)) && (alTail(alTail(rawret)) == nil))
				},
			)
		},
	)
	rsc := xaAvlPut("result", true, sc)
	if alTruthy(xaMtpHoleP(rawret)) {
		return xaMtpHole(rawret, mlex, env)
	} else if (alTruthy(two) && alTruthy(xaMtpRetRefinedP(rawret, env, tpset))) {
		return []any{
			xaMtpRtype(alHead(rawret), tpset, mlex, env, rsc),
			xaMtpExprTp(nth(1, rawret), rsc, mlex, env, tpset),
		}
	} else {
		return xaMtpRtype(rawret, tpset, mlex, env, rsc)
	}
}

// Rewrites leading `requires`/`ensures`/`decreases` clauses of a template `def` body (putting `result` in scope
// only inside `ensures`), then rewrites the remaining body forms without `result` in scope.
func xaMtpContractsBody(xs any, sc any, mlex any, env any, tpset any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaMtpRevOnto(acc, xs)
	} else if alTruthy(xaMtpHoleP(xs)) {
		return xaMtpRevOnto(acc, xaMtpHole(xs, mlex, env))
	} else {
		f := alHead(xs)
		if alTruthy(xaMtpHoleP(f)) {
			return xaMtpContractsBody(alTail(xs), sc, mlex, env, tpset, alCons(xaMtpHole(f, mlex, env), acc))
		} else if ((!(alTail(xs) == nil)) && pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "ensures") {
				return xaMtpContractsBody(
					alTail(xs),
					sc,
					mlex,
					env,
					tpset,
					alCons(alCons(alHead(f), xaMtpList(alTail(f), xaAvlPut("result", true, sc), mlex, env, tpset)), acc),
				)
			} else if (alEqual(hn, "requires") || alEqual(hn, "decreases")) {
				return xaMtpContractsBody(
					alTail(xs),
					sc,
					mlex,
					env,
					tpset,
					alCons(alCons(alHead(f), xaMtpList(alTail(f), sc, mlex, env, tpset)), acc),
				)
			} else {
				return xaMtpListLoop(xs, sc, mlex, env, tpset, acc)
			}
		} else {
			return xaMtpListLoop(xs, sc, mlex, env, tpset, acc)
		}
	}
}

// (def name params [-> ret] [caps] body...) emitted by a template, with a plain, hole, or generic `(name tp...)`
// header (a nested `defmacro` keeps its plain body): the name belongs to the use site, params scope contracts and
// body (`result` only in return refinements and `ensures`), and parameter/return/body types thread `tpset`.
func xaMtpDef(f any, sc any, mlex any, env any, tpset any) any {
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	shapeOk := alAnd(
		pairp(alTail(f)),
		func() any {
			return alAnd(
				pairp(alTail(alTail(f))),
				func() any {
					return alAnd(
						xaMtpDefHdrOk(hdr),
						func() any {
							return alAnd(
								alOr(
									symbolp(hdr),
									func() any {
										return alOr(
											xaMtpHoleP(hdr),
											func() any {
												return (alEqual(stringDowncase(alStr(alHead(f))), "defmacro") == nil)
											},
										)
									},
								),
								func() any {
									return xaMtpParamsOk(nth(2, f))
								},
							)
						},
					)
				},
			)
		},
	)
	isdm := alEqual(stringDowncase(alStr(alHead(f))), "defmacro")
	sig := func() any {
		if (shapeOk == nil) {
			return nil
		} else if alTruthy(isdm) {
			return []any{nil, nil, nil, nil, alTail(alTail(alTail(f)))}
		} else {
			return xaSplitDefunSig(alTail(alTail(alTail(f))))
		}
	}()
	if alTruthy(shapeOk) {
		genp := (pairp(hdr) && (xaMtpHoleP(hdr) == nil))
		tpset1 := func() any { if alTruthy(genp) { return xaStrListToAvl(xaMtpTparamNames(alTail(hdr), nil), tpset) }; return tpset }()
		pr := xaMtpParams(nth(2, f), sc, mlex, env, tpset1)
		bsc := alTail(pr)
		nhdr := func() any {
			if alTruthy(xaMtpHoleP(hdr)) {
				return xaMtpHole(hdr, mlex, env)
			} else if (alTruthy(genp) && alTruthy(xaMtpHoleP(alHead(hdr)))) {
				return alCons(xaMtpHole(alHead(hdr), mlex, env), alTail(hdr))
			} else {
				return hdr
			}
		}()
		nret := func() any { if alTruthy(nth(0, sig)) { return xaMtpRet(nth(1, sig), bsc, mlex, env, tpset1) }; return nil }()
		nbody := func() any { if alTruthy(isdm) { return xaMtpList(nth(4, sig), bsc, mlex, env, tpset1) }; return xaMtpContractsBody(nth(4, sig), bsc, mlex, env, tpset1, nil) }()
		withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(xaMtpOpaque(nth(3, sig), mlex, env), nbody) }; return nbody }()
		return alCons(alHead(f), alCons(nhdr, alCons(alHead(pr), func() any { if alTruthy(nth(0, sig)) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }())))
	} else {
		return xaMtpOpaque(f, mlex, env)
	}
}

// Lowercase names of a template def's generic type parameter symbols.
func xaMtpTparamNames(tps any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		return xaMtpTparamNames(alTail(tps), alCons(stringDowncase(alStr(alHead(tps))), acc))
	}
}

// Validates that a template `let`/`let*`/`par-let` binding list has recognizable binder shapes before
// scope-aware rewriting.
func xaMtpBndsOk(bnds any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if ((symbolp(b) && (!(b == nil))) ||
			alTruthy(xaMtpHoleP(b)) ||
			(pairp(b) &&
				alTruthy(xaProperListP(b)) &&
				pairp(alTail(b)) &&
				(alTail(alTail(b)) == nil) &&
				(symbolp(alHead(b)) ||
					alTruthy(xaMtpHoleP(alHead(b))) ||
					(pairp(alHead(b)) &&
						(symbolp(alHead(alHead(b))) || alTruthy(xaMtpHoleP(alHead(alHead(b))))) &&
						pairp(alTail(alHead(b))) &&
						(alTail(alTail(alHead(b))) == nil))))) {
			return xaMtpBndsOk(alTail(bnds))
		} else {
			return nil
		}
	}
}

// rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
// sees the binder itself as well (`xa-mod-rw-bnd-pair`).
func xaMtpBndsLoop(bnds any, sc any, isstar any, nsc any, mlex any, env any, tpset any, acc any) any {
	if (pairp(bnds) == nil) {
		return alCons(reverse(acc), nsc)
	} else {
		b := alHead(bnds)
		if alTruthy(xaMtpHoleP(b)) {
			return xaMtpBndsLoop(
				alTail(bnds),
				sc,
				isstar,
				nsc,
				mlex,
				env,
				tpset,
				alCons(xaMtpHole(b, mlex, env), acc),
			)
		} else if pairp(b) {
			lhs := alHead(b)
			init := xaMtpSub(
				nth(1, b),
				func() any { if alTruthy(isstar) { return nsc }; return sc }(),
				mlex,
				env,
				tpset,
			)
			nlhs := func() any {
				if alTruthy(xaMtpHoleP(lhs)) {
					return xaMtpHole(lhs, mlex, env)
				} else if pairp(lhs) {
					return []any{
						func() any { if alTruthy(xaMtpHoleP(alHead(lhs))) { return xaMtpHole(alHead(lhs), mlex, env) }; return alHead(lhs) }(),
						xaMtpRtype(
							nth(1, lhs),
							tpset,
							mlex,
							env,
							xaMtpBind(lhs, func() any { if alTruthy(isstar) { return nsc }; return sc }()),
						),
					}
				} else {
					return lhs
				}
			}()
			return xaMtpBndsLoop(
				alTail(bnds),
				sc,
				isstar,
				xaMtpBind(lhs, nsc),
				mlex,
				env,
				tpset,
				alCons([]any{nlhs, init}, acc),
			)
		} else {
			return xaMtpBndsLoop(alTail(bnds), sc, isstar, xaMtpBind(b, nsc), mlex, env, tpset, alCons(b, acc))
		}
	}
}

// Rewrites a template `let`/`let*`/`par-let` with proper parallel/sequential scoping, falling back to
// opaque on exotic shapes.
func xaMtpLet(f any, sc any, mlex any, env any, tpset any) any {
	bnds := nth(1, f)
	if (pairp(alTail(f)) == nil) {
		return xaMtpOpaque(f, mlex, env)
	} else if alTruthy(xaMtpHoleP(bnds)) {
		return alCons(alHead(f), alCons(xaMtpHole(bnds, mlex, env), xaMtpList(alTail(alTail(f)), sc, mlex, env, tpset)))
	} else if alTruthy(xaMtpBndsOk(bnds)) {
		isstar := alEqual(stringDowncase(alStr(alHead(f))), "let*")
		br := xaMtpBndsLoop(bnds, sc, isstar, sc, mlex, env, tpset, nil)
		return alCons(alHead(f), alCons(alHead(br), xaMtpList(alTail(alTail(f)), alTail(br), mlex, env, tpset)))
	} else {
		return xaMtpOpaque(f, mlex, env)
	}
}

// Rewrites a template `bind`/`mv-let` form, qualifying the producer in outer scope and body in extended binder scope.
func xaMtpBindForm(f any, sc any, mlex any, env any, tpset any) any {
	if (pairp(alTail(f)) && pairp(alTail(alTail(f))) && alTruthy(xaMtpParamsOk(nth(1, f)))) {
		pr := xaMtpParams(nth(1, f), sc, mlex, env, tpset)
		return alCons(alHead(f), alCons(alHead(pr), alCons(xaMtpSub(nth(2, f), sc, mlex, env, tpset), xaMtpList(alTail(alTail(alTail(f))), alTail(pr), mlex, env, tpset))))
	} else {
		return xaMtpOpaque(f, mlex, env)
	}
}

// Rewrites all `cond` clauses inside a macro template while preserving unquote-hole clauses and dotted tails.
func xaMtpCondCls(cls any, sc any, mlex any, env any, tpset any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaMtpRevOnto(acc, cls)
	} else if alTruthy(xaMtpHoleP(cls)) {
		return xaMtpRevOnto(acc, xaMtpHole(cls, mlex, env))
	} else {
		cl := alHead(cls)
		return xaMtpCondCls(
			alTail(cls),
			sc,
			mlex,
			env,
			tpset,
			alCons(func() any { if alTruthy(xaMtpHoleP(cl)) { return xaMtpHole(cl, mlex, env) }; return xaMtpList(cl, sc, mlex, env, tpset) }(), acc),
		)
	}
}

// Rewrites `case` clause bodies inside a macro template while keeping key datums opaque (only expanding unquote holes).
func xaMtpCaseCls(cls any, sc any, mlex any, env any, tpset any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaMtpRevOnto(acc, cls)
	} else if alTruthy(xaMtpHoleP(cls)) {
		return xaMtpRevOnto(acc, xaMtpHole(cls, mlex, env))
	} else {
		cl := alHead(cls)
		return xaMtpCaseCls(
			alTail(cls),
			sc,
			mlex,
			env,
			tpset,
			alCons(func() any {
				if alTruthy(xaMtpHoleP(cl)) {
					return xaMtpHole(cl, mlex, env)
				} else if pairp(cl) {
					return alCons(xaMtpOpaque(alHead(cl), mlex, env), xaMtpList(alTail(cl), sc, mlex, env, tpset))
				} else {
					return cl
				}
			}(), acc),
		)
	}
}

// Explicit-stack check detecting whether a template match pattern contains any `,` or `,@` unquote holes.
func xaMtpPatHasHole(stk any) any {
	if (stk == nil) {
		return nil
	} else if alTruthy(xaMtpHoleP(alHead(stk))) {
		return true
	} else if pairp(alHead(stk)) {
		return xaMtpPatHasHole(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else {
		return xaMtpPatHasHole(alTail(stk))
	}
}

// Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
// `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
func xaMtpPatSyms(stk any, sc any) any {
	if (stk == nil) {
		return sc
	} else if symbolp(alHead(stk)) {
		s := stringDowncase(alStr(alHead(stk)))
		if ((alHead(stk) == nil) || alEqual(s, "_") || alEqual(s, "t")) {
			return xaMtpPatSyms(alTail(stk), sc)
		} else {
			return xaMtpPatSyms(alTail(stk), xaAvlPut(s, true, sc))
		}
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		rem := alTail(stk)
		if (symbolp(alHead(p)) && (!(alHead(p) == nil))) {
			hs := stringDowncase(alStr(alHead(p)))
			if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
				return xaMtpPatSyms(rem, sc)
			} else if (alEqual(hs, ":") && pairp(alTail(p))) {
				return xaMtpPatSyms(alCons(alHead(alTail(p)), rem), sc)
			} else if ((alLen(hs) > 1) && alEqual(alAt(hs, 0), 58)) {
				if (alTail(p) == nil) {
					pun := alSub(hs, 1, alLen(hs))
					if (alEqual(pun, "_") || alEqual(pun, "t") || alEqual(pun, "nil")) {
						return xaMtpPatSyms(rem, sc)
					} else {
						return xaMtpPatSyms(rem, xaAvlPut(pun, true, sc))
					}
				} else if (pairp(alTail(p)) &&
					symbolp(alHead(alTail(p))) &&
					alEqual(stringDowncase(alStr(alHead(alTail(p)))), ":opt") &&
					pairp(alTail(alTail(p)))) {
					return xaMtpPatSyms(alCons(alHead(alTail(alTail(p))), rem), sc)
				} else {
					return xaMtpPatSyms(alCons(alTail(p), rem), sc)
				}
			} else {
				return xaMtpPatSyms(alCons(alTail(p), rem), sc)
			}
		} else {
			return xaMtpPatSyms(alCons(alHead(p), alCons(alTail(p), rem)), sc)
		}
	} else {
		return xaMtpPatSyms(alTail(stk), sc)
	}
}

// Rewrites `match`/`recv-match` clauses in a macro template with pattern-bound variables shadowing module bindings.
func xaMtpMatchCls(cls any, isrecv any, sc any, mlex any, env any, tpset any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaMtpRevOnto(acc, cls)
	} else if alTruthy(xaMtpHoleP(cls)) {
		return xaMtpRevOnto(acc, xaMtpHole(cls, mlex, env))
	} else {
		cl := alHead(cls)
		return xaMtpMatchCls(
			alTail(cls),
			isrecv,
			sc,
			mlex,
			env,
			tpset,
			alCons(func() any {
				if alTruthy(xaMtpHoleP(cl)) {
					return xaMtpHole(cl, mlex, env)
				} else if (pairp(cl) == nil) {
					return cl
				} else if (alTruthy(isrecv) &&
					pairp(alHead(cl)) &&
					symbolp(alHead(alHead(cl))) &&
					alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after") &&
					pairp(alTail(alHead(cl)))) {
					return alCons([]any{alHead(alHead(cl)), xaMtpSub(nth(1, alHead(cl)), sc, mlex, env, tpset)}, xaMtpList(alTail(cl), sc, mlex, env, tpset))
				} else if alTruthy(xaMtpPatHasHole([]any{alHead(cl)})) {
					return alCons(xaMtpOpaque(alHead(cl), mlex, env), xaMtpList(alTail(cl), xaMtpPatSyms([]any{alHead(cl)}, sc), mlex, env, tpset))
				} else {
					pr := xaModPatEval(alHead(cl), nil, env, sc, nil)
					return alCons(alHead(pr), xaMtpList(alTail(cl), alTail(pr), mlex, env, tpset))
				}
			}(), acc),
		)
	}
}

// Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable `__xa_b_*` aliases.
func xaMtpCallHead(s any, sc any, env any) any {
	r := xaMtpSym(s, sc, env)
	if (symbolp(r) && alEq(r, s) && (!(s == nil))) {
		nm := stringDowncase(alStr(s))
		if ((xaSbHasP(nm, sc) == nil) && alTruthy(xaMtpShieldedBiP(nm))) {
			return alSym(alCat("__xa_b_", nm))
		} else {
			return r
		}
	} else {
		return r
	}
}

// Rewrites a template `if-some` or `when-some` form with sequential binder scoping over `then`/body only (not `else`).
func xaMtpSomeForm(f any, isIf any, sc any, mlex any, env any, tpset any) any {
	if (pairp(alTail(f)) == nil) {
		return xaMtpOpaque(f, mlex, env)
	} else {
		spec := nth(1, f)
		rest := alTail(alTail(f))
		if alTruthy(xaMtpHoleP(spec)) {
			return alCons(alHead(f), alCons(xaMtpHole(spec, mlex, env), xaMtpList(rest, sc, mlex, env, tpset)))
		} else if (pairp(spec) &&
			(symbolp(alHead(spec)) || alTruthy(xaMtpHoleP(alHead(spec)))) &&
			alTruthy(xaProperListP(spec)) &&
			alEqual(xaListLen(spec), 2)) {
			br := xaMtpBndsLoop([]any{spec}, sc, true, sc, mlex, env, tpset, nil)
			nspec := alHead(alHead(br))
			bsc := alTail(br)
			if (alTruthy(isIf) && pairp(rest)) {
				return alCons(alHead(f), alCons(nspec, alCons(xaMtpSub(alHead(rest), bsc, mlex, env, tpset), xaMtpList(alTail(rest), sc, mlex, env, tpset))))
			} else {
				return alCons(alHead(f), alCons(nspec, xaMtpList(rest, bsc, mlex, env, tpset)))
			}
		} else if (pairp(spec) && alTruthy(xaMtpBndsOk(spec))) {
			br := xaMtpBndsLoop(spec, sc, true, sc, mlex, env, tpset, nil)
			bsc := alTail(br)
			if (alTruthy(isIf) && pairp(rest)) {
				return alCons(alHead(f), alCons(alHead(br), alCons(xaMtpSub(alHead(rest), bsc, mlex, env, tpset), xaMtpList(alTail(rest), sc, mlex, env, tpset))))
			} else {
				return alCons(alHead(f), alCons(alHead(br), xaMtpList(rest, bsc, mlex, env, tpset)))
			}
		} else {
			return xaMtpOpaque(f, mlex, env)
		}
	}
}

// Rewrites a template `if-match` or `when-match` form, scoping pattern binders over `then`/body only (not `else`).
func xaMtpIfmatchForm(f any, isIf any, sc any, mlex any, env any, tpset any) any {
	if ((pairp(alTail(f)) == nil) || (pairp(alTail(alTail(f))) == nil)) {
		return xaMtpOpaque(f, mlex, env)
	} else {
		pat := nth(1, f)
		nscrut := xaMtpSub(nth(2, f), sc, mlex, env, tpset)
		rest := alTail(alTail(alTail(f)))
		pr := func() any { if alTruthy(xaMtpPatHasHole([]any{pat})) { return alCons(xaMtpOpaque(pat, mlex, env), xaMtpPatSyms([]any{pat}, sc)) }; return xaModPatEval(pat, nil, env, sc, nil) }()
		npat := alHead(pr)
		psc := alTail(pr)
		if (alTruthy(isIf) && pairp(rest)) {
			return alCons(alHead(f), alCons(npat, alCons(nscrut, alCons(xaMtpSub(alHead(rest), psc, mlex, env, tpset), xaMtpList(alTail(rest), sc, mlex, env, tpset)))))
		} else {
			return alCons(alHead(f), alCons(npat, alCons(nscrut, xaMtpList(rest, psc, mlex, env, tpset))))
		}
	}
}

// Core scope-aware macro-template walker qualifying free module symbols while threading `tpset` into nested
// type annotations and leaving binders, quotes, and decls intact.
func xaMtpExprTp(f any, sc any, mlex any, env any, tpset any) any {
	if (pairp(f) == nil) {
		if (symbolp(f) && (!(f == nil))) {
			return xaMtpSym(f, sc, env)
		} else {
			return f
		}
	} else if alTruthy(xaMtpHoleP(f)) {
		return xaMtpHole(f, mlex, env)
	} else if (xaProperListP(f) == nil) {
		return xaMtpOpaque(f, mlex, env)
	} else if (symbolp(alHead(f)) == nil) {
		return xaMtpList(f, sc, mlex, env, tpset)
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		if (alEqual(hn, "quote") ||
			alEqual(hn, "__xa_vec_lit") ||
			alEqual(hn, "quasiquote") ||
			alEqual(hn, "unquote") ||
			alEqual(hn, "unquote-splicing") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type") ||
			alEqual(hn, "module") ||
			alEqual(hn, "import") ||
			alEqual(hn, "export")) {
			return xaMtpOpaque(f, mlex, env)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			return xaMtpLet(f, sc, mlex, env, tpset)
		} else if alEqual(hn, "lambda") {
			return xaMtpLambda(f, sc, mlex, env, tpset)
		} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			return xaMtpBindForm(f, sc, mlex, env, tpset)
		} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
			return xaMtpSomeForm(f, alEqual(hn, "if-some"), sc, mlex, env, tpset)
		} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
			return xaMtpIfmatchForm(f, alEqual(hn, "if-match"), sc, mlex, env, tpset)
		} else if (alEqual(hn, "def") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "defmacro")) {
			return xaMtpDef(f, sc, mlex, env, tpset)
		} else if alEqual(hn, "cond") {
			return alCons(alHead(f), xaMtpCondCls(alTail(f), sc, mlex, env, tpset, nil))
		} else if alEqual(hn, "case") {
			if pairp(alTail(f)) {
				return alCons(alHead(f), alCons(xaMtpSub(nth(1, f), sc, mlex, env, tpset), xaMtpCaseCls(alTail(alTail(f)), sc, mlex, env, tpset, nil)))
			} else {
				return f
			}
		} else if alEqual(hn, "match") {
			if pairp(alTail(f)) {
				return alCons(alHead(f), alCons(xaMtpSub(nth(1, f), sc, mlex, env, tpset), xaMtpMatchCls(alTail(alTail(f)), nil, sc, mlex, env, tpset, nil)))
			} else {
				return f
			}
		} else if alEqual(hn, "recv-match") {
			return alCons(alHead(f), xaMtpMatchCls(alTail(f), true, sc, mlex, env, tpset, nil))
		} else if (alEqual(hn, "if") ||
			alEqual(hn, "and") ||
			alEqual(hn, "or") ||
			alEqual(hn, "progn") ||
			alEqual(hn, "__xa_while") ||
			alEqual(hn, "catch-return") ||
			alEqual(hn, "return-val") ||
			alEqual(hn, "values") ||
			alEqual(hn, "with-arena") ||
			alEqual(hn, "future") ||
			alEqual(hn, "->>")) {
			return alCons(alHead(f), xaMtpList(alTail(f), sc, mlex, env, tpset))
		} else {
			return alCons(xaMtpCallHead(alHead(f), sc, env), xaMtpList(alTail(f), sc, mlex, env, tpset))
		}
	}
}

// Entry point for scope-aware macro-template expression walking with an initially empty type-parameter set.
func xaMtpExpr(f any, sc any, mlex any, env any) any {
	return xaMtpExprTp(f, sc, mlex, env, nil)
}

// names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
func xaMtpDefNames(stk any, sc any) any {
	if (stk == nil) {
		return sc
	} else if (pairp(alHead(stk)) == nil) {
		return xaMtpDefNames(alTail(stk), sc)
	} else {
		x := alHead(stk)
		hd := alHead(x)
		hn := func() any { if symbolp(hd) { return stringDowncase(alStr(hd)) }; return "" }()
		sc2 := func() any {
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "defmacro")) &&
				pairp(alTail(x)) &&
				(!(xaDefHdrName(nth(1, x)) == nil))) {
				return xaAvlPut(stringDowncase(alStr(xaDefHdrName(nth(1, x)))), true, sc)
			} else {
				return sc
			}
		}()
		return xaMtpDefNames(alCons(alHead(x), alCons(alTail(x), alTail(stk))), sc2)
	}
}

// Entry point for template hygiene rewriting; pre-seeds scope with names defined by the template so they
// stay use-site local.
func xaModTplRoot(form any, mlex any, env any) any {
	return xaMtpExpr(form, xaMtpDefNames([]any{form}, nil), mlex, env)
}

// Element-by-element quasiquote rewriter for `__xa_vec_lit` bodies so literal `unquote`/`quasiquote` symbols
// inside vectors never hijack the tail spine.
func xaModRwQqVec(xs any, depth any, lex any, env any, kstk any) any {
	if (pairp(xs) == nil) {
		return xaModRwQqCont(xs, lex, env, kstk)
	} else {
		return xaModRwQqEval(alHead(xs), depth, lex, env, alCons([]any{3, alTail(xs), depth}, kstk))
	}
}

// Explicit-stack quasiquote rewriter for non-template data: leaves template structure untouched and
// qualifies depth-0 unquotes.
func xaModRwQqEval(form any, depth any, lex any, env any, kstk any) any {
	if (pairp(form) == nil) {
		return xaModRwQqCont(form, lex, env, kstk)
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
			return xaModRwQqVec(tl, depth, lex, env, alCons([]any{1, hd}, kstk))
		} else if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "unquote") ||
				alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if alEqual(depth, 0) {
				return xaModRwQqCont([]any{hd, xaModRwExpr(alHead(tl), lex, env)}, lex, env, kstk)
			} else {
				return xaModRwQqEval(alHead(tl), (depth - 1), lex, env, alCons([]any{2, hd}, kstk))
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaModRwQqEval(alHead(tl), (depth + 1), lex, env, alCons([]any{2, hd}, kstk))
		} else {
			return xaModRwQqEval(hd, depth, lex, env, alCons([]any{0, tl, depth}, kstk))
		}
	}
}

// Continuation step of `xa-mod-rw-qq-eval` rebuilding rewritten quasiquote cons trees and nested unquote wrappers.
func xaModRwQqCont(val any, lex any, env any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			return xaModRwQqEval(nth(1, fr), nth(2, fr), lex, env, alCons([]any{1, val}, rem))
		} else if alEqual(kind, 1) {
			return xaModRwQqCont(alCons(nth(1, fr), val), lex, env, rem)
		} else if alEqual(kind, 3) {
			return xaModRwQqVec(nth(1, fr), nth(2, fr), lex, env, alCons([]any{1, val}, rem))
		} else {
			return xaModRwQqCont([]any{nth(1, fr), val}, lex, env, rem)
		}
	}
}

// macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
// macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
func xaModRwCsym(s any, lex any, env any, callp any) any {
	r := xaModRwSym(s, lex, nil, env)
	if (alTruthy(callp) &&
		(!(nth(7, env) == nil)) &&
		(!(nth(0, env) == nil)) &&
		symbolp(s) &&
		(!(s == nil)) &&
		(!(nth(10, env) == nil))) {
		nm := stringDowncase(alStr(s))
		if ((xaSbHasP(nm, lex) == nil) &&
			(!(xaSbHasP(nm, nth(10, env)) == nil)) &&
			alEqual(stringDowncase(alStr(r)), alCat(nth(0, env), alCat("/", nm)))) {
			return alSym(alCat(nth(0, env), alCat("/__xa_mh_", nm)))
		} else {
			return r
		}
	} else {
		return r
	}
}

// Main explicit-stack module-expression rewriter resolving imports, aliases, local defs, and hygienic
// macro-time templates.
func xaModRwExprEval(expr any, lex any, env any, kstk any) any {
	if (pairp(expr) == nil) {
		if symbolp(expr) {
			return xaModRwExprCont(xaModRwCsym(expr, lex, env, true), lex, env, kstk)
		} else {
			return xaModRwExprCont(expr, lex, env, kstk)
		}
	} else if (xaModProperListP(alTail(expr)) == nil) {
		return xaModRwExprCont(expr, lex, env, kstk)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaModRwExprList(expr, lex, env, kstk)
		} else {
			hn := stringDowncase(alStr(hd))
			if alTruthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match")) {
				return xaModRwExprCont(xaModRwBform(hd, hn, args, lex, env), lex, env, kstk)
			} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaModRwExprCont(
					func() any {
						if (alEqual(hn, "quote") &&
							(!(nth(7, env) == nil)) &&
							pairp(args) &&
							alTruthy(xaMflMemq(expr, nth(8, env)))) {
							return []any{hd, xaMtpSym(alHead(args), nil, env)}
						} else {
							return expr
						}
					}(),
					lex,
					env,
					kstk,
				)
			} else if alEqual(hn, "quasiquote") {
				if (pairp(args) && (alTail(args) == nil)) {
					return xaModRwExprCont(
						[]any{
							hd,
							func() any { if ((!(nth(7, env) == nil)) && alTruthy(xaMflMemq(expr, nth(8, env)))) { return xaModTplRoot(alHead(args), lex, env) }; return xaModRwQqEval(alHead(args), 0, lex, env, nil) }(),
						},
						lex,
						env,
						kstk,
					)
				} else {
					panic("Malformed quasiquote: expects 1 argument")
				}
			} else if alEqual(hn, "module") {
				panic("Module error: module must be at top level")
			} else if alEqual(hn, "import") {
				panic("Module error: (import ...) is only allowed at top level or inside (module ...)")
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				pairp(args) &&
				alTruthy(xaModBndsPairListP(alHead(args)))) {
				bnds := alHead(args)
				body := alTail(args)
				if (bnds == nil) {
					return xaModRwExprList(body, lex, env, alCons([]any{1, []any{hd, nil}}, kstk))
				} else {
					b0 := alHead(bnds)
					nlhs := xaModRwBndPair(b0, lex, nil, env)
					return xaModRwExprEval(
						nth(1, b0),
						lex,
						env,
						alCons([]any{2, hd, nil, alTail(bnds), body, nlhs, lex, alEqual(hn, "let*"), lex}, kstk),
					)
				}
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xaModProperListP(alHead(args)))) {
				pr := xaModRwParams(alHead(args), lex, env)
				return xaModRwExprEval(
					nth(1, args),
					lex,
					env,
					alCons([]any{3, hd, nth(0, pr), alTail(alTail(args)), nth(1, pr)}, kstk),
				)
			} else if (alEqual(hn, "lambda") && pairp(args) && alTruthy(xaModProperListP(alHead(args)))) {
				lh := xaParseLambdaHdr(args)
				pr := xaModRwParams(nth(0, lh), lex, env)
				pfx := func() any { if alTruthy(nth(2, lh)) { return []any{hd, nth(0, pr), alSym("->"), xaModRwRetSig(nth(3, lh), nth(1, pr), env)} }; return []any{hd, nth(0, pr)} }()
				return xaModRwExprList(nth(4, lh), nth(1, pr), env, alCons([]any{1, pfx}, kstk))
			} else if (alEqual(hn, "case") && pairp(args) && alTruthy(xaModAllProperPairsP(alTail(args)))) {
				return xaModRwExprEval(alHead(args), lex, env, alCons([]any{4, hd, alTail(args), lex}, kstk))
			} else if (alEqual(hn, "cond") && alTruthy(xaModAllProperPairsP(args))) {
				return xaModRwExprCond(args, lex, env, kstk)
			} else if (alEqual(hn, "match") && pairp(args) && alTruthy(xaModAllProperPairsP(alTail(args)))) {
				return xaModRwExprEval(alHead(args), lex, env, alCons([]any{6, hd, alTail(args), lex}, kstk))
			} else if (alEqual(hn, "recv-match") && alTruthy(xaModAllProperPairsP(args))) {
				return xaModRwExprMatchcls(args, true, lex, env, alCons([]any{1, []any{hd}}, kstk))
			} else if (alEqual(hn, "if") ||
				alEqual(hn, "and") ||
				alEqual(hn, "or") ||
				alEqual(hn, "progn") ||
				alEqual(hn, "__xa_while") ||
				alEqual(hn, "catch-return") ||
				alEqual(hn, "return-val") ||
				alEqual(hn, "values") ||
				alEqual(hn, "with-arena") ||
				alEqual(hn, "let") ||
				alEqual(hn, "let*") ||
				alEqual(hn, "par-let") ||
				alEqual(hn, "mv-let") ||
				alEqual(hn, "bind") ||
				alEqual(hn, "lambda") ||
				alEqual(hn, "case") ||
				alEqual(hn, "cond") ||
				alEqual(hn, "match") ||
				alEqual(hn, "recv-match") ||
				alEqual(hn, "future") ||
				alEqual(hn, "->>")) {
				return xaModRwExprList(args, lex, env, alCons([]any{1, []any{hd}}, kstk))
			} else if (alEqual(hn, "pack-dyn") && pairp(args)) {
				return xaModRwExprList(
					alTail(args),
					lex,
					env,
					alCons([]any{1, []any{hd, xaModRwDynSpec(alHead(args), xaNthSafe(11, env), env)}}, kstk),
				)
			} else if alEqual(hn, "__xa_setq") {
				v := xaModRwSym(alHead(args), lex, nil, env)
				return xaModRwExprList(alTail(args), lex, env, alCons([]any{1, []any{hd, v}}, kstk))
			} else {
				nhd := xaModRwCsym(hd, lex, env, xaMflMemq(expr, nth(8, env)))
				return xaModRwExprList(args, lex, env, alCons([]any{1, []any{nhd}}, kstk))
			}
		}
	}
}

// Explicit-stack helper rewriting every test and body expression of a `cond` form during module qualification.
func xaModRwExprCond(cls any, lex any, env any, kstk any) any {
	if (cls == nil) {
		return xaModRwExprCont([]any{alSym("cond")}, lex, env, kstk)
	} else {
		return xaModRwExprList(
			alHead(cls),
			lex,
			env,
			alCons([]any{5, nil, alTail(cls), lex}, alCons([]any{1, []any{alSym("cond")}}, kstk)),
		)
	}
}

// Explicit-stack helper rewriting `case` clause bodies during module qualification while keeping key datums literal.
func xaModRwExprCasecls(cls any, lex any, env any, kstk any) any {
	if (cls == nil) {
		return xaModRwExprCont(nil, lex, env, kstk)
	} else {
		cl0 := alHead(cls)
		return xaModRwExprList(
			alTail(cl0),
			lex,
			env,
			alCons([]any{7, nil, alTail(cls), alHead(cl0), lex}, kstk),
		)
	}
}

// Explicit-stack helper qualifying `match`/`recv-match` patterns, `:after` timeouts, and arm bodies with pattern scope.
func xaModRwExprMatchcls(cls any, isrecv any, lex any, env any, kstk any) any {
	if (cls == nil) {
		return xaModRwExprCont(nil, lex, env, kstk)
	} else {
		cl0 := alHead(cls)
		if (alTruthy(isrecv) &&
			pairp(alHead(cl0)) &&
			symbolp(alHead(alHead(cl0))) &&
			alEqual(stringDowncase(alStr(alHead(alHead(cl0)))), ":after")) {
			a0 := alHead(cl0)
			return xaModRwExprEval(
				nth(1, a0),
				lex,
				env,
				alCons([]any{9, nil, alTail(cls), alTail(cl0), isrecv, lex}, kstk),
			)
		} else {
			pr := xaModPatEval(alHead(cl0), nil, env, lex, nil)
			npat := alHead(pr)
			clex := alTail(pr)
			return xaModRwExprList(
				alTail(cl0),
				clex,
				env,
				alCons([]any{8, nil, alTail(cls), npat, isrecv, lex}, kstk),
			)
		}
	}
}

// Continuation machine for `xa-mod-rw-expr-eval` reconstructing qualified `let*`, `mv-let`, `case`, `cond`,
// and `match` forms.
func xaModRwExprCont(val any, lex any, env any, kstk any) any {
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
				return xaModRwExprCont(reverse(ndone), lex, env, rem)
			} else {
				return xaModRwExprEval(
					alHead(todo),
					nth(3, fr),
					env,
					alCons([]any{0, ndone, alTail(todo), nth(3, fr)}, rem),
				)
			}
		} else if alEqual(kind, 1) {
			return xaModRwExprCont(xaAppendFast(nth(1, fr), val), lex, env, rem)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			ndone := alCons([]any{nth(5, fr), val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			curlex := nth(6, fr)
			isstar := nth(7, fr)
			baselex := nth(8, fr)
			vn := stringDowncase(alStr(xaMacBndVar([]any{nth(5, fr), nil})))
			nextlex := func() any { if alTruthy(isstar) { return xaAvlPut(vn, true, curlex) }; return curlex }()
			if (btodo == nil) {
				rbnds := reverse(ndone)
				f_lex := func() any { if alTruthy(isstar) { return nextlex }; return xaModLexAddBnds(rbnds, baselex) }()
				return xaModRwExprList(body, f_lex, env, alCons([]any{1, []any{hd, rbnds}}, rem))
			} else {
				bn := alHead(btodo)
				nlhs := xaModRwBndPair(bn, nextlex, nil, env)
				return xaModRwExprEval(
					nth(1, bn),
					nextlex,
					env,
					alCons([]any{2, hd, ndone, alTail(btodo), body, nlhs, nextlex, isstar, baselex}, rem),
				)
			}
		} else if alEqual(kind, 3) {
			return xaModRwExprList(
				nth(3, fr),
				nth(4, fr),
				env,
				alCons([]any{1, []any{nth(1, fr), nth(2, fr), val}}, rem),
			)
		} else if alEqual(kind, 4) {
			return xaModRwExprCasecls(nth(2, fr), nth(3, fr), env, alCons([]any{1, []any{nth(1, fr), val}}, rem))
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaModRwExprCont(reverse(ndone), lex, env, rem)
			} else {
				return xaModRwExprList(
					alHead(todo),
					nth(3, fr),
					env,
					alCons([]any{5, ndone, alTail(todo), nth(3, fr)}, rem),
				)
			}
		} else if alEqual(kind, 6) {
			return xaModRwExprMatchcls(
				nth(2, fr),
				nil,
				nth(3, fr),
				env,
				alCons([]any{1, []any{nth(1, fr), val}}, rem),
			)
		} else if alEqual(kind, 7) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaModRwExprCont(reverse(ndone), lex, env, rem)
			} else {
				nxt := alHead(todo)
				return xaModRwExprList(
					alTail(nxt),
					nth(4, fr),
					env,
					alCons([]any{7, ndone, alTail(todo), alHead(nxt), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(kind, 8) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaModRwExprCont(reverse(ndone), lex, env, rem)
			} else {
				nxt := alHead(todo)
				if (alTruthy(nth(4, fr)) &&
					pairp(alHead(nxt)) &&
					symbolp(alHead(alHead(nxt))) &&
					alEqual(stringDowncase(alStr(alHead(alHead(nxt)))), ":after")) {
					return xaModRwExprEval(
						nth(1, alHead(nxt)),
						nth(5, fr),
						env,
						alCons([]any{9, ndone, alTail(todo), alTail(nxt), true, nth(5, fr)}, rem),
					)
				} else {
					pr := xaModPatEval(alHead(nxt), nil, env, nth(5, fr), nil)
					return xaModRwExprList(
						alTail(nxt),
						alTail(pr),
						env,
						alCons([]any{8, ndone, alTail(todo), alHead(pr), nth(4, fr), nth(5, fr)}, rem),
					)
				}
			}
		} else {
			abody := xaModRwExprs(nth(3, fr), nth(5, fr), env)
			ncl := alCons([]any{alSym(":after"), val}, abody)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaModRwExprCont(reverse(ndone), lex, env, rem)
			} else {
				nxt := alHead(todo)
				pr := xaModPatEval(alHead(nxt), nil, env, nth(5, fr), nil)
				return xaModRwExprList(
					alTail(nxt),
					alTail(pr),
					env,
					alCons([]any{8, ndone, alTail(todo), alHead(pr), true, nth(5, fr)}, rem),
				)
			}
		}
	}
}

// Entry point qualifying all module-scoped references in an expression under a given lexical scope.
func xaModRwExpr(expr any, lex any, env any) any {
	return xaModRwExprEval(expr, lex, env, nil)
}

// Qualifies a list of expressions under a shared lexical scope during module expansion.
func xaModRwExprs(xs any, lex any, env any) any {
	if (xs == nil) {
		return nil
	} else {
		return xaModRwExprsLoop(xs, lex, env, nil)
	}
}

// Tail-recursive driver applying `xa-mod-rw-expr` across a list of expressions.
func xaModRwExprsLoop(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaModRwExprsLoop(alTail(xs), lex, env, alCons(xaModRwExpr(alHead(xs), lex, env), acc))
	}
}

// Adds all parameter names of a `defun`/`lambda` to the lexical scope AVL set before rewriting predicates and bodies
// (stopping at a bare-symbol or dotted parameter tail, which the post-expansion shape check rejects).
func xaModParamLexLoop(ps any, lex any) any {
	if (!pairp(ps)) {
		return lex
	} else {
		p := alHead(ps)
		nm := stringDowncase(func() any { if pairp(p) { return alStr(alHead(p)) }; return alStr(p) }())
		return xaModParamLexLoop(alTail(ps), xaAvlPut(nm, true, lex))
	}
}

// Qualifies parameter type annotations and optional refinement predicates while building the rewritten parameter list;
// a bare-symbol or dotted parameter tail is kept verbatim so the post-expansion shape check still reports it.
func xaModRwParamsLoop(ps any, lex any, env any, acc any) any {
	if (ps == nil) {
		return []any{reverse(acc), lex}
	} else if (!pairp(ps)) {
		return []any{xaRevPrepend(acc, ps), lex}
	} else {
		return xaModRwParamsLoop(alTail(ps), lex, env, alCons(xaModRwParamSpec(alHead(ps), lex, env), acc))
	}
}

// Qualifies one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
// `(x . T)`, extra elements, a dotted tail) so the post-expansion checks reject it exactly as in a module-free program.
func xaModRwParamSpec(p any, lex any, env any) any {
	if (pairp(p) && pairp(alTail(p))) {
		nt := xaModRwTypeLex(nth(1, p), xaNthSafe(11, env), env, lex)
		tl := alTail(alTail(p))
		if pairp(tl) {
			return alCons(alHead(p), alCons(nt, alCons(xaModRwExpr(alHead(tl), lex, env), alTail(tl))))
		} else {
			return alCons(alHead(p), alCons(nt, tl))
		}
	} else {
		return p
	}
}

// Qualifies a parameter list and returns `(rewritten-params extended-lex-scope)` with parameters in scope
// for predicates.
func xaModRwParams(ps any, lex any, env any) any {
	nlex := xaModParamLexLoop(ps, lex)
	return xaModRwParamsLoop(ps, nlex, env, nil)
}

// Qualifies leading `requires`/`ensures`/`decreases` clauses (adding `result` to scope for `ensures`) and
// the function body.
func xaModRwContractsBody(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		f := alHead(xs)
		if ((!(alTail(xs) == nil)) && pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "ensures") {
				elex := xaAvlPut("result", true, lex)
				return xaModRwContractsBody(
					alTail(xs),
					lex,
					env,
					alCons(alCons(alHead(f), xaModRwExprs(alTail(f), elex, env)), acc),
				)
			} else if (alEqual(hn, "requires") || alEqual(hn, "decreases")) {
				return xaModRwContractsBody(
					alTail(xs),
					lex,
					env,
					alCons(alCons(alHead(f), xaModRwExprs(alTail(f), lex, env)), acc),
				)
			} else {
				return xaModRwExprsRev(xs, lex, env, acc)
			}
		} else {
			return xaModRwExprsRev(xs, lex, env, acc)
		}
	}
}

// Tail-recursively qualifies remaining body forms onto an existing reversed accumulator.
func xaModRwExprsRev(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaModRwExprsRev(alTail(xs), lex, env, alCons(xaModRwExpr(alHead(xs), lex, env), acc))
	}
}

