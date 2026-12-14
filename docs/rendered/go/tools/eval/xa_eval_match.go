// [Alien pure view (go) | 225 fns, 0 structs | 23 effectful]
// effects: sys-exec=1, io=4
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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
func alVecFromList(xs any) []any {
	if s, ok := xs.([]any); ok {
		out := make([]any, len(s))
		copy(out, s)
		return out
	}
	var out []any
	for p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {
		out = append(out, p.Head)
		xs = p.Tail
	}
	return out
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
func alValues(xs ...any) []any { return xs }

// Builds the struct/ADT table the compiler's xa-mac-collect-structs gives match expansion, from top-level forms only:
// "s:<name>" -> struct field count, "v:<variant>" -> #(type nfields), "d:<type>" -> #(type variants tparams) with
// variants #(name nfields field-types) in declaration order, " tp" -> every generic struct/data tparam, and for the
// alias pass "n:<name>" -> struct/data tparam count, "t:<alias>" -> #(tparams target), " al" -> t when aliases exist.
func xaeSmvTable(forms any, smap any) any {
	return xaeSmvTableLoop(
		forms,
		smap,
		xaeSmvDeclLoop(forms, alPut(alPut(map[any]any{}, " tp", map[any]any{}), " smap", smap)),
	)
}

// Pass 1: records struct/data tparam counts and generic tparams, and top-level type aliases (xa-ta-collect-sd-loop,
// xa-ta-collect-aliases); malformed declarations are skipped, their own validation reports them.
func xaeSmvDeclLoop(forms any, tbl any) any {
	if pairp(forms) {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)) && alTruthy(xaeProperListP(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		hdr := func() any { if alEqual(hn, "") { return nil }; return xaeSmvTypeHdr(alHead(alTail(f))) }()
		return xaeSmvDeclLoop(
			alTail(forms),
			func() any {
				if (hdr == nil) {
					return tbl
				} else if (alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "newtype")) {
					return xaeSmvAddTps(
						alPut(tbl, alCat("n:", alHead(hdr)), xaeProperListLenLoop(alTail(hdr), 0)),
						alTail(hdr),
					)
				} else if (alEqual(hn, "type") && (xaeProperListLenLoop(f, 0) == 3)) {
					return alPut(alPut(tbl, alCat("t:", alHead(hdr)), []any{alTail(hdr), nth(2, f)}), " al", true)
				} else {
					return tbl
				}
			}(),
		)
	} else {
		return tbl
	}
}

// Pass 2: folds xae-smv-table-form over the top-level forms.
func xaeSmvTableLoop(forms any, smap any, tbl any) any {
	if pairp(forms) {
		return xaeSmvTableLoop(alTail(forms), smap, xaeSmvTableForm(alHead(forms), smap, tbl))
	} else {
		return tbl
	}
}

// Adds one top-level struct or data declaration; a malformed one is skipped (its own validation reports it) and the
// first declaration of a name wins.
func xaeSmvTableForm(f any, smap any, tbl any) any {
	if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)) && alTruthy(xaeProperListP(f))) {
		hn := stringDowncase(alStr(alHead(f)))
		hdr := xaeSmvTypeHdr(alHead(alTail(f)))
		if (hdr == nil) {
			return tbl
		} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
			return xaeSmvTableStruct(f, hdr, smap, tbl)
		} else if alEqual(hn, "data") {
			return xaeSmvTableData(f, hdr, tbl)
		} else {
			return tbl
		}
	} else {
		return tbl
	}
}

// Leniently parses a struct/data/alias header into (lowercase-name . lowercase-tparams), or nil when malformed.
func xaeSmvTypeHdr(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		return alCons(stringDowncase(alStr(hdr)), nil)
	} else if (pairp(hdr) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		pairp(alTail(hdr)) &&
		alTruthy(xaeProperListP(hdr))) {
		return alCons(stringDowncase(alStr(alHead(hdr))), reverse(xaeCollectSymStrs(alTail(hdr), nil)))
	} else {
		return nil
	}
}

// Records every generic type parameter name in the table's " tp" set (the compiler's __all_tparams).
func xaeSmvAddTps(tbl any, tps any) any {
	if (tps == nil) {
		return tbl
	} else {
		return alPut(tbl, " tp", xaeTparamSet(tps, alGet(tbl, " tp")))
	}
}

// Registers a struct's field count, using the evaluator's struct field-list reading (one `(f T)` spec vs a field list).
func xaeSmvTableStruct(f any, hdr any, smap any, tbl any) any {
	key := alCat("s:", alHead(hdr))
	fields := xaeDefstructRawFields(alTail(alTail(f)), xaeTparamSet(alTail(hdr), map[any]any{}), smap)
	nf := xaeProperListLenLoop(fields, 0)
	if (alHas(tbl, key) || (nf < 0)) {
		return tbl
	} else {
		return alPut(tbl, key, nf)
	}
}

// Registers an ADT with its variants (field counts and alias-expanded field types); a declaration with a malformed
// variant or field spec is skipped.
func xaeSmvTableData(f any, hdr any, tbl any) any {
	tname := alHead(hdr)
	vs := func() any { if alHas(tbl, alCat("d:", tname)) { return alSym("bad") }; return xaeSmvVariants(alTail(alTail(f)), xaeSmvIdSub(alTail(hdr), map[any]any{}), tbl, nil) }()
	if alEq(vs, alSym("bad")) {
		return tbl
	} else {
		return xaeSmvPutVars(vs, tname, alPut(tbl, alCat("d:", tname), []any{tname, vs, alTail(hdr)}))
	}
}

// Parses the variant specs of a data declaration into #(name nfields field-types), or the symbol `bad`.
func xaeSmvVariants(vars any, sub any, tbl any, acc any) any {
	if (vars == nil) {
		return reverse(acc)
	} else if (!pairp(vars)) {
		return alSym("bad")
	} else {
		v := alHead(vars)
		if (symbolp(v) && (!(v == nil))) {
			return xaeSmvVariants(alTail(vars), sub, tbl, alCons([]any{stringDowncase(alStr(v)), 0, nil}, acc))
		} else if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil)) && alTruthy(xaeProperListP(v))) {
			raws := xaeSmvRawFtypes(alTail(v), sub, tbl, nil)
			if alEq(raws, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaeSmvVariants(
					alTail(vars),
					sub,
					tbl,
					alCons([]any{stringDowncase(alStr(alHead(v))), xaeProperListLenLoop(raws, 0), raws}, acc),
				)
			}
		} else {
			return alSym("bad")
		}
	}
}

// True when bare variant field symbol `sp` auto-promotes to a typed field (0-arity declared type, in-scope value
// generic parameter, or nullary builtin value type), matching `xae-rewrite-fields-type-promote` and the AOT compiler.
func xaeSmvBarePromP(sp any, sub any, tbl any) bool {
	if ((sp == nil) || alEq(sp, true)) {
		return nil
	} else {
		low := stringDowncase(alStr(sp))
		nar := alGet(tbl, alCat("n:", low))
		tal := alGet(tbl, alCat("t:", low))
		sar := xaeLookupTdeclArity(low, alGet(tbl, " smap"))
		if (!(nar == nil)) {
			return (nar == 0)
		} else if (!(tal == nil)) {
			return (alAt(tal, 0) == nil)
		} else if (!(sar == nil)) {
			return (sar == 0)
		} else if (alHas(sub, low) && (alLen(low) > 0) && (!(alAt(low, 0) == 33))) {
			return true
		} else {
			return xaePromotableBuiltinP(sp)
		}
	}
}

// Field types of a variant's field specs (0 for an untyped field, as xa-mac-struct-rawftypes) after bare-symbol
// auto-promotion and the compiler's alias pass, or `bad` for a malformed spec.
func xaeSmvRawFtypes(specs any, sub any, tbl any, acc any) any {
	if (specs == nil) {
		return reverse(acc)
	} else {
		sp := alHead(specs)
		if (symbolp(sp) && (!(sp == nil))) {
			return xaeSmvRawFtypes(
				alTail(specs),
				sub,
				tbl,
				alCons(func() any { if alTruthy(xaeSmvBarePromP(sp, sub, tbl)) { return xaeSmvExpandType(sp, sub, tbl) }; return 0 }(), acc),
			)
		} else if (pairp(sp) && symbolp(alHead(sp)) && pairp(alTail(sp)) && (alTail(alTail(sp)) == nil)) {
			return xaeSmvRawFtypes(
				alTail(specs),
				sub,
				tbl,
				alCons(xaeSmvExpandType(alHead(alTail(sp)), sub, tbl), acc),
			)
		} else {
			return alSym("bad")
		}
	}
}

// Registers each variant name of an ADT as "v:<name>" -> #(type nfields), keeping the first owner of a name.
func xaeSmvPutVars(vs any, tname any, tbl any) any {
	if (vs == nil) {
		return tbl
	} else {
		key := alCat("v:", alAt(alHead(vs), 0))
		return xaeSmvPutVars(
			alTail(vs),
			tname,
			func() any { if alHas(tbl, key) { return tbl }; return alPut(tbl, key, []any{tname, alAt(alHead(vs), 1)}) }(),
		)
	}
}

// Identity substitution of enclosing type parameters, which shadow aliases (xa-ta-tpset-submap).
func xaeSmvIdSub(tps any, acc any) any {
	if pairp(tps) {
		return xaeSmvIdSub(alTail(tps), alPut(acc, alHead(tps), alSym(alHead(tps))))
	} else {
		return acc
	}
}

// Applies the compiler's alias pass to a declared type when the program has aliases (it skips the pass otherwise).
func xaeSmvExpandType(te any, sub any, tbl any) any {
	if alTruthy(alGet(tbl, " al")) {
		return xaeSmvTa(te, sub, map[any]any{}, tbl, 64)
	} else {
		return te
	}
}

// Mirrors the compiler's type-alias expansion (xa-ta-exp-eval), which rewrites declared types before match expansion:
// aliases are substituted (`submap` binds shadowing type parameters and alias parameters) and, inside an alias body, a
// bare non-generic struct/data name becomes `(struct Name)`, an opaque domain for exhaustiveness. Expansion errors
// (arity, cycles) keep the type as written; the evaluator's alias validation reports them.
func xaeSmvTa(te any, submap any, vis any, tbl any, fuel int64) any {
	if (fuel <= 0) {
		return te
	} else if (symbolp(te) && (!(te == nil))) {
		low := stringDowncase(alStr(te))
		ent := alGet(tbl, alCat("t:", low))
		if alHas(submap, low) {
			return alGet(submap, low)
		} else if (ent == nil) {
			if ((alLen(vis) > 0) && alEqual(alGet(tbl, alCat("n:", low)), 0)) {
				return []any{alSym("struct"), te}
			} else {
				return te
			}
		} else if ((!(alAt(ent, 0) == nil)) || alHas(vis, low)) {
			return te
		} else {
			return xaeSmvTa(alAt(ent, 1), map[any]any{}, alPut(vis, low, true), tbl, alWrap((fuel - 1)))
		}
	} else if (pairp(te) && symbolp(alHead(te)) && (!(alHead(te) == nil)) && alTruthy(xaeProperListP(te))) {
		hs := stringDowncase(alStr(alHead(te)))
		ent := alGet(tbl, alCat("t:", hs))
		if (alEqual(hs, "struct") || alEqual(hs, "fn")) {
			return te
		} else if (ent == nil) {
			if (alTail(te) == nil) {
				return te
			} else {
				return alCons(alHead(te), xaeSmvTaList(alTail(te), submap, vis, tbl, fuel))
			}
		} else if (alHas(vis, hs) ||
			(!(xaeProperListLenLoop(alAt(ent, 0), 0) == xaeProperListLenLoop(alTail(te), 0)))) {
			return te
		} else {
			return xaeSmvTa(
				alAt(ent, 1),
				xaeSmvBindSub(alAt(ent, 0), xaeSmvTaList(alTail(te), submap, vis, tbl, fuel), map[any]any{}),
				alPut(vis, hs, true),
				tbl,
				alWrap((fuel - 1)),
			)
		}
	} else {
		return te
	}
}

// Expands each type of a list (alias arguments or constructor arguments) under the current substitution.
func xaeSmvTaList(xs any, submap any, vis any, tbl any, fuel int64) any {
	if pairp(xs) {
		return alCons(xaeSmvTa(alHead(xs), submap, vis, tbl, fuel), xaeSmvTaList(alTail(xs), submap, vis, tbl, fuel))
	} else {
		return nil
	}
}

// Binds alias parameters to their expanded argument types (xa-ta-bind-submap).
func xaeSmvBindSub(tps any, vals any, acc any) any {
	if (pairp(tps) && pairp(vals)) {
		return xaeSmvBindSub(alTail(tps), alTail(vals), alPut(acc, alHead(tps), alHead(vals)))
	} else {
		return acc
	}
}

// Variant record #(type nfields) of a lowercase name, or nil.
func xaeSmvVar(tbl any, nm string) any {
	return alGet(tbl, alCat("v:", nm))
}

// Mirrors xa-mac-pat-var-sym-p: a symbol other than `_`, `nil` and `t` binds a variable unless, in an ADT match, it
// names a variant.
func xaeSmvPvarP(p any, allowAdt any, tbl any) bool {
	return (symbolp(p) &&
		alTruthy(func() any {
			nm := stringDowncase(alStr(p))
			return ((!(alEqual(nm, "_"))) &&
				(!(alEqual(nm, "nil"))) &&
				(!(alEqual(nm, "t"))) &&
				((!alTruthy(allowAdt)) || (xaeSmvVar(tbl, nm) == nil)))
		}()))
}

// Mirrors xa-mac-pat-dup-loop: no pattern binds a variable twice along any `or` path, within the compiler's limits
// (65536 steps, 512 `or` patterns, 64 queued alternatives).
func xaeSmvDupLoop(stk any, seen any, alts any, allowAdt any, tbl any, brcnt int64, orsteps int64, steps int64) any {
	if (steps > 65536) {
		return xaeRaise("Match pattern complexity limit exceeded")
	} else {
		nsteps := alWrap((steps + 1))
		if (stk == nil) {
			if (alts == nil) {
				return true
			} else {
				return xaeSmvDupLoop(
					alHead(alHead(alts)),
					alTail(alHead(alts)),
					alTail(alts),
					allowAdt,
					tbl,
					brcnt,
					orsteps,
					nsteps,
				)
			}
		} else if alTruthy(xaeSmvPvarP(alHead(stk), allowAdt, tbl)) {
			low := stringDowncase(alStr(alHead(stk)))
			if alHas(seen, low) {
				return xaeRaise(alCat("Match error: duplicate pattern variable ", alStr(alHead(stk))))
			} else {
				return xaeSmvDupLoop(alTail(stk), alPut(seen, low, true), alts, allowAdt, tbl, brcnt, orsteps, nsteps)
			}
		} else if ((!pairp(alHead(stk))) || (!symbolp(alHead(alHead(stk))))) {
			return xaeSmvDupLoop(alTail(stk), seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps)
		} else {
			p := alHead(stk)
			rem := alTail(stk)
			hn := stringDowncase(alStr(alHead(p)))
			if (!alTruthy(xaeProperListP(alTail(p)))) {
				return xaeRaise(func() any { if alEqual(hn, "or") { return "match: invalid or pattern" }; return "match: invalid pattern list" }())
			} else if alEqual(hn, "quote") {
				if (pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
					return xaeSmvDupLoop(rem, seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps)
				} else {
					return xaeRaise("Match error: quote pattern expects 1 argument")
				}
			} else if alEqual(hn, "__xa_vec_lit") {
				return xaeSmvDupLoop(rem, seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps)
			} else if alEqual(hn, ":") {
				sub := func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), rem) }; return rem }()
				return xaeSmvDupLoop(sub, seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps)
			} else if alEqual(hn, "record") {
				it := xaeT18RecExtractItems(alTail(p), nil, nil)
				ns := xaeT18SmvAddBindersDup(alHead(it), seen)
				return xaeSmvDupLoop(xaeRevOnto(alTail(it), rem), ns, alts, allowAdt, tbl, brcnt, orsteps, nsteps)
			} else if alEqual(hn, "or") {
				nos := alWrap((orsteps + 1))
				if (nos > 512) {
					return xaeRaise("Match error: pattern or-expansion limit exceeded")
				} else if (alTail(p) == nil) {
					return xaeSmvDupLoop(rem, seen, alts, allowAdt, tbl, brcnt, nos, nsteps)
				} else {
					pr := xaeSmvDupPushOr(alTail(alTail(p)), rem, seen, alts, brcnt)
					return xaeSmvDupLoop(
						alCons(alHead(alTail(p)), rem),
						seen,
						alHead(pr),
						allowAdt,
						tbl,
						alTail(pr),
						nos,
						nsteps,
					)
				}
			} else {
				return xaeSmvDupLoop(xaeRevOnto(alTail(p), rem), seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps)
			}
		}
	}
}

// Mirrors xa-mac-pat-dup-push-or: queues the other `or` alternatives with the current binder set (64-branch cap).
func xaeSmvDupPushOr(args any, rem any, seen any, alts any, brcnt int64) any {
	if pairp(args) {
		nb := alWrap((brcnt + 1))
		if (nb > 64) {
			return xaeRaise("Match error: pattern or-expansion limit exceeded")
		} else {
			return xaeSmvDupPushOr(
				alTail(args),
				rem,
				seen,
				alCons(alCons(alCons(alHead(args), rem), seen), alts),
				nb,
			)
		}
	} else {
		return alCons(alts, brcnt)
	}
}

// Mirrors xa-mac-pat-flat-vars-loop: the set of variables a pattern binds (the first alternative of each `or`).
func xaeSmvFlatVars(stk any, allowAdt any, tbl any, vset any) any {
	if (stk == nil) {
		return vset
	} else if alTruthy(xaeSmvPvarP(alHead(stk), allowAdt, tbl)) {
		return xaeSmvFlatVars(
			alTail(stk),
			allowAdt,
			tbl,
			alPut(vset, stringDowncase(alStr(alHead(stk))), true),
		)
	} else if ((!pairp(alHead(stk))) || (!symbolp(alHead(alHead(stk))))) {
		return xaeSmvFlatVars(alTail(stk), allowAdt, tbl, vset)
	} else {
		p := alHead(stk)
		hn := stringDowncase(alStr(alHead(p)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeSmvFlatVars(alTail(stk), allowAdt, tbl, vset)
		} else if alEqual(hn, ":") {
			return xaeSmvFlatVars(
				func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), alTail(stk)) }; return alTail(stk) }(),
				allowAdt,
				tbl,
				vset,
			)
		} else if alEqual(hn, "record") {
			it := xaeT18RecExtractItems(alTail(p), nil, nil)
			return xaeSmvFlatVars(
				xaeRevOnto(alTail(it), alTail(stk)),
				allowAdt,
				tbl,
				xaeT18AddBindersSet(alHead(it), vset),
			)
		} else if alEqual(hn, "or") {
			return xaeSmvFlatVars(
				func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), alTail(stk)) }; return alTail(stk) }(),
				allowAdt,
				tbl,
				vset,
			)
		} else {
			return xaeSmvFlatVars(xaeRevOnto(alTail(p), alTail(stk)), allowAdt, tbl, vset)
		}
	}
}

// Mirrors xa-mac-collect-ors-loop: the alternative lists of every `or` subpattern, nested ones included.
func xaeSmvCollectOrs(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if ((!pairp(alHead(stk))) || (!symbolp(alHead(alHead(stk))))) {
		return xaeSmvCollectOrs(alTail(stk), acc)
	} else {
		p := alHead(stk)
		hn := stringDowncase(alStr(alHead(p)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeSmvCollectOrs(alTail(stk), acc)
		} else if alEqual(hn, ":") {
			return xaeSmvCollectOrs(
				func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), alTail(stk)) }; return alTail(stk) }(),
				acc,
			)
		} else if alEqual(hn, "record") {
			it := xaeT18RecExtractItems(alTail(p), nil, nil)
			return xaeSmvCollectOrs(xaeRevOnto(alTail(it), alTail(stk)), acc)
		} else {
			return xaeSmvCollectOrs(
				xaeRevOnto(alTail(p), alTail(stk)),
				func() any { if alEqual(hn, "or") { return alCons(alTail(p), acc) }; return acc }(),
			)
		}
	}
}

// Mirrors xa-mac-check-or-vars-pat: every `or` subpattern is a non-empty proper list whose alternatives all bind the
// variables of its first alternative.
func xaeSmvCheckOrVars(pat any, allowAdt any, tbl any) any {
	return xaeSmvCheckOrList(xaeSmvCollectOrs([]any{pat}, nil), allowAdt, tbl)
}

// Checks each collected `or` alternative list in turn (xa-mac-check-one-or).
func xaeSmvCheckOrList(ors any, allowAdt any, tbl any) any {
	if (ors == nil) {
		return true
	} else if ((alHead(ors) == nil) || (!alTruthy(xaeProperListP(alHead(ors))))) {
		return xaeRaise("Match error: invalid or-pattern")
	} else {
		alts := alHead(ors)
		ref := xaeSmvFlatVars([]any{alHead(alts)}, allowAdt, tbl, map[any]any{})
		_ok := xaeSmvCheckOrAlts(alTail(alts), ref, allowAdt, tbl)
		return xaeSmvCheckOrList(alTail(ors), allowAdt, tbl)
	}
}

// Rejects an `or` alternative whose binder set differs from the first alternative's (xa-mac-check-or-alts-loop).
func xaeSmvCheckOrAlts(alts any, ref any, allowAdt any, tbl any) any {
	if (alts == nil) {
		return true
	} else if alTruthy(func() any {
		vs := xaeSmvFlatVars([]any{alHead(alts)}, allowAdt, tbl, map[any]any{})
		return alAnd((alLen(vs) == alLen(ref)), func() any { return xaeVarKeysInP(mapKeys(vs), ref) })
	}()) {
		return xaeSmvCheckOrAlts(alTail(alts), ref, allowAdt, tbl)
	} else {
		return xaeRaise("Match error: or-pattern alternatives must bind identical variables")
	}
}

// Mirrors xa-mac-split-all-clauses: #(pat hasg guard body) per clause, with a bare top-level `else` read as `_`.
func xaeSmvSplitAll(cls any, acc any) any {
	if pairp(cls) {
		sc := xaeSplitMatchClause(alHead(cls))
		return xaeSmvSplitAll(
			alTail(cls),
			alCons([]any{xaeNormTopPat(alAt(sc, 0), nil), alAt(sc, 1), alAt(sc, 2), alAt(sc, 3)}, acc),
		)
	} else {
		return reverse(acc)
	}
}

// Mirrors xa-mac-check-clause-dups: binder uniqueness then `or` consistency for every split clause, in order.
func xaeSmvCheckDups(scls any, allowAdt any, tbl any) any {
	if (scls == nil) {
		return true
	} else {
		pat := alAt(alHead(scls), 0)
		_d := xaeSmvDupLoop([]any{pat}, map[any]any{}, nil, allowAdt, tbl, 1, 0, 0)
		_o := xaeSmvCheckOrVars(pat, allowAdt, tbl)
		return xaeSmvCheckDups(alTail(scls), allowAdt, tbl)
	}
}

// Mirrors xa-mac-adt-detect-pat: the data record of the first variant a top-level pattern (or a top-level `or`
// alternative) names, or nil.
func xaeSmvDetectPat(stk any, tbl any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) && symbolp(alHead(alHead(stk)))) {
		pat := alHead(stk)
		hn := stringDowncase(alStr(alHead(pat)))
		if alEqual(hn, "or") {
			return xaeSmvDetectPat(
				append(
					func() any { if alTruthy(xaeProperListP(alTail(pat))) { return alTail(pat) }; return nil }(),
					alTail(stk),
				),
				tbl,
			)
		} else {
			v := xaeSmvVar(tbl, hn)
			if (v == nil) {
				return xaeSmvDetectPat(alTail(stk), tbl)
			} else {
				return alGet(tbl, alCat("d:", alAt(v, 0)))
			}
		}
	} else if symbolp(alHead(stk)) {
		sn := stringDowncase(alStr(alHead(stk)))
		if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t") || alEqual(sn, "nil")) {
			return xaeSmvDetectPat(alTail(stk), tbl)
		} else {
			v := xaeSmvVar(tbl, sn)
			if (v == nil) {
				return xaeSmvDetectPat(alTail(stk), tbl)
			} else {
				return alGet(tbl, alCat("d:", alAt(v, 0)))
			}
		}
	} else {
		return xaeSmvDetectPat(alTail(stk), tbl)
	}
}

// Mirrors xa-mac-adt-detect: the data record of the first clause whose top-level pattern names a variant.
func xaeSmvDetect(cls any, tbl any) any {
	if pairp(cls) {
		hit := func() any { if pairp(alHead(cls)) { return xaeSmvDetectPat([]any{alHead(alHead(cls))}, tbl) }; return nil }()
		if (hit == nil) {
			return xaeSmvDetect(alTail(cls), tbl)
		} else {
			return hit
		}
	} else {
		return nil
	}
}

// Mirrors xa-mac-has-any-adt-pat: does a variant name appear at any depth of a pattern (outside quoted data)?
func xaeSmvAnyAdtPat(stk any, tbl any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) && symbolp(alHead(alHead(stk)))) {
		pat := alHead(stk)
		hn := stringDowncase(alStr(alHead(pat)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeSmvAnyAdtPat(alTail(stk), tbl)
		} else if alEqual(hn, ":") {
			return xaeSmvAnyAdtPat(
				func() any { if pairp(alTail(pat)) { return alCons(alHead(alTail(pat)), alTail(stk)) }; return alTail(stk) }(),
				tbl,
			)
		} else if alEqual(hn, "record") {
			it := xaeT18RecExtractItems(alTail(pat), nil, nil)
			return xaeSmvAnyAdtPat(append(alTail(it), alTail(stk)), tbl)
		} else if (!(xaeSmvVar(tbl, hn) == nil)) {
			return true
		} else {
			return xaeSmvAnyAdtPat(
				append(
					func() any { if alTruthy(xaeProperListP(alTail(pat))) { return alTail(pat) }; return nil }(),
					alTail(stk),
				),
				tbl,
			)
		}
	} else if symbolp(alHead(stk)) {
		sn := stringDowncase(alStr(alHead(stk)))
		if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t") || alEqual(sn, "nil")) {
			return xaeSmvAnyAdtPat(alTail(stk), tbl)
		} else if (!(xaeSmvVar(tbl, sn) == nil)) {
			return true
		} else {
			return xaeSmvAnyAdtPat(alTail(stk), tbl)
		}
	} else {
		return xaeSmvAnyAdtPat(alTail(stk), tbl)
	}
}

// Mirrors xa-mac-has-any-adt-p over raw match clauses.
func xaeSmvAnyAdt(cls any, tbl any) any {
	if (!pairp(cls)) {
		return nil
	} else if (pairp(alHead(cls)) && alTruthy(xaeSmvAnyAdtPat([]any{alHead(alHead(cls))}, tbl))) {
		return true
	} else {
		return xaeSmvAnyAdt(alTail(cls), tbl)
	}
}

// Mirrors xa-mac-adt-simple-fields-p: every field pattern is a plain variable or `_` (no literal or variant).
func xaeSmvSimpleFieldsP(pats any, tbl any) any {
	if (!pairp(pats)) {
		return true
	} else if symbolp(alHead(pats)) {
		nm := stringDowncase(alStr(alHead(pats)))
		if (alEqual(nm, "nil") || alEqual(nm, "t") || (!(xaeSmvVar(tbl, nm) == nil))) {
			return nil
		} else {
			return xaeSmvSimpleFieldsP(alTail(pats), tbl)
		}
	} else {
		return nil
	}
}

// Structural membership (`equal`) of a pattern among earlier unguarded arm patterns (xa-mac-adt-pat-in-list-p).
func xaeSmvMemberP(p any, ps any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(p, alHead(ps)) {
		return true
	} else {
		return xaeSmvMemberP(p, alTail(ps))
	}
}

// Field-count check shared by ADT arm validation: raises the compiler's "expects N fields" message on a mismatch.
func xaeSmvChkArity(hn string, v any, got int64) any {
	if (got == alAt(v, 1)) {
		return true
	} else {
		return xaeRaise(alCat("Match error: variant ", hn, " expects ", alStr(alAt(v, 1)), " fields, got ", alStr(got)))
	}
}

// Mirrors xa-mac-adt-or-check2: validates the alternatives of a top-level ADT `or` arm (variant membership, field
// counts, duplicates against earlier arms) and returns #(seen seenpats owild).
func xaeSmvOrCheck(stk any, tname any, tbl any, hasg any, preseen any, seen any, seenpats any, owild any) any {
	if (stk == nil) {
		return []any{seen, seenpats, owild}
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || (symbolp(p) && alEqual(stringDowncase(alStr(p)), "nil"))) {
			return xaeRaise("Match error: invalid nil pattern in data match")
		} else if (pairp(p) && symbolp(alHead(p))) {
			hn := stringDowncase(alStr(alHead(p)))
			fargs := alTail(p)
			if (!alTruthy(xaeProperListP(fargs))) {
				return xaeRaise("Match error: invalid pattern list in data match")
			} else if alEqual(hn, "or") {
				if (fargs == nil) {
					return xaeRaise("Match error: empty or-pattern in data match")
				} else {
					return xaeSmvOrCheck(append(fargs, rem), tname, tbl, hasg, preseen, seen, seenpats, owild)
				}
			} else {
				v := xaeSmvVar(tbl, hn)
				if (v == nil) {
					return xaeRaise(alCat("Match error: unknown variant ", hn))
				} else if (!(alEqual(alAt(v, 0), tname))) {
					return xaeRaise(alCat("Match error: variant ", hn, " does not belong to data type ", tname))
				} else if (!(alTruthy(xaeSmvChkArity(hn, v, xaeProperListLenLoop(fargs, 0))))) {
					return nil
				} else if alHas(preseen, hn) {
					return xaeRaise(alCat("Match error: duplicate pattern for variant ", hn))
				} else if ((!alTruthy(hasg)) && alTruthy(xaeSmvMemberP(p, seenpats))) {
					return xaeRaise(alCat("Match error: duplicate pattern for variant ", hn))
				} else {
					return xaeSmvOrCheck(
						rem,
						tname,
						tbl,
						hasg,
						preseen,
						func() any { if ((!alTruthy(hasg)) && alTruthy(xaeSmvSimpleFieldsP(fargs, tbl))) { return alPut(seen, hn, true) }; return seen }(),
						func() any { if alTruthy(hasg) { return seenpats }; return alCons(p, seenpats) }(),
						owild,
					)
				}
			}
		} else if symbolp(p) {
			sn := stringDowncase(alStr(p))
			v := func() any { if alEqual(sn, "t") { return nil }; return xaeSmvVar(tbl, sn) }()
			if alEqual(sn, "t") {
				return xaeSmvOrCheck(rem, tname, tbl, hasg, preseen, seen, seenpats, owild)
			} else if (v == nil) {
				return xaeSmvOrCheck(rem, tname, tbl, hasg, preseen, seen, seenpats, true)
			} else if (!(alEqual(alAt(v, 0), tname))) {
				return xaeRaise(alCat("Match error: variant ", sn, " does not belong to data type ", tname))
			} else if (!(alAt(v, 1) == 0)) {
				return xaeRaise(alCat("Match error: variant ", sn, " expects ", alStr(alAt(v, 1)), " fields, got 0"))
			} else if alHas(preseen, sn) {
				return xaeRaise(alCat("Match error: duplicate pattern for variant ", sn))
			} else if ((!alTruthy(hasg)) && alTruthy(xaeSmvMemberP(p, seenpats))) {
				return xaeRaise(alCat("Match error: duplicate pattern for variant ", sn))
			} else {
				return xaeSmvOrCheck(
					rem,
					tname,
					tbl,
					hasg,
					preseen,
					func() any { if alTruthy(hasg) { return seen }; return alPut(seen, sn, true) }(),
					func() any { if alTruthy(hasg) { return seenpats }; return alCons(p, seenpats) }(),
					owild,
				)
			}
		} else {
			return xaeRaise("Match error: invalid pattern in data match")
		}
	}
}

// Mirrors xa-mac-adt-validate-scls over clauses whose top-level `t`/`else` read as `_`: rejects `nil` patterns,
// unknown or foreign variants, wrong field counts, duplicate variant arms and arms after an unguarded wildcard, and
// returns #(seen haswild) for the exhaustiveness check.
func xaeSmvAdtValidate(scls any, tname any, tbl any, seen any, seenpats any, haswild any) any {
	if (scls == nil) {
		return []any{seen, haswild}
	} else if alTruthy(haswild) {
		return xaeRaise("Match error: unreachable arm after wildcard")
	} else {
		sc := alHead(scls)
		pat := alAt(sc, 0)
		hasg := alAt(sc, 1)
		if ((pat == nil) || (symbolp(pat) && alEqual(stringDowncase(alStr(pat)), "nil"))) {
			return xaeRaise("Match error: invalid nil pattern in data match")
		} else if (pairp(pat) && symbolp(alHead(pat))) {
			hn := stringDowncase(alStr(alHead(pat)))
			fargs := alTail(pat)
			if (!alTruthy(xaeProperListP(fargs))) {
				return xaeRaise("Match error: invalid pattern list in data match")
			} else if alEqual(hn, "or") {
				if (fargs == nil) {
					return xaeRaise("Match error: empty or-pattern in data match")
				} else {
					ores := xaeSmvOrCheck(fargs, tname, tbl, hasg, seen, seen, seenpats, nil)
					return xaeSmvAdtValidate(
						alTail(scls),
						tname,
						tbl,
						alAt(ores, 0),
						alAt(ores, 1),
						func() any { if ((!alTruthy(hasg)) && alTruthy(alAt(ores, 2))) { return true }; return haswild }(),
					)
				}
			} else {
				v := xaeSmvVar(tbl, hn)
				if (v == nil) {
					return xaeRaise(alCat("Match error: unknown variant ", hn))
				} else if (!(alEqual(alAt(v, 0), tname))) {
					return xaeRaise(alCat("Match error: variant ", hn, " does not belong to data type ", tname))
				} else if (!(alTruthy(xaeSmvChkArity(hn, v, xaeProperListLenLoop(fargs, 0))))) {
					return nil
				} else if alHas(seen, hn) {
					return xaeRaise(alCat("Match error: duplicate pattern for variant ", hn))
				} else if ((!alTruthy(hasg)) && alTruthy(xaeSmvMemberP(pat, seenpats))) {
					return xaeRaise(alCat("Match error: duplicate pattern for variant ", hn))
				} else {
					return xaeSmvAdtValidate(
						alTail(scls),
						tname,
						tbl,
						func() any { if ((!alTruthy(hasg)) && alTruthy(xaeSmvSimpleFieldsP(fargs, tbl))) { return alPut(seen, hn, true) }; return seen }(),
						func() any { if alTruthy(hasg) { return seenpats }; return alCons(pat, seenpats) }(),
						haswild,
					)
				}
			}
		} else if symbolp(pat) {
			sn := stringDowncase(alStr(pat))
			wild := (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t"))
			v := func() any { if alTruthy(wild) { return nil }; return xaeSmvVar(tbl, sn) }()
			if (v == nil) {
				return xaeSmvAdtValidate(
					alTail(scls),
					tname,
					tbl,
					seen,
					seenpats,
					func() any { if alTruthy(hasg) { return haswild }; return true }(),
				)
			} else if (!(alEqual(alAt(v, 0), tname))) {
				return xaeRaise(alCat("Match error: variant ", sn, " does not belong to data type ", tname))
			} else if (!(alAt(v, 1) == 0)) {
				return xaeRaise(alCat("Match error: variant ", sn, " expects ", alStr(alAt(v, 1)), " fields, got 0"))
			} else if alHas(seen, sn) {
				return xaeRaise(alCat("Match error: duplicate pattern for variant ", sn))
			} else if ((!alTruthy(hasg)) && alTruthy(xaeSmvMemberP(pat, seenpats))) {
				return xaeRaise(alCat("Match error: duplicate pattern for variant ", sn))
			} else {
				return xaeSmvAdtValidate(
					alTail(scls),
					tname,
					tbl,
					func() any { if alTruthy(hasg) { return seen }; return alPut(seen, sn, true) }(),
					func() any { if alTruthy(hasg) { return seenpats }; return alCons(pat, seenpats) }(),
					haswild,
				)
			}
		} else {
			return xaeRaise("Match error: invalid pattern in data match")
		}
	}
}

// Mirrors xa-mac-adt-collect-sub-or for one variant: the field-pattern lists of the matching `or` alternatives.
func xaeSmvSubOr(alts any, vn string, acc any) any {
	if pairp(alts) {
		p := alHead(alts)
		if (pairp(p) && symbolp(alHead(p)) && alEqual(stringDowncase(alStr(alHead(p))), "or")) {
			return xaeSmvSubOr(append(alTail(p), alTail(alts)), vn, acc)
		} else if (pairp(p) && symbolp(alHead(p)) && alEqual(stringDowncase(alStr(alHead(p))), vn)) {
			return xaeSmvSubOr(alTail(alts), vn, alCons(alTail(p), acc))
		} else if (symbolp(p) && alEqual(stringDowncase(alStr(p)), vn)) {
			return xaeSmvSubOr(alTail(alts), vn, alCons(nil, acc))
		} else {
			return xaeSmvSubOr(alTail(alts), vn, acc)
		}
	} else {
		return acc
	}
}

// Mirrors xa-mac-adt-ung-vrows: the field-pattern rows of the unguarded arms naming variant `vn` (in any order).
func xaeSmvUngRows(scls any, vn string, acc any) any {
	if (scls == nil) {
		return acc
	} else {
		pat := alAt(alHead(scls), 0)
		return xaeSmvUngRows(
			alTail(scls),
			vn,
			func() any {
				if alTruthy(alAt(alHead(scls), 1)) {
					return acc
				} else if (pairp(pat) && symbolp(alHead(pat))) {
					hn := stringDowncase(alStr(alHead(pat)))
					if alEqual(hn, "or") {
						return xaeSmvSubOr(alTail(pat), vn, acc)
					} else if alEqual(hn, vn) {
						return alCons(alTail(pat), acc)
					} else {
						return acc
					}
				} else if (symbolp(pat) && alEqual(stringDowncase(alStr(pat)), vn)) {
					return alCons(nil, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Mirrors xa-mac-mat-targ-for: the type argument bound to ADT type parameter `s` (0 when unknown), else `rt`.
func xaeSmvTargFor(s string, rt any, tps any, targs any) any {
	if (!pairp(tps)) {
		return rt
	} else if alEqual(s, alHead(tps)) {
		if pairp(targs) {
			return alHead(targs)
		} else {
			return 0
		}
	} else {
		return xaeSmvTargFor(
			s,
			rt,
			alTail(tps),
			func() any { if pairp(targs) { return alTail(targs) }; return nil }(),
		)
	}
}

// Mirrors xa-mac-mat-subst-eval: substitutes an ADT's type parameters in a raw field type (heads are kept).
func xaeSmvSubst(rt any, tps any, targs any) any {
	if (symbolp(rt) && (!(rt == nil))) {
		return xaeSmvTargFor(stringDowncase(alStr(rt)), rt, tps, targs)
	} else if (pairp(rt) && pairp(alTail(rt)) && alTruthy(xaeProperListP(rt))) {
		return alCons(alHead(rt), xaeSmvDomains(alTail(rt), tps, targs))
	} else {
		return rt
	}
}

// Mirrors xa-mac-mat-field-domains for source declarations: raw field types instantiated with type arguments.
func xaeSmvDomains(raws any, tps any, targs any) any {
	if pairp(raws) {
		return alCons(xaeSmvSubst(alHead(raws), tps, targs), xaeSmvDomains(alTail(raws), tps, targs))
	} else {
		return nil
	}
}

// Mirrors xa-mac-mat-resolve: (data-record . type-args) for a column type naming a declared ADT; a type parameter
// (the definition's own, or a generic struct/data tparam no declared nullary type of the same name shadows), a builtin,
// a struct, an alias-wrapped `(struct Name)` or an unknown (0) type is an open domain (nil).
func xaeSmvResolve(rt any, tbl any, fntps any) any {
	if (rt == nil) {
		return nil
	} else if symbolp(rt) {
		s := stringDowncase(alStr(rt))
		if ((alHas(alGet(tbl, " tp"), s) && (!(alEqual(alGet(tbl, alCat("n:", s)), 0)))) ||
			alHas(fntps, s)) {
			return nil
		} else {
			d := alGet(tbl, alCat("d:", s))
			if (d == nil) {
				return nil
			} else {
				return alCons(d, nil)
			}
		}
	} else if (pairp(rt) && symbolp(alHead(rt)) && (!(alHead(rt) == nil)) && alTruthy(xaeProperListP(rt))) {
		d := alGet(tbl, alCat("d:", stringDowncase(alStr(alHead(rt)))))
		if (d == nil) {
			return nil
		} else {
			return alCons(d, alTail(rt))
		}
	} else {
		return nil
	}
}

// Mirrors xa-mac-mat-is-wild-p: `_` and binder symbols are wildcards; `nil`, `t`, literals and variants are not.
func xaeSmvWildP(p any, tbl any) bool {
	if symbolp(p) {
		sn := stringDowncase(alStr(p))
		if alEqual(sn, "_") {
			return true
		} else if (alEqual(sn, "nil") || alEqual(sn, "t")) {
			return nil
		} else {
			return (xaeSmvVar(tbl, sn) == nil)
		}
	} else {
		panic("non-exhaustive")
	}
}

// Tests whether some matrix row holds only wildcards (xa-mac-mat-any-wild-row-p).
func xaeSmvWildRowP(rows any, tbl any) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xaeSmvAllWildP(alHead(rows), tbl)) {
		return true
	} else {
		return xaeSmvWildRowP(alTail(rows), tbl)
	}
}

// Tests whether every cell of a matrix row is a wildcard (xa-mac-mat-row-wild-p).
func xaeSmvAllWildP(row any, tbl any) any {
	if (!pairp(row)) {
		return true
	} else if alTruthy(xaeSmvWildP(alHead(row), tbl)) {
		return xaeSmvAllWildP(alTail(row), tbl)
	} else {
		return nil
	}
}

// Builds `n` wildcard cells (xa-mac-mat-mk-wilds).
func xaeSmvWilds(n int64, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaeSmvWilds(alWrap((n - 1)), alCons(alSym("_"), acc))
	}
}

// Mirrors xa-mac-mat-replace-col: replaces column `c` of a row with the spliced list `sub`.
func xaeSmvReplaceCol(row any, c int64, sub any, acc any) any {
	if (!pairp(row)) {
		return reverse(acc)
	} else if (c == 0) {
		return xaeSmvReplaceCol(alTail(row), alWrap((c - 1)), sub, xaeRevOnto(sub, acc))
	} else {
		return xaeSmvReplaceCol(alTail(row), alWrap((c - 1)), sub, alCons(alHead(row), acc))
	}
}

// Mirrors xa-mac-mat-flat-ors: nested `or` cells flattened into one alternative list.
func xaeSmvFlatOrs(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if (pairp(alHead(stk)) &&
		symbolp(alHead(alHead(stk))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(stk)))), "or")) {
		return xaeSmvFlatOrs(append(alTail(alHead(stk)), alTail(stk)), acc)
	} else {
		return xaeSmvFlatOrs(alTail(stk), alCons(alHead(stk), acc))
	}
}

// Mirrors xa-mac-mat-expand-col-rows: one row per `or` alternative in column `c`.
func xaeSmvExpandRows(rows any, c int64, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		pc := nth(c, alHead(rows))
		if (pairp(pc) && symbolp(alHead(pc)) && alEqual(stringDowncase(alStr(alHead(pc))), "or")) {
			return xaeSmvExpandRows(
				alTail(rows),
				c,
				xaeSmvExpandAlts(alHead(rows), c, xaeSmvFlatOrs(alTail(pc), nil), acc),
			)
		} else {
			return xaeSmvExpandRows(alTail(rows), c, alCons(alHead(rows), acc))
		}
	}
}

// Pushes one copy of `row` per alternative placed in column `c` (xa-mac-mat-expand-col-alts).
func xaeSmvExpandAlts(row any, c int64, alts any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		return xaeSmvExpandAlts(
			row,
			c,
			alTail(alts),
			alCons(xaeSmvReplaceCol(row, c, []any{alHead(alts)}, nil), acc),
		)
	}
}

// Mirrors xa-mac-mat-find-col: the leftmost column holding a non-wildcard cell, or -1.
func xaeSmvFindCol(rows any, c int64, ncols int64, tbl any) any {
	if (c >= ncols) {
		return -1
	} else if alTruthy(xaeSmvColNonwildP(rows, c, tbl)) {
		return c
	} else {
		return xaeSmvFindCol(rows, alWrap((c + 1)), ncols, tbl)
	}
}

// Tests whether column `c` holds a non-wildcard cell in some row (xa-mac-mat-col-has-nonwild-p).
func xaeSmvColNonwildP(rows any, c int64, tbl any) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xaeSmvWildP(nth(c, alHead(rows)), tbl)) {
		return xaeSmvColNonwildP(alTail(rows), c, tbl)
	} else {
		return true
	}
}

// Mirrors xa-mac-mat-spec-rows: specializes column `c` on variant `vname` of arity `varity`; a nil `vname` keeps
// only the wildcard rows (the default matrix of an open domain).
func xaeSmvSpecRows(rows any, c int64, vname any, varity int64, tbl any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		pc := nth(c, row)
		if alTruthy(xaeSmvWildP(pc, tbl)) {
			return xaeSmvSpecRows(
				alTail(rows),
				c,
				vname,
				varity,
				tbl,
				alCons(xaeSmvReplaceCol(row, c, xaeSmvWilds(varity, nil), nil), acc),
			)
		} else if (alTruthy(vname) &&
			pairp(pc) &&
			symbolp(alHead(pc)) &&
			alEqual(stringDowncase(alStr(alHead(pc))), vname) &&
			(xaeProperListLenLoop(alTail(pc), 0) == varity)) {
			return xaeSmvSpecRows(
				alTail(rows),
				c,
				vname,
				varity,
				tbl,
				alCons(xaeSmvReplaceCol(row, c, alTail(pc), nil), acc),
			)
		} else if (alTruthy(vname) && symbolp(pc) && alEqual(stringDowncase(alStr(pc)), vname) && (varity == 0)) {
			return xaeSmvSpecRows(
				alTail(rows),
				c,
				vname,
				varity,
				tbl,
				alCons(xaeSmvReplaceCol(row, c, nil, nil), acc),
			)
		} else {
			return xaeSmvSpecRows(alTail(rows), c, vname, varity, tbl, acc)
		}
	}
}

// Mirrors xa-mac-mat-push-vmeta: one specialized sub-problem per constructor of the resolved column ADT.
func xaeSmvPushVars(vs any, drec any, targs any, rows any, types any, c int64, tbl any, work any) any {
	if pairp(vs) {
		fields := xaeSmvDomains(alAt(alHead(vs), 2), alAt(drec, 2), targs)
		srows := xaeSmvSpecRows(rows, c, alAt(alHead(vs), 0), xaeProperListLenLoop(fields, 0), tbl, nil)
		return xaeSmvPushVars(
			alTail(vs),
			drec,
			targs,
			rows,
			types,
			c,
			tbl,
			alCons(alCons(srows, xaeSmvReplaceCol(types, c, fields, nil)), work),
		)
	} else {
		return work
	}
}

// Mirrors xa-mac-mat-exhaust-loop: proves coverage of declared field domains over a pattern-matrix worklist.
func xaeSmvExhaust(work any, tbl any, fntps any) any {
	if (work == nil) {
		return true
	} else {
		rows := alHead(alHead(work))
		types := alTail(alHead(work))
		rem := alTail(work)
		if (rows == nil) {
			return nil
		} else if alTruthy(xaeSmvWildRowP(rows, tbl)) {
			return xaeSmvExhaust(rem, tbl, fntps)
		} else {
			c := xaeSmvFindCol(rows, 0, xaeProperListLenLoop(types, 0), tbl)
			erows := xaeSmvExpandRows(rows, c, nil)
			dr := xaeSmvResolve(nth(c, types), tbl, fntps)
			if alTruthy(dr) {
				return xaeSmvExhaust(
					xaeSmvPushVars(alAt(alHead(dr), 1), alHead(dr), alTail(dr), erows, types, c, tbl, rem),
					tbl,
					fntps,
				)
			} else {
				return xaeSmvExhaust(
					alCons(alCons(xaeSmvSpecRows(erows, c, nil, 0, tbl, nil), xaeSmvReplaceCol(types, c, nil, nil)), rem),
					tbl,
					fntps,
				)
			}
		}
	}
}

// Mirrors xa-mac-adt-check-exhaust: every variant of the matched ADT is covered by a simple unguarded arm or by a
// matrix proof over its field domains instantiated with the scrutinee's type arguments.
func xaeSmvCheckExhaust(vs any, seen any, tname string, scls any, targs any, drec any, tbl any, fntps any) any {
	if (!pairp(vs)) {
		return true
	} else if alHas(seen, alAt(alHead(vs), 0)) {
		return xaeSmvCheckExhaust(alTail(vs), seen, tname, scls, targs, drec, tbl, fntps)
	} else {
		vn := alAt(alHead(vs), 0)
		rows := xaeSmvUngRows(scls, vn, nil)
		if ((!(rows == nil)) &&
			alTruthy(xaeSmvExhaust(
				[]any{alCons(rows, xaeSmvDomains(alAt(alHead(vs), 2), alAt(drec, 2), targs))},
				tbl,
				fntps,
			))) {
			return xaeSmvCheckExhaust(alTail(vs), seen, tname, scls, targs, drec, tbl, fntps)
		} else {
			return xaeRaise(alCat("Non-exhaustive match on ", tname, ": missing variant ", vn))
		}
	}
}

// Mirrors the error behavior of xa-mac-pt-eval: walks a pattern as the compiler lowers it, rejecting a non-symbol
// head, a `cons` without exactly 2 parts, an unknown head and wrong struct or variant field counts.
func xaeSmvPtChk(pat any, allowAdt any, tbl any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return true
	} else if symbolp(pat) {
		nm := stringDowncase(alStr(pat))
		v := func() any { if ((!alTruthy(allowAdt)) || alEqual(nm, "nil") || alEqual(nm, "t")) { return nil }; return xaeSmvVar(tbl, nm) }()
		if ((v == nil) || (alAt(v, 1) == 0)) {
			return true
		} else {
			return xaeRaise(alCat("Match error: variant ", nm, " expects ", alStr(alAt(v, 1)), " fields, got 0"))
		}
	} else if (!pairp(pat)) {
		return true
	} else if (!symbolp(alHead(pat))) {
		return xaeRaise("match: invalid pattern")
	} else {
		hn := stringDowncase(alStr(alHead(pat)))
		args := alTail(pat)
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return true
		} else if alEqual(hn, "record") {
			return xaeT18SmvPtChkRec(pat, allowAdt, tbl, nil)
		} else if alEqual(hn, ":") {
			return xaeT18SmvPtChkTy(pat, allowAdt, tbl, nil)
		} else if (alEqual(hn, "list") || alEqual(hn, "vec")) {
			return xaeSmvPtChkList(args, allowAdt, tbl)
		} else if alEqual(hn, "or") {
			return xaeT18SmvPtChkOrList(args, allowAdt, tbl, true)
		} else if alEqual(hn, "cons") {
			if (xaeProperListLenLoop(args, 0) == 2) {
				return xaeSmvPtChkList(args, allowAdt, tbl)
			} else {
				return xaeRaise("match: cons pattern expects 2 args")
			}
		} else if (!(alGet(tbl, alCat("s:", hn)) == nil)) {
			if (xaeProperListLenLoop(args, 0) == alGet(tbl, alCat("s:", hn))) {
				return xaeSmvPtChkList(args, allowAdt, tbl)
			} else {
				return xaeRaise(alCat("match: wrong arity for struct ", hn))
			}
		} else {
			v := xaeSmvVar(tbl, hn)
			if (v == nil) {
				return xaeRaise(alCat("match: unknown pattern head: ", hn))
			} else {
				xaeSmvChkArity(hn, v, xaeProperListLenLoop(args, 0))
				return xaeSmvPtChkList(args, allowAdt, tbl)
			}
		}
	}
}

// Applies xae-smv-pt-chk to each subpattern in order.
func xaeSmvPtChkList(xs any, allowAdt any, tbl any) any {
	if pairp(xs) {
		xaeSmvPtChk(alHead(xs), allowAdt, tbl)
		return xaeSmvPtChkList(alTail(xs), allowAdt, tbl)
	} else {
		return true
	}
}

// Mirrors xa-mac-pat-has-or-vars-p: does some `or` subpattern bind variables (its arm then lowers per disjunct)?
func xaeSmvHasOrVars(stk any, allowAdt any, tbl any) any {
	if (stk == nil) {
		return nil
	} else if ((!pairp(alHead(stk))) || (!symbolp(alHead(alHead(stk))))) {
		return xaeSmvHasOrVars(alTail(stk), allowAdt, tbl)
	} else {
		p := alHead(stk)
		hn := stringDowncase(alStr(alHead(p)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeSmvHasOrVars(alTail(stk), allowAdt, tbl)
		} else if alEqual(hn, ":") {
			return xaeSmvHasOrVars(
				func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), alTail(stk)) }; return alTail(stk) }(),
				allowAdt,
				tbl,
			)
		} else if alEqual(hn, "record") {
			it := xaeT18RecExtractItems(alTail(p), nil, nil)
			return xaeSmvHasOrVars(xaeRevOnto(alTail(it), alTail(stk)), allowAdt, tbl)
		} else if alEqual(hn, "or") {
			if (alLen(xaeSmvFlatVars([]any{p}, allowAdt, tbl, map[any]any{})) > 0) {
				return true
			} else {
				return xaeSmvHasOrVars(alTail(stk), allowAdt, tbl)
			}
		} else {
			return xaeSmvHasOrVars(xaeRevOnto(alTail(p), alTail(stk)), allowAdt, tbl)
		}
	}
}

// Mirrors xa-mac-pat-find-or: the one-step expansion of the leftmost `or` subpattern (nil when there is none).
func xaeSmvFindOr(cur any, ctx any) any {
	if pairp(cur) {
		hd := alHead(cur)
		if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
			return xaeSmvFindOrCont(cur, ctx)
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), ":")) {
			return xaeT18SmvFindOrTy(cur, ctx)
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "record")) {
			return xaeT18SmvFindOrRec(cur, ctx)
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "or")) {
			return xaeSmvPlugAlts(alTail(cur), ctx, nil)
		} else {
			return xaeSmvFindOr(alHead(cur), alCons(alCons(nil, alTail(cur)), ctx))
		}
	} else {
		return xaeSmvFindOrCont(cur, ctx)
	}
}

// Continuation of xae-smv-find-or across sibling elements and enclosing zipper frames (xa-mac-pat-find-or-cont).
func xaeSmvFindOrCont(val any, ctx any) any {
	if (ctx == nil) {
		return nil
	} else {
		ndone := alCons(val, alHead(alHead(ctx)))
		todo := alTail(alHead(ctx))
		if pairp(todo) {
			return xaeSmvFindOr(alHead(todo), alCons(alCons(ndone, alTail(todo)), alTail(ctx)))
		} else {
			return xaeSmvFindOrCont(reverse(ndone), alTail(ctx))
		}
	}
}

// Plugs each `or` alternative back into its zipper context (xa-mac-pat-plug-or-alts).
func xaeSmvPlugAlts(alts any, ctx any, acc any) any {
	if pairp(alts) {
		return xaeSmvPlugAlts(alTail(alts), ctx, alCons(xaeSmvPlug(alHead(alts), ctx), acc))
	} else {
		return reverse(acc)
	}
}

// Rebuilds a pattern around a replacement subpattern through its zipper frames (xa-mac-pat-plug-ctx).
func xaeSmvPlug(val any, ctx any) any {
	if (ctx == nil) {
		return val
	} else {
		return xaeSmvPlug(xaeRevOnto(alHead(alHead(ctx)), alCons(val, alTail(alHead(ctx)))), alTail(ctx))
	}
}

// Mirrors xa-mac-pat-dist-ors: distributes nested `or` patterns into disjuncts, rejecting more than 128 branches.
func xaeSmvDistOrs(todo any, done any, cnt int64) any {
	if (todo == nil) {
		return reverse(done)
	} else {
		ex := xaeSmvFindOr(alHead(todo), nil)
		if (ex == nil) {
			return xaeSmvDistOrs(alTail(todo), alCons(alHead(todo), done), cnt)
		} else {
			nc := alWrap((cnt + xaeProperListLenLoop(ex, 0)))
			if (nc > 128) {
				return xaeRaise("Match error: or-pattern expansion exceeds 128 branches")
			} else {
				return xaeSmvDistOrs(append(ex, alTail(todo)), done, nc)
			}
		}
	}
}

// Mirrors one arm's lowering (xa-mac-match-clause-one): an arm whose `or` subpatterns bind variables is distributed
// into disjuncts lowered last-first, any other pattern is lowered as is.
func xaeSmvArmChk(pat any, allowAdt any, tbl any) any {
	xaeT18ChkNoDfltInOr(pat, nil)
	if alTruthy(xaeSmvHasOrVars([]any{pat}, allowAdt, tbl)) {
		return xaeSmvPtChkList(reverse(xaeSmvDistOrs([]any{pat}, nil, 0)), allowAdt, tbl)
	} else {
		return xaeSmvPtChk(pat, allowAdt, tbl)
	}
}

// Lowers the split arms in the compiler's order (xa-mac-match-scls-loop folds them from the last one).
func xaeSmvArmsChk(rscls any, allowAdt any, tbl any) any {
	if (rscls == nil) {
		return true
	} else {
		xaeSmvArmChk(alAt(alHead(rscls), 0), allowAdt, tbl)
		return xaeSmvArmsChk(alTail(rscls), allowAdt, tbl)
	}
}

// Rewrites top-level `t`/`else` arm patterns of an ADT match to `_` (xa-mac-adt-norm-scls).
func xaeSmvNormAdt(scls any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		sc := alHead(scls)
		pat := alAt(sc, 0)
		low := func() any { if symbolp(pat) { return stringDowncase(alStr(pat)) }; return "" }()
		return xaeSmvNormAdt(
			alTail(scls),
			alCons([]any{
				func() any { if (alEqual(low, "t") || alEqual(low, "else")) { return alSym("_") }; return pat }(),
				alAt(sc, 1),
				alAt(sc, 2),
				alAt(sc, 3),
			}, acc),
		)
	}
}

// Mirrors xa-mac-scrut-targs: the declared type arguments of a scrutinee naming a typed, never-rebound parameter
// whose (alias-pass) type is the matched ADT, else nil (type-parameter fields then stay open domains).
func xaeSmvScrutTargs(scrut any, tname string, mtp any) any {
	if (symbolp(scrut) && (!(scrut == nil)) && (!(mtp == nil))) {
		rt := alGet(mtp, stringDowncase(alStr(scrut)))
		if (pairp(rt) &&
			symbolp(alHead(rt)) &&
			(!(alHead(rt) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(rt))), tname)) {
			return alTail(rt)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Checks the subpatterns of a validated ADT match arm (variant heads are already validated against the ADT, not structs).
func xaeSmvAdtPatChk(pat any, tbl any) any {
	if (!pairp(pat)) {
		return true
	} else if (!symbolp(alHead(pat))) {
		return xaeRaise("match: invalid pattern")
	} else if alEqual(stringDowncase(alStr(alHead(pat))), "or") {
		return xaeSmvAdtPatChkList(alTail(pat), tbl)
	} else {
		return xaeSmvPtChkList(alTail(pat), true, tbl)
	}
}

// Applies xae-smv-adt-pat-chk to every disjunct of a top-level ADT `or` pattern.
func xaeSmvAdtPatChkList(pats any, tbl any) any {
	if pairp(pats) {
		xaeSmvAdtPatChk(alHead(pats), tbl)
		return xaeSmvAdtPatChkList(alTail(pats), tbl)
	} else {
		return true
	}
}

// Lowers a single ADT match arm: distributes variable-binding `or` subpatterns then checks each variant's field subpatterns.
func xaeSmvAdtArmChk(pat any, tbl any) any {
	if alTruthy(xaeSmvHasOrVars([]any{pat}, true, tbl)) {
		return xaeSmvAdtPatChkList(reverse(xaeSmvDistOrs([]any{pat}, nil, 0)), tbl)
	} else {
		return xaeSmvAdtPatChk(pat, tbl)
	}
}

// Lowers the validated arms of an ADT match in the compiler's last-first order without letting same-name structs shadow variants.
func xaeSmvAdtArmsChk(rscls any, tbl any) any {
	if (rscls == nil) {
		return true
	} else {
		xaeSmvAdtArmChk(alAt(alHead(rscls), 0), tbl)
		return xaeSmvAdtArmsChk(alTail(rscls), tbl)
	}
}

// Mirrors the checks of xa-mac-expand-match for one `match` (ctx #(table fn-tparams scoped-typed-params)): clause
// shapes, binder rules, ADT arm validation and exhaustiveness (when no unguarded wildcard arm), then pattern lowering.
func xaeSmvMatch(scrut any, cls any, ctx any) any {
	tbl := alPut(alAt(ctx, 0), " fntps", alAt(ctx, 1))
	scls0 := xaeSmvSplitAll(cls, nil)
	isTyped := xaeT18SmvTypedMatchP(scls0, tbl)
	drec := func() any { if alTruthy(isTyped) { return nil }; return xaeSmvDetect(cls, tbl) }()
	allowAdt := alOr((!(drec == nil)), func() any { return xaeSmvAnyAdt(cls, tbl) })
	_d := xaeSmvCheckDups(scls0, allowAdt, tbl)
	if (drec == nil) {
		return xaeSmvArmsChk(reverse(scls0), allowAdt, tbl)
	} else {
		tname := alAt(drec, 0)
		scls := xaeSmvNormAdt(scls0, nil)
		vr := xaeSmvAdtValidate(scls, tname, tbl, map[any]any{}, nil, nil)
		_e := func() any {
			if alTruthy(alAt(vr, 1)) {
				return true
			} else {
				return xaeSmvCheckExhaust(
					alAt(drec, 1),
					alAt(vr, 0),
					tname,
					scls,
					xaeSmvScrutTargs(scrut, tname, alAt(ctx, 2)),
					drec,
					tbl,
					alAt(ctx, 1),
				)
			}
		}()
		return xaeSmvAdtArmsChk(reverse(scls), tbl)
	}
}

// Mirrors xa-mac-parse-recv-raw: #(clauses has-after after-spec) of a recv-match (clauses #(pat hasg guard body),
// after-spec (timeout-expr . body)), raising its syntax errors.
func xaeSmvParseRecv(cls any, seenAfter any, pcls any, after any) any {
	if (cls == nil) {
		if ((pcls == nil) && (!alTruthy(seenAfter))) {
			return xaeRaise("recv-match: expected at least one clause")
		} else {
			return []any{reverse(pcls), seenAfter, after}
		}
	} else if (!pairp(cls)) {
		return xaeRaise("Malformed recv-match: improper argument list")
	} else if ((!pairp(alHead(cls))) || (!alTruthy(xaeProperListP(alHead(cls))))) {
		return xaeRaise("recv-match: invalid clause")
	} else if alTruthy(seenAfter) {
		return xaeRaise("recv-match: :after clause must be last")
	} else {
		cl := alHead(cls)
		c0 := alHead(cl)
		crest := alTail(cl)
		if (symbolp(c0) && alEqual(stringDowncase(alStr(c0)), ":after")) {
			return xaeRaise("recv-match: :after clause must be ((:after timeout-ms) body...)")
		} else if (pairp(c0) && symbolp(alHead(c0)) && alEqual(stringDowncase(alStr(alHead(c0))), ":after")) {
			if ((!pairp(alTail(c0))) || (!(alTail(alTail(c0)) == nil))) {
				return xaeRaise("recv-match: :after expects 1 timeout expression")
			} else {
				return xaeSmvParseRecv(alTail(cls), true, pcls, alCons(alHead(alTail(c0)), crest))
			}
		} else if (pairp(crest) &&
			symbolp(alHead(crest)) &&
			alEqual(stringDowncase(alStr(alHead(crest))), ":when")) {
			if pairp(alTail(crest)) {
				return xaeSmvParseRecv(
					alTail(cls),
					nil,
					alCons([]any{xaeNormTopPat(c0, nil), true, alHead(alTail(crest)), alTail(alTail(crest))}, pcls),
					after,
				)
			} else {
				return xaeRaise("recv-match: :when expects guard expression")
			}
		} else {
			return xaeSmvParseRecv(
				alTail(cls),
				nil,
				alCons([]any{xaeNormTopPat(c0, nil), nil, true, crest}, pcls),
				after,
			)
		}
	}
}

// Mirrors xa-mac-adt-detect-recv: the ADT named by the first recv-match clause whose top-level pattern is a variant.
func xaeSmvDetectRecv(pcls any, tbl any) any {
	if (pcls == nil) {
		return nil
	} else {
		hit := xaeSmvDetectPat([]any{alAt(alHead(pcls), 0)}, tbl)
		if (hit == nil) {
			return xaeSmvDetectRecv(alTail(pcls), tbl)
		} else {
			return hit
		}
	}
}

// Mirrors xa-mac-has-any-adt-recv: checks whether any parsed recv-match clause mentions an ADT variant at any depth.
func xaeSmvAnyAdtRecv(pcls any, tbl any) any {
	if (pcls == nil) {
		return nil
	} else if alTruthy(xaeSmvAnyAdtPat([]any{alAt(alHead(pcls), 0)}, tbl)) {
		return true
	} else {
		return xaeSmvAnyAdtRecv(alTail(pcls), tbl)
	}
}

// Mirrors the per-clause checks of xa-mac-expand-recv-match from the last clause: binder rules, then pattern lowering
// (unmatched messages stay queued, so there is no exhaustiveness check).
func xaeSmvRecvLoop(rcls any, allowAdt any, tbl any) any {
	if (rcls == nil) {
		return true
	} else {
		pat := alAt(alHead(rcls), 0)
		_d := xaeSmvDupLoop([]any{pat}, map[any]any{}, nil, allowAdt, tbl, 1, 0, 0)
		_o := xaeSmvCheckOrVars(pat, allowAdt, tbl)
		_p := xaeSmvArmChk(pat, allowAdt, tbl)
		return xaeSmvRecvLoop(alTail(rcls), allowAdt, tbl)
	}
}

// Mirrors the shape check of xa-mac-rw-bnd-type-in: a typed let binder `(name T)` needs a symbol name and one type.
func xaeSmvChkBnd(b any) any {
	if (pairp(b) && pairp(alHead(b))) {
		lhs := alHead(b)
		if ((!symbolp(alHead(lhs))) || (!pairp(alTail(lhs))) || (!(alTail(alTail(lhs)) == nil))) {
			return xaeRaise("Invalid typed binding in let/let*")
		} else {
			return true
		}
	} else {
		return true
	}
}

// Walks one expression in the compiler macro pass's order: every match/recv-match is validated after its scrutinee,
// guards and bodies, typed let binders before their initializers; quoted data and quasiquote templates are skipped.
func xaeSmvWalk(e any, ctx any) any {
	if (!pairp(e)) {
		return true
	} else {
		args := alTail(e)
		if (!symbolp(alHead(e))) {
			return xaeSmvWalkList(e, ctx)
		} else {
			hn := stringDowncase(alStr(alHead(e)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return true
			} else if alEqual(hn, "pack-dyn") {
				if (pairp(args) && pairp(alTail(args))) {
					return xaeSmvWalk(alHead(alTail(args)), ctx)
				} else {
					return true
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if pairp(args) {
					xaeSmvWalkBnds(alHead(args), ctx)
					return xaeSmvWalkList(alTail(args), ctx)
				} else {
					return true
				}
			} else if alEqual(hn, "par-let") {
				if pairp(args) {
					xaeSmvChkBnds(alHead(args))
					xaeSmvWalkBndInits(alHead(args), ctx)
					return xaeSmvWalkList(alTail(args), ctx)
				} else {
					return true
				}
			} else if alEqual(hn, "quasiquote") {
				if pairp(args) {
					return xaeSmvWalkQq(alHead(args), 0, ctx)
				} else {
					return true
				}
			} else if alEqual(hn, "cond") {
				return xaeSmvWalkCond(args, ctx)
			} else if alEqual(hn, "lambda") {
				return xaeSmvWalkList(xaeSmvLambdaBody(args), ctx)
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind") || alEqual(hn, "__xa_setq")) {
				if pairp(args) {
					return xaeSmvWalkList(alTail(args), ctx)
				} else {
					return true
				}
			} else if alEqual(hn, "case") {
				if pairp(args) {
					xaeSmvWalk(alHead(args), ctx)
					return xaeSmvWalkBodies(alTail(args), ctx)
				} else {
					return true
				}
			} else if alEqual(hn, "match") {
				if pairp(args) {
					xaeSmvWalk(alHead(args), ctx)
					xaeT18WalkClsDflts(
						alTail(args),
						func(x any) any {
							return xaeSmvWalk(x, ctx)
						},
					)
					xaeSmvWalkBodies(alTail(args), ctx)
					return xaeSmvMatch(alHead(args), alTail(args), ctx)
				} else {
					return true
				}
			} else if alEqual(hn, "recv-match") {
				pr := xaeSmvParseRecv(args, nil, nil, nil)
				rtbl := alPut(alAt(ctx, 0), " fntps", alAt(ctx, 1))
				xaeT18WalkClsDflts(
					args,
					func(x any) any {
						return xaeSmvWalk(x, ctx)
					},
				)
				xaeSmvWalkRecvBodies(alAt(pr, 0), ctx)
				xaeSmvWalkList(alAt(pr, 2), ctx)
				return xaeSmvRecvLoop(
					reverse(alAt(pr, 0)),
					alOr(
						(!(xaeSmvDetectRecv(alAt(pr, 0), rtbl) == nil)),
						func() any {
							return xaeSmvAnyAdtRecv(alAt(pr, 0), rtbl)
						},
					),
					rtbl,
				)
			} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
				return xaeT18SmvWalkSome(hn, args, ctx)
			} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
				return xaeT18SmvWalkIfmatch(hn, args, ctx)
			} else {
				return xaeSmvWalkList(args, ctx)
			}
		}
	}
}

// Walks every element of a list as an expression.
func xaeSmvWalkList(xs any, ctx any) any {
	if pairp(xs) {
		xaeSmvWalk(alHead(xs), ctx)
		return xaeSmvWalkList(alTail(xs), ctx)
	} else {
		return true
	}
}

// Walks `cond` clauses, each clause's test and body being expressions (xa-mac-rw-cond).
func xaeSmvWalkCond(cls any, ctx any) any {
	if pairp(cls) {
		if pairp(alHead(cls)) {
			xaeSmvWalkList(alHead(cls), ctx)
		} else {
			xaeSmvWalk(alHead(cls), ctx)
		}
		return xaeSmvWalkCond(alTail(cls), ctx)
	} else {
		return true
	}
}

// Walks the bodies of case/match clauses (guards included), leaving keys and patterns alone (xa-mac-rw-clauses).
func xaeSmvWalkBodies(cls any, ctx any) any {
	if pairp(cls) {
		if pairp(alHead(cls)) {
			xaeSmvWalkList(alTail(alHead(cls)), ctx)
		} else {
			_ = true
		}
		return xaeSmvWalkBodies(alTail(cls), ctx)
	} else {
		return true
	}
}

// Walks the guards and bodies of parsed recv-match clauses.
func xaeSmvWalkRecvBodies(pcls any, ctx any) any {
	if (pcls == nil) {
		return true
	} else {
		xaeSmvWalk(alAt(alHead(pcls), 2), ctx)
		xaeSmvWalkList(alAt(alHead(pcls), 3), ctx)
		return xaeSmvWalkRecvBodies(alTail(pcls), ctx)
	}
}

// Mirrors xa-mac-rw-let: checks each typed binder, then walks its initializer, binding by binding.
func xaeSmvWalkBnds(bnds any, ctx any) any {
	if pairp(bnds) {
		xaeSmvChkBnd(alHead(bnds))
		if (pairp(alHead(bnds)) && pairp(alTail(alHead(bnds)))) {
			xaeSmvWalk(alHead(alTail(alHead(bnds))), ctx)
		} else {
			_ = true
		}
		return xaeSmvWalkBnds(alTail(bnds), ctx)
	} else {
		return true
	}
}

// Checks every typed binder of a binding list (par-let validates all of them before its initializers).
func xaeSmvChkBnds(bnds any) any {
	if pairp(bnds) {
		xaeSmvChkBnd(alHead(bnds))
		return xaeSmvChkBnds(alTail(bnds))
	} else {
		return true
	}
}

// Walks the initializers of a binding list.
func xaeSmvWalkBndInits(bnds any, ctx any) any {
	if pairp(bnds) {
		if (pairp(alHead(bnds)) && pairp(alTail(alHead(bnds)))) {
			xaeSmvWalk(alHead(alTail(alHead(bnds))), ctx)
		} else {
			_ = true
		}
		return xaeSmvWalkBndInits(alTail(bnds), ctx)
	} else {
		return true
	}
}

// Walks elements of a quasiquoted vector literal `#(...)` to validate depth-0 unquote holes.
func xaeSmvWalkQqVec(v any, i int64, n int64, depth int64, ctx any) any {
	if (i >= n) {
		return true
	} else {
		xaeSmvWalkQq(alAt(v, i), depth, ctx)
		return xaeSmvWalkQqVec(v, alWrap((i + 1)), n, depth, ctx)
	}
}

// Walks the depth-0 unquote holes of a quasiquote template (lists and vector literals; the template itself is data).
func xaeSmvWalkQq(e any, depth int64, ctx any) any {
	if vecp(e) {
		return xaeSmvWalkQqVec(e, 0, alLen(e), depth, ctx)
	} else if (!pairp(e)) {
		return true
	} else if (symbolp(alHead(e)) &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil) &&
		(alEqual(stringDowncase(alStr(alHead(e))), "unquote") ||
			alEqual(stringDowncase(alStr(alHead(e))), "unquote-splicing"))) {
		if (depth == 0) {
			return xaeSmvWalk(alHead(alTail(e)), ctx)
		} else {
			return xaeSmvWalkQq(alHead(alTail(e)), alWrap((depth - 1)), ctx)
		}
	} else if (symbolp(alHead(e)) &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil) &&
		alEqual(stringDowncase(alStr(alHead(e))), "quasiquote")) {
		return xaeSmvWalkQq(alHead(alTail(e)), alWrap((depth + 1)), ctx)
	} else {
		xaeSmvWalkQq(alHead(e), depth, ctx)
		return xaeSmvWalkQq(alTail(e), depth, ctx)
	}
}

// The body of a `lambda` after its parameter list and optional `-> T` (xa-parse-lambda-hdr).
func xaeSmvLambdaBody(args any) any {
	if pairp(args) {
		rest := alTail(args)
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			alEqual(alStr(alHead(rest)), "->") &&
			pairp(alTail(rest)) &&
			pairp(alTail(alTail(rest)))) {
			return alTail(alTail(rest))
		} else {
			return rest
		}
	} else {
		return nil
	}
}

// Mirrors xa-mac-body-binders: every name a definition body may rebind (let/lambda/bind binders, nested definition
// names and parameters, setq/defvar targets, and every symbol of a match/recv-match pattern).
func xaeSmvBinders(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!pairp(alHead(stk))) {
		return xaeSmvBinders(alTail(stk), acc)
	} else {
		e := alHead(stk)
		args := alTail(e)
		hn := func() any { if (symbolp(alHead(e)) && (!(alHead(e) == nil))) { return stringDowncase(alStr(alHead(e))) }; return "" }()
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeSmvBinders(alTail(stk), acc)
		} else {
			return xaeSmvBinders(
				xaeSmvPushAny(e, alTail(stk)),
				func() any {
					if (!pairp(args)) {
						return acc
					} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
						return xaeSmvBndNames(alHead(args), acc)
					} else if (alEqual(hn, "lambda") || alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
						return xaeSmvParamNames(alHead(args), acc)
					} else if (alEqual(hn, "def") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun-local") ||
						alEqual(hn, "defmacro")) {
						return xaeSmvParamNames(
							func() any { if pairp(alTail(args)) { return alHead(alTail(args)) }; return nil }(),
							xaeSmvParamNames([]any{alHead(args)}, acc),
						)
					} else if (alEqual(hn, "setq") || alEqual(hn, "defvar")) {
						return xaeSmvParamNames([]any{alHead(args)}, acc)
					} else if alEqual(hn, "match") {
						return xaeSmvClsPatSyms(alTail(args), acc)
					} else if alEqual(hn, "recv-match") {
						return xaeSmvClsPatSyms(args, acc)
					} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
						return xaeT18SmvSomeBinders(args, acc)
					} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
						return xaeSmvPatSyms([]any{alHead(args)}, acc)
					} else {
						return acc
					}
				}(),
			)
		}
	}
}

// Pushes every element of a list, an improper tail included, onto a worklist (xa-mod-push-any).
func xaeSmvPushAny(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaeSmvPushAny(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Adds the names a parameter list binds (bare symbols, `(name T ...)` entries, a dotted rest name) to a set.
func xaeSmvParamNames(ps any, acc any) any {
	if pairp(ps) {
		p := alHead(ps)
		return xaeSmvParamNames(
			alTail(ps),
			func() any {
				if (symbolp(p) && (!(p == nil))) {
					return alPut(acc, stringDowncase(alStr(p)), true)
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alPut(acc, stringDowncase(alStr(alHead(p))), true)
				} else {
					return acc
				}
			}(),
		)
	} else if (symbolp(ps) && (!(ps == nil))) {
		return alPut(acc, stringDowncase(alStr(ps)), true)
	} else {
		return acc
	}
}

// Adds the binder names of a let/let*/par-let binding list (plain or typed binders) to a set.
func xaeSmvBndNames(bnds any, acc any) any {
	if pairp(bnds) {
		b := alHead(bnds)
		v := func() any {
			if symbolp(b) {
				return b
			} else if pairp(b) {
				if pairp(alHead(b)) {
					return alHead(alHead(b))
				} else {
					return alHead(b)
				}
			} else {
				return nil
			}
		}()
		return xaeSmvBndNames(
			alTail(bnds),
			func() any { if (symbolp(v) && (!(v == nil))) { return alPut(acc, stringDowncase(alStr(v)), true) }; return acc }(),
		)
	} else {
		return acc
	}
}

// Adds every symbol of the patterns of match/recv-match clauses to a set (any of them may be a binder).
func xaeSmvClsPatSyms(cls any, acc any) any {
	if (!pairp(cls)) {
		return acc
	} else if pairp(alHead(cls)) {
		return xaeSmvClsPatSyms(alTail(cls), xaeSmvPatSyms([]any{alHead(alHead(cls))}, acc))
	} else {
		return xaeSmvClsPatSyms(alTail(cls), acc)
	}
}

// Adds every binder symbol of a pattern tree to a set (skipping types in `(: p T)` and keys/defaults in `(record ...)`).
func xaeSmvPatSyms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		if alTruthy(xaeT18TyPatP(p)) {
			return xaeSmvPatSyms(
				func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), alTail(stk)) }; return alTail(stk) }(),
				acc,
			)
		} else if alTruthy(xaeT18RecPatP(p)) {
			it := xaeT18RecExtractItems(alTail(p), nil, nil)
			return xaeSmvPatSyms(xaeRevOnto(alTail(it), alTail(stk)), xaeT18AddBindersSet(alHead(it), acc))
		} else {
			return xaeSmvPatSyms(alCons(alHead(p), alCons(alTail(p), alTail(stk))), acc)
		}
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		return xaeSmvPatSyms(alTail(stk), alPut(acc, stringDowncase(alStr(alHead(stk))), true))
	} else {
		return xaeSmvPatSyms(alTail(stk), acc)
	}
}

// Mirrors xa-mac-typed-params: name -> alias-pass type of each `(name T ...)` parameter whose name is not in `rebound`.
func xaeSmvTypedParams(params any, rebound any, acc any, sub any, tbl any) any {
	if pairp(params) {
		p := alHead(params)
		return xaeSmvTypedParams(
			alTail(params),
			rebound,
			func() any {
				if (pairp(p) &&
					symbolp(alHead(p)) &&
					(!(alHead(p) == nil)) &&
					pairp(alTail(p)) &&
					(!(alHas(rebound, stringDowncase(alStr(alHead(p))))))) {
					return alPut(acc, stringDowncase(alStr(alHead(p))), xaeSmvExpandType(alHead(alTail(p)), sub, tbl))
				} else {
					return acc
				}
			}(),
			sub,
			tbl,
		)
	} else {
		return acc
	}
}

// Mirrors xa-mac-def-scope-stbl: the typed parameters a definition body never rebinds (nil when none is typed, so
// untyped definitions skip the binder scan); `sub` shadows aliases with the definition's own type parameters.
func xaeSmvScope(params any, body any, sub any, tbl any) any {
	typed := xaeSmvTypedParams(params, map[any]any{}, map[any]any{}, sub, tbl)
	if (alLen(typed) == 0) {
		return nil
	} else {
		rebound := xaeSmvBinders(body, map[any]any{})
		if (alLen(rebound) == 0) {
			return typed
		} else {
			return xaeSmvTypedParams(params, rebound, map[any]any{}, sub, tbl)
		}
	}
}

// Walks a top-level definition like xa-mac-expand-top-counted: parameter refinement predicates and a return
// refinement under the definition's type parameters, then the body with its never-rebound typed parameters.
func xaeSmvDef(f any, tbl any) any {
	if (pairp(alTail(f)) && pairp(alTail(alTail(f))) && alTruthy(xaeProperListP(f))) {
		hinfo := func() any { if pairp(alHead(alTail(f))) { return xaeParseFnHdr(alHead(alTail(f))) }; return nil }()
		fntps := func() any { if (hinfo == nil) { return map[any]any{} }; return alAt(hinfo, 2) }()
		params := nth(2, f)
		after := alTail(alTail(alTail(f)))
		hasRet := (pairp(after) &&
			symbolp(alHead(after)) &&
			alEqual(alStr(alHead(after)), "->") &&
			pairp(alTail(after)) &&
			pairp(alTail(alTail(after))))
		after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		body := func() any { if (pairp(after1) && pairp(alTail(after1)) && alTruthy(xaeMacCapSpecP(alHead(after1)))) { return alTail(after1) }; return after1 }()
		pctx := []any{tbl, fntps, nil}
		_p := xaeSmvWalkParamPreds(params, pctx)
		_r := func() any { if (alTruthy(hasRet) && alTruthy(xaeMacRetRefinementP(alHead(alTail(after))))) { return xaeSmvWalk(alHead(alTail(alHead(alTail(after)))), pctx) }; return true }()
		return xaeSmvWalkList(
			body,
			[]any{
				tbl,
				fntps,
				xaeSmvScope(
					params,
					body,
					xaeSmvIdSub(
						func() any { if (hinfo == nil) { return nil }; return alAt(hinfo, 1) }(),
						map[any]any{},
					),
					tbl,
				),
			},
		)
	} else {
		return xaeSmvWalkList(alTail(f), []any{tbl, map[any]any{}, nil})
	}
}

// Walks the refinement predicate of every `(name T pred ...)` parameter (xa-mac-rw-param-preds).
func xaeSmvWalkParamPreds(ps any, ctx any) any {
	if pairp(ps) {
		if (pairp(alHead(ps)) && pairp(alTail(alHead(ps))) && pairp(alTail(alTail(alHead(ps))))) {
			xaeSmvWalk(nth(2, alHead(ps)), ctx)
		} else {
			_ = true
		}
		return xaeSmvWalkParamPreds(alTail(ps), ctx)
	} else {
		return true
	}
}

// Validates one top-level form as xa-mac-expand-top-counted dispatches it (declarations hold no code to check).
func xaeSmvTopForm(f any, tbl any) any {
	hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return alStr(alHead(f)) }; return "" }()
	if (alEqual(hn, "defstruct") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "export") ||
		alEqual(hn, "type") ||
		alEqual(hn, "extern-c") ||
		alEqual(hn, "export-c") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "__xa_mod_priv_meta") ||
		alEqual(hn, "__xa_type_meta")) {
		return true
	} else if alEqual(hn, "__xa_mod_top") {
		if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
			return xaeSmvWalk(nth(2, f), []any{tbl, map[any]any{}, nil})
		} else {
			return true
		}
	} else if (alEqual(hn, "defun") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "def") ||
		alEqual(hn, "def-")) {
		return xaeSmvDef(f, tbl)
	} else {
		return xaeSmvWalk(f, []any{tbl, map[any]any{}, nil})
	}
}

// Validates every top-level form in order.
func xaeSmvTop(forms any, tbl any) any {
	if pairp(forms) {
		xaeSmvTopForm(alHead(forms), tbl)
		return xaeSmvTop(alTail(forms), tbl)
	} else {
		return true
	}
}

// Entry point of the static macro-pass validation: builds the struct/ADT table from the expanded program and checks
// every top-level form before anything is evaluated.
func xaeSmvProgram(forms any, smap any) any {
	return xaeSmvTop(forms, xaeSmvTable(forms, smap))
}

// A closed CLI program can only obtain a raw wrapper by constructing one, by receiving a wire value,
// or by evaluating dynamically supplied code. Scan expanded code and its first-class builtin references;
// any internal builtin alias is conservatively treated as a possible ingress.
// local
func xaePlainMapProgramP(stk []any) bool {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if pairp(x) {
			return xaePlainMapProgramP(alCons(alHead(x), alCons(alTail(x), rest)))
		} else if vecp(x) {
			return xaePlainMapProgramP(xaePushVecWork(x, alWrap((alLen(x) - 1)), rest))
		} else if symbolp(x) {
			__xar_case_k := x
			switch __xar_case_k {
			case alSym("struct"), alSym("defstruct"), alSym("recv"), alSym("recv-timeout"), alSym("recv-match"), alSym("xa-jit-call"):
				return nil
			default:
				name := alStr(x)
				return ((!((alLen(name) >= 2) && (alAt(name, 0) == 95) && (alAt(name, 1) == 95))) &&
					alTruthy(xaePlainMapProgramP(rest)))
			}
		} else {
			return xaePlainMapProgramP(rest)
		}
	}
}

// Strips an internal `(__xa_mod_top mod form)` ownership wrapper when present, returning the inner form.
func xaeUnwrapModTop(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(stringDowncase(alStr(alHead(f))), "__xa_mod_top") &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		(alTail(alTail(alTail(f))) == nil)) {
		return nth(2, f)
	} else {
		return f
	}
}

// Tests whether a program declares any trait or impl at its top level (or inside a `__xa_mod_top` wrapper).
func xaeHasTraitP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else if alTruthy(func() any {
		h := xaeTopHead(xaeUnwrapModTop(alHead(forms)))
		return (alEqual(h, "trait") || alEqual(h, "impl"))
	}()) {
		return true
	} else {
		return xaeHasTraitP(alTail(forms))
	}
}

// Lowercase head name of a top-level form, or "" when it is not a symbol-headed list.
func xaeTopHead(f any) string {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return ""
	}
}

// Partitions top-level forms into type declarations, traits, and everything else, each kept in source order.
func xaeTraitOrderLoop(forms any, decls any, traits any, rest any) any {
	if (!pairp(forms)) {
		return append(reverse(decls), append(xaeTraitTopo(reverse(traits)), reverse(rest)))
	} else {
		f := alHead(forms)
		h := xaeTopHead(f)
		if (alEqual(h, "struct") || alEqual(h, "defstruct") || alEqual(h, "data") || alEqual(h, "type")) {
			return xaeTraitOrderLoop(alTail(forms), alCons(f, decls), traits, rest)
		} else if alEqual(h, "trait") {
			return xaeTraitOrderLoop(alTail(forms), decls, alCons(f, traits), rest)
		} else {
			return xaeTraitOrderLoop(alTail(forms), decls, traits, alCons(f, rest))
		}
	}
}

// Lowercase name a top-level trait form declares, or "" when its header is malformed (eval reports that).
func xaeTraitFormName(f any) string {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return stringDowncase(alStr(alHead(hdr)))
	} else {
		return ""
	}
}

// Lowercase direct supertrait names of a top-level trait form, read loosely (xae-eval-trait validates the clause).
func xaeTraitFormSupers(f any) any {
	body := func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }()
	if (pairp(body) && alTruthy(xaeSuperKwP(alHead(body))) && pairp(alTail(body))) {
		return xaeTraitEntryNames(xaeSuperSpecEntries(alHead(alTail(body))), nil)
	} else {
		return nil
	}
}

// Lowercase head names of well-shaped `(Name a)` supertrait entries.
func xaeTraitEntryNames(es any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		return xaeTraitEntryNames(
			alTail(es),
			func() any { if (pairp(alHead(es)) && symbolp(alHead(alHead(es))) && (!(alHead(alHead(es)) == nil))) { return alCons(stringDowncase(alStr(alHead(alHead(es)))), acc) }; return acc }(),
		)
	}
}

// Maps each trait name to its first declaring form.
func xaeTraitNameMap(fs any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else {
		nm := xaeTraitFormName(alHead(fs))
		return xaeTraitNameMap(
			alTail(fs),
			func() any { if (alEqual(nm, "") || alHas(acc, nm)) { return acc }; return alPut(acc, nm, alHead(fs)) }(),
		)
	}
}

// Renders the supertrait cycle that closes on `nm` from the active visit path (most recent first).
func xaeTraitCycleStr(path any, nm string, acc string) string {
	if (!pairp(path)) {
		return acc
	} else if alEqual(alHead(path), nm) {
		return alCat(nm, " -> ", acc)
	} else {
		return xaeTraitCycleStr(alTail(path), nm, alCat(alHead(path), " -> ", acc))
	}
}

// Depth-first visit of one trait name: its supertraits are emitted first, and meeting a name already on the visit
// path is the cycle error. Returns (values done emitted-reversed).
func xaeTraitTopoVisit(nm string, nmap any, path any, done any, acc any) any {
	if alHas(done, nm) {
		return alValues(done, acc)
	} else if alTruthy(xaeEffMemberP(nm, path)) {
		return xaeRaise(alCat("Trait error: supertrait cycle: ", xaeTraitCycleStr(path, nm, nm)))
	} else if (!(alHas(nmap, nm))) {
		return alValues(done, acc)
	} else {
		f := alGet(nmap, nm)
		d2, a2 := xaeTraitTopoSupers(xaeTraitFormSupers(f), nmap, alCons(nm, path), done, acc)
		return alValues(alPut(d2, nm, true), alCons(f, a2))
	}
}

// Visits every supertrait of one trait in declaration order.
func xaeTraitTopoSupers(sups any, nmap any, path any, done any, acc any) (any, any) {
	if (!pairp(sups)) {
		return done, acc
	} else {
		d2, a2 := xaeTraitTopoVisit(alHead(sups), nmap, path, done, acc)
		return xaeTraitTopoSupers(alTail(sups), nmap, path, d2, a2)
	}
}

// Walks the trait forms in source order; a malformed or duplicate declaration is kept in place for eval to reject.
func xaeTraitTopoLoop(fs any, nmap any, done any, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		nm := xaeTraitFormName(f)
		if (alEqual(nm, "") || (!(alEq(alGet(nmap, nm), f)))) {
			return xaeTraitTopoLoop(alTail(fs), nmap, done, alCons(f, acc))
		} else {
			d2, a2 := xaeTraitTopoVisit(nm, nmap, nil, done, acc)
			return xaeTraitTopoLoop(alTail(fs), nmap, d2, a2)
		}
	}
}

// Orders trait declarations so every supertrait precedes the traits extending it (a stable topological sort that
// keeps source order otherwise), rejecting a supertrait cycle of any length with the names on the cycle.
func xaeTraitTopo(fs any) any {
	return xaeTraitTopoLoop(fs, xaeTraitNameMap(fs, map[any]any{}), map[any]any{}, nil)
}

// Gives a trait program the compiler's whole-program view: every struct, ADT, alias and trait is declared before
// any impl, definition or expression runs, so an impl may precede the trait or type it names, and a trait's
// methods are checked against every struct and ADT helper. Local binders taking the reserved `__xat_` namespace
// are refused first, as the compiler refuses them in a trait program. Programs without traits keep their order.
func xaeTraitOrder(forms any) any {
	if alTruthy(xaeHasTraitP(forms)) {
		_lb := xaeXatChkLocals(forms)
		return xaeTraitOrderLoop(forms, nil, nil, nil)
	} else {
		return forms
	}
}

// Rejects one local binder taking the reserved `__xat_` namespace with the compiler's diagnostic: in the compiled
// program such a binder would shadow the impl helper or specialization calls Pass B writes inside its scope.
func xaeXatBindChk(x any) bool {
	if (symbolp(x) && (!(x == nil)) && (stringFind(stringDowncase(alStr(x)), "__xat_", 0) >= 0)) {
		return xaeRaise(alCat("Trait error: forbidden internal compiler name ", stringDowncase(alStr(x)), ": the __xat_ prefix is reserved for trait lowering"))
	} else {
		return true
	}
}

// Checks a parameter or binder list: plain symbols, `(name type ...)` entries, and a dotted or bare rest symbol.
func xaeXatChkParams(ps any) bool {
	if symbolp(ps) {
		return xaeXatBindChk(ps)
	} else if (!pairp(ps)) {
		return true
	} else {
		p := alHead(ps)
		_c := func() any {
			if symbolp(p) {
				return xaeXatBindChk(p)
			} else if (pairp(p) && symbolp(alHead(p))) {
				return xaeXatBindChk(alHead(p))
			} else {
				return true
			}
		}()
		return xaeXatChkParams(alTail(ps))
	}
}

// Checks `let`-style bindings: `name`, `(name init)` and `((name type) init)`.
func xaeXatChkBnds(bs any) bool {
	if (!pairp(bs)) {
		return true
	} else {
		b := alHead(bs)
		_c := func() any {
			if symbolp(b) {
				return xaeXatBindChk(b)
			} else if (pairp(b) && symbolp(alHead(b))) {
				return xaeXatBindChk(alHead(b))
			} else if (pairp(b) && pairp(alHead(b)) && symbolp(alHead(alHead(b)))) {
				return xaeXatBindChk(alHead(alHead(b)))
			} else {
				return true
			}
		}()
		return xaeXatChkBnds(alTail(bs))
	}
}

// Checks every symbol a `match` pattern binds (quoted literals excepted).
func xaeXatChkPat(stk any) bool {
	if (!pairp(stk)) {
		return true
	} else {
		p := alHead(stk)
		if symbolp(p) {
			xaeXatBindChk(p)
			return xaeXatChkPat(alTail(stk))
		} else if (pairp(p) &&
			alTruthy(func() any {
				ph := xaeTopHead(p)
				return (alEqual(ph, "quote") || alEqual(ph, "quasiquote"))
			}())) {
			return xaeXatChkPat(alTail(stk))
		} else if pairp(p) {
			return xaeXatChkPat(alCons(alHead(p), alCons(alTail(p), alTail(stk))))
		} else {
			return xaeXatChkPat(alTail(stk))
		}
	}
}

// Checks the pattern of every clause of a `match` / `recv-match`.
func xaeXatChkClauses(cls any) bool {
	if (!pairp(cls)) {
		return true
	} else {
		_p := func() any { if pairp(alHead(cls)) { return xaeXatChkPat([]any{alHead(alHead(cls))}) }; return true }()
		return xaeXatChkClauses(alTail(cls))
	}
}

// Pushes the initializer expressions of `let`-style bindings onto a worklist.
func xaeXatBndInits(bs any, stk any) any {
	if (!pairp(bs)) {
		return stk
	} else if (pairp(alHead(bs)) && pairp(alTail(alHead(bs)))) {
		return xaeXatBndInits(alTail(bs), append(alTail(alHead(bs)), stk))
	} else {
		return xaeXatBndInits(alTail(bs), stk)
	}
}

// Pushes the refinement predicates of `(x T pred)` parameters onto a worklist.
func xaeXatPushParamPreds(ps any, stk any) any {
	if (!pairp(ps)) {
		return stk
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps))) && pairp(alTail(alTail(alHead(ps))))) {
		return xaeXatPushParamPreds(alTail(ps), append(alTail(alTail(alHead(ps))), stk))
	} else {
		return xaeXatPushParamPreds(alTail(ps), stk)
	}
}

// Checks the binders of every `match` / `recv-match` clause pattern and pushes each clause's guard and body
// expressions onto a worklist.
func xaeXatClsExprs(cls any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else if pairp(alHead(cls)) {
		_p := xaeXatChkPat([]any{alHead(alHead(cls))})
		return xaeXatClsExprs(alTail(cls), append(alTail(alHead(cls)), stk))
	} else {
		return xaeXatClsExprs(alTail(cls), stk)
	}
}

// Walks a trait program (a worklist of forms) structurally, checking the binders of every `let`, `let*`,
// `par-let`, `lambda`, `bind`, `mv-let`, definition parameter and `match` / `recv-match` pattern, and walking
// initializers, refinements, guards and bodies as expressions; quoted data is skipped. Mirrors the binders the
// compiler's Pass B checks.
func xaeXatChkLocals(stk any) bool {
	if (!pairp(stk)) {
		return true
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		if (!pairp(f)) {
			return xaeXatChkLocals(rem)
		} else {
			h := xaeTopHead(f)
			args := func() any { if alTruthy(xaeProperListP(f)) { return alTail(f) }; return nil }()
			if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
				return xaeXatChkLocals(rem)
			} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
				_b := func() any { if pairp(args) { return xaeXatChkBnds(alHead(args)) }; return true }()
				return xaeXatChkLocals(func() any { if pairp(args) { return xaeXatBndInits(alHead(args), append(alTail(args), rem)) }; return rem }())
			} else if (alEqual(h, "lambda") || alEqual(h, "bind") || alEqual(h, "mv-let")) {
				_b := func() any { if pairp(args) { return xaeXatChkParams(alHead(args)) }; return true }()
				return xaeXatChkLocals(func() any { if pairp(args) { return xaeXatPushParamPreds(alHead(args), append(alTail(args), rem)) }; return rem }())
			} else if (alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) {
				if (pairp(args) && pairp(alTail(args))) {
					_b := xaeXatChkParams(alHead(alTail(args)))
					return xaeXatChkLocals(xaeXatPushParamPreds(alHead(alTail(args)), append(alTail(alTail(args)), rem)))
				} else {
					return xaeXatChkLocals(rem)
				}
			} else if alEqual(h, "match") {
				return xaeXatChkLocals(func() any { if pairp(args) { return alCons(alHead(args), xaeXatClsExprs(alTail(args), rem)) }; return rem }())
			} else if alEqual(h, "recv-match") {
				return xaeXatChkLocals(xaeXatClsExprs(args, rem))
			} else {
				return xaeXatChkLocals(append(func() any { if alTruthy(xaeProperListP(f)) { return f }; return nil }(), rem))
			}
		}
	}
}

// Lowercase names of the top-level `defmacro` forms of a program (unwrapping `__xa_mod_top`).
func xaeTraitMacroNames(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		if (alEqual(xaeTopHead(f), "defmacro") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			(!(alHead(alTail(f)) == nil))) {
			return xaeTraitMacroNames(alTail(forms), alPut(acc, stringDowncase(alStr(alHead(alTail(f)))), true))
		} else {
			return xaeTraitMacroNames(alTail(forms), acc)
		}
	}
}

// First method of one trait body (signatures and default methods, a `:super` clause skipped) named like a macro,
// as `(method . trait)`, or nil.
func xaeTraitMacroHitMs(ms0 any, tlow string, mset any) any {
	return xaeTraitMacroHitL(xaeTraitBodyItems(ms0), tlow, mset)
}

// Spine walk of xae-trait-macro-hit-ms over the method items.
func xaeTraitMacroHitL(ms any, tlow string, mset any) any {
	h := func() any { if pairp(ms) { return xaeTraitItemHead(alHead(ms)) }; return nil }()
	if (!pairp(ms)) {
		return nil
	} else if (symbolp(h) && (!(h == nil)) && alHas(mset, stringDowncase(alStr(h)))) {
		return alCons(stringDowncase(alStr(h)), tlow)
	} else {
		return xaeTraitMacroHitL(alTail(ms), tlow, mset)
	}
}

// Rejects a trait method named like a user macro before the macros expand, with the compiler's diagnostic: the
// macro would silently rewrite every call of the method into its expansion.
func xaeTraitChkMacros(forms any, mset any) bool {
	if (!pairp(forms)) {
		return true
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		if (alEqual(xaeTopHead(f), "trait") &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f))))) {
			hit := xaeTraitMacroHitMs(alTail(alTail(f)), stringDowncase(alStr(alHead(alHead(alTail(f))))), mset)
			if (hit == nil) {
				return xaeTraitChkMacros(alTail(forms), mset)
			} else {
				return xaeRaise(alCat("Trait error: method ", alHead(hit), " of trait ", alTail(hit), " collides with the definition of ", alHead(hit), " in this unit"))
			}
		} else {
			return xaeTraitChkMacros(alTail(forms), mset)
		}
	}
}

// Rejects any top-level `trait` whose method name is bound by an unqualified top-level `(import ...)` in `unqual`.
func xaeTraitChkUnqualImports(forms any, unqual any) bool {
	if ((!pairp(forms)) || (alLen(unqual) == 0)) {
		return true
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		if (alEqual(xaeTopHead(f), "trait") &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f))))) {
			hit := xaeTraitMacroHitMs(alTail(alTail(f)), stringDowncase(alStr(alHead(alHead(alTail(f))))), unqual)
			if (hit == nil) {
				return xaeTraitChkUnqualImports(alTail(forms), unqual)
			} else {
				qn := alTail(alGet(unqual, alHead(hit)))
				return xaeRaise(alCat("Trait error: method ", alHead(hit), " of trait ", alTail(hit), " collides with imported ", qn, " in this unit"))
			}
		} else {
			return xaeTraitChkUnqualImports(alTail(forms), unqual)
		}
	}
}

// Every lowercase symbol of a work list of forms (vectors included), as a set (the compiler's `xa-mpm-sym-set-loop`).
func xaeSymSetLoop(stk []any, acc XaeStrSet) XaeStrSet {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xaeSymSetLoop(
				rem,
				func() any { if (x == nil) { return acc }; return alPut(acc, stringDowncase(alStr(x)), true) }(),
			)
		} else if pairp(x) {
			return xaeSymSetLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else if vecp(x) {
			return xaeSymSetLoop(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), acc)
		} else {
			return xaeSymSetLoop(rem, acc)
		}
	}
}

// Full program pipeline: normalize f64 lits, prevalidate, expand modules & macros, enforce privacy, prescan types, run the
// compiler's static macro-pass checks (match/recv-match/typed binders, dead code included), and eval.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalProgram(forms0 any, genv any) (any, any) {
	forms0a := xaeT18cEraseForms(xaeNormF64Lits(forms0), nil)
	_pgdm := xaeMacChkPrognDefmacro(xaeMacTagForms(forms0a, nil, nil))
	_nxam := func() any { if alTruthy(xaeHasDefmacroP(forms0a)) { return xaeMacChkNoXam(forms0a) }; return true }()
	hasmac := xaeHasDefmacroP(forms0a)
	_pv0 := func() any { if alTruthy(hasmac) { return xaePviForms(forms0a) }; return xaePrevalidate(forms0a) }()
	forms := xaeT21aDesugarForms(forms0a)
	hasm := xaeModHasFormsP(forms)
	mres := func() any { if alTruthy(hasm) { return xaeExpandModulesWithPrivsU(forms) }; return []any{forms, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}} }()
	expanded0 := alAt(mres, 0)
	privmap := alAt(mres, 1)
	unqual := alAt(mres, 2)
	authcounts := alAt(mres, 3)
	_pchk0 := func() any { if (alTruthy(hasm) || (alLen(privmap) > 0)) { return xaeModChkAllPrivsPre(expanded0, privmap) }; return true }()
	_tic := func() any { if ((alLen(unqual) > 0) && alTruthy(xaeHasTraitP(expanded0))) { return xaeTraitChkUnqualImports(expanded0, unqual) }; return true }()
	scope := func() any { if (alTruthy(hasm) && (alLen(alAt(mres, 4)) > 0)) { return xaeModScopeBindsAll(forms, alAt(mres, 4), map[any]any{}) }; return map[any]any{} }()
	_msc := func() any { if alTruthy(xaeHasTraitP(forms)) { return xaeModChkScopeBinds(forms, scope) }; return true }()
	_tmac := func() any { if (alTruthy(hasmac) && alTruthy(xaeHasTraitP(expanded0))) { return xaeTraitChkMacros(expanded0, xaeTraitMacroNames(expanded0, map[any]any{})) }; return true }()
	expanded1, authcounts2 := func() any {
	if alTruthy(xaeHasDefmacroP(expanded0)) {
		wout, wac := xaeMacRunWavesAcc(
	expanded0,
	(xaeMacMaxMg([]any{expanded0}, 0) + 1),
	0,
	map[any]any{},
	unqual,
	privmap,
	hasm,
	authcounts,
)
		return alValues(xaeNormF64Lits(wout), wac)
	} else {
		return alValues(expanded0, authcounts)
	}
}()
	_mscw := func() any { if (alLen(scope) > 0) { return xaeModChkScopeBinds(expanded1, scope) }; return true }()
	stripped := func() any { if (alTruthy(hasm) || (alLen(privmap) > 0)) { return xaeMhStripLoop(expanded1, nil) }; return expanded1 }()
	_gcol := func() any { if (alTruthy(hasm) || (alLen(privmap) > 0)) { return xaeModChkGenCollisions(stripped, map[any]any{}) }; return true }()
	_tpd := xaeChkTopPrognDecls(stripped, xaeTopDefNames(stripped, map[any]any{}))
	expandedPre := func() any { if (alTruthy(hasm) || (alLen(privmap) > 0)) { return xaeModEnforcePrivsLoop(stripped, privmap, true, authcounts2, nil) }; return expanded1 }()
	_pv1 := func() any { if alTruthy(hasmac) { return xaePrevalidate(expandedPre) }; return true }()
	expanded := func() any { if alTruthy(hasmac) { return xaeT21aDesugarForms(expandedPre) }; return expandedPre }()
	smap1 := xaeT15PrescanAssocs(expanded, xaePrescanTypeDeclsLoop(expanded, xaeGenvStructs(genv)))
	_smv := xaeSmvProgram(expanded, smap1)
	_tchk := xaeValidateTopTypes(expanded, smap1)
	_t21h := xaeT21aChkHelperRedefs(expanded, smap1)
	_t12 := xaeT12StaticProgram(expanded, smap1, privmap)
	expandedT15 := xaeT15StaticAndRewrite(expanded, smap1)
	smap1d := xaeXatPrescanDefs(expandedT15, smap1)
	ntr := xaeT21nRewrite(expandedT15, smap1)
	g1 := xaeGenvWithStructs(
		genv,
		func() any { if (alAt(ntr, 1) == nil) { return smap1d }; return alPut(smap1d, alSym("__t21n_dflt"), alAt(ntr, 1)) }(),
	)
	evalForms := func() any { if alTruthy(xaeGenvCtr(genv)) { return xaeT12eWrProgram(alAt(ntr, 0), smap1) }; return alAt(ntr, 0) }()
	g2 := func() any { if alEq(alAt(genv, 17), alSym("check-maps")) { return alPut(g1, 17, alSym("plain-maps")) }; return g1 }()
	v, ng := xaeEvalFormsLoop(xaeTraitOrder(evalForms), g2, nil)
	smap2 := xaeGenvStructs(ng)
	xaeImplChkPending(reverse(alMapGetOr(smap2, alSym("__xat_pending_sup"), nil)), smap2)
	xaeT15ChkPending(reverse(alMapGetOr(smap2, alSym("__xat_t15_pending"), nil)), smap2)
	if ((!(alGet(smap2, alSym("__xat_any_gen")) == nil)) ||
		(!(alGet(smap2, alSym("__xat_any_trait")) == nil))) {
		xaeXatAuditProgram(expandedT15, smap2)
	} else {
		_ = true
	}
	xaeT18bAuditProgram(expandedT15, smap2)
	return v, ng
}

// Builtin handler for xa-jit-call evaluating forms in a fresh isolated env and invoking only a newly defined user closure.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBXaJitCall(args any, genv any) any {
	xaeArity3(args, "xa-jit-call")
	forms := alHead(args)
	fnName := xaeExpectStr(alHead(alTail(args)), "xa-jit-call")
	callArgs := nth(2, args)
	xaeCheckProperList(forms, "xa-jit-call")
	xaeCheckProperList(callArgs, "xa-jit-call")
	jitEnv0 := xaeGenvWithNestTry(
		xaeGenvWithTryDepth(xaeMakeEnv(), xaeGenvTryDepth(genv)),
		xaeGenvNestTry(genv),
	)
	fnSym := alSym(fnName)
	bm0 := xaeGenvBindings(jitEnv0)
	preVal := alMapGetOr(bm0, fnSym, xaeOkSentinel)
	_, jitEnv1 := xaeEvalProgram(forms, jitEnv0)
	bm1 := xaeGenvBindings(jitEnv1)
	if (!(alHas(bm1, fnSym))) {
		return xaeRaise(alCat("Unknown user function in xa-jit-call: ", fnName))
	} else {
		fn := alGet(bm1, fnSym)
		if (alEq(fn, preVal) ||
			(!alTruthy(functionp(fn))) ||
			(!(alEq(alAt(fn(), 0), alSym("xae-clo")) || alEq(alAt(fn(), 0), alSym("xae-raw-ctor"))))) {
			return xaeRaise(alCat("Unknown user function in xa-jit-call: ", fnName))
		} else {
			cres, _ := xaeApplyTail(fn, callArgs, jitEnv1)
			return xaeSingle(cres)
		}
	}
}

func init() {
	xaeDefBCap(xaeBSysArgv, "sys-argv", Bangio, sysArgv)
}

func init() {
	xaeDefBCap(xaeBSysStat, "sys-stat", BangfsRo, sysStat, str)
}

func init() {
	xaeDefBCap(xaeBSysLstat, "sys-lstat", BangfsRo, sysLstat, str)
}

func init() {
	xaeDefBCap(xaeBSysReadlink, "sys-readlink", BangfsRo, sysReadlink, str)
}

func init() {
	xaeDefBCap(xaeBSysGetcwd, "sys-getcwd", BangfsRo, sysGetcwd)
}

func init() {
	xaeDefBCap(xaeBSysMkdir, "sys-mkdir", Bangfs, sysMkdir, str)
}

func init() {
	xaeDefBCap(xaeBSysRename, "sys-rename", Bangfs, sysRename, str, str)
}

func init() {
	xaeDefBCap(xaeBSysUnlink, "sys-unlink", Bangfs, sysUnlink, str)
}

func init() {
	xaeDefBCap(xaeBSysTimeNs, "sys-time-ns", Bangio, sysTimeNs)
}

func init() {
	xaeDefBCap(xaeBSysWallSeconds, "sys-wall-seconds", Bangio, sysWallSeconds)
}

func init() {
	xaeDefBCap(xaeBSysReaddir, "sys-readdir", BangfsRo, sysReaddir, str)
}

// Builtin handler for sys-exec delegating stdin and argv validation to the host runtime so every error message
// (Expected string, Expected pair, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled
// backends, which check stdin first; it also walks a long argv once instead of twice.
// !caps: !exec
func xaeBSysExec(args any, genv any) any {
	xaeArity2(args, "sys-exec")
	return sysExec(alHead(args), alHead(alTail(args)))
}

// Builtin handler for proc-spawn delegating argv validation to the host runtime so every error message (Expected pair,
// Expected string, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled backends.
// !caps: !exec
func xaeBProcSpawn(args any, genv any) any {
	return procSpawn(xaeArity1(args, "proc-spawn"))
}

// Builtin handler for proc-write delegating to the host runtime, which validates the handle before the data argument
// exactly like the compiled backends (binary-safe string write, or nil to close the child's stdin).
// !caps: !exec
func xaeBProcWrite(args any, genv any) any {
	xaeArity2(args, "proc-write")
	return procWrite(alHead(args), alHead(alTail(args)))
}

// Builtin handler for proc-read-line reading one dynamic newline-delimited line from child stdout.
// !caps: !exec
func xaeBProcReadLine(args any, genv any) any {
	h := xaeArity1(args, "proc-read-line")
	return procReadLine(h)
}

// Builtin handler for proc-wait closing stdin, draining stdout to EOF, reaping the child, and returning normalized exit status.
// !caps: !exec
func xaeBProcWait(args any, genv any) any {
	h := xaeArity1(args, "proc-wait")
	return procWait(h)
}

// Sequentially evaluates pmap over a proper list under the non-tail task barrier, preserving compiled error parity.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePmapLoop(fn any, xs any, genv any, acc any) any {
	if (xs == nil) {
		return alValues(reverse(acc), genv)
	} else if pairp(xs) {
		v, ng := xaeApplyTaskNt(fn, []any{alHead(xs)}, genv)
		return xaePmapLoop(fn, alTail(xs), ng, alCons(v, acc))
	} else {
		return xaeRaise("Expected pair")
	}
}

// Builtin handler for pmap: rejects a non-callable (or future) function, then, like compiled code, raises "Expected pair"
// for anything but a proper list before any element runs.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBPmap(args any, genv any) any {
	xaeArity2(args, "pmap")
	fn := alHead(args)
	xs := alHead(alTail(args))
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return xaeRaise("Not callable")
	} else if (xaeProperListLenLoop(xs, 0) < 0) {
		return xaeRaise("Expected pair")
	} else {
		return xaePmapLoop(fn, xs, genv, nil)
	}
}

// Builtin handler for force evaluating a future thunk under the task barrier and memoizing the result by future id.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBForce(args any, genv any) (any, any) {
	f := xaeArity1(args, "force")
	if alTruthy(xaeFuturep(f)) {
		desc := f()
		thunk := alAt(desc, 1)
		fid := alVecGetOr(desc, 2, -1)
		fc := xaeGenvFcache(genv)
		cmap := alTail(fc)
		if ((fid >= 0) && alHas(cmap, fid)) {
			return alGet(cmap, fid), genv
		} else {
			v, ng := xaeApplyTask(thunk, nil, genv)
			sv := xaeSingle(v)
			fc2 := xaeGenvFcache(ng)
			ng2 := func() any { if (fid >= 0) { return xaeGenvWithFcache(ng, alCons(alHead(fc2), alPut(alTail(fc2), fid, sv))) }; return ng }()
			return sv, ng2
		}
	} else {
		return xaeRaise(alCat("force expects future, got ", xaeFormatSexp(f)))
	}
}

func init() {
	xaeDefB(xaeBFuturep, "futurep", xaeFuturep, any)
}

// Maps a callable across vector elements under the task barrier, returning a new immutable vector. Each element call
// is non-tail (`xae-apply-task-nt`, like `pmap`): a typed callee's `-> T` checks its own element result, never the
// enclosing definition's pending typed tail return (that is the result vector).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePmapVecLoop(fn any, v any, i any, n any, genv any, acc any) (any, any) {
	if (i >= n) {
		return alApply(vec, reverse(acc)), genv
	} else {
		val, ng := xaeApplyTaskNt(fn, []any{alAt(v, i)}, genv)
		return xaePmapVecLoop(fn, v, alWrap((i + 1)), n, ng, alCons(val, acc))
	}
}

// Builtin handler for pmap-vec validating callable and boxed-vector arguments (rejecting raw structs for AOT parity) before task-isolated mapping.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBPmapVec(args any, genv any) any {
	xaeArity2(args, "pmap-vec")
	fn := alHead(args)
	v := alHead(alTail(args))
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return xaeRaise("Not callable")
	} else if (!alTruthy(xaePlainVecP(v))) {
		return xaeRaise("Runtime type error")
	} else {
		return xaePmapVecLoop(fn, v, 0, alLen(v), genv, nil)
	}
}

// Evaluates one pfold element by applying fn then combine under the task barrier, both non-tail so a typed callee's
// `-> T` checks its own result rather than joining the caller's pending typed tail return.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePfoldStep(fn any, combine any, el any, acc any, genv any) (any, any) {
	mapped, ng1 := xaeApplyTaskNt(fn, []any{el}, genv)
	nacc, ng2 := xaeApplyTaskNt(combine, []any{acc, mapped}, ng1)
	return nacc, ng2
}

// Folds a proper list left-to-right with xae-pfold-step under the task barrier.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePfoldListLoop(fn any, combine any, xs any, acc any, genv any) any {
	if (xs == nil) {
		return alValues(acc, genv)
	} else if pairp(xs) {
		nacc, ng := xaePfoldStep(fn, combine, alHead(xs), acc, genv)
		return xaePfoldListLoop(fn, combine, alTail(xs), nacc, ng)
	} else {
		return xaeRaise("pfold expects proper list")
	}
}

// Reads element i from a generic or packed typed vector (vec, i64, f64, f32, i32, u8) for pfold.
func xaePfoldElem(coll any, kind any, i any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case alSym("vec"):
		return alAt(coll, i)
	case alSym("i64"):
		return alVecRef(coll, i)
	case alSym("f64"):
		return alVecRef(coll, i)
	case alSym("f32"):
		return alVecRef(coll, i)
	case alSym("i32"):
		return alVecRef(coll, i)
	default:
		return alVecRef(coll, i)
	}
}

// Folds a contiguous chunk [i, n) of an indexed collection using xae-pfold-step.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePfoldIdxLoop(fn any, combine any, coll any, kind any, i any, n any, acc any, genv any) (any, any) {
	if (i >= n) {
		return acc, genv
	} else {
		nacc, ng := xaePfoldStep(fn, combine, xaePfoldElem(coll, kind, i), acc, genv)
		return xaePfoldIdxLoop(fn, combine, coll, kind, alWrap((i + 1)), n, nacc, ng)
	}
}

// Computes the chunk count floor(n/32) clamped to [1, 4096], matching the compiled runtime's pfold reduction tree.
func xaePfoldK(n any) any {
	k := alDiv(n, 32)
	if (k < 1) {
		return 1
	} else if (k > 4096) {
		return 4096
	} else {
		return k
	}
}

// Reduces chunks independently from init and merges chunk totals with combine to mirror compiled pfold associativity.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePfoldChunks(fn any, combine any, init any, coll any, kind any, n any, k any, j any, lo any, total any, genv any) (any, any) {
	if (j >= k) {
		return total, genv
	} else {
		hi := alDiv(((j + 1) * n), k)
		r, g1 := xaePfoldIdxLoop(fn, combine, coll, kind, lo, hi, init, genv)
		if (j == 0) {
			return xaePfoldChunks(fn, combine, init, coll, kind, n, k, (j + 1), hi, r, g1)
		} else {
			nt, g2 := xaeApplyTaskNt(combine, []any{total, xaeSingle(r)}, g1)
			return xaePfoldChunks(fn, combine, init, coll, kind, n, k, (j + 1), hi, nt, g2)
		}
	}
}

// Dispatches chunked pfold reduction over an indexed collection, returning init directly when empty.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaePfoldRun(fn any, combine any, init any, coll any, kind any, n any, genv any) (any, any) {
	if (n <= 0) {
		return init, genv
	} else {
		return xaePfoldChunks(fn, combine, init, coll, kind, n, xaePfoldK(n), 0, 0, nil, genv)
	}
}

// Builtin handler for pfold validating callables and dispatching across vec, packed vectors, and proper lists; as in
// compiled code an improper list raises "Expected pair" and any other collection "Runtime type error".
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBPfold(args any, genv any) any {
	xaeArity4(args, "pfold")
	fn := alHead(args)
	combine := alHead(alTail(args))
	init := nth(2, args)
	coll := nth(3, args)
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return xaeRaise("Not callable")
	} else if ((!alTruthy(functionp(combine))) || alTruthy(xaeFuturep(combine))) {
		return xaeRaise("Not callable")
	} else if alTruthy(xaeRawStructP(coll)) {
		return xaeRaise("Runtime type error")
	} else if alTruthy(xaeVecp(coll)) {
		return xaePfoldRun(fn, combine, init, coll, alSym("vec"), alLen(coll), genv)
	} else if i64Vecp(coll) {
		return xaePfoldRun(fn, combine, init, coll, alSym("i64"), alLen(coll), genv)
	} else if f32Vecp(coll) {
		return xaePfoldRun(fn, combine, init, coll, alSym("f32"), alLen(coll), genv)
	} else if i32Vecp(coll) {
		return xaePfoldRun(fn, combine, init, coll, alSym("i32"), alLen(coll), genv)
	} else if u8Vecp(coll) {
		return xaePfoldRun(fn, combine, init, coll, alSym("u8"), alLen(coll), genv)
	} else if f64Vecp(coll) {
		return xaePfoldRun(fn, combine, init, coll, alSym("f64"), alLen(coll), genv)
	} else if ((coll == nil) || pairp(coll)) {
		if (xaeProperListLenLoop(coll, 0) < 0) {
			return xaeRaise("Expected pair")
		} else {
			return xaePfoldRun(fn, combine, init, alApply(vec, coll), alSym("vec"), alLen(coll), genv)
		}
	} else {
		return xaeRaise("Runtime type error")
	}
}

// Scan only after native-style fixnum checks (scanner positions are clamped, not bounds-checked).
func xaeBByteScan(args any, name any, op any) any {
	xaeArity2(args, name)
	s := xaeExpectStr(alHead(args), name)
	i := alHead(alTail(args))
	if (numberp(i) && alTruthy(xaeFix61p(i))) {
		return op(s, i)
	} else {
		return xaeRaise("Index out of bounds")
	}
}

// Dispatch the ASCII-whitespace scanner with native offset errors.
func xaeBBytesSkipWs(args any, genv any) any {
	return xaeBByteScan(args, "bytes-skip-ws", bytesSkipWs)
}

// Dispatch the atom-delimiter scanner with native offset errors.
func xaeBBytesScanAtom(args any, genv any) any {
	return xaeBByteScan(args, "bytes-scan-atom", bytesScanAtom)
}

// Check both fixnum arguments before searching; a valid fixnum needle is masked to a byte.
func xaeBBytesFindByte(args any, genv any) any {
	xaeArity3(args, "bytes-find-byte")
	s := xaeExpectStr(alHead(args), "bytes-find-byte")
	i := alHead(alTail(args))
	b := nth(2, args)
	if (numberp(i) && alTruthy(xaeFix61p(i)) && numberp(b) && alTruthy(xaeFix61p(b))) {
		return bytesFindByte(s, i, b)
	} else {
		return xaeRaise("Index out of bounds")
	}
}

// Native checks in native order (a string, then a fixnum start; a negative start scans from 0), then the reference
// scan below rather than the native kernel, so alien-eval parity independently checks the SIMD paths.
func xaeBBytesFindHtmlSpecial(args any, genv any) any {
	xaeArity2(args, "bytes-find-html-special")
	s := xaeExpectStr(alHead(args), "bytes-find-html-special")
	i := alHead(alTail(args))
	if (numberp(i) && alTruthy(xaeFix61p(i))) {
		return xaeHtmlSpecialAt(s, func() any { if (i < 0) { return 0 }; return i }(), alLen(s))
	} else {
		return xaeRaise("Index out of bounds")
	}
}

// Reference HTML special scan: the first index >= i of `"` (34), `&` (38), `'` (39), `<` (60) or `>` (62), else -1.
func xaeHtmlSpecialAt(s any, i any, n any) any {
	if (i >= n) {
		return -1
	} else {
		b := alAt(s, i)
		if ((b == 34) || (b == 38) || (b == 39) || (b == 60) || (b == 62)) {
			return i
		} else {
			return xaeHtmlSpecialAt(s, alWrap((i + 1)), n)
		}
	}
}

// Mirror the runtime's checked start offset and end-of-string sentinel.
func xaeBBytesFindNonAscii(args any, genv any) any {
	xaeArity2(args, "bytes-find-non-ascii")
	s := xaeExpectStr(alHead(args), "bytes-find-non-ascii")
	i := xaeExpectCidx(alHead(alTail(args)), "bytes-find-non-ascii")
	if ((i < 0) || (i > alLen(s))) {
		return xaeRaise("Index out of bounds")
	} else {
		return bytesFindNonAscii(s, i)
	}
}

// Dispatch bounded scans after checking offsets with native fixnum semantics.
func xaeBBoundedScan(args any, name any, mode any) any {
	if alEq(mode, alSym("find")) {
		xaeArity4(args, name)
	} else {
		xaeArity3(args, name)
	}
	b := func() any { if alEq(mode, alSym("find")) { return xaeExpectCidx(nth(3, args), name) }; return 0 }()
	s := xaeExpectStr(alHead(args), name)
	i := xaeExpectCidx(alHead(alTail(args)), name)
	end := xaeExpectCidx(nth(2, args), name)
	if alEq(mode, alSym("find")) {
		return bytesFindByteIn(s, i, end, b)
	} else if alEq(mode, alSym("special")) {
		return bytesFindJsonSpecial(s, i, end)
	} else {
		return bytesSkipJsonWs(s, i, end)
	}
}

func init() {
	xaeDefBBytesAt(xaeBBytesI64At, "bytes-i64-at", 8, bytesI64At)
}

// Builtin handler for slice: fixnum start/end (else out of bounds), then a string/slice source, then 0 <= start <= end <= len,
// in compiled code's order.
func xaeBSlice(args any, genv any) any {
	xaeArity3(args, "slice")
	src := alHead(args)
	st := xaeExpectCidx(alHead(alTail(args)), "slice")
	en := xaeExpectCidx(nth(2, args), "slice")
	n := func() any {
		if stringp(src) {
			return alLen(src)
		} else if alTruthy(slicep(src)) {
			return alLen(src)
		} else {
			return xaeRaise("Expected string")
		}
	}()
	if ((st < 0) || (st > en) || (en > n)) {
		return xaeRaise("Index out of bounds")
	} else {
		return alSub(src, st, en)
	}
}

func init() {
	xaeDefB(xaeBSlicep, "slicep", slicep, any)
}

func init() {
	xaeDefB(xaeBSliceLen, "slice-len", len, slice)
}

func init() {
	xaeDefBRef(xaeBSliceRef, "slice-ref", slice, cidx, len, at)
}

func init() {
	xaeDefB(xaeBSliceToString, "slice-to-string", str, slice)
}

func init() {
	xaeDefB(xaeBSliceToSymbol, "slice-to-symbol", sym, slice)
}

// Builtin handler for slice-eq comparing byte contents of any combination of strings and slices.
func xaeBSliceEq(args any, genv any) any {
	xaeArity2(args, "slice-eq")
	a := alHead(args)
	b := alHead(alTail(args))
	if ((stringp(a) || alTruthy(slicep(a))) && (stringp(b) || alTruthy(slicep(b)))) {
		return sliceEq(a, b)
	} else {
		return xaeRaise("Expected string")
	}
}

// Checks that every map-from-pairs element is a cons pair ("Expected pair"); like compiled code, a non-list tail ends the walk.
func xaeCheckAlist(xs any) any {
	if (!pairp(xs)) {
		return true
	} else if pairp(alHead(xs)) {
		return xaeCheckAlist(alTail(xs))
	} else {
		return xaeRaise("Expected pair")
	}
}

// Inserts key-value pairs from a validated alist into acc with raw-struct and NaN key equivalence (stopping on any non-pair tail).
func xaeMapFromPairsLoop(ps any, acc any, plain bool) any {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		return xaeMapFromPairsLoop(alTail(ps), xaeMapPutEq(acc, alHead(p), alTail(p), plain), plain)
	}
}

// Builtin handler for map-from-pairs returning an empty map for non-list inputs and validating alists otherwise.
func xaeBMapFromPairs(args any, genv any) any {
	ps := xaeArity1(args, "map-from-pairs")
	if ((ps == nil) || pairp(ps)) {
		xaeCheckAlist(ps)
		return xaeMapFromPairsLoop(ps, map[any]any{}, xaeGenvPlainMapsP(genv))
	} else {
		return map[any]any{}
	}
}

// Merges entries of host map b over acc with raw-struct and NaN key equivalence.
func xaeMapMergeLoop(b map[any]any, ks []any, acc any, plain bool) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaeMapMergeLoop(b, alTail(ks), xaeMapPutEq(acc, k, alGet(b, k), plain), plain)
	}
}

// Merges a list of (key . val) NaN-key entries into acc without host map get lookups.
func xaeMapMergeEntries(entries []any, acc any, plain bool) any {
	if (entries == nil) {
		return acc
	} else {
		e := alHead(entries)
		return xaeMapMergeEntries(alTail(entries), xaeMapPutEq(acc, alHead(e), alTail(e), plain), plain)
	}
}

// Builtin handler for map-merge overlaying b's entries (including NaN-key entries) onto a.
func xaeBMapMerge(args any, genv any) any {
	xaeArity2(args, "map-merge")
	a := xaeExpectMap(alHead(args), "map-merge")
	b := xaeExpectMap(alHead(alTail(args)), "map-merge")
	bbase := func() any { if alTruthy(xaeNanMapP(b)) { return xaeNanMapBase(b) }; return b }()
	plain := xaeGenvPlainMapsP(genv)
	acc1 := xaeMapMergeLoop(bbase, mapKeys(bbase), a, plain)
	if alTruthy(xaeNanMapP(b)) {
		return xaeMapMergeEntries(xaeNanMapEntries(b), acc1, plain)
	} else {
		return acc1
	}
}

// Folds host-map entries `(fn acc k v)` over keys ks, threading updated global env.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMapFoldKeys(fn any, m any, ks any, acc any, genv any) (any, any) {
	if (ks == nil) {
		return acc, genv
	} else {
		k := alHead(ks)
		nacc, ng := xaeApplyNt(fn, []any{acc, k, alGet(m, k)}, genv)
		return xaeMapFoldKeys(fn, m, alTail(ks), xaeSingle(nacc), ng)
	}
}

// Folds a list of NaN-key `(k . v)` entries `(fn acc k v)`, threading updated global env.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMapFoldEntries(fn any, entries any, acc any, genv any) (any, any) {
	if (entries == nil) {
		return acc, genv
	} else {
		e := alHead(entries)
		nacc, ng := xaeApplyNt(fn, []any{acc, alHead(e), alTail(e)}, genv)
		return xaeMapFoldEntries(fn, alTail(entries), xaeSingle(nacc), ng)
	}
}

// Builtin handler for unordered `(map-fold fn init m)` validating callable fn and map m, including NaN-key entries.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBMapFold(args any, genv any) (any, any) {
	xaeArity3(args, "map-fold")
	fn := alHead(args)
	init := alHead(alTail(args))
	m := nth(2, args)
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return xaeRaise("Not callable")
	} else {
		mv := xaeExpectMap(m, "map-fold")
		mbase := func() any { if alTruthy(xaeNanMapP(mv)) { return xaeNanMapBase(mv) }; return mv }()
		acc1, g1 := xaeMapFoldKeys(fn, mbase, mapKeys(mbase), init, genv)
		if alTruthy(xaeNanMapP(mv)) {
			return xaeMapFoldEntries(fn, xaeNanMapEntries(mv), acc1, g1)
		} else {
			return acc1, g1
		}
	}
}

// Validates a proper list of f64 or integer values for f64-vec-from-list.
func xaeCheckF64numList(xs any, who any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		xaeExpectF64num(alHead(xs), who)
		return xaeCheckF64numList(alTail(xs), who)
	} else {
		return xaeRaise("Expected pair")
	}
}

// Validates that a builtin argument is a packed f64-vec.
func xaeExpectF64vec(v any, name any) any {
	if f64Vecp(v) {
		return v
	} else {
		return xaeRaise(alCat("f64-vec operation expects an f64-vec, got ", xaeTypeName(v)))
	}
}

func init() {
	xaeDefB(xaeBF64Vecp, "f64-vecp", f64Vecp, any)
}

// Builtin handler for f64-vec-from-list checking numeric list elements before constructing a packed f64-vec.
func xaeBF64VecFromList(args any, genv any) any {
	xs := xaeArity1(args, "f64-vec-from-list")
	xaeCheckF64numList(xs, "f64-vec-from-list")
	return alVecFromList(xs)
}

func init() {
	xaeDefB(xaeBF64VecLen, "f64-vec-len", f64VecLen, f64vec)
}

func init() {
	xaeDefBRef(xaeBF64VecRef, "f64-vec-ref", f64vec, cidx, f64VecLen, f64VecRef)
}

func init() {
	xaeDefBSet(xaeBF64VecSet, "f64-vec-set", f64vec, f64numF64, f64VecLen, f64VecSet)
}

func init() {
	xaeDefBVeclen2(xaeBF64VecDot, "f64-vec-dot", f64vec, f64VecLen, f64VecDot)
}

func init() {
	xaeDefBVeclen2(xaeBF64VecAdd, "f64-vec-add", f64vec, f64VecLen, f64VecAdd)
}

func init() {
	xaeDefBVeclen2(xaeBF64VecMul, "f64-vec-mul", f64vec, f64VecLen, f64VecMul)
}

func init() {
	xaeDefB(xaeBF64VecScale, "f64-vec-scale", f64VecScale, f64vec, f64)
}

func init() {
	xaeDefB(xaeBF64VecSum, "f64-vec-sum", f64VecSum, f64vec)
}

// Builtin handler for f64-vec-axpy verifying scalar f64 and matching vector lengths before computing a*x + y.
func xaeBF64VecAxpy(args any, genv any) any {
	xaeArity3(args, "f64-vec-axpy")
	a := xaeExpectF64(alHead(args), "f64-vec-axpy")
	x := xaeExpectF64vec(alHead(alTail(args)), "f64-vec-axpy")
	y := xaeExpectF64vec(alHead(alTail(alTail(args))), "f64-vec-axpy")
	if (!(alLen(x) == alLen(y))) {
		return xaeRaise("Index out of bounds")
	} else {
		return f64VecAxpy(a, x, y)
	}
}

// Validates that a builtin argument is a packed i64-vec.
func xaeExpectI64vec(v any, name any) any {
	if i64Vecp(v) {
		return v
	} else {
		return xaeRaise(alCat("i64-vec operation expects an i64-vec, got ", xaeTypeName(v)))
	}
}

// Checks a packed i64 lane before calling the native builtin, preserving its integer error.
func xaeExpectI64Elem(v any) any {
	if alTruthy(xaeFix64p(v)) {
		return v
	} else {
		return xaeRaise("Expected integer")
	}
}

// Validates a proper list of signed 64-bit integers for i64-vec-from-list.
func xaeCheckI64List(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		xaeExpectI64Elem(alHead(xs))
		return xaeCheckI64List(alTail(xs))
	} else {
		return xaeRaise("Expected pair")
	}
}

func init() {
	xaeDefB(xaeBI64Vecp, "i64-vecp", i64Vecp, any)
}

func init() {
	xaeDefB(xaeBI64VecLen, "i64-vec-len", i64VecLen, i64vec)
}

// Builtin handler for i64-vec-make enforcing size 0..33554432 and a signed 64-bit fill value.
func xaeBI64VecMake(args any, genv any) any {
	xaeArity2(args, "i64-vec-make")
	n := xaeExpectIdx(alHead(args), "i64-vec-make")
	if ((n < 0) || (n > 33554432)) {
		return xaeRaise("Vector size out of range (valid sizes are 0 to 33554432 elements)")
	} else {
		fill := xaeExpectI64Elem(alHead(alTail(args)))
		return i64VecMake(n, fill)
	}
}

// Builtin handler for i64-vec-from-list checking signed 64-bit elements before constructing a packed i64-vec.
func xaeBI64VecFromList(args any, genv any) any {
	xs := xaeArity1(args, "i64-vec-from-list")
	xaeCheckI64List(xs)
	return alVecFromList(xs)
}

func init() {
	xaeDefBRef(xaeBI64VecRef, "i64-vec-ref", i64vec, cidx, i64VecLen, i64VecRef)
}

// Builtin handler for i64-vec-set supporting negative fixnum indices and signed 64-bit elements.
func xaeBI64VecSet(args any, genv any) any {
	xaeArity3(args, "i64-vec-set")
	v := xaeExpectI64vec(alHead(args), "i64-vec-set")
	idx := xaeExpectCidx(alHead(alTail(args)), "i64-vec-set")
	n := alLen(v)
	ridx := func() any { if (idx < 0) { return (idx + n) }; return idx }()
	if ((ridx < 0) || (ridx >= n)) {
		return xaeRaise("Index out of bounds")
	} else {
		val := xaeExpectI64Elem(nth(2, args))
		return i64VecSet(v, ridx, val)
	}
}

func init() {
	xaeDefB(xaeBI64VecSum, "i64-vec-sum", i64VecSum, i64vec)
}

// Validates that a builtin argument is a packed f32-vec.
func xaeExpectF32vec(v any, name any) any {
	if f32Vecp(v) {
		return v
	} else {
		return xaeRaise(alCat("f32-vec operation expects an f32-vec, got ", xaeTypeName(v)))
	}
}

// Validates that a builtin argument is a packed i32-vec.
func xaeExpectI32vec(v any, name any) any {
	if i32Vecp(v) {
		return v
	} else {
		return xaeRaise(alCat("i32-vec operation expects an i32-vec, got ", xaeTypeName(v)))
	}
}

// Validates that a builtin argument is a packed u8-vec.
func xaeExpectU8vec(v any, name any) any {
	if u8Vecp(v) {
		return v
	} else {
		return xaeRaise(alCat("u8-vec operation expects a u8-vec, got ", xaeTypeName(v)))
	}
}

// Validates that a value is an integer within signed 32-bit range (-2^31..2^31-1).
func xaeExpectI32(v any, name any) any {
	n := xaeExpectInt(v, name)
	if ((n >= -2147483648) && (n <= 2147483647)) {
		return n
	} else {
		return xaeRaise("i32 element out of range (expected -2147483648..2147483647)")
	}
}

// Validates that a value is an integer within unsigned byte range (0..255).
func xaeExpectU8(v any, name any) any {
	n := xaeExpectInt(v, name)
	if ((n >= 0) && (n <= 255)) {
		return n
	} else {
		return xaeRaise("u8 element out of range (expected 0..255)")
	}
}

// Validates a proper list of i32 elements within the 134,217,724-element i32-vec cap.
func xaeCheckI32List(xs any, who any, cnt any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if (cnt >= 134217724) {
			return xaeRaise(alCat(who, ": list exceeds max i32-vec length"))
		} else {
			xaeExpectI32(alHead(xs), who)
			return xaeCheckI32List(alTail(xs), who, (cnt + 1))
		}
	} else {
		return xaeRaise("Expected pair")
	}
}

// Validates a proper list of u8 bytes within the 268,435,456-element u8-vec cap.
func xaeCheckU8List(xs any, who any, cnt any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if (cnt >= 268435456) {
			return xaeRaise(alCat(who, ": list exceeds max u8-vec length"))
		} else {
			xaeExpectU8(alHead(xs), who)
			return xaeCheckU8List(alTail(xs), who, (cnt + 1))
		}
	} else {
		return xaeRaise("Expected pair")
	}
}

// Validates a proper list of numeric f32 elements within the 134,217,724-element f32-vec cap.
func xaeCheckF32List(xs any, who any, cnt any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if (cnt >= 134217724) {
			return xaeRaise(alCat(who, ": list exceeds max f32-vec length"))
		} else {
			xaeExpectF64num(alHead(xs), who)
			return xaeCheckF32List(alTail(xs), who, (cnt + 1))
		}
	} else {
		return xaeRaise("Expected pair")
	}
}

func init() {
	xaeDefB(xaeBF32Vecp, "f32-vecp", f32Vecp, any)
}

func init() {
	xaeDefB(xaeBF32VecLen, "f32-vec-len", f32VecLen, f32vec)
}

// Builtin handler for f32-vec-make enforcing size 0..134217724 and numeric fill value.
func xaeBF32VecMake(args any, genv any) any {
	xaeArity2(args, "f32-vec-make")
	n := xaeExpectIdx(alHead(args), "f32-vec-make")
	if ((n < 0) || (n > 134217724)) {
		return xaeRaise("Vector size out of range (valid sizes are 0 to 134217724 elements)")
	} else {
		fill := xaeExpectF64num(alHead(alTail(args)), "f32-vec-make")
		return f32VecMake(n, fill)
	}
}

// Builtin handler for f32-vec-from-list checking list length and element types before building an f32-vec.
func xaeBF32VecFromList(args any, genv any) any {
	xs := xaeArity1(args, "f32-vec-from-list")
	xaeCheckF32List(xs, "f32-vec-from-list", 0)
	return alVecFromList(xs)
}

func init() {
	xaeDefBRef(xaeBF32VecRef, "f32-vec-ref", f32vec, cidx, f32VecLen, f32VecRef)
}

func init() {
	xaeDefBSet(xaeBF32VecSet, "f32-vec-set", f32vec, f64num, f32VecLen, f32VecSet)
}

func init() {
	xaeDefBVeclen2(xaeBF32VecDot, "f32-vec-dot", f32vec, f32VecLen, f32VecDot)
}

func init() {
	xaeDefBVeclen2(xaeBF32VecAdd, "f32-vec-add", f32vec, f32VecLen, f32VecAdd)
}

func init() {
	xaeDefB(xaeBF32VecScale, "f32-vec-scale", f32VecScale, f32vec, f64num)
}

func init() {
	xaeDefB(xaeBF32VecSum, "f32-vec-sum", f32VecSum, f32vec)
}

func init() {
	xaeDefB(xaeBI32Vecp, "i32-vecp", i32Vecp, any)
}

func init() {
	xaeDefB(xaeBI32VecLen, "i32-vec-len", i32VecLen, i32vec)
}

// Builtin handler for i32-vec-make enforcing size 0..134217724 and signed 32-bit fill value.
func xaeBI32VecMake(args any, genv any) any {
	xaeArity2(args, "i32-vec-make")
	n := xaeExpectIdx(alHead(args), "i32-vec-make")
	if ((n < 0) || (n > 134217724)) {
		return xaeRaise("Vector size out of range (valid sizes are 0 to 134217724 elements)")
	} else {
		fill := xaeExpectI32(alHead(alTail(args)), "i32-vec-make")
		return i32VecMake(n, fill)
	}
}

// Builtin handler for i32-vec-from-list checking list length and i32 element range before building an i32-vec.
func xaeBI32VecFromList(args any, genv any) any {
	xs := xaeArity1(args, "i32-vec-from-list")
	xaeCheckI32List(xs, "i32-vec-from-list", 0)
	return alVecFromList(xs)
}

func init() {
	xaeDefBRef(xaeBI32VecRef, "i32-vec-ref", i32vec, cidx, i32VecLen, i32VecRef)
}

func init() {
	xaeDefBSet(xaeBI32VecSet, "i32-vec-set", i32vec, i32, i32VecLen, i32VecSet)
}

func init() {
	xaeDefBVeclen2(xaeBI32VecAdd, "i32-vec-add", i32vec, i32VecLen, i32VecAdd)
}

// i32-vec-dot is exact (mathematical integer, BigInt when needed).
func xaeI32DotLoop(a any, b any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaeI32DotLoop(a, b, alWrap((i + 1)), n, (acc + (alVecRef(a, i) * alVecRef(b, i))))
	}
}

// Builtin handler for i32-vec-dot checking equal lengths and computing an exact arbitrary-precision dot product.
func xaeBI32VecDot(args any, genv any) any {
	xaeArity2(args, "i32-vec-dot")
	a := xaeExpectI32vec(alHead(args), "i32-vec-dot")
	b := xaeExpectI32vec(alHead(alTail(args)), "i32-vec-dot")
	if (!(alLen(a) == alLen(b))) {
		return xaeRaise("Index out of bounds")
	} else {
		return xaeI32DotLoop(a, b, 0, alLen(a), 0)
	}
}

func init() {
	xaeDefB(xaeBI32VecSum, "i32-vec-sum", i32VecSum, i32vec)
}

func init() {
	xaeDefB(xaeBU8Vecp, "u8-vecp", u8Vecp, any)
}

func init() {
	xaeDefB(xaeBU8VecLen, "u8-vec-len", u8VecLen, u8vec)
}

// Builtin handler for u8-vec-make enforcing size 0..268435456 and byte fill value in 0..255.
func xaeBU8VecMake(args any, genv any) any {
	xaeArity2(args, "u8-vec-make")
	n := xaeExpectIdx(alHead(args), "u8-vec-make")
	if ((n < 0) || (n > 268435456)) {
		return xaeRaise("Vector size out of range (valid sizes are 0 to 268435456 elements)")
	} else {
		fill := xaeExpectU8(alHead(alTail(args)), "u8-vec-make")
		return u8VecMake(n, fill)
	}
}

// Builtin handler for u8-vec-from-list checking list length and byte element range before building a u8-vec.
func xaeBU8VecFromList(args any, genv any) any {
	xs := xaeArity1(args, "u8-vec-from-list")
	xaeCheckU8List(xs, "u8-vec-from-list", 0)
	return alVecFromList(xs)
}

func init() {
	xaeDefBRef(xaeBU8VecRef, "u8-vec-ref", u8vec, cidx, u8VecLen, u8VecRef)
}

func init() {
	xaeDefBSet(xaeBU8VecSet, "u8-vec-set", u8vec, u8, u8VecLen, u8VecSet)
}

// Copy string bytes with the same bounds and persistent semantics as compiled code.
func xaeBU8VecCopyStr(args any, genv any) any {
	xaeArity3(args, "u8-vec-copy-str")
	v := xaeExpectU8vec(alHead(args), "u8-vec-copy-str")
	s := xaeExpectStr(nth(2, args), "u8-vec-copy-str")
	i := xaeExpectCidx(alHead(alTail(args)), "u8-vec-copy-str")
	if ((i < 0) || (i > (alLen(v) - alLen(s)))) {
		return xaeRaise("Index out of bounds")
	} else {
		return u8VecCopyStr(v, i, s)
	}
}

// Enforces an exact argument count for the wide byte-buffer builtins, returning args.
func xaeArityExact(args any, n int64, name any) any {
	got := xaeProperListLenLoop(args, 0)
	if (got == n) {
		return args
	} else {
		return xaeRaiseArity("function", n, got)
	}
}

// True when a 2D rectangle (rows rows of w bytes, row r at off + r * st) fits a len-byte vector, by the compiled
// runtime's rule: off <= len always, and with rows > 0 and w > 0 also w <= len - off and, compared by division so
// no product can overflow, (rows - 1) * st <= len - off - w. All arguments are non-negative fixnums.
func xaeSpan2dOk(vlen int64, off int64, st int64, w int64, rows int64) bool {
	if (off > vlen) {
		return nil
	} else if ((rows == 0) || (w == 0)) {
		return true
	} else if (w > (vlen - off)) {
		return nil
	} else if ((rows == 1) || (st == 0)) {
		return true
	} else {
		return ((rows - 1) <= alWrap(alDiv(((vlen - off) - w), st)))
	}
}

// Copy a string into rows of a u8-vec with the compiled checks and error order (u8-vec, string, fixnum offset,
// stride and row count, all non-negative, rectangle inside the vector), then the native copy.
func xaeBU8VecCopyStr2d(args any, genv any) any {
	xaeArityExact(args, 5, "u8-vec-copy-str-2d")
	v := xaeExpectU8vec(alHead(args), "u8-vec-copy-str-2d")
	s := xaeExpectStr(nth(4, args), "u8-vec-copy-str-2d")
	off := xaeExpectCidx(nth(1, args), "u8-vec-copy-str-2d")
	st := xaeExpectCidx(nth(2, args), "u8-vec-copy-str-2d")
	rows := xaeExpectCidx(nth(3, args), "u8-vec-copy-str-2d")
	if ((off < 0) ||
		(st < 0) ||
		(rows < 0) ||
		(!(alTruthy(xaeSpan2dOk(alLen(v), off, st, alLen(s), rows))))) {
		return xaeRaise("Index out of bounds")
	} else {
		return u8VecCopyStr2d(v, off, st, rows, s)
	}
}

// Blit a rectangle between u8-vecs with the compiled checks and error order (destination then source u8-vec, six
// non-negative fixnum counts, both rectangles inside their vectors), then the native blit, which reads the source as
// it was before the call even when it is the destination itself.
func xaeBU8VecBlit2d(args any, genv any) any {
	xaeArityExact(args, 8, "u8-vec-blit-2d")
	d := xaeExpectU8vec(alHead(args), "u8-vec-blit-2d")
	s := xaeExpectU8vec(nth(3, args), "u8-vec-blit-2d")
	doff := xaeExpectCidx(nth(1, args), "u8-vec-blit-2d")
	dst := xaeExpectCidx(nth(2, args), "u8-vec-blit-2d")
	soff := xaeExpectCidx(nth(4, args), "u8-vec-blit-2d")
	sst := xaeExpectCidx(nth(5, args), "u8-vec-blit-2d")
	w := xaeExpectCidx(nth(6, args), "u8-vec-blit-2d")
	rows := xaeExpectCidx(nth(7, args), "u8-vec-blit-2d")
	if ((doff < 0) ||
		(dst < 0) ||
		(soff < 0) ||
		(sst < 0) ||
		(w < 0) ||
		(rows < 0) ||
		(!(alTruthy(xaeSpan2dOk(alLen(d), doff, dst, w, rows)))) ||
		(!(alTruthy(xaeSpan2dOk(alLen(s), soff, sst, w, rows))))) {
		return xaeRaise("Index out of bounds")
	} else {
		return u8VecBlit2d(d, doff, dst, s, soff, sst, w, rows)
	}
}

// Builtin handler for u8-vec-find checking target byte range and start offset in 0..len before scanning.
func xaeBU8VecFind(args any, genv any) any {
	xaeArity3(args, "u8-vec-find")
	v := xaeExpectU8vec(alHead(args), "u8-vec-find")
	b := xaeExpectU8(alHead(alTail(args)), "u8-vec-find")
	st := xaeExpectCidx(nth(2, args), "u8-vec-find")
	n := alLen(v)
	if ((st < 0) || (st > n)) {
		return xaeRaise("Index out of bounds")
	} else {
		return u8VecFind(v, b, st)
	}
}

func init() {
	xaeDefB(xaeBU8VecSum, "u8-vec-sum", u8VecSum, u8vec)
}

// Builtin handler for f64 converting an integer, f64, or numeric string into an IEEE-754 f64.
func xaeBF64(args any, genv any) any {
	v := xaeArity1(args, "f64")
	if (numberp(v) || f64p(v) || stringp(v)) {
		return f64(v)
	} else {
		return xaeRaise("Expected integer")
	}
}

func init() {
	xaeDefB(xaeBF64ToInt, "f64->int", f64ToInt, f64num)
}

func init() {
	xaeDefB(xaeBF64ToStr, "f64->str", f64ToStr, f64num)
}

func init() {
	xaeDefB(xaeBF64p, "f64p", f64p, any)
}

func init() {
	xaeDefB(xaeBF64Add, "f64+", f64Plus, f64num, f64num)
}

func init() {
	xaeDefB(xaeBF64Sub, "f64-", f64_2, f64num, f64num)
}

func init() {
	xaeDefB(xaeBF64Mul, "f64*", f64Star, f64num, f64num)
}

func init() {
	xaeDefB(xaeBF64Div, "f64/", f64Div, f64num, f64num)
}

func init() {
	xaeDefB(xaeBF64sqrt, "f64sqrt", f64sqrt, f64num)
}

func init() {
	xaeDefB(xaeBF64Lt, "f64<", f64Lt, f64num, f64num)
}

func init() {
	xaeDefB(xaeBF64Gt, "f64>", f64Gt, f64num, f64num)
}

func init() {
	xaeDefB(xaeBF64Eq, "f64=", f64Eq, f64num, f64num)
}

// Validates that a builtin argument is a persistent vector (pvec), raising a nonl error matching AOT.
func xaeExpectPvec(v any, name any) any {
	if alTruthy(pvecp(v)) {
		return v
	} else {
		return xaeRaiseNonl(alCat(name, ": expected pvec"))
	}
}

func init() {
	xaeDefB(xaeBPvecEmpty, "pvec-empty", pvecEmpty)
}

func init() {
	xaeDefB(xaeBPvecp, "pvecp", pvecp, any)
}

func init() {
	xaeDefB(xaeBPvecLen, "pvec-len", pvecLen, pvec)
}

func init() {
	xaeDefBRef(xaeBPvecRef, "pvec-ref", pvec, idx, pvecLen, pvecRef)
}

func init() {
	xaeDefBSet(xaeBPvecSet, "pvec-set", pvec, any, pvecLen, pvecSet)
}

func init() {
	xaeDefB(xaeBPvecPush, "pvec-push", pvecPush, pvec, any)
}

// Private stdlib twin of `pvecp` (reserved by the compiler; lib/result.aln calls it so user overrides cannot hijack it).
func xaeBXaPvecOkP(args any, genv any) any {
	return xaeBPvecp(args, genv)
}

// Private stdlib twin of `pvec-len` used by lib/result.aln (same checks and messages as the public builtin).
func xaeBXaPvecLen(args any, genv any) any {
	return xaeBPvecLen(args, genv)
}

// Private stdlib twin of `pvec-ref` used by lib/result.aln (same checks and messages as the public builtin).
func xaeBXaPvecRef(args any, genv any) any {
	return xaeBPvecRef(args, genv)
}

// Builds a persistent map from flat alternating key/value arguments, raising on odd argument counts.
func xaeMapKvLoop(xs any, acc any, plain bool) any {
	if (xs == nil) {
		return acc
	} else if (alTail(xs) == nil) {
		return xaeRaise("map expects even number of key/value arguments")
	} else {
		return xaeMapKvLoop(alTail(alTail(xs)), xaeMapPutEq(acc, alHead(xs), alHead(alTail(xs)), plain), plain)
	}
}

// Builtin handler for variadic (map k1 v1 ...) map construction.
func xaeBMap(args any, genv any) any {
	return xaeMapKvLoop(args, map[any]any{}, xaeGenvPlainMapsP(genv))
}

// Builtin handler for polymorphic len across nil, strings, vecs, packed vecs, maps, slices, pvecs, and lists.
func xaeBLen(args any, genv any) any {
	x := xaeArity1(args, "len")
	if (x == nil) {
		return 0
	} else if stringp(x) {
		return alLen(x)
	} else if alTruthy(xaeMapp(x)) {
		return xaeMapLenVal(x)
	} else if vecp(x) {
		return alLen(xaeVecUnwrap(x))
	} else if i64Vecp(x) {
		return alLen(x)
	} else if f64Vecp(x) {
		return alLen(x)
	} else if f32Vecp(x) {
		return alLen(x)
	} else if i32Vecp(x) {
		return alLen(x)
	} else if u8Vecp(x) {
		return alLen(x)
	} else if alTruthy(slicep(x)) {
		return alLen(x)
	} else if alTruthy(pvecp(x)) {
		return pvecLen(x)
	} else if pairp(x) {
		return alLen(x)
	} else {
		return xaeRaise(alCat("len expects str, vec, map, slice, or list, got ", xaeTypeName(x)))
	}
}

// Builtin handler for polymorphic at dispatching indexed access across vecs, packed vecs, pvecs, slices, strings, and lists.
func xaeBAt(args any, genv any) any {
	xaeArity2(args, "at")
	seq := alHead(args)
	if alTruthy(xaeVecp(seq)) {
		return xaeBVecRef(args, genv)
	} else if i64Vecp(seq) {
		return xaeBI64VecRef(args, genv)
	} else if f64Vecp(seq) {
		return xaeBF64VecRef(args, genv)
	} else if f32Vecp(seq) {
		return xaeBF32VecRef(args, genv)
	} else if i32Vecp(seq) {
		return xaeBI32VecRef(args, genv)
	} else if u8Vecp(seq) {
		return xaeBU8VecRef(args, genv)
	} else if alTruthy(pvecp(seq)) {
		return xaeBPvecRef(args, genv)
	} else if alTruthy(slicep(seq)) {
		return xaeBSliceRef(args, genv)
	} else if stringp(seq) {
		return xaeBCharCodeAt(args, genv)
	} else if (pairp(seq) || (seq == nil)) {
		idx := xaeExpectIdx(alHead(alTail(args)), "at")
		if (idx < 0) {
			return nil
		} else {
			return xaeNthWalk(idx, seq)
		}
	} else {
		return xaeRaise(alCat("at expects str, list, vec, typed vec, or slice, got ", xaeTypeName(seq)))
	}
}

// Builtin handler for polymorphic put dispatching functional update across maps, vecs, packed vecs, and pvecs.
func xaeBPut(args any, genv any) any {
	xaeArity3(args, "put")
	col := alHead(args)
	if alTruthy(xaeMapp(col)) {
		return xaeMapPutEq(col, alHead(alTail(args)), nth(2, args), xaeGenvPlainMapsP(genv))
	} else if vecp(col) {
		return xaeBVecSet(args, genv)
	} else if i64Vecp(col) {
		return xaeBI64VecSet(args, genv)
	} else if f32Vecp(col) {
		return xaeBF32VecSet(args, genv)
	} else if i32Vecp(col) {
		return xaeBI32VecSet(args, genv)
	} else if u8Vecp(col) {
		return xaeBU8VecSet(args, genv)
	} else if alTruthy(pvecp(col)) {
		return xaeBPvecSet(args, genv)
	} else if f64Vecp(col) {
		return xaeBF64VecSet(args, genv)
	} else {
		return xaeRaise(alCat("put expects vec, typed vec, f64-vec, or map, got ", xaeTypeName(col)))
	}
}

// Builtin handler for polymorphic str converting atoms directly and falling back to xae-format-sexp for containers.
func xaeBStr(args any, genv any) any {
	x := xaeArity1(args, "str")
	if stringp(x) {
		return x
	} else if (x == nil) {
		return "nil"
	} else if alEq(x, true) {
		return "t"
	} else if symbolp(x) {
		return alStr(x)
	} else if numberp(x) {
		return alStr(x)
	} else if f64p(x) {
		return alStr(x)
	} else if alTruthy(slicep(x)) {
		return alStr(x)
	} else {
		return xaeFormatSexp(x)
	}
}

// Builtin handler for sym interning a symbol from a symbol, string, or byte slice.
func xaeBSym(args any, genv any) any {
	x := xaeArity1(args, "sym")
	if symbolp(x) {
		return x
	} else if stringp(x) {
		return alSym(x)
	} else if alTruthy(slicep(x)) {
		return alSym(x)
	} else {
		return xaeRaise(alCat("sym expects str, sym, or slice, got ", xaeTypeName(x)))
	}
}

// Builtin handler for int converting integers, f64s, or lenient decimal strings into integers.
func xaeBInt(args any, genv any) any {
	x := xaeArity1(args, "int")
	if numberp(x) {
		return x
	} else if f64p(x) {
		return alInt(x)
	} else if stringp(x) {
		return alInt(x)
	} else {
		return xaeRaise(alCat("int expects integer, str, or f64, got ", xaeTypeName(x)))
	}
}

// Builtin handler for byte aliasing 2-arg char-code-at string byte indexing.
func xaeBByte(args any, genv any) any {
	xaeArity2(args, "byte")
	return xaeBCharCodeAt(args, genv)
}

// Builtin handler for 3-arg map-get-or / get-or returning the stored value (including nil) when present or default otherwise.
func xaeBMapGetOr(args any, genv any) any {
	xaeArity3(args, "map-get-or")
	m := alHead(args)
	k := alHead(alTail(args))
	default_ := nth(2, args)
	if (!alTruthy(xaeMapp(m))) {
		return xaeRaiseNonl("map-get-or: expected map")
	} else {
		return xaeMapGetEq(m, k, default_, xaeGenvPlainMapsP(genv))
	}
}

// Builtin handler for 3-arg vec-get-or supporting negative indices and returning default when out of bounds.
func xaeBVecGetOr(args any, genv any) any {
	xaeArity3(args, "vec-get-or")
	v := alHead(args)
	i := alHead(alTail(args))
	default_ := nth(2, args)
	if (!alTruthy(xaeVecp(v))) {
		return xaeRaiseNonl("vec-get-or: expected vec")
	} else if (!numberp(i)) {
		return xaeRaiseNonl("vec-get-or: expected integer index")
	} else {
		return alVecGetOr(xaeVecUnwrap(v), i, default_)
	}
}

// Builtin handler for 3-arg pvec-get-or supporting negative indices and returning default when out of bounds.
func xaeBPvecGetOr(args any, genv any) any {
	xaeArity3(args, "pvec-get-or")
	v := alHead(args)
	i := alHead(alTail(args))
	default_ := nth(2, args)
	if (!alTruthy(pvecp(v))) {
		return xaeRaiseNonl("pvec-get-or: expected pvec")
	} else if (!numberp(i)) {
		return xaeRaiseNonl("pvec-get-or: expected integer index")
	} else {
		return alVecGetOr(v, i, default_)
	}
}

// Builtin handler for 2-arg list-head-or returning car on pairs, default on nil, or raising on non-lists.
func xaeBListHeadOr(args any, genv any) any {
	xaeArity2(args, "list-head-or")
	xs := alHead(args)
	default_ := alHead(alTail(args))
	if pairp(xs) {
		return alHead(xs)
	} else if (xs == nil) {
		return default_
	} else {
		return xaeRaiseNonl("list-head-or: expected list")
	}
}

// Probes once whether the host compiled runtime supports native nested xa-try (1 yes, -1 no).
// !caps: !try
func xaeProbeNativeNestTry() any {
	p := xaTry(
		func() any {
			return xaTry(
				func() any {
					return true
				},
			)
		},
	)
	if (vecp(p) &&
		alEq(alAt(p, 0), alSym("ok")) &&
		vecp(alAt(p, 1)) &&
		alEq(alAt(alAt(p, 1), 0), alSym("ok"))) {
		return 1
	} else {
		return -1
	}
}

// (xa-try thunk) -> #(ok v) | #(err msg); catches evaluator errors and native
// runtime errors alike (used for batch differential testing). Nestable both
// before and after native nestable xa-try lands.
// Translates native xa-try + catch-return envelopes into #(ok v) or #(err msg) with AOT newline parity and state restoration.
func xaeTryUnwrap(r any, genv any) (any, any) {
	d0 := xaeGenvDepth(genv)
	c0 := xaeGenvChk(genv)
	b0 := xaeGenvBarrier(genv)
	td0 := xaeGenvTryDepth(genv)
	if alEq(alAt(r, 0), alSym("ok")) {
		res := alAt(r, 1)
		if (vecp(res) && (alLen(res) == 3) && alEq(alAt(res, 0), xaeOkSentinel)) {
			return []any{alSym("ok"), alAt(res, 1)}, xaeGenvWithTryDepth(
				xaeGenvWithBarrier(xaeGenvWithChk(xaeGenvWithDepth(alAt(res, 2), d0), c0), b0),
				td0,
			)
		} else if (pairp(res) && alEq(alHead(res), xaeErrSentinel)) {
			return []any{
				alSym("err"),
				func() any { if vecp(alTail(res)) { return alAt(alTail(res), 1) }; return alCat(alTail(res), "\n") }(),
			}, genv
		} else if (vecp(res) && (alLen(res) == 3) && alEq(alAt(res, 0), xaeRetSentinel)) {
			return []any{alSym("err"), "return-val outside catch-return\n"}, genv
		} else {
			alReturnVal(res)
		}
	} else {
		return r, genv
	}
}

// Builtin handler for nestable xa-try catching both evaluator-raised and native runtime errors into #(ok v) or #(err msg).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBXaTry(args any, genv any) any {
	f := xaeArity1(args, "xa-try")
	if ((!alTruthy(functionp(f))) || alTruthy(xaeFuturep(f))) {
		return xaeRaise("xa-try expects a 0-arg function")
	} else {
		td := xaeGenvTryDepth(genv)
		nc0 := xaeGenvNestTry(genv)
		nc := func() any { if ((td == 0) && (nc0 == 0)) { return xaeProbeNativeNestTry() }; return nc0 }()
		g0 := func() any { if (nc == nc0) { return genv }; return xaeGenvWithNestTry(genv, nc) }()
		igenv := xaeGenvWithTryDepth(xaeGenvWithBarrier(g0, nil), alWrap((td + 1)))
		if ((td > 0) && (!(nc == 1))) {
			return xaeTryUnwrap(
				[]any{
					alSym("ok"),
					alCatchReturn(func() any {
						v, ng := xaeApplyNt(f, nil, igenv)
						return []any{xaeOkSentinel, v, ng}
					}),
				},
				g0,
			)
		} else {
			return xaeTryUnwrap(
				xaTry(
					func() any {
						return alCatchReturn(func() any {
								v, ng := xaeApplyNt(f, nil, igenv)
								return []any{xaeOkSentinel, v, ng}
							})
					},
				),
				g0,
			)
		}
	}
}

