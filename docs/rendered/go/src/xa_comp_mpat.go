// [Alien pure view (go) | 170 fns, 0 structs | 0 effectful]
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

// Lowercased head name of a compound pattern, or "" for an atom or a non-symbol head.
func xaMpatHn(p any) any {
	if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
		return stringDowncase(alStr(alHead(p)))
	} else {
		return ""
	}
}

// True for a `(record ...)` pattern.
func xaMpatRecP(p any) any {
	return alEqual(xaMpatHn(p), "record")
}

// True for a `(: p T)` type pattern.
func xaMpatTyP(p any) any {
	return alEqual(xaMpatHn(p), ":")
}

// Wraps a compiler-generated pure read so the generic checker types it `any` without typing the read itself:
// probe reads may touch keys or slots a member of the scrutinee type lacks, and binder types come from markers.
func xaMpatMany(e any) any {
	return []any{alSym("__xa_uniq"), nil, e, nil, []any{alSym("quote"), []any{alSym("__xa_many")}}}
}

// Builds a 4-slot typing marker `(__xa_uniq nil e nil (quote spec))`.
func xaMpatMark(e any, spec any) any {
	return []any{alSym("__xa_uniq"), nil, e, nil, []any{alSym("quote"), spec}}
}

// Splits record pattern items into `(items . open-p)`, rejecting an `&open` that is not the last item.
func xaMpatRecItems(args any, acc any) any {
	if (args == nil) {
		return alCons(reverse(acc), nil)
	} else if (pairp(args) == nil) {
		panic("Match error: &open must end a record pattern")
	} else if alTruthy(xaRecSymIsP(alHead(args), "&open")) {
		if (alTail(args) == nil) {
			return alCons(reverse(acc), true)
		} else {
			panic("Match error: &open must end a record pattern")
		}
	} else {
		return xaMpatRecItems(alTail(args), alCons(alHead(args), acc))
	}
}

// Raises the malformed record field diagnostic for field item `it`.
func xaMpatBadField(it any) any {
	panic(alCat("Match error: malformed record field pattern ", alCat(formatSexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")))
}

// True for `t` and `nil`, the literal patterns that may never bind.
func xaMpatTnilP(x any) any {
	return alOr(
		(x == nil),
		func() any {
			return alOr(
				alEq(x, true),
				func() any {
					return alAnd(symbolp(x), func() any { return xaStrIn(stringDowncase(alStr(x)), "t", "nil") })
				},
			)
		},
	)
}

// Rejects a pun or a defaulted binder that would bind `t` or `nil`.
func xaMpatTnilErr(it any, kstr any, nm any) any {
	panic(alCat("Match error: record pattern pun ", alCat(formatSexp(it), alCat(" cannot bind ", alCat(nm, alCat("; write (", alCat(kstr, " name)")))))))
}

// Parses the defaulted field `(:k :opt x dflt)`, whose binder slot must be a variable symbol or `_`.
func xaMpatParseDflt(it any, kstr any) any {
	x := nth(2, it)
	if alTruthy(xaMpatTnilP(x)) {
		return xaMpatTnilErr(
			it,
			kstr,
			func() any { if (x == nil) { return "nil" }; return stringDowncase(alStr(x)) }(),
		)
	} else if symbolp(x) {
		return []any{kstr, "dflt", x, nth(3, it)}
	} else {
		panic(alCat("Match error: record pattern default for ", alCat(kstr, " needs a binder or _ (a refutable pattern cannot follow a default)")))
	}
}

// Parses one record pattern field into `(key mode sub dflt [pun])` with mode "req", "opt" or "dflt"; a pun's
// sub-pattern is the binder named after the key, flagged so validation can reject a pun naming a variant.
func xaMpatParseField(it any) any {
	if ((pairp(it) == nil) || (xaProperListP(it) == nil)) {
		return xaMpatBadField(it)
	} else {
		k := alHead(it)
		kstr := xaRecKwName(k)
		n := xaListLen(it)
		if (kstr == nil) {
			panic(alCat("Match error: record pattern key must be a keyword symbol, got ", formatSexp(k)))
		} else if alEqual(n, 1) {
			nm := stringDowncase(alSub(kstr, 1, alLen(kstr)))
			if alTruthy(xaStrIn(nm, "t", "nil")) {
				return xaMpatTnilErr(it, kstr, nm)
			} else {
				return []any{kstr, "req", alSym(nm), nil, true}
			}
		} else if (alEqual(n, 2) && (xaRecSymIsP(nth(1, it), ":opt") == nil)) {
			return []any{kstr, "req", nth(1, it), nil}
		} else if (alEqual(n, 3) && alTruthy(xaRecSymIsP(nth(1, it), ":opt"))) {
			return []any{kstr, "opt", nth(2, it), nil}
		} else if (alEqual(n, 4) && alTruthy(xaRecSymIsP(nth(1, it), ":opt"))) {
			return xaMpatParseDflt(it, kstr)
		} else {
			return xaMpatBadField(it)
		}
	}
}

// Parses field items in written order, rejecting a repeated key.
func xaMpatParseFields(items any, seen any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		f := xaMpatParseField(alHead(items))
		k := alHead(f)
		if (!(xaSbHasP(k, seen) == nil)) {
			panic(alCat("Match error: duplicate record pattern key ", k))
		} else {
			return xaMpatParseFields(alTail(items), xaAvlPut(k, true, seen), alCons(f, acc))
		}
	}
}

// Parses a record pattern into `(fields open-p)`; fields keep their written order.
func xaMpatParseRec(p any) any {
	ir := xaMpatRecItems(alTail(p), nil)
	return []any{xaMpatParseFields(alHead(ir), nil, nil), alTail(ir)}
}

// Validates a type pattern `(: p T)` and returns `(p . T)`.
func xaMpatParseTy(p any) any {
	if (alTruthy(xaProperListP(p)) && alEqual(xaListLen(p), 3)) {
		return alCons(nth(1, p), nth(2, p))
	} else {
		panic(alCat("Match error: type pattern expects (: pattern type), got ", formatSexp(p)))
	}
}

// Sub-patterns of parsed record fields in written order.
func xaMpatFieldSubs(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xaMpatFieldSubs(alTail(fs), alCons(nth(2, alHead(fs)), acc))
	}
}

// True when a parsed field list holds a defaulted field.
func xaMpatHasDfltP(fs any) any {
	if (fs == nil) {
		return nil
	} else if alEqual(nth(1, alHead(fs)), "dflt") {
		return true
	} else {
		return xaMpatHasDfltP(alTail(fs))
	}
}

// Sub-patterns of a pattern: a record's field patterns (never keys or defaults), a type pattern's inner pattern
// (never its type), every argument of another compound pattern, and none for literals.
func xaMpatKids(p any) any {
	hn := xaMpatHn(p)
	if (alEqual(hn, "") || alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		return nil
	} else if alEqual(hn, "record") {
		return xaMpatFieldSubs(alHead(xaMpatParseRec(p)), nil)
	} else if alEqual(hn, ":") {
		return []any{alHead(xaMpatParseTy(p))}
	} else if alTruthy(xaProperListP(alTail(p))) {
		return alTail(p)
	} else {
		return nil
	}
}

// Pushes `(kid . flag)` frames so the first kid is processed first.
func xaMpatPushKids(rks any, flag any, rem any) any {
	if (rks == nil) {
		return rem
	} else {
		return xaMpatPushKids(alTail(rks), flag, alCons(alCons(alHead(rks), flag), rem))
	}
}

// Validates every record and type pattern inside a pattern: shapes, keys, defaults only on binders and never
// under an `or`, and no pun or defaulted binder naming a variant. Frames are `(pattern . under-or-p)`.
func xaMpatValidateLoop(stk any, stbl any) any {
	if (stk == nil) {
		return true
	} else {
		p := alHead(alHead(stk))
		inor := alTail(alHead(stk))
		rem := alTail(stk)
		hn := xaMpatHn(p)
		if alEqual(hn, "record") {
			fs := alHead(xaMpatParseRec(p))
			_vb := xaMpatChkVarBinders(fs, stbl)
			if (alTruthy(inor) && alTruthy(xaMpatHasDfltP(fs))) {
				panic("Match error: record pattern defaults are not allowed inside an or pattern")
			} else {
				return xaMpatValidateLoop(xaMpatPushKids(reverse(xaMpatFieldSubs(fs, nil)), inor, rem), stbl)
			}
		} else if alEqual(hn, "or") {
			return xaMpatValidateLoop(xaMpatPushKids(reverse(xaMpatKids(p)), true, rem), stbl)
		} else {
			return xaMpatValidateLoop(xaMpatPushKids(reverse(xaMpatKids(p)), inor, rem), stbl)
		}
	}
}

// Rejects a pun or a defaulted binder whose name is a variant: as a pattern symbol it would test the variant
// instead of binding the field.
func xaMpatChkVarBinders(fs any, stbl any) any {
	if (fs == nil) {
		return true
	} else if alTruthy(func() any {
		f := alHead(fs)
		return alAnd(
			alOr(nth(4, f), func() any { return alEqual(nth(1, f), "dflt") }),
			func() any {
				return (symbolp(nth(2, f)) &&
					(!(nth(2, f) == nil)) &&
					pairp(xaSbGetVal(alCat("__data_var:", stringDowncase(alStr(nth(2, f)))), stbl)))
			},
		)
	}()) {
		f := alHead(fs)
		if alTruthy(nth(4, f)) {
			panic(alCat("Match error: record pattern pun (", alCat(alHead(f), alCat(") names a variant; write (", alCat(alHead(f), " name)")))))
		} else {
			panic(alCat("Match error: record pattern default for ", alCat(alHead(f), " needs a binder or _ (a variant is not a binder)")))
		}
	} else {
		return xaMpatChkVarBinders(alTail(fs), stbl)
	}
}

// Explicit-stack scan for a record pattern (`want-rec`) or for any record or type pattern; never parses, so it
// is safe on malformed input.
func xaMpatHasLoop(stk any, wantRec any) any {
	if (stk == nil) {
		return nil
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		hn := xaMpatHn(p)
		if alEqual(hn, "record") {
			return true
		} else if alEqual(hn, ":") {
			if alTruthy(wantRec) {
				return xaMpatHasLoop(
					func() any { if pairp(alTail(p)) { return alCons(nth(1, p), rem) }; return rem }(),
					wantRec,
				)
			} else {
				return true
			}
		} else if (alEqual(hn, "") || alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaMpatHasLoop(rem, wantRec)
		} else if alTruthy(xaProperListP(alTail(p))) {
			return xaMpatHasLoop(xaRevPrepend(alTail(p), rem), wantRec)
		} else {
			return xaMpatHasLoop(rem, wantRec)
		}
	}
}

// True when a pattern contains a record or type pattern at any depth.
func xaMpatRichP(p any) any {
	return xaMpatHasLoop([]any{p}, nil)
}

// True when a pattern contains a record pattern at any depth.
func xaMpatHasRecP(p any) any {
	return xaMpatHasLoop([]any{p}, true)
}

// Explicit-stack rewrite of a pattern for the existing scanners. Mode "dup" keeps binders (a record becomes a
// `vec` pattern over its field sub-patterns, a type pattern its inner pattern); mode "mat" replaces every record
// and type pattern with a refutable literal, so the ADT matrix never counts them as covering.
func xaMpatViewEval(p any, mode any, kstk any) any {
	hn := xaMpatHn(p)
	if (alEqual(hn, "") ||
		alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		(xaProperListP(p) == nil)) {
		return xaMpatViewCont(p, mode, kstk)
	} else if (alEqual(mode, "mat") && (alEqual(hn, "record") || alEqual(hn, ":"))) {
		return xaMpatViewCont([]any{alSym("quote"), alSym("__xa_rich")}, mode, kstk)
	} else if alEqual(hn, ":") {
		return xaMpatViewEval(alHead(xaMpatParseTy(p)), mode, kstk)
	} else if alEqual(hn, "record") {
		return xaMpatViewList(alSym("vec"), xaMpatFieldSubs(alHead(xaMpatParseRec(p)), nil), mode, kstk)
	} else {
		return xaMpatViewList(alHead(p), alTail(p), mode, kstk)
	}
}

// Starts the rewrite of the items of a compound pattern headed by `hd`.
func xaMpatViewList(hd any, items any, mode any, kstk any) any {
	if (items == nil) {
		return xaMpatViewCont([]any{hd}, mode, kstk)
	} else {
		return xaMpatViewEval(alHead(items), mode, alCons([]any{[]any{hd}, alTail(items)}, kstk))
	}
}

// Continuation of `xa-mpat-view-eval`, rebuilding each compound pattern once its items are rewritten.
func xaMpatViewCont(val any, mode any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		ndone := alCons(val, nth(0, fr))
		todo := nth(1, fr)
		if pairp(todo) {
			return xaMpatViewEval(alHead(todo), mode, alCons([]any{ndone, alTail(todo)}, alTail(kstk)))
		} else {
			return xaMpatViewCont(reverse(ndone), mode, alTail(kstk))
		}
	}
}

// Rewrites the pattern of every split clause `(pat hasg guard body)` into its legacy view.
func xaMpatViewScls(scls any, mode any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(scls)
		return xaMpatViewScls(
			alTail(scls),
			mode,
			alCons(alCons(xaMpatViewEval(alHead(cl), mode, nil), alTail(cl)), acc),
		)
	}
}

// Binder symbols of a pattern in a stable order (first `or` alternative), read from its binder-preserving view.
func xaMpatBinders(p any, allowAdt any, stbl any) any {
	vw := xaMpatViewEval(p, "dup", nil)
	return xaMacStrsToSyms(
		reverse(xaMacAvlValsStk([]any{xaMacPatFlatVarsLoop([]any{vw}, allowAdt, stbl, nil)}, nil)),
		nil,
	)
}

// Rebuilds a record field item around a rewritten sub-pattern `s`.
func xaMpatFieldItem(f any, s any) any {
	k := alSym(alHead(f))
	mode := nth(1, f)
	if alEqual(mode, "req") {
		return []any{k, s}
	} else if alEqual(mode, "opt") {
		return []any{k, alSym(":opt"), s}
	} else {
		return []any{k, alSym(":opt"), s, nth(3, f)}
	}
}

// Rebuilds record field items from parsed fields and rewritten sub-patterns (same order).
func xaMpatFieldItems(fs any, subs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xaMpatFieldItems(
			alTail(fs),
			alTail(subs),
			alCons(xaMpatFieldItem(alHead(fs), alHead(subs)), acc),
		)
	}
}

// Splits a compound pattern into `(data . kids)`: data is `("gen" hd)`, `(":" hd T)` or `("rec" hd fields open)`.
func xaMpatDecompose(p any) any {
	hn := xaMpatHn(p)
	if alEqual(hn, ":") {
		pt := xaMpatParseTy(p)
		return alCons([]any{":", alHead(p), alTail(pt)}, []any{alHead(pt)})
	} else if alEqual(hn, "record") {
		pr := xaMpatParseRec(p)
		return alCons([]any{"rec", alHead(p), alHead(pr), nth(1, pr)}, xaMpatFieldSubs(alHead(pr), nil))
	} else {
		return alCons([]any{"gen", alHead(p)}, alTail(p))
	}
}

// Inverse of `xa-mpat-decompose` over rewritten kids.
func xaMpatRecompose(data any, kids any) any {
	kind := alHead(data)
	if alEqual(kind, ":") {
		return []any{nth(1, data), alHead(kids), nth(2, data)}
	} else if alEqual(kind, "rec") {
		items := xaMpatFieldItems(nth(2, data), kids, nil)
		return alCons(nth(1, data), func() any { if alTruthy(nth(3, data)) { return xaAppendFast(items, []any{alSym("&open")}) }; return items }())
	} else {
		return alCons(nth(1, data), kids)
	}
}

// Prepends every alternative of one child to one partial reversed kid list.
func xaMpatCrossOne(part any, alts any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		return xaMpatCrossOne(part, alTail(alts), alCons(alCons(alHead(alts), part), acc))
	}
}

// Cartesian step: extends every partial kid list with every alternative of the next child (capped at 128).
func xaMpatCross(parts any, alts any, acc any) any {
	if (xaListLen(acc) > 128) {
		panic("Match error: or-pattern expansion exceeds 128 branches")
	} else if (parts == nil) {
		return reverse(acc)
	} else {
		return xaMpatCross(alTail(parts), alts, xaMpatCrossOne(alHead(parts), alts, acc))
	}
}

// Recomposes every partial kid list into a full pattern.
func xaMpatRecomposeAll(data any, parts any, acc any) any {
	if (parts == nil) {
		return reverse(acc)
	} else {
		return xaMpatRecomposeAll(
			data,
			alTail(parts),
			alCons(xaMpatRecompose(data, reverse(alHead(parts))), acc),
		)
	}
}

// Explicit-stack expansion of a pattern into its `or`-free alternatives, descending only into sub-pattern
// positions (never types, keys or defaults).
func xaMpatAltsEval(p any, kstk any) any {
	hn := xaMpatHn(p)
	if (alEqual(hn, "") ||
		alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		(xaProperListP(p) == nil)) {
		return xaMpatAltsCont([]any{p}, kstk)
	} else if alEqual(hn, "or") {
		if (alTail(p) == nil) {
			return xaMpatAltsCont(nil, kstk)
		} else {
			return xaMpatAltsEval(nth(1, p), alCons([]any{"or", nil, alTail(alTail(p))}, kstk))
		}
	} else {
		dk := xaMpatDecompose(p)
		if (alTail(dk) == nil) {
			return xaMpatAltsCont([]any{p}, kstk)
		} else {
			return xaMpatAltsEval(
				alHead(alTail(dk)),
				alCons([]any{"cmp", alHead(dk), []any{nil}, alTail(alTail(dk))}, kstk),
			)
		}
	}
}

// Continuation of `xa-mpat-alts-eval` combining child alternatives.
func xaMpatAltsCont(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		if alEqual(alHead(fr), "or") {
			acc := xaAppendFast(nth(1, fr), val)
			todo := nth(2, fr)
			if (xaListLen(acc) > 128) {
				panic("Match error: or-pattern expansion exceeds 128 branches")
			} else if (todo == nil) {
				return xaMpatAltsCont(acc, rem)
			} else {
				return xaMpatAltsEval(alHead(todo), alCons([]any{"or", acc, alTail(todo)}, rem))
			}
		} else {
			parts := xaMpatCross(nth(2, fr), val, nil)
			todo := nth(3, fr)
			if (todo == nil) {
				return xaMpatAltsCont(xaMpatRecomposeAll(nth(1, fr), parts, nil), rem)
			} else {
				return xaMpatAltsEval(alHead(todo), alCons([]any{"cmp", nth(1, fr), parts, alTail(todo)}, rem))
			}
		}
	}
}

// Raises the no-runtime-test diagnostic for a raw type (a type parameter, an unknown name, `values`, ...).
func xaMpatUntestable(rt any) any {
	panic(alCat("Match error: type pattern cannot test ", formatSexp(rt)))
}

// Shadow-proof 61-bit fixnum test, the `i64` spelling of `xa-inline-type-guard-base`.
func xaMpatFixTest(v any) any {
	return []any{
		alSym("and"),
		[]any{alSym("__xa_b_numberp"), v},
		[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), v}},
		[]any{alSym("__xa_b_>="), v, -1152921504606846976},
		[]any{alSym("__xa_b_<="), v, 1152921504606846975},
	}
}

// Test for a builtin type name (bare containers test their kind only); nil when `nm` is not a builtin. `bool` is
// strict everywhere: exactly `t` or `nil`.
func xaMpatTtPrim(nm any, v any) any {
	if alEqual(nm, "any") {
		return true
	} else if alTruthy(xaStrIn(nm, "i64", "fixnum")) {
		return xaMpatFixTest(v)
	} else if alTruthy(xaStrIn(nm, "int", "integer")) {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_b_numberp"), v},
			[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), v}},
		}
	} else if alTruthy(xaStrIn(nm, "num", "number")) {
		return []any{alSym("or"), []any{alSym("__xa_b_numberp"), v}, []any{alSym("__xa_b_f64p"), v}}
	} else if alTruthy(xaStrIn(nm, "f64", "float")) {
		return []any{alSym("__xa_b_f64p"), v}
	} else if alTruthy(xaStrIn(nm, "str", "string")) {
		return []any{alSym("__xa_b_stringp"), v}
	} else if alTruthy(xaStrIn(nm, "sym", "symbol")) {
		return []any{alSym("__xa_b_symbolp"), v}
	} else if alTruthy(xaStrIn(nm, "bool", "boolean")) {
		return []any{
			alSym("or"),
			[]any{alSym("__xa_b_eq"), v, []any{alSym("quote"), true}},
			[]any{alSym("__xa_b_null"), v},
		}
	} else if alEqual(nm, "nil") {
		return []any{alSym("__xa_b_null"), v}
	} else if alEqual(nm, "list") {
		return []any{alSym("or"), []any{alSym("__xa_b_null"), v}, []any{alSym("__xa_b_pairp"), v}}
	} else if alEqual(nm, "pair") {
		return []any{alSym("__xa_b_pairp"), v}
	} else if alTruthy(xaStrIn(nm, "vec", "vector", "tuple")) {
		return []any{alSym("__xa_b_vecp"), v}
	} else if alEqual(nm, "map") {
		return []any{alSym("__xa_b_mapp"), v}
	} else if alTruthy(xaStrIn(nm, "fn", "function")) {
		return []any{alSym("__xa_b_functionp"), v}
	} else if alTruthy(xaStrIn(
		nm,
		"slice",
		"strbuf",
		"ext-bytes",
		"mut-bytes",
		"pid",
		"future",
		"pvec",
		"i64-vec",
		"f64-vec",
		"f32-vec",
		"i32-vec",
		"u8-vec",
	)) {
		return xaInlineTypeGuardBase(v, nm, nil)
	} else {
		return nil
	}
}

// A list of `n` wildcard patterns.
func xaMpatWilds(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaMpatWilds((n - 1), alCons(alSym("_"), acc))
	}
}

// Disjunction of the header tests of every variant of a data type record `drec` over symbol `v`.
func xaMpatTtVariants(vmeta any, v any, stbl any, gid any, acc any) any {
	if (vmeta == nil) {
		return alCons(xaMacMkOr(reverse(acc)), gid)
	} else {
		ent := alHead(vmeta)
		vs := alSym(alHead(ent))
		nf := xaListLen(nth(2, ent))
		tr := xaMacPtEval(
			func() any { if alEqual(nf, 0) { return vs }; return alCons(vs, xaMpatWilds(nf, nil)) }(),
			v,
			true,
			nil,
			stbl,
			gid,
		)
		return xaMpatTtVariants(alTail(vmeta), v, stbl, alTail(tr), alCons(alHead(tr), acc))
	}
}

// Header test of a nominal named `nm` (data type: any variant; struct: its header, including raw unboxed
// structs), or nil when `nm` names neither.
func xaMpatTtNominal(nm any, v any, stbl any, gid any) any {
	drec := xaSbGetVal(alCat("__data_type:", nm), stbl)
	shit := xaAvlGet(nm, stbl)
	if pairp(drec) {
		return xaMpatTtVariants(nth(2, drec), v, stbl, gid, nil)
	} else if ((!(shit == nil)) &&
		pairp(alTail(shit)) &&
		symbolp(alHead(alTail(shit))) &&
		numberp(alTail(alTail(shit)))) {
		return xaMacPtEval(alCons(alSym(nm), xaMpatWilds(alTail(alTail(shit)), nil)), v, nil, nil, stbl, gid)
	} else {
		return nil
	}
}

// Test of a type name: a declared nominal shadows only `num` / `number`; otherwise builtins first.
func xaMpatTtName(rt any, v any, stbl any, gid any) any {
	nm := stringDowncase(alStr(rt))
	nom := func() any { if ((xaBuiltinTypeNameP(nm) == nil) || alTruthy(xaNumPrimNameP(nm))) { return xaMpatTtNominal(nm, v, stbl, gid) }; return nil }()
	if (!(nom == nil)) {
		return nom
	} else {
		pt := xaMpatTtPrim(nm, v)
		if (pt == nil) {
			return xaMpatUntestable(rt)
		} else {
			return alCons(pt, gid)
		}
	}
}

// True for an inline refinement spec `(Base binder pred ...)` over a builtin base.
func xaMpatRefineFormP(rt any) any {
	return alAnd(
		xaProperListP(rt),
		func() any {
			return alAnd(
				(xaListLen(rt) >= 3),
				func() any {
					return alAnd(
						symbolp(alHead(rt)),
						func() any {
							return alAnd(
								symbolp(nth(1, rt)),
								func() any {
									return alAnd(
										(!(nth(1, rt) == nil)),
										func() any {
											return alAnd(
												pairp(nth(2, rt)),
												func() any {
													return func() any {
														s := stringDowncase(alStr(alHead(rt)))
														return alAnd(
															(xaRefParamHeadP(s) == nil),
															func() any {
																return alOr(xaBuiltinTypeNameP(s), func() any { return xaNumPrimNameP(s) })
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
		},
	)
}

// Starts the record type test over symbol `v`: `(and (mapp v) (let* (probes) (and field-tests... count)))`.
func xaMpatTtRecStart(rt any, v any, stbl any, gid any, kstk any) any {
	pr := xaRecParse(rt)
	fr := []any{"rec", v, nth(0, pr), nil, nil, 0, nil, (!(alTruthy(nth(1, pr)))), nil}
	return xaMpatTtRecNext(fr, stbl, gid, kstk)
}

// Emits the probes of the next record field and evaluates its type test, or finishes the record test.
func xaMpatTtRecNext(fr any, stbl any, gid any, kstk any) any {
	v := nth(1, fr)
	fields := nth(2, fr)
	if (fields == nil) {
		return xaMpatTtCont(xaMpatTtRecDone(fr), stbl, gid, kstk)
	} else {
		f := alHead(fields)
		qk := []any{alSym("quote"), alSym(alHead(f))}
		g1 := xaMacGensym(gid)
		g2 := xaMacGensym(alTail(g1))
		r := alHead(g1)
		h := alHead(g2)
		bnds := alCons([]any{h, []any{alSym("if"), r, true, xaMpatMany([]any{alSym("__xa_b_map-has"), v, qk})}}, alCons([]any{r, xaMpatMany([]any{alSym("__xa_b_map-get"), v, qk})}, nth(4, fr)))
		nfr := []any{
			"rec",
			v,
			alTail(fields),
			nth(3, fr),
			bnds,
			nth(5, fr),
			nth(6, fr),
			nth(7, fr),
			[]any{r, h, nth(1, f)},
		}
		return xaMpatTtEval(nth(2, f), r, stbl, alTail(g2), alCons(nfr, kstk))
	}
}

// Closes a record test frame into its final expression.
func xaMpatTtRecDone(fr any) any {
	v := nth(1, fr)
	conj := nth(3, fr)
	cnt := xaMpatCountExpr(nth(5, fr), nth(6, fr))
	conj2 := func() any { if alTruthy(nth(7, fr)) { return alCons([]any{alSym("__xa_b_fx="), xaMpatMany([]any{alSym("__xa_b_map-len"), v}), cnt}, conj) }; return conj }()
	body := xaMacMkAnd(reverse(conj2))
	if ((nth(4, fr) == nil) && alEq(body, true)) {
		return []any{alSym("__xa_b_mapp"), v}
	} else {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_b_mapp"), v},
			[]any{alSym("let*"), reverse(nth(4, fr)), body},
		}
	}
}

// Expected `map-len` of a closed record: `nreq` plus one for each presence flag in `hs` that holds.
func xaMpatCountExpr(nreq any, hs any) any {
	if (hs == nil) {
		return nreq
	} else {
		return xaMpatCountExpr(
			[]any{alSym("__xa_b_fx+"), nreq, []any{alSym("if"), alHead(hs), 1, 0}},
			alTail(hs),
		)
	}
}

// Explicit-stack builder of the runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
func xaMpatTtEval(rt any, v any, stbl any, gid any, kstk any) any {
	if (rt == nil) {
		return xaMpatTtCont([]any{alSym("__xa_b_null"), v}, stbl, gid, kstk)
	} else if (symbolp(rt) && alTruthy(xaTrdynNameP(stringDowncase(alStr(rt))))) {
		return xaTrdynPatUntestable(stringDowncase(alStr(rt)))
	} else if (pairp(rt) && symbolp(alHead(rt)) && alTruthy(xaTrdynNameP(stringDowncase(alStr(alHead(rt)))))) {
		return xaTrdynPatUntestable(stringDowncase(alStr(alHead(rt))))
	} else if (!(xaNtStepName(rt, stbl) == nil)) {
		return xaMpatTtCont(
			xaNtRepTest(v, alHead(xaNtRep(xaNtStepName(rt, stbl), stbl)), stbl),
			stbl,
			gid,
			kstk,
		)
	} else if symbolp(rt) {
		r := xaMpatTtName(rt, v, stbl, gid)
		return xaMpatTtCont(alHead(r), stbl, alTail(r), kstk)
	} else if (pairp(rt) && symbolp(alHead(rt)) && (!(alHead(rt) == nil))) {
		hs := stringDowncase(alStr(alHead(rt)))
		if alEqual(hs, "quote") {
			return xaMpatTtCont(xaSymGuardAst(v, xaSymTypeQuoteName(rt)), stbl, gid, kstk)
		} else if alEqual(hs, "or") {
			if (alTail(rt) == nil) {
				return xaMpatTtCont(nil, stbl, gid, kstk)
			} else {
				return xaMpatTtEval(nth(1, rt), v, stbl, gid, alCons([]any{"or", nil, alTail(alTail(rt)), v}, kstk))
			}
		} else if alEqual(hs, "?") {
			if pairp(alTail(rt)) {
				return xaMpatTtEval(nth(1, rt), v, stbl, gid, alCons([]any{"opt", v}, kstk))
			} else {
				return xaMpatUntestable(rt)
			}
		} else if alTruthy(xaRecTypeP(rt)) {
			return xaMpatTtRecStart(rt, v, stbl, gid, kstk)
		} else if alEqual(hs, "__xa_refined") {
			return xaMpatTtEval(nth(1, rt), v, stbl, gid, kstk)
		} else if (alEqual(hs, "struct") &&
			pairp(alTail(rt)) &&
			symbolp(nth(1, rt)) &&
			(alTail(alTail(rt)) == nil)) {
			return xaMpatTtEval(nth(1, rt), v, stbl, gid, kstk)
		} else if (!(xaVecnParse(rt) == nil)) {
			vk := nth(0, xaVecnParse(rt))
			return xaMpatTtCont(
				func() any { if alEqual(vk, "vec") { return []any{alSym("__xa_b_vecp"), v} }; return xaMpatTtPrim(vk, v) }(),
				stbl,
				gid,
				kstk,
			)
		} else if alTruthy(xaTypeIsUniqueP(rt)) {
			return xaMpatTtEval(alSym(xaTypeUniqueBase(rt)), v, stbl, gid, kstk)
		} else if alTruthy(xaMpatRefineFormP(rt)) {
			return xaMpatTtEval(alHead(rt), v, stbl, gid, kstk)
		} else if alTruthy(xaStrIn(
			hs,
			"vec",
			"vector",
			"list",
			"map",
			"pvec",
			"pair",
			"tuple",
			"pid",
			"future",
			"fn",
			"function",
		)) {
			return xaMpatTtCont(xaMpatTtPrim(hs, v), stbl, gid, kstk)
		} else {
			nom := xaMpatTtNominal(hs, v, stbl, gid)
			if (nom == nil) {
				return xaMpatUntestable(rt)
			} else {
				return xaMpatTtCont(alHead(nom), stbl, alTail(nom), kstk)
			}
		}
	} else {
		return xaMpatUntestable(rt)
	}
}

// Continuation of `xa-mpat-tt-eval`: `or` disjunctions, `?` wrappers and record field conjuncts.
func xaMpatTtCont(val any, stbl any, gid any, kstk any) any {
	if (kstk == nil) {
		return alCons(val, gid)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, "or") {
			done := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaMpatTtCont(xaMacMkOr(reverse(done)), stbl, gid, rem)
			} else {
				return xaMpatTtEval(
					alHead(todo),
					nth(3, fr),
					stbl,
					gid,
					alCons([]any{"or", done, alTail(todo), nth(3, fr)}, rem),
				)
			}
		} else if alEqual(kind, "opt") {
			return xaMpatTtCont(
				func() any { if alEq(val, true) { return true }; return []any{alSym("or"), []any{alSym("__xa_b_null"), nth(1, fr)}, val} }(),
				stbl,
				gid,
				rem,
			)
		} else {
			cur := nth(8, fr)
			h := nth(1, cur)
			req := nth(2, cur)
			conj := func() any {
				if alTruthy(req) {
					return alCons(func() any { if alEq(val, true) { return h }; return []any{alSym("and"), h, val} }(), nth(3, fr))
				} else if alEq(val, true) {
					return nth(3, fr)
				} else {
					return alCons([]any{alSym("if"), h, val, true}, nth(3, fr))
				}
			}()
			nreq := func() any { if alTruthy(req) { return (nth(5, fr) + 1) }; return nth(5, fr) }()
			hs := func() any { if alTruthy(req) { return nth(6, fr) }; return alCons(h, nth(6, fr)) }()
			nfr := []any{"rec", nth(1, fr), nth(2, fr), conj, nth(4, fr), nreq, hs, nth(7, fr), nil}
			return xaMpatTtRecNext(nfr, stbl, gid, rem)
		}
	}
}

// Runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
func xaMpatTypeTest(rt any, v any, stbl any, gid any) any {
	return xaMpatTtEval(rt, v, stbl, gid, nil)
}

// True for the wildcard symbol `_`.
func xaMpatWildP(p any) any {
	return (symbolp(p) && (!(p == nil)) && alEqual(alStr(p), "_"))
}

// Field descriptor marker: the static type of field `kstr` of the map described by `msdx` in `mode`, narrowed by `rsum`.
func xaMpatFsdx(msdx any, kstr any, mode any, pri any, rsum any) any {
	return xaMpatMark(nil, []any{alSym("__xa_mfld"), msdx, alSym(kstr), mode, pri, rsum})
}

// Pushes `(0 kid v sdx nil)` items for slot reads of kids (skipping wildcards), binding each read to a temporary;
// `rd` builds the runtime read of slot `i` and `sd` its descriptor. Returns `(stk steps gid)`.
func xaMpatPcSlots(kids any, i any, v any, sdx any, rds any, sds any, stk any, steps any, gid any) any {
	if (kids == nil) {
		return []any{stk, steps, gid}
	} else {
		k := alHead(kids)
		if alTruthy(xaMpatWildP(k)) {
			return xaMpatPcSlots(alTail(kids), (i + 1), v, sdx, alTail(rds), alTail(sds), stk, steps, gid)
		} else {
			gp := xaMacGensym(gid)
			tmp := alHead(gp)
			return xaMpatPcSlots(
				alTail(kids),
				(i + 1),
				v,
				sdx,
				alTail(rds),
				alTail(sds),
				alCons([]any{0, k, tmp, alHead(sds), nil}, stk),
				alCons([]any{alSym("b"), tmp, xaMpatMany(alHead(rds))}, steps),
				alTail(gp),
			)
		}
	}
}

// Slot reads `(vec-ref v i)` for i from `i0` over `n` kids, plus their descriptors over `sdx`.
func xaMpatVrefReads(n any, i any, v any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xaMpatVrefReads((n - 1), (i + 1), v, alCons([]any{alSym("__xa_b_vec-ref"), v, i}, acc))
	}
}

// Descriptors of variant field reads: `(let ((vs <sdx narrowed to D>)) <typed field read>)` per field.
func xaMpatVarSds(n any, i any, vs any, nsdx any, vname any, stbl any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xaMpatVarSds(
			(n - 1),
			(i + 1),
			vs,
			nsdx,
			vname,
			stbl,
			alCons([]any{alSym("let"), []any{[]any{vs, nsdx}}, xaMacAdtFldProj(vs, i, vname, stbl)}, acc),
		)
	}
}

// Reverses kid items so the first kid is processed first.
func xaMpatRevItems(stk0 any, stk any) any {
	if (stk0 == nil) {
		return stk
	} else {
		return xaMpatRevItems(alTail(stk0), alCons(alHead(stk0), stk))
	}
}

// Compiles a struct or variant pattern: header test, then one temporary per non-wildcard field. The fields read a
// value narrowed by a marker naming the variant (or the struct) and the priors `apri` of a top-level position, so the
// checker decides its admissibility as it does a typed match's variant or struct arm (a vector forging the header, a
// newtype over the nominal); a struct's fields then read that narrowed value.
func xaMpatPcNominal(p any, v any, sdx any, apri any, rem any, steps any, gid any, ctx any) any {
	stbl := nth(3, ctx)
	hn := xaMpatHn(p)
	args := alTail(p)
	shit := xaAvlGet(hn, stbl)
	vrec := func() any { if (shit == nil) { return xaSbGetVal(alCat("__data_var:", hn), stbl) }; return nil }()
	nf := func() any {
		if (!(shit == nil)) {
			return alTail(alTail(shit))
		} else if pairp(vrec) {
			return xaListLen(nth(3, vrec))
		} else {
			return -1
		}
	}()
	if ((nf < 0) || (!(alEqual(nf, xaListLen(args))))) {
		_e := xaMacPtEval(p, v, true, nil, stbl, gid)
		return []any{rem, steps, gid}
	} else {
		hr := xaMacPtEval(alCons(alHead(p), xaMpatWilds(nf, nil)), v, true, nil, stbl, gid)
		steps1 := func() any { if alEq(alHead(hr), true) { return steps }; return alCons([]any{true, alHead(hr)}, steps) }()
		gp := xaMacGensym(alTail(hr))
		rds := xaMpatVrefReads(nf, 1, v, nil)
		sds := func() any {
			if (shit == nil) {
				return xaMpatVarSds(
					nf,
					1,
					alHead(gp),
					xaMpatMark(
						sdx,
						[]any{alSym("__xa_mty"), alSym(nth(0, vrec)), nil, alSym("variant"), alSym(hn), apri},
					),
					hn,
					stbl,
					nil,
				)
			} else {
				return xaMpatVrefReads(
					nf,
					1,
					xaMpatMark(sdx, []any{alSym("__xa_mty"), alSym(hn), nil, alSym("struct"), alSym(hn), apri}),
					nil,
				)
			}
		}()
		r := xaMpatPcSlots(args, 1, v, sdx, rds, sds, nil, steps1, alTail(gp))
		return []any{xaMpatRevItems(nth(0, r), rem), nth(1, r), nth(2, r)}
	}
}

// True when `nm` (lowercased) names a declared struct or ADT nominal in `stbl`.
func xaMpatNomInStblP(nm any, stbl any) any {
	shit := xaAvlGet(nm, stbl)
	return (pairp(xaSbGetVal(alCat("__data_type:", nm), stbl)) ||
		((!(shit == nil)) &&
			pairp(alTail(shit)) &&
			symbolp(alHead(alTail(shit))) &&
			numberp(alTail(alTail(shit)))))
}

// Explicit-stack check: true when every raw type on `stk` has a runtime guard that provably rejects `nil`
// (excludes `any`, `nil`, `bool`, `sym`, `list`, `?`, enclosing function type parameters and unknown names).
func xaMpatRawtNonnilLoop(stk any, stbl any, tps any) any {
	if (stk == nil) {
		return true
	} else {
		rt := alHead(stk)
		rem := alTail(stk)
		if (rt == nil) {
			return nil
		} else if symbolp(rt) {
			nm := stringDowncase(alStr(rt))
			if (((tps == nil) || (xaSbHasP(nm, tps) == nil)) &&
				(alTruthy(xaStrIn(
						nm,
						"i64",
						"fixnum",
						"int",
						"integer",
						"num",
						"number",
						"f64",
						"float",
						"str",
						"string",
						"pair",
						"vec",
						"vector",
						"tuple",
						"pvec",
						"map",
						"fn",
						"function",
						"slice",
						"strbuf",
						"ext-bytes",
						"mut-bytes",
						"pid",
						"future",
						"i64-vec",
						"f64-vec",
						"f32-vec",
						"i32-vec",
						"u8-vec",
					)) ||
					alTruthy(xaMpatNomInStblP(nm, stbl)))) {
				return xaMpatRawtNonnilLoop(rem, stbl, tps)
			} else {
				return nil
			}
		} else if (pairp(rt) && alTruthy(xaProperListP(rt)) && symbolp(alHead(rt)) && (!(alHead(rt) == nil))) {
			hs := stringDowncase(alStr(alHead(rt)))
			if ((!(tps == nil)) && (!(xaSbHasP(hs, tps) == nil))) {
				return nil
			} else if alTruthy(xaRecTypeP(rt)) {
				return xaMpatRawtNonnilLoop(rem, stbl, tps)
			} else if alEqual(hs, "__xa_refined") {
				if pairp(alTail(rt)) {
					return xaMpatRawtNonnilLoop(alCons(nth(1, rt), rem), stbl, tps)
				} else {
					return nil
				}
			} else if alEqual(hs, "struct") {
				if (pairp(alTail(rt)) && symbolp(nth(1, rt))) {
					return xaMpatRawtNonnilLoop(alCons(nth(1, rt), rem), stbl, tps)
				} else {
					return nil
				}
			} else if alEqual(hs, "or") {
				if pairp(alTail(rt)) {
					return xaMpatRawtNonnilLoop(xaAppendFast(alTail(rt), rem), stbl, tps)
				} else {
					return nil
				}
			} else if alTruthy(xaStrIn(
				hs,
				"vec",
				"vector",
				"map",
				"pvec",
				"pair",
				"tuple",
				"pid",
				"future",
				"fn",
				"function",
				"i64-vec",
				"f64-vec",
				"f32-vec",
				"i32-vec",
				"u8-vec",
				"!vec",
				"!map",
				"!i64-vec",
				"!f64-vec",
				"!f32-vec",
				"!i32-vec",
				"!u8-vec",
				"&vec",
				"&map",
				"&i64-vec",
				"&f64-vec",
				"&f32-vec",
				"&i32-vec",
				"&u8-vec",
			)) {
				return xaMpatRawtNonnilLoop(rem, stbl, tps)
			} else if alTruthy(xaMpatRefineFormP(rt)) {
				return xaMpatRawtNonnilLoop(alCons(alHead(rt), rem), stbl, tps)
			} else if alTruthy(xaMpatNomInStblP(hs, stbl)) {
				return xaMpatRawtNonnilLoop(rem, stbl, tps)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// True when every runtime value passing raw type `rt`'s guard is provably non-`nil`.
func xaMpatRawtNonnilP(rt any, stbl any) any {
	return xaMpatRawtNonnilLoop([]any{rt}, stbl, xaSbGetVal("__fn_tparams", stbl))
}

// True when `or`-free pattern `p` can never match runtime value `nil`, allowing a `"req"` record field to skip its
// `map-has` presence test without changing absent vs present-`nil` behavior.
func xaMpatRejectsNilP(p any, allowAdt any, stbl any) any {
	if (p == nil) {
		return nil
	} else if (alEq(p, true) || stringp(p) || numberp(p) || f64p(p)) {
		return true
	} else if symbolp(p) {
		s := stringDowncase(alStr(p))
		return alOr(
			alEqual(s, "t"),
			func() any {
				return alAnd(
					allowAdt,
					func() any {
						return ((!(alTruthy(xaStrIn(s, "nil", "_")))) && pairp(xaSbGetVal(alCat("__data_var:", s), stbl)))
					},
				)
			},
		)
	} else if pairp(p) {
		hn := xaMpatHn(p)
		if alEqual(hn, "quote") {
			return (pairp(alTail(p)) && (!(nth(1, p) == nil)))
		} else if (alEqual(hn, "__xa_vec_lit") || alTruthy(xaStrIn(hn, "cons", "vec", "record"))) {
			return true
		} else if alEqual(hn, "list") {
			return pairp(alTail(p))
		} else if alEqual(hn, ":") {
			if (alTruthy(xaProperListP(p)) && alEqual(xaListLen(p), 3)) {
				if alTruthy(xaMpatRawtNonnilP(nth(2, p), stbl)) {
					return true
				} else {
					return xaMpatRejectsNilP(nth(1, p), allowAdt, stbl)
				}
			} else {
				return nil
			}
		} else {
			return xaMpatNomInStblP(hn, stbl)
		}
	} else {
		return nil
	}
}

// Safe non-throwing parser of a `(record ...)` parameter raw type into `((kstr req rawT) ...)` for static field
// non-nil and presence proofs, returning `nil` on any non-record or malformed shape.
func xaMpatSrtFieldsLoop(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else if (!pairp(items)) {
		return nil
	} else if alTruthy(xaRecSymIsP(alHead(items), "&open")) {
		if ((alTail(items) == nil) || ((alTail(alTail(items)) == nil) && symbolp(nth(1, items)))) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		it := alHead(items)
		if (pairp(it) && alTruthy(xaProperListP(it))) {
			kstr := xaRecKwName(alHead(it))
			n := xaListLen(it)
			if (kstr == nil) {
				return nil
			} else if alEqual(n, 2) {
				return xaMpatSrtFieldsLoop(alTail(items), alCons([]any{kstr, true, nth(1, it)}, acc))
			} else if (alEqual(n, 3) && alTruthy(xaRecSymIsP(nth(1, it), ":opt"))) {
				return xaMpatSrtFieldsLoop(alTail(items), alCons([]any{kstr, nil, nth(2, it)}, acc))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Parses `srt` when it is a `(record ...)` / `(!record ...)` / `(&record ...)` type into `(ok . fields)`, else nil.
func xaMpatSrtRec(srt any) any {
	if (alTruthy(xaRecTypeP(srt)) && alTruthy(xaProperListP(srt))) {
		fs := xaMpatSrtFieldsLoop(alTail(srt), nil)
		if ((!(fs == nil)) || (alTail(srt) == nil) || alTruthy(xaRecSymIsP(alHead(alTail(srt)), "&open"))) {
			return alCons(true, fs)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Decides presence-check kind for one record field: `'always` (statically present), `'skip` (sub-pattern rejects nil),
// `'rk` (`rk` itself is non-nil iff present), `'none` (unneeded), or `'has` (needs `map-has` when `rk` is nil).
func xaMpatFieldHkind(f any, closed any, top any, ctx any) any {
	kstr := alHead(f)
	mode := nth(1, f)
	rinfo := func() any { if alTruthy(top) { return nth(4, ctx) }; return nil }()
	rf := func() any { if (pairp(rinfo) && (!(alTail(rinfo) == nil))) { return xaRecFieldOf(alTail(rinfo), kstr) }; return nil }()
	fnn := alAnd((!(rf == nil)), func() any { return xaMpatRawtNonnilP(nth(2, rf), nth(3, ctx)) })
	freq := alAnd(fnn, func() any { return nth(1, rf) })
	if alEqual(mode, "req") {
		if alTruthy(freq) {
			return alSym("always")
		} else if alTruthy(xaMpatRejectsNilP(nth(2, f), nth(2, ctx), nth(3, ctx))) {
			return alSym("skip")
		} else if alTruthy(fnn) {
			return alSym("rk")
		} else {
			return alSym("has")
		}
	} else if alEqual(mode, "opt") {
		if (!alTruthy(closed)) {
			return alSym("none")
		} else if alTruthy(freq) {
			return alSym("always")
		} else if alTruthy(fnn) {
			return alSym("rk")
		} else {
			return alSym("has")
		}
	} else {
		if alTruthy(fnn) {
			return alSym("rk")
		} else {
			return alSym("has")
		}
	}
}

// Allocates presence-flag work for a record pattern's fields; returns `(items hks nreq gid)` with items in order.
func xaMpatPcFields(fs any, m any, msdx any, top any, closed any, rsum any, ctx any, items any, hks any, nreq any, gid any) any {
	if (fs == nil) {
		return []any{reverse(items), hks, nreq, gid}
	} else {
		f := alHead(fs)
		kstr := alHead(f)
		mode := nth(1, f)
		fcache := func() any { if alTruthy(top) { return nth(5, ctx) }; return nil }()
		cached := func() any { if (fcache == nil) { return nil }; return xaSbGetVal(kstr, fcache) }()
		g1 := func() any { if (cached == nil) { return xaMacGensym(gid) }; return alCons(cached, gid) }()
		rk := alHead(g1)
		hkd := xaMpatFieldHkind(f, closed, top, ctx)
		g2 := func() any { if alEq(hkd, alSym("has")) { return xaMacGensym(alTail(g1)) }; return alCons(nil, alTail(g1)) }()
		h := alHead(g2)
		deferP := ((!alTruthy(closed)) && alEqual(mode, "dflt") && (cached == nil))
		hks1 := func() any {
			if (alTruthy(closed) && (!(alEqual(mode, "req")))) {
				if alEq(hkd, alSym("has")) {
					return alCons(h, hks)
				} else if alEq(hkd, alSym("rk")) {
					return alCons(rk, hks)
				} else {
					return hks
				}
			} else {
				return hks
			}
		}()
		nreq1 := func() any { if (alEqual(mode, "req") || (alTruthy(closed) && alEq(hkd, alSym("always")))) { return (nreq + 1) }; return nreq }()
		return xaMpatPcFields(
			alTail(fs),
			m,
			msdx,
			top,
			closed,
			rsum,
			ctx,
			alCons([]any{1, f, m, msdx, rk, h, top, cached, hkd, deferP, rsum}, items),
			hks1,
			nreq1,
			alTail(g2),
		)
	}
}

// Compiles a record pattern over temporary `v`: optional `mapp` (elided when statically or previously proven), then
// per-field probe items and the closed count test.
func xaMpatPcRecord(p any, v any, sdx any, top any, rem any, steps any, gid any, ctx any) any {
	pr := xaMpatParseRec(p)
	closed := (!(alTruthy(nth(1, pr))))
	rsum := xaMpatSummary(p, nth(2, ctx), nth(3, ctx))
	sm := func() any { if alTruthy(top) { return nth(6, ctx) }; return nil }()
	steps1 := func() any {
		if alEq(sm, true) {
			return steps
		} else if (symbolp(sm) && (!(sm == nil))) {
			return alCons([]any{true, sm}, steps)
		} else {
			return alCons([]any{true, []any{alSym("__xa_b_mapp"), v}}, steps)
		}
	}()
	fr := xaMpatPcFields(nth(0, pr), v, sdx, top, closed, rsum, ctx, nil, nil, 0, gid)
	tail := func() any { if alTruthy(closed) { return alCons([]any{2, v, nth(2, fr), reverse(nth(1, fr))}, rem) }; return rem }()
	return []any{xaMpatRevItems(reverse(nth(0, fr)), tail), steps1, nth(3, fr)}
}

// Compiles one record field probe: reuses cached reads, skips redundant `map-has` when sound, and defers `&open`
// defaulted field probes to Phase 2 so failing arms never touch them.
func xaMpatPcField(it any, rem any, steps any, dflts any, gid any, ctx any) any {
	f := nth(1, it)
	m := nth(2, it)
	msdx := nth(3, it)
	rk := nth(4, it)
	hk := nth(5, it)
	pri := func() any { if alTruthy(nth(6, it)) { return nth(1, ctx) }; return nil }()
	cached := nth(7, it)
	hkd := nth(8, it)
	deferP := nth(9, it)
	rsum := nth(10, it)
	kstr := alHead(f)
	mode := nth(1, f)
	qk := []any{alSym("quote"), alSym(kstr)}
	if alTruthy(deferP) {
		return []any{
			rem,
			steps,
			alCons([]any{
				nth(2, f),
				rk,
				hk,
				nth(3, f),
				xaMpatFsdx(msdx, kstr, alSym("dflt"), pri, rsum),
				msdx,
				kstr,
				pri,
				m,
				qk,
				hkd,
				rsum,
			}, dflts),
			gid,
		}
	} else {
		s1 := func() any { if (!(cached == nil)) { return steps }; return alCons([]any{alSym("b"), rk, xaMpatMany([]any{alSym("__xa_b_map-get"), m, qk})}, steps) }()
		s2 := func() any {
			if alEq(hkd, alSym("has")) {
				return alCons([]any{
					alSym("b"),
					hk,
					[]any{alSym("if"), rk, true, xaMpatMany([]any{alSym("__xa_b_map-has"), m, qk})},
				}, s1)
			} else {
				return s1
			}
		}()
		pres := func() any {
			if alEq(hkd, alSym("has")) {
				return hk
			} else if alEq(hkd, alSym("rk")) {
				return rk
			} else {
				return nil
			}
		}()
		if alEqual(mode, "req") {
			return []any{
				alCons([]any{0, nth(2, f), rk, xaMpatFsdx(msdx, kstr, alSym("req"), pri, rsum), nil}, rem),
				func() any { if (pres == nil) { return s2 }; return alCons([]any{true, pres}, s2) }(),
				dflts,
				gid,
			}
		} else if alEqual(mode, "opt") {
			return []any{
				alCons([]any{0, nth(2, f), rk, xaMpatFsdx(msdx, kstr, alSym("opt"), pri, rsum), nil}, rem),
				s2,
				dflts,
				gid,
			}
		} else {
			return []any{
				rem,
				s2,
				alCons([]any{
					nth(2, f),
					rk,
					pres,
					nth(3, f),
					xaMpatFsdx(msdx, kstr, alSym("dflt"), pri, rsum),
					msdx,
					kstr,
					pri,
					nil,
					nil,
					nil,
					rsum,
				}, dflts),
				gid,
			}
		}
	}
}

// Compiles one pattern item; returns `(stk steps outs gid)`.
func xaMpatPcPat(it any, rem any, steps any, outs any, gid any, ctx any) any {
	p := nth(1, it)
	v := nth(2, it)
	sdx := nth(3, it)
	top := nth(4, it)
	allowAdt := nth(2, ctx)
	stbl := nth(3, ctx)
	hn := xaMpatHn(p)
	if alTruthy(xaMacPatVarSymP(p, allowAdt, stbl)) {
		return []any{rem, steps, alCons([]any{p, v, sdx}, outs), gid}
	} else if alTruthy(xaMpatWildP(p)) {
		return []any{rem, steps, outs, gid}
	} else if (alEqual(hn, "") || alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		tr := xaMacPtEval(p, v, allowAdt, nil, stbl, gid)
		return []any{
			rem,
			func() any { if alEq(alHead(tr), true) { return steps }; return alCons([]any{true, alHead(tr)}, steps) }(),
			outs,
			alTail(tr),
		}
	} else if alEqual(hn, "list") {
		return []any{alCons([]any{0, xaMacDesugarList(alTail(p)), v, sdx, top}, rem), steps, outs, gid}
	} else if alEqual(hn, "cons") {
		if (!(alEqual(xaListLen(alTail(p)), 2))) {
			panic("match: cons pattern expects 2 args")
		} else {
			r := xaMpatPcSlots(
				alTail(p),
				0,
				v,
				sdx,
				[]any{[]any{alSym("__xa_b_car"), v}, []any{alSym("__xa_b_cdr"), v}},
				[]any{[]any{alSym("__xa_b_car"), sdx}, []any{alSym("__xa_b_cdr"), sdx}},
				nil,
				alCons([]any{true, []any{alSym("__xa_b_pairp"), v}}, steps),
				gid,
			)
			return []any{xaMpatRevItems(nth(0, r), rem), nth(1, r), outs, nth(2, r)}
		}
	} else if alEqual(hn, "vec") {
		k := xaListLen(alTail(p))
		tst := []any{
			alSym("and"),
			[]any{alSym("__xa_b_vecp"), v},
			[]any{alSym("__xa_b_fx="), xaMpatMany([]any{alSym("__xa_b_vec-len"), v}), k},
		}
		r := xaMpatPcSlots(
			alTail(p),
			0,
			v,
			sdx,
			xaMpatVrefReads(k, 0, v, nil),
			xaMpatVrefReads(k, 0, sdx, nil),
			nil,
			alCons([]any{true, tst}, steps),
			gid,
		)
		return []any{xaMpatRevItems(nth(0, r), rem), nth(1, r), outs, nth(2, r)}
	} else if alEqual(hn, "record") {
		r := xaMpatPcRecord(p, v, sdx, top, rem, steps, gid, ctx)
		return []any{nth(0, r), nth(1, r), outs, nth(2, r)}
	} else if alEqual(hn, ":") {
		pt := xaMpatParseTy(p)
		pri := func() any { if alTruthy(top) { return nth(1, ctx) }; return nil }()
		tsdx := xaMpatMark(sdx, []any{alSym("__xa_mty"), alTail(pt), pri})
		tr := xaMpatTypeTest(alTail(pt), v, stbl, gid)
		chk := []any{true, xaMpatMark(true, []any{alSym("__xa_mchk"), tsdx})}
		return []any{
			alCons([]any{0, alHead(pt), v, tsdx, nil}, rem),
			func() any { if alEq(alHead(tr), true) { return alCons(chk, steps) }; return alCons([]any{true, alHead(tr)}, alCons(chk, steps)) }(),
			outs,
			alTail(tr),
		}
	} else if alEqual(hn, "or") {
		panic("Match error: internal: or pattern reached the probe compiler")
	} else {
		r := xaMpatPcNominal(
			p,
			v,
			sdx,
			func() any { if alTruthy(top) { return nth(1, ctx) }; return nil }(),
			rem,
			steps,
			gid,
			ctx,
		)
		return []any{nth(0, r), nth(1, r), outs, nth(2, r)}
	}
}

// Explicit-stack probe compiler over work items; returns `(steps dflts outs gid)` (steps and dflts newest first).
func xaMpatPcLoop(stk any, steps any, dflts any, outs any, gid any, ctx any) any {
	if (stk == nil) {
		return []any{steps, dflts, outs, gid}
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		kind := alHead(it)
		if alEqual(kind, 0) {
			r := xaMpatPcPat(it, rem, steps, outs, gid, ctx)
			return xaMpatPcLoop(nth(0, r), nth(1, r), dflts, nth(2, r), nth(3, r), ctx)
		} else if alEqual(kind, 1) {
			r := xaMpatPcField(it, rem, steps, dflts, gid, ctx)
			return xaMpatPcLoop(nth(0, r), nth(1, r), nth(2, r), outs, nth(3, r), ctx)
		} else {
			tst := []any{
				alSym("__xa_b_fx="),
				xaMpatMany([]any{alSym("__xa_b_map-len"), nth(1, it)}),
				xaMpatCountExpr(nth(2, it), nth(3, it)),
			}
			return xaMpatPcLoop(rem, alCons([]any{true, tst}, steps), dflts, outs, gid, ctx)
		}
	}
}

// Phase 2: binds every defaulted field in written order (emitting deferred `&open` probes first, then
// `(if present value default)` with the default expanded and wrapped for the checker); returns `(binds outs gid)`.
func xaMpatPcDflts(ds any, binds any, outs any, gid any, stbl any) any {
	if (ds == nil) {
		return []any{reverse(binds), outs, gid}
	} else {
		d := alHead(ds)
		x := nth(0, d)
		rk := nth(1, d)
		pres0 := nth(2, d)
		dm := nth(8, d)
		dqk := nth(9, d)
		dhkd := nth(10, d)
		b1 := func() any { if (dm == nil) { return binds }; return alCons([]any{rk, xaMpatMany([]any{alSym("__xa_b_map-get"), dm, dqk})}, binds) }()
		b2 := func() any { if ((!(dm == nil)) && alEq(dhkd, alSym("has"))) { return alCons([]any{pres0, []any{alSym("if"), rk, true, xaMpatMany([]any{alSym("__xa_b_map-has"), dm, dqk})}}, b1) }; return b1 }()
		ptest := func() any { if ((!(dm == nil)) && alEq(dhkd, alSym("rk"))) { return rk }; return pres0 }()
		rw := xaMacRwEval(nth(3, d), nil, stbl, gid)
		wrapped := xaMpatMark(
			alHead(rw),
			[]any{alSym("__xa_mdflt"), nth(5, d), alSym(nth(6, d)), nth(7, d), nth(11, d)},
		)
		gp := xaMacGensym(alTail(rw))
		tmp := alHead(gp)
		return xaMpatPcDflts(
			alTail(ds),
			alCons([]any{tmp, []any{alSym("if"), ptest, rk, wrapped}}, b2),
			func() any { if alTruthy(xaMpatWildP(x)) { return outs }; return alCons([]any{x, tmp, nth(4, d)}, outs) }(),
			alTail(gp),
			stbl,
		)
	}
}

// Compiles an `or`-free pattern against root `g`; returns `(steps p2binds outs gid)`.
func xaMpatProbe(pat any, g any, ctx any, gid any) any {
	r := xaMpatPcLoop([]any{[]any{0, pat, g, g, true}}, nil, nil, nil, gid, ctx)
	d := xaMpatPcDflts(reverse(nth(1, r)), nil, nth(2, r), nth(3, r), nth(3, ctx))
	return []any{nth(0, r), nth(0, d), nth(1, d), nth(2, d)}
}

// Folds newest-first steps around `acc`: temporaries become `let`s, tests `(and e acc)` when `fail` is `nil`
// (avoiding `t`/`nil` materialization in truthiness probes) or `(if e acc fail)` otherwise.
func xaMpatFold(steps any, acc any, fail any) any {
	if (steps == nil) {
		return acc
	} else if alEq(alHead(alHead(steps)), alSym("b")) {
		return xaMpatFold(
			alTail(steps),
			[]any{alSym("let"), []any{[]any{nth(1, alHead(steps)), nth(2, alHead(steps))}}, acc},
			fail,
		)
	} else {
		e := nth(1, alHead(steps))
		return xaMpatFold(
			alTail(steps),
			func() any {
				if alEq(e, true) {
					return acc
				} else if ((fail == nil) && alEq(acc, true)) {
					return e
				} else if (fail == nil) {
					return []any{alSym("and"), e, acc}
				} else {
					return []any{alSym("if"), e, acc, fail}
				}
			}(),
			fail,
		)
	}
}

// `(tmp sdx)` an alternative recorded for binder `x`, matched case-insensitively.
func xaMpatOutOf(x any, outs any) any {
	if (outs == nil) {
		panic(alCat("Match error: or-pattern alternatives must bind identical variables, missing ", alStr(x)))
	} else if alEqual(stringDowncase(alStr(alHead(alHead(outs)))), stringDowncase(alStr(x))) {
		return alTail(alHead(outs))
	} else {
		return xaMpatOutOf(x, alTail(outs))
	}
}

// Temporaries (and descriptors) of every binder in `vnames` order: returns `(tmps . sdxs)`.
func xaMpatOutsFor(vnames any, outs any, tmps any, sdxs any) any {
	if (vnames == nil) {
		return alCons(reverse(tmps), reverse(sdxs))
	} else {
		o := xaMpatOutOf(alHead(vnames), outs)
		return xaMpatOutsFor(alTail(vnames), outs, alCons(alHead(o), tmps), alCons(nth(1, o), sdxs))
	}
}

// Success and failure results of an alternative's probe for `nv` binders.
func xaMpatSucc(nv any, tmps any) any {
	if alEqual(nv, 0) {
		return true
	} else if (nv <= 7) {
		return alCons(alSym("values"), alCons([]any{alSym("quote"), true}, tmps))
	} else {
		return alCons(alSym("__xa_b_vec"), alCons([]any{alSym("quote"), true}, tmps))
	}
}

// Failure result matching `xa-mpat-succ`.
func xaMpatFail(nv any) any {
	if ((nv > 0) && (nv <= 7)) {
		return alCons(alSym("values"), xaMacMkNils((nv + 1), nil))
	} else {
		return nil
	}
}

// Compiles every alternative into its probe expression; returns `(codes sdx-lists gid)` in order.
func xaMpatAltCodes(alts any, vnames any, nv any, ctx any, gid any, codes any, sdxl any) any {
	if (alts == nil) {
		return []any{reverse(codes), reverse(sdxl), gid}
	} else {
		pr := xaMpatProbe(alHead(alts), nth(0, ctx), ctx, gid)
		ts := xaMpatOutsFor(vnames, nth(2, pr), nil, nil)
		succ := xaMpatSucc(nv, alHead(ts))
		body := func() any { if (nth(1, pr) == nil) { return succ }; return []any{alSym("let*"), nth(1, pr), succ} }()
		code := xaMpatFold(nth(0, pr), body, xaMpatFail(nv))
		return xaMpatAltCodes(
			alTail(alts),
			vnames,
			nv,
			ctx,
			nth(3, pr),
			alCons(code, codes),
			alCons(alTail(ts), sdxl),
		)
	}
}

// Fresh gensyms, `n` of them; returns `(syms . gid)`.
func xaMpatGensyms(n any, gid any, acc any) any {
	if (n <= 0) {
		return alCons(reverse(acc), gid)
	} else {
		gp := xaMacGensym(gid)
		return xaMpatGensyms((n - 1), alTail(gp), alCons(alHead(gp), acc))
	}
}

// Chains alternative probes (reversed list) so the first that matches supplies the binder values.
func xaMpatChainAlts(rcodes any, nv any, acc any, gid any) any {
	if (rcodes == nil) {
		return alCons(acc, gid)
	} else {
		c := alHead(rcodes)
		if alEqual(nv, 0) {
			return xaMpatChainAlts(alTail(rcodes), nv, []any{alSym("if"), c, true, acc}, gid)
		} else if (nv <= 7) {
			gs := xaMpatGensyms((nv + 1), gid, nil)
			ok := alHead(alHead(gs))
			ss := alTail(alHead(gs))
			return xaMpatChainAlts(
				alTail(rcodes),
				nv,
				[]any{
					alSym("mv-let"),
					alHead(gs),
					c,
					[]any{alSym("if"), ok, alCons(alSym("values"), alCons([]any{alSym("quote"), true}, ss)), acc},
				},
				alTail(gs),
			)
		} else {
			gp := xaMacGensym(gid)
			return xaMpatChainAlts(
				alTail(rcodes),
				nv,
				[]any{
					alSym("let"),
					[]any{[]any{alHead(gp), c}},
					[]any{alSym("if"), alHead(gp), alHead(gp), acc},
				},
				alTail(gp),
			)
		}
	}
}

// The i-th descriptor of every alternative, de-duplicated, as an `__xa_msrc` spec.
func xaMpatMsrc(sdxl any, i any, acc any) any {
	if (sdxl == nil) {
		return alCons(alSym("__xa_msrc"), reverse(acc))
	} else {
		d := nth(i, alHead(sdxl))
		return xaMpatMsrc(
			alTail(sdxl),
			i,
			func() any { if alTruthy(xaMpatMemberEqualP(d, acc)) { return acc }; return alCons(d, acc) }(),
		)
	}
}

// True when `x` is `equal` to an element of `xs`.
func xaMpatMemberEqualP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaMpatMemberEqualP(x, alTail(xs))
	}
}

// Binder bindings at the arm site: each binder reads its slot through an `__xa_msrc` typing marker.
func xaMpatSiteBinds(vnames any, slots any, sdxl any, i any, acc any) any {
	if (vnames == nil) {
		return reverse(acc)
	} else {
		return xaMpatSiteBinds(
			alTail(vnames),
			alTail(slots),
			sdxl,
			(i + 1),
			alCons([]any{alHead(vnames), xaMpatMark(alHead(slots), xaMpatMsrc(sdxl, i, nil))}, acc),
		)
	}
}

// Slot reads of a packed binder vector `pk` (slot 0 is the success flag).
func xaMpatPkSlots(n any, pk any, i any, acc any) any {
	if (i > n) {
		return reverse(acc)
	} else {
		return xaMpatPkSlots(n, pk, (i + 1), alCons([]any{alSym("__xa_b_vec-ref"), pk, i}, acc))
	}
}

// Symbols occurring in an expression (explicit stack), added to an AVL set.
func xaMpatSymsIn(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		return xaMpatSymsIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), acc)
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		return xaMpatSymsIn(alTail(stk), xaAvlPut(alStr(alHead(stk)), true, acc))
	} else {
		return xaMpatSymsIn(alTail(stk), acc)
	}
}

// Keeps the temporaries (newest-first steps) that binders need, transitively; returns binds in order.
func xaMpatNeededBinds(steps any, need any, acc any) any {
	if (steps == nil) {
		return acc
	} else if (alEq(alHead(alHead(steps)), alSym("b")) &&
		alTruthy(xaSbHasP(alStr(nth(1, alHead(steps))), need))) {
		return xaMpatNeededBinds(
			alTail(steps),
			xaMpatSymsIn([]any{nth(2, alHead(steps))}, need),
			alCons([]any{nth(1, alHead(steps)), nth(2, alHead(steps))}, acc),
		)
	} else {
		return xaMpatNeededBinds(alTail(steps), need, acc)
	}
}

// Wraps `e` in `let*` over `bnds` when there are any.
func xaMpatLetStar(bnds any, e any) any {
	if (bnds == nil) {
		return e
	} else {
		return []any{alSym("let*"), bnds, e}
	}
}

// Record-free single-alternative arm: a pure test, then the binders re-read their positions (pure projections)
// inside the accepted branch, exactly like an ordinary pattern arm.
func xaMpatSimpleArm(alt any, vnames any, hasg any, guard any, body any, next any, ctx any, gid any) any {
	pr := xaMpatProbe(alt, nth(0, ctx), ctx, gid)
	ts := xaMpatOutsFor(vnames, nth(2, pr), nil, nil)
	tst := xaMpatFold(nth(0, pr), true, nil)
	need := xaMpatSymsIn(alHead(ts), nil)
	pb := xaMpatNeededBinds(nth(0, pr), need, nil)
	sb := xaMpatSiteBinds(vnames, alHead(ts), []any{alTail(ts)}, 0, nil)
	bnds := xaAppendFast(pb, sb)
	gb := xaMpatLetStar(bnds, guard)
	tb := xaMpatLetStar(bnds, body)
	return alCons(func() any {
		if (alEq(tst, true) && (hasg == nil)) {
			return tb
		} else if alEq(tst, true) {
			return []any{alSym("if"), gb, tb, next}
		} else if (hasg == nil) {
			return []any{alSym("if"), tst, tb, next}
		} else {
			return []any{alSym("if"), []any{alSym("if"), tst, gb, nil}, tb, next}
		}
	}(), nth(3, pr))
}

// True when `e` is a tiny fallback expression safe to repeat across up to 4 test arms without code bloat.
func xaMpatTrivialFailP(e any) any {
	return ((!pairp(e)) || alEqual(e, []any{alSym("__xa_b_error"), "Match failure"}))
}

// Number of non-trivial `'t` test steps in `steps`.
func xaMpatCountTests(steps any, acc any) any {
	if (steps == nil) {
		return acc
	} else if (alEq(alHead(alHead(steps)), true) && (!(alEq(nth(1, alHead(steps)), true)))) {
		return xaMpatCountTests(alTail(steps), (acc + 1))
	} else {
		return xaMpatCountTests(alTail(steps), acc)
	}
}

// True when AST `e` has at most `lim` cons/atom nodes (explicit-stack bounded counter for avoiding fallback bloat).
func xaMpatSmallExprLoop(stk any, n any, lim any) any {
	if (n > lim) {
		return nil
	} else if (stk == nil) {
		return true
	} else if pairp(alHead(stk)) {
		return xaMpatSmallExprLoop(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			(n + 1),
			lim,
		)
	} else {
		return xaMpatSmallExprLoop(alTail(stk), (n + 1), lim)
	}
}

// True when `e` fits within `lim` AST nodes.
func xaMpatSmallExprP(e any, lim any) any {
	return xaMpatSmallExprLoop([]any{e}, 0, lim)
}

// Single-alternative record arm with no guard and a trivial fallback: folds probe tests directly around Phase-2
// defaults and binder bindings without `mv-let` / `values` scaffolding.
func xaMpatDirectRecArm(alt any, vnames any, body any, next any, ctx any, gid any) any {
	pr := xaMpatProbe(alt, nth(0, ctx), ctx, gid)
	ts := xaMpatOutsFor(vnames, nth(2, pr), nil, nil)
	if (xaMpatCountTests(nth(0, pr), 0) <= 4) {
		sb := xaMpatSiteBinds(vnames, alHead(ts), []any{alTail(ts)}, 0, nil)
		armBody := xaMpatLetStar(xaAppendFast(nth(1, pr), sb), body)
		return alCons(xaMpatFold(nth(0, pr), armBody, next), nth(3, pr))
	} else {
		nv := xaListLen(vnames)
		succ := xaMpatSucc(nv, alHead(ts))
		pbody := func() any { if (nth(1, pr) == nil) { return succ }; return []any{alSym("let*"), nth(1, pr), succ} }()
		code := xaMpatFold(nth(0, pr), pbody, xaMpatFail(nv))
		sdxl := []any{alTail(ts)}
		return xaMpatMvWrap(code, sdxl, vnames, nv, nil, nil, body, next, nth(3, pr))
	}
}

// Wraps a compiled multi-value or packed-vector probe `code` into the arm dispatch expression.
func xaMpatMvWrap(code any, sdxl any, vnames any, nv any, hasg any, guard any, body any, next any, gid any) any {
	if alEqual(nv, 0) {
		return alCons([]any{
			alSym("if"),
			func() any { if alTruthy(hasg) { return []any{alSym("if"), code, guard, nil} }; return code }(),
			body,
			next,
		}, gid)
	} else if (nv <= 7) {
		gs := xaMpatGensyms((nv + 1), gid, nil)
		ok := alHead(alHead(gs))
		binds := xaMpatSiteBinds(vnames, alTail(alHead(gs)), sdxl, 0, nil)
		return alCons([]any{alSym("mv-let"), alHead(gs), code, xaMacOrSelectedArm(ok, binds, hasg, guard, body, next)}, alTail(gs))
	} else {
		gp := xaMacGensym(gid)
		pk := alHead(gp)
		binds := xaMpatSiteBinds(vnames, xaMpatPkSlots(nv, pk, 1, nil), sdxl, 0, nil)
		return alCons([]any{
			alSym("let"),
			[]any{[]any{pk, code}},
			xaMacOrSelectedArm(pk, binds, hasg, guard, body, next),
		}, alTail(gp))
	}
}

// Compiles one arm whose pattern holds record or type patterns. `ctx` is `(g priors allow-adt stbl rinfo fcache sm)`.
func xaMpatRichArm(pat any, hasg any, guard any, body any, next any, ctx any, gid any) any {
	allowAdt := nth(2, ctx)
	stbl := nth(3, ctx)
	_v := xaMpatValidateLoop([]any{alCons(pat, nil)}, stbl)
	vnames := xaMpatBinders(pat, allowAdt, stbl)
	nv := xaListLen(vnames)
	alts := xaMpatAltsEval(pat, nil)
	if (alts == nil) {
		return alCons(next, gid)
	} else if ((alTail(alts) == nil) && (xaMpatHasRecP(pat) == nil)) {
		return xaMpatSimpleArm(alHead(alts), vnames, hasg, guard, body, next, ctx, gid)
	} else if ((alTail(alts) == nil) && (hasg == nil) && (nv > 0) && alTruthy(xaMpatTrivialFailP(next))) {
		return xaMpatDirectRecArm(alHead(alts), vnames, body, next, ctx, gid)
	} else {
		return xaMpatMvArm(alts, vnames, nv, hasg, guard, body, next, ctx, gid)
	}
}

// Arm with records or several alternatives: one probe expression yields the success flag and binder values
// (`mv-let` up to 7 binders, a packed vector beyond), so nothing is re-probed and no default runs twice.
func xaMpatMvArm(alts any, vnames any, nv any, hasg any, guard any, body any, next any, ctx any, gid any) any {
	ac := xaMpatAltCodes(alts, vnames, nv, ctx, gid, nil, nil)
	rc := reverse(nth(0, ac))
	ch := xaMpatChainAlts(alTail(rc), nv, alHead(rc), nth(2, ac))
	return xaMpatMvWrap(alHead(ch), nth(1, ac), vnames, nv, hasg, guard, body, next, alTail(ch))
}

// True for an irrefutable sub-pattern: a binder or `_`.
func xaMpatIrrefP(p any, allowAdt any, stbl any) any {
	return alOr(xaMpatWildP(p), func() any { return xaMacPatVarSymP(p, allowAdt, stbl) })
}

// True when every pattern of `ps` is irrefutable.
func xaMpatAllIrrefP(ps any, allowAdt any, stbl any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaMpatIrrefP(alHead(ps), allowAdt, stbl)) {
		return xaMpatAllIrrefP(alTail(ps), allowAdt, stbl)
	} else {
		return nil
	}
}

// Summary of a literal or quoted atom pattern.
func xaMpatSumAtom(p any) any {
	if (p == nil) {
		return []any{"nil"}
	} else if alEq(p, true) {
		return []any{"t"}
	} else if stringp(p) {
		return []any{"lit", "str"}
	} else if f64p(p) {
		return []any{"lit", "f64"}
	} else if numberp(p) {
		return []any{"lit", func() any { if alTruthy(xaFixnumFits(p)) { return "fix" }; return "big" }()}
	} else if (symbolp(p) && alTruthy(xaStrIn(stringDowncase(alStr(p)), "nil"))) {
		return []any{"nil"}
	} else if (symbolp(p) && alTruthy(xaStrIn(stringDowncase(alStr(p)), "t"))) {
		return []any{"t"}
	} else if alEqual(xaMpatHn(p), "quote") {
		qv := nth(1, p)
		if (qv == nil) {
			return []any{"nil"}
		} else if alEq(qv, true) {
			return []any{"t"}
		} else if symbolp(qv) {
			return []any{"sym", alStr(qv)}
		} else if stringp(qv) {
			return []any{"lit", "str"}
		} else if f64p(qv) {
			return []any{"lit", "f64"}
		} else if numberp(qv) {
			return []any{"lit", func() any { if alTruthy(xaFixnumFits(qv)) { return "fix" }; return "big" }()}
		} else {
			return []any{"lit", "other"}
		}
	} else {
		return []any{"lit", "other"}
	}
}

// Summary of a struct or variant pattern (`args` nil for a nullary variant symbol).
func xaMpatSumNominal(hn any, args any, allowAdt any, stbl any) any {
	shit := xaAvlGet(hn, stbl)
	vrec := xaSbGetVal(alCat("__data_var:", hn), stbl)
	if (!(shit == nil)) {
		return []any{"struct", hn, xaMpatAllIrrefP(args, allowAdt, stbl)}
	} else if pairp(vrec) {
		return []any{"var", nth(0, vrec), hn, xaMpatAllIrrefP(args, allowAdt, stbl)}
	} else {
		return []any{"other"}
	}
}

// Explicit-stack summary builder (records and `or` recurse through frames).
func xaMpatSumEval(p any, allowAdt any, stbl any, kstk any) any {
	hn := xaMpatHn(p)
	if alTruthy(xaMpatIrrefP(p, allowAdt, stbl)) {
		return xaMpatSumCont([]any{"w"}, allowAdt, stbl, kstk)
	} else if (symbolp(p) &&
		(!(p == nil)) &&
		(!(alEq(p, true))) &&
		pairp(xaSbGetVal(alCat("__data_var:", stringDowncase(alStr(p))), stbl)) &&
		(xaStrIn(stringDowncase(alStr(p)), "t", "nil") == nil)) {
		return xaMpatSumCont(
			xaMpatSumNominal(stringDowncase(alStr(p)), nil, allowAdt, stbl),
			allowAdt,
			stbl,
			kstk,
		)
	} else if (alEqual(hn, "") || alEqual(hn, "quote")) {
		return xaMpatSumCont(xaMpatSumAtom(p), allowAdt, stbl, kstk)
	} else if alEqual(hn, "__xa_vec_lit") {
		return xaMpatSumCont([]any{"lit", "vec"}, allowAdt, stbl, kstk)
	} else if (xaProperListP(p) == nil) {
		return xaMpatSumCont([]any{"other"}, allowAdt, stbl, kstk)
	} else if alEqual(hn, "list") {
		return xaMpatSumCont(
			func() any { if (alTail(p) == nil) { return []any{"nil"} }; return []any{"pair", nil} }(),
			allowAdt,
			stbl,
			kstk,
		)
	} else if alEqual(hn, "cons") {
		return xaMpatSumCont([]any{"pair", xaMpatAllIrrefP(alTail(p), allowAdt, stbl)}, allowAdt, stbl, kstk)
	} else if alEqual(hn, "vec") {
		return xaMpatSumCont([]any{"vec"}, allowAdt, stbl, kstk)
	} else if alEqual(hn, ":") {
		pt := xaMpatParseTy(p)
		return xaMpatSumCont(
			[]any{"ty", alTail(pt), xaMpatIrrefP(alHead(pt), allowAdt, stbl)},
			allowAdt,
			stbl,
			kstk,
		)
	} else if alEqual(hn, "record") {
		pr := xaMpatParseRec(p)
		if (alHead(pr) == nil) {
			return xaMpatSumCont([]any{"rec", (!(alTruthy(nth(1, pr)))), nil}, allowAdt, stbl, kstk)
		} else {
			return xaMpatSumEval(
				nth(2, alHead(alHead(pr))),
				allowAdt,
				stbl,
				alCons([]any{"rec", (!(alTruthy(nth(1, pr)))), nil, alHead(pr)}, kstk),
			)
		}
	} else if alEqual(hn, "or") {
		if (alTail(p) == nil) {
			return xaMpatSumCont([]any{"or", nil}, allowAdt, stbl, kstk)
		} else {
			return xaMpatSumEval(nth(1, p), allowAdt, stbl, alCons([]any{"or", nil, alTail(alTail(p))}, kstk))
		}
	} else {
		return xaMpatSumCont(xaMpatSumNominal(hn, alTail(p), allowAdt, stbl), allowAdt, stbl, kstk)
	}
}

// Continuation of `xa-mpat-sum-eval`.
func xaMpatSumCont(val any, allowAdt any, stbl any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		if alEqual(alHead(fr), "or") {
			done := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaMpatSumCont([]any{"or", reverse(done)}, allowAdt, stbl, rem)
			} else {
				return xaMpatSumEval(alHead(todo), allowAdt, stbl, alCons([]any{"or", done, alTail(todo)}, rem))
			}
		} else {
			f := alHead(nth(3, fr))
			done := alCons([]any{alHead(f), nth(1, f), val}, nth(2, fr))
			todo := alTail(nth(3, fr))
			if (todo == nil) {
				return xaMpatSumCont([]any{"rec", nth(1, fr), reverse(done)}, allowAdt, stbl, rem)
			} else {
				return xaMpatSumEval(
					nth(2, alHead(todo)),
					allowAdt,
					stbl,
					alCons([]any{"rec", nth(1, fr), done, todo}, rem),
				)
			}
		}
	}
}

// Summary of a top-level arm pattern.
func xaMpatSummary(p any, allowAdt any, stbl any) any {
	return xaMpatSumEval(p, allowAdt, stbl, nil)
}

// Data type of a top-level variant summary (a variant, or an `or` of variants of one data type), else nil.
func xaMpatSumData(s any) any {
	return xaMpatSumDataLoop([]any{s}, nil)
}

// Worklist of `xa-mpat-sum-data`: every leaf must be a variant summary of the same data type.
func xaMpatSumDataLoop(stk any, d any) any {
	if (stk == nil) {
		return d
	} else if alEqual(alHead(alHead(stk)), "var") {
		if ((d == nil) || alEqual(d, nth(1, alHead(stk)))) {
			return xaMpatSumDataLoop(alTail(stk), nth(1, alHead(stk)))
		} else {
			return nil
		}
	} else if (alEqual(alHead(alHead(stk)), "or") && pairp(nth(1, alHead(stk)))) {
		return xaMpatSumDataLoop(xaAppendFast(nth(1, alHead(stk)), alTail(stk)), d)
	} else {
		return nil
	}
}

// Distinct data types of top-level variant summaries.
func xaMpatSumDatas(sums any, acc any) any {
	if (sums == nil) {
		return reverse(acc)
	} else {
		d := xaMpatSumData(alHead(sums))
		return xaMpatSumDatas(
			alTail(sums),
			func() any { if ((d == nil) || alTruthy(xaMpatMemberEqualP(d, acc))) { return acc }; return alCons(d, acc) }(),
		)
	}
}

// Matrix-view clauses whose top-level summary is a variant arm of data type `d`.
func xaMpatDataScls(mscls any, sums any, d any, acc any) any {
	if (mscls == nil) {
		return reverse(acc)
	} else {
		return xaMpatDataScls(
			alTail(mscls),
			alTail(sums),
			d,
			func() any { if alEqual(xaMpatSumData(alHead(sums)), d) { return alCons(alHead(mscls), acc) }; return acc }(),
		)
	}
}

// Variants of `vmeta` that the unguarded variant arms `dscls` do not cover (Maranget matrix per variant).
func xaMpatMissingVars(vmeta any, drec any, dscls any, stbl any, acc any) any {
	if (vmeta == nil) {
		return reverse(acc)
	} else {
		vent := alHead(vmeta)
		vn := alHead(vent)
		rows := xaMacAdtUngVrows(dscls, vn, nil)
		raw := alTail(assoc(vn, nth(5, drec)))
		types := xaMacMatFieldDomains(nth(3, vent), raw, nth(4, drec), nil, nil)
		ok := alAnd(
			(!(rows == nil)),
			func() any {
				return xaMacMatExhaustLoop([]any{alCons(rows, types)}, stbl)
			},
		)
		return xaMpatMissingVars(
			alTail(vmeta),
			drec,
			dscls,
			stbl,
			func() any { if alTruthy(ok) { return acc }; return alCons(vn, acc) }(),
		)
	}
}

// Variant names of a data type record.
func xaMpatVnames(vmeta any, acc any) any {
	if (vmeta == nil) {
		return reverse(acc)
	} else {
		return xaMpatVnames(alTail(vmeta), alCons(alHead(alHead(vmeta)), acc))
	}
}

// Per data type of the arms: `(data (variants ...) (uncovered-by-variant-arms ...))`.
func xaMpatAdtInfo(datas any, mscls any, sums any, stbl any, acc any) any {
	if (datas == nil) {
		return reverse(acc)
	} else {
		d := alHead(datas)
		drec := xaSbGetVal(alCat("__data_type:", d), stbl)
		vmeta := func() any { if pairp(drec) { return nth(2, drec) }; return nil }()
		dscls := xaMpatDataScls(mscls, sums, d, nil)
		return xaMpatAdtInfo(
			alTail(datas),
			mscls,
			sums,
			stbl,
			alCons([]any{d, xaMpatVnames(vmeta, nil), xaMpatMissingVars(vmeta, drec, dscls, stbl, nil)}, acc),
		)
	}
}

// True for the synthetic wildcard `__xa_msyn` that `if-match` / `when-match` place in their fallback arm.
func xaMpatSynP(p any) any {
	return (symbolp(p) && (!(p == nil)) && alEqual(alStr(p), "__xa_msyn"))
}

// Data type of a top-level variant pattern (a variant, a nullary variant symbol or an `or` of them), else nil.
func xaMpatTopData(p any, stbl any) any {
	hn := func() any {
		if (symbolp(p) && (!(p == nil)) && (!(alEq(p, true)))) {
			return stringDowncase(alStr(p))
		} else if alTruthy(xaMpatRecP(p)) {
			return ""
		} else {
			return xaMpatHn(p)
		}
	}()
	if alEqual(hn, "or") {
		if pairp(alTail(p)) {
			return xaMpatTopData(nth(1, p), stbl)
		} else {
			return nil
		}
	} else if alEqual(hn, "") {
		return nil
	} else {
		vrec := xaSbGetVal(alCat("__data_var:", hn), stbl)
		if pairp(vrec) {
			return nth(0, vrec)
		} else {
			return nil
		}
	}
}

// Top-level alternatives of a clause pattern: the leaves of nested top-level `or` patterns, else the pattern.
func xaMpatTopAlts(stk any, acc any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return reverse(acc)
	} else if (alEqual(xaMpatHn(alHead(stk)), "or") && alTruthy(xaProperListP(alTail(alHead(stk))))) {
		return xaMpatTopAlts(xaAppendFast(alTail(alHead(stk)), alTail(stk)), acc, (n + 1))
	} else {
		return xaMpatTopAlts(alTail(stk), alCons(alHead(stk), acc), (n + 1))
	}
}

// Scans split clauses for the typed-match triggers; returns `(rich-any rich-top nil-arm datas)`.
func xaMpatScanScls(scls any, stbl any, rich any, top any, nilp any, datas any) any {
	if (scls == nil) {
		return []any{rich, top, nilp, datas}
	} else {
		p := alHead(alHead(scls))
		return xaMpatScanAlts(
			alTail(scls),
			stbl,
			alOr(rich, func() any { return xaMpatRichP(p) }),
			top,
			nilp,
			datas,
			xaMpatTopAlts([]any{p}, nil, 0),
		)
	}
}

// Folds the top-level alternatives of one clause into the scan state, then continues with the next clause.
func xaMpatScanAlts(scls any, stbl any, rich any, top any, nilp any, datas any, alts any) any {
	if (alts == nil) {
		return xaMpatScanScls(scls, stbl, rich, top, nilp, datas)
	} else {
		p := alHead(alts)
		d := xaMpatTopData(p, stbl)
		return xaMpatScanAlts(
			scls,
			stbl,
			rich,
			alOr(top, func() any { return alOr(xaMpatRecP(p), func() any { return xaMpatTyP(p) }) }),
			alOr(
				nilp,
				func() any {
					return ((p == nil) || (symbolp(p) && alEqual(stringDowncase(alStr(p)), "nil")))
				},
			),
			func() any { if ((d == nil) || alTruthy(xaMpatMemberEqualP(d, datas))) { return datas }; return alCons(d, datas) }(),
			alTail(alts),
		)
	}
}

// Classifies a match: "typed" (a top-level record or type arm, a `nil` arm beside variants, variants of two
// data types, or variants plus a nested record or type pattern), "rich" (only nested ones), or nil (unchanged).
func xaMpatMatchKind(scls any, stbl any) any {
	sc := xaMpatScanScls(scls, stbl, nil, nil, nil, nil)
	rich := nth(0, sc)
	datas := nth(3, sc)
	if alTruthy(nth(1, sc)) {
		return "typed"
	} else if (alTruthy(nth(2, sc)) && (!(datas == nil))) {
		return "typed"
	} else if (pairp(datas) && pairp(alTail(datas))) {
		return "typed"
	} else if (alTruthy(rich) && (!(datas == nil))) {
		return "typed"
	} else if alTruthy(rich) {
		return "rich"
	} else {
		return nil
	}
}

// Replaces a final synthetic `__xa_msyn` clause head with `_` in raw clauses (for the unchanged expansion).
func xaMpatDesynClauses(clauses any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else if ((alTail(clauses) == nil) &&
		pairp(alHead(clauses)) &&
		alTruthy(xaMpatSynP(alHead(alHead(clauses))))) {
		return reverse(alCons(alCons(alSym("_"), alTail(alHead(clauses))), acc))
	} else {
		return xaMpatDesynClauses(alTail(clauses), alCons(alHead(clauses), acc))
	}
}

// Untyped chain over reversed split clauses: rich arms through the probe compiler, others as before.
func xaMpatRichLoop(rscls any, g any, allowAdt any, stbl any, rinfo any, fcache any, sm any, gid any, acc any) any {
	if (rscls == nil) {
		return alCons(acc, gid)
	} else {
		scl := alHead(rscls)
		pat := nth(0, scl)
		body := xaMacMkProgn(nth(3, scl))
		mr := func() any {
			if alTruthy(xaMpatRichP(pat)) {
				return xaMpatRichArm(
					pat,
					nth(1, scl),
					nth(2, scl),
					body,
					acc,
					[]any{g, nil, allowAdt, stbl, rinfo, fcache, sm},
					gid,
				)
			} else {
				return xaMacMatchClauseOne(pat, nth(1, scl), nth(2, scl), body, g, allowAdt, stbl, gid, acc)
			}
		}()
		_chk := xaMacSbxChk(alHead(mr), stbl)
		return xaMpatRichLoop(alTail(rscls), g, allowAdt, stbl, rinfo, fcache, sm, alTail(mr), alHead(mr))
	}
}

// Summaries of the unguarded arms before each arm (priors), per arm in order (order-independent shared-tail list).
func xaMpatPriors(scls any, sums any, acc any, out any) any {
	if (scls == nil) {
		return reverse(out)
	} else {
		return xaMpatPriors(
			alTail(scls),
			alTail(sums),
			func() any { if alTruthy(nth(1, alHead(scls))) { return acc }; return alCons(alHead(sums), acc) }(),
			alCons(acc, out),
		)
	}
}

// One arm of a typed match. Variant arms read their fields from a gensym narrowed to their data type; a final
// binder arm binds the residual; record and type arms go through the probe compiler.
func xaMpatTypedArm(scl any, sum any, pri any, g any, allowAdt any, stbl any, rinfo any, fcache any, sm any, gid any, next any) any {
	pat := nth(0, scl)
	hasg := nth(1, scl)
	guard := nth(2, scl)
	body := xaMacMkProgn(nth(3, scl))
	d := xaMpatSumData(sum)
	if alTruthy(xaMpatRichP(pat)) {
		return xaMpatRichArm(
			pat,
			hasg,
			guard,
			body,
			next,
			[]any{g, pri, allowAdt, stbl, rinfo, fcache, sm},
			gid,
		)
	} else if (!(d == nil)) {
		gp := xaMacGensym(gid)
		vn := alHead(gp)
		mr := xaMacMatchClauseOne(pat, hasg, guard, body, vn, true, stbl, alTail(gp), next)
		return alCons([]any{
			alSym("let"),
			[]any{[]any{vn, xaMpatMark(g, []any{alSym("__xa_mty"), alSym(d), nil, alSym("variant")})}},
			alHead(mr),
		}, alTail(mr))
	} else if alTruthy(xaMacPatVarSymP(pat, allowAdt, stbl)) {
		b := []any{[]any{pat, xaMpatMark(g, []any{alSym("__xa_mty"), alSym("any"), pri})}}
		return alCons(func() any { if alTruthy(hasg) { return []any{alSym("if"), []any{alSym("let"), b, guard}, []any{alSym("let"), b, body}, next} }; return []any{alSym("let"), b, body} }(), gid)
	} else {
		return xaMacMatchClauseOne(pat, hasg, guard, body, g, allowAdt, stbl, gid, next)
	}
}

// Typed chain over reversed clauses with their summaries and priors (all reversed).
func xaMpatTypedLoop(rscls any, rsums any, rpris any, g any, allowAdt any, stbl any, rinfo any, fcache any, sm any, gid any, acc any) any {
	if (rscls == nil) {
		return alCons(acc, gid)
	} else {
		mr := xaMpatTypedArm(
			alHead(rscls),
			alHead(rsums),
			alHead(rpris),
			g,
			allowAdt,
			stbl,
			rinfo,
			fcache,
			sm,
			gid,
			acc,
		)
		_chk := xaMacSbxChk(alHead(mr), stbl)
		return xaMpatTypedLoop(
			alTail(rscls),
			alTail(rsums),
			alTail(rpris),
			g,
			allowAdt,
			stbl,
			rinfo,
			fcache,
			sm,
			alTail(mr),
			alHead(mr),
		)
	}
}

// Records the field keys of one record pattern into `(fset cnts order)` for multi-arm hoisting.
func xaMpatCountRecFields(fs any, firstP any, fset any, cnts any, order any) any {
	if (fs == nil) {
		return []any{fset, cnts, order}
	} else {
		k := alHead(alHead(fs))
		prev := xaSbGetVal(k, cnts)
		nc := func() any { if (prev == nil) { return 1 }; return (prev + 1) }()
		norder := func() any { if (prev == nil) { return alCons(k, order) }; return order }()
		nfset := func() any { if alTruthy(firstP) { return xaAvlPut(k, true, fset) }; return fset }()
		return xaMpatCountRecFields(alTail(fs), firstP, nfset, xaAvlPut(k, nc, cnts), norder)
	}
}

// Counts top-level field-key occurrences across a consecutive run of `(record ...)` clauses (forward order).
func xaMpatRunKeyStats(scls any, firstP any, fset any, cnts any, order any) any {
	if (scls == nil) {
		return []any{fset, cnts, reverse(order)}
	} else {
		fs := alHead(xaMpatParseRec(nth(0, alHead(scls))))
		st := xaMpatCountRecFields(fs, firstP, fset, cnts, order)
		return xaMpatRunKeyStats(alTail(scls), nil, nth(0, st), nth(1, st), nth(2, st))
	}
}

// Picks up to `lim` repeated keys to hoist: any key probed in >= 2 arms and in the first arm (or >= 3 arms).
func xaMpatSelectHoist(order any, fset any, cnts any, lim any, acc any) any {
	if ((order == nil) || (lim <= 0)) {
		return reverse(acc)
	} else {
		k := alHead(order)
		c := xaSbGetVal(k, cnts)
		if ((c >= 2) && (alTruthy(xaSbHasP(k, fset)) || (c >= 3))) {
			return xaMpatSelectHoist(alTail(order), fset, cnts, (lim - 1), alCons(k, acc))
		} else {
			return xaMpatSelectHoist(alTail(order), fset, cnts, lim, acc)
		}
	}
}

// Allocates hoisted `map-get` temporaries for `keys`; returns `(fcache binds gid)` with binds in forward order.
func xaMpatAllocFcache(keys any, g any, mok any, gid any, fcache any, binds any) any {
	if (keys == nil) {
		return []any{fcache, reverse(binds), gid}
	} else {
		k := alHead(keys)
		gp := xaMacGensym(gid)
		ck := alHead(gp)
		rd := xaMpatMany([]any{alSym("__xa_b_map-get"), g, []any{alSym("quote"), alSym(k)}})
		rhs := func() any { if (mok == nil) { return rd }; return []any{alSym("if"), mok, rd, nil} }()
		return xaMpatAllocFcache(
			alTail(keys),
			g,
			mok,
			alTail(gp),
			xaAvlPut(k, ck, fcache),
			alCons([]any{ck, rhs}, binds),
		)
	}
}

// Splits forward clauses/summaries/priors into chunks: `('rec-run rscls rsums rpris fwd-scls)` for >= 2 consecutive
// top-level `(record ...)` arms, or `('one scl sum pri)` otherwise; returns chunks in reversed order.
func xaMpatChunkArms(scls any, sums any, pris any, rScls any, rSums any, rPris any, acc any) any {
	if (scls == nil) {
		return xaMpatFlushRun(rScls, rSums, rPris, acc)
	} else if alTruthy(xaMpatRecP(nth(0, alHead(scls)))) {
		return xaMpatChunkArms(
			alTail(scls),
			func() any { if (sums == nil) { return nil }; return alTail(sums) }(),
			func() any { if (pris == nil) { return nil }; return alTail(pris) }(),
			alCons(alHead(scls), rScls),
			func() any { if (sums == nil) { return nil }; return alCons(alHead(sums), rSums) }(),
			func() any { if (pris == nil) { return nil }; return alCons(alHead(pris), rPris) }(),
			acc,
		)
	} else {
		acc1 := xaMpatFlushRun(rScls, rSums, rPris, acc)
		return xaMpatChunkArms(
			alTail(scls),
			func() any { if (sums == nil) { return nil }; return alTail(sums) }(),
			func() any { if (pris == nil) { return nil }; return alTail(pris) }(),
			nil,
			nil,
			nil,
			alCons([]any{
				alSym("one"),
				alHead(scls),
				func() any { if (sums == nil) { return nil }; return alHead(sums) }(),
				func() any { if (pris == nil) { return nil }; return alHead(pris) }(),
			}, acc1),
		)
	}
}

// Flushes an accumulated reversed record run onto `acc` (a 1-arm run stays `'one`, >= 2 becomes `'rec-run`).
func xaMpatFlushRun(rScls any, rSums any, rPris any, acc any) any {
	if (rScls == nil) {
		return acc
	} else if (alTail(rScls) == nil) {
		return alCons([]any{
			alSym("one"),
			alHead(rScls),
			func() any { if (rSums == nil) { return nil }; return alHead(rSums) }(),
			func() any { if (rPris == nil) { return nil }; return alHead(rPris) }(),
		}, acc)
	} else {
		return alCons([]any{alSym("rec-run"), rScls, rSums, rPris, reverse(rScls)}, acc)
	}
}

// Compiles one consecutive record-arm run with one hoisted `mapp` test and one hoisted `map-get` per repeated key.
func xaMpatCompileRecRun(ch any, g any, allowAdt any, stbl any, rinfo any, typedP any, gid any, acc any) any {
	rscls := nth(1, ch)
	rsums := nth(2, ch)
	rpris := nth(3, ch)
	st := xaMpatRunKeyStats(nth(4, ch), true, nil, nil, nil)
	hkeys := xaMpatSelectHoist(nth(2, st), nth(0, st), nth(1, st), 8, nil)
	knownRec := (!(rinfo == nil))
	smallAcc := alAnd((!alTruthy(knownRec)), func() any { return xaMpatSmallExprP(acc, 24) })
	mgp := func() any { if (alTruthy(knownRec) || alTruthy(smallAcc)) { return alCons(nil, gid) }; return xaMacGensym(gid) }()
	mok := alHead(mgp)
	fc := xaMpatAllocFcache(hkeys, g, mok, alTail(mgp), nil, nil)
	sm := func() any { if (mok == nil) { return true }; return mok }()
	inner := func() any { if alTruthy(typedP) { return xaMpatTypedLoop(rscls, rsums, rpris, g, allowAdt, stbl, rinfo, nth(0, fc), sm, nth(2, fc), acc) }; return xaMpatRichLoop(rscls, g, allowAdt, stbl, rinfo, nth(0, fc), sm, nth(2, fc), acc) }()
	wrapped := func() any {
		if alTruthy(knownRec) {
			return xaMpatLetStar(nth(1, fc), alHead(inner))
		} else if alTruthy(smallAcc) {
			return []any{
				alSym("if"),
				[]any{alSym("__xa_b_mapp"), g},
				xaMpatLetStar(nth(1, fc), alHead(inner)),
				acc,
			}
		} else {
			return []any{
				alSym("let*"),
				alCons([]any{mok, []any{alSym("__xa_b_mapp"), g}}, nth(1, fc)),
				alHead(inner),
			}
		}
	}()
	_chk := xaMacSbxChk(wrapped, stbl)
	return alCons(wrapped, alTail(inner))
}

// Compiles reversed arm chunks bottom-up, sharing `mapp` and repeated field probes across consecutive record arms.
func xaMpatCompileChunks(rchunks any, g any, allowAdt any, stbl any, rinfo any, typedP any, gid any, acc any) any {
	if (rchunks == nil) {
		return alCons(acc, gid)
	} else {
		ch := alHead(rchunks)
		sm := func() any { if (!(rinfo == nil)) { return true }; return nil }()
		mr := func() any {
			if alEq(alHead(ch), alSym("rec-run")) {
				return xaMpatCompileRecRun(ch, g, allowAdt, stbl, rinfo, typedP, gid, acc)
			} else {
				r1 := func() any {
					if alTruthy(typedP) {
						return xaMpatTypedArm(nth(1, ch), nth(2, ch), nth(3, ch), g, allowAdt, stbl, rinfo, nil, sm, gid, acc)
					} else {
						scl := nth(1, ch)
						pat := nth(0, scl)
						body := xaMacMkProgn(nth(3, scl))
						if alTruthy(xaMpatRichP(pat)) {
							return xaMpatRichArm(
								pat,
								nth(1, scl),
								nth(2, scl),
								body,
								acc,
								[]any{g, nil, allowAdt, stbl, rinfo, nil, sm},
								gid,
							)
						} else {
							return xaMacMatchClauseOne(pat, nth(1, scl), nth(2, scl), body, g, allowAdt, stbl, gid, acc)
						}
					}
				}()
				_chk := xaMacSbxChk(alHead(r1), stbl)
				return r1
			}
		}()
		return xaMpatCompileChunks(alTail(rchunks), g, allowAdt, stbl, rinfo, typedP, alTail(mr), alHead(mr))
	}
}

// Summaries of every clause.
func xaMpatSummaries(scls any, allowAdt any, stbl any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		return xaMpatSummaries(
			alTail(scls),
			allowAdt,
			stbl,
			alCons(xaMpatSummary(alHead(alHead(scls)), allowAdt, stbl), acc),
		)
	}
}

// `(pat summary guarded-p synthetic-p)` per arm for the `__xa_mexh` marker.
func xaMpatMexhArms(scls any, sums any, synidx any, i any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		return xaMpatMexhArms(
			alTail(scls),
			alTail(sums),
			synidx,
			(i + 1),
			alCons([]any{alHead(alHead(scls)), alHead(sums), nth(1, alHead(scls)), alEqual(i, synidx)}, acc),
		)
	}
}

// Index of a final synthetic arm, or -1; and the clauses with its head replaced by `_`.
func xaMpatSynSplit(scls any) any {
	n := xaListLen(scls)
	if ((n > 0) && alTruthy(xaMpatSynP(alHead(nth((n - 1), scls))))) {
		return alCons((n - 1), xaMpatDesynClauses(scls, nil))
	} else {
		return alCons(-1, scls)
	}
}

// Expands a typed or rich match (`kind` from `xa-mpat-match-kind`) over split clauses.
func xaMpatExpandMatch(scrut any, scls0 any, stbl0 any, gid0 any, kind any) any {
	ss := xaMpatSynSplit(scls0)
	scls := alTail(ss)
	_v := xaMpatValidateAll(scls, stbl0)
	view := xaMpatViewScls(scls, "dup", nil)
	adt := xaMacAdtDetect(view, stbl0)
	allowAdt := alOr((!(adt == nil)), func() any { return xaMacHasAnyAdtP(view, stbl0) })
	_dup := xaMacCheckClauseDups(view, allowAdt, stbl0)
	gp := xaMacGensym(gid0)
	g := alHead(gp)
	srt := xaMacScrutRawt(scrut, stbl0)
	rinfo := xaMpatSrtRec(srt)
	stbl := func() any { if (srt == nil) { return stbl0 }; return xaAvlPut(alCat(" ?mvty:", alStr(g)), srt, stbl0) }()
	if alEqual(kind, "rich") {
		rchunks := xaMpatChunkArms(scls, nil, nil, nil, nil, nil, nil)
		cr := xaMpatCompileChunks(rchunks, g, allowAdt, stbl, rinfo, nil, alTail(gp), nil)
		return alCons([]any{alSym("let"), []any{[]any{g, scrut}}, alHead(cr)}, alTail(cr))
	} else {
		sums := xaMpatSummaries(scls, allowAdt, stbl, nil)
		pris := xaMpatPriors(scls, sums, nil, nil)
		rchunks := xaMpatChunkArms(scls, sums, pris, nil, nil, nil, nil)
		cr := xaMpatCompileChunks(
			rchunks,
			g,
			allowAdt,
			stbl,
			rinfo,
			true,
			alTail(gp),
			[]any{alSym("__xa_b_error"), "Match failure"},
		)
		mscls := xaMpatViewScls(scls, "mat", nil)
		info := xaMpatAdtInfo(xaMpatSumDatas(sums, nil), mscls, sums, stbl, nil)
		spec := []any{alSym("__xa_mexh"), g, xaMpatMexhArms(scls, sums, alHead(ss), 0, nil), info}
		return alCons([]any{alSym("let"), []any{[]any{g, scrut}}, xaMpatMark(alHead(cr), spec)}, alTail(cr))
	}
}

// Validates the record and type patterns of every clause.
func xaMpatValidateAll(scls any, stbl any) any {
	if (scls == nil) {
		return true
	} else {
		_v := xaMpatValidateLoop([]any{alCons(alHead(alHead(scls)), nil)}, stbl)
		return xaMpatValidateAll(alTail(scls), stbl)
	}
}

// True for the name of one of the four binding forms (the frontend scan sets its macro-expansion flag for them).
func xaMpatBformNameP(s any) any {
	return xaStrIn(s, "if-some", "when-some", "if-match", "when-match")
}

// True for a symbol usable as a binder: not `nil`, `t`, `_`, a keyword or empty.
func xaMpatVarOkP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return alAnd(
				(!(x == nil)),
				func() any {
					return alAnd(
						(!(alEq(x, true))),
						func() any {
							return func() any {
								s := alStr(x)
								return ((alLen(s) > 0) &&
									(!(alEqual(alAt(s, 0), 58))) &&
									(xaStrIn(stringDowncase(s), "nil", "t", "_") == nil))
							}()
						},
					)
				},
			)
		},
	)
}

// True for a binding entry `(x e)` or `((x T) e)`.
func xaMpatBndOkP(b any) any {
	return alAnd(
		pairp(b),
		func() any {
			return alAnd(
				xaProperListP(b),
				func() any {
					return alAnd(
						alEqual(xaListLen(b), 2),
						func() any {
							return alOr(
								xaMpatVarOkP(alHead(b)),
								func() any {
									return alAnd(
										pairp(alHead(b)),
										func() any {
											return alAnd(
												xaProperListP(alHead(b)),
												func() any {
													return alAnd(alEqual(xaListLen(alHead(b)), 2), func() any { return xaMpatVarOkP(alHead(alHead(b))) })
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

// True when every entry of a binding list is well formed.
func xaMpatBndsOkP(bs any) any {
	if (bs == nil) {
		return true
	} else if (pairp(bs) == nil) {
		return nil
	} else if alTruthy(xaMpatBndOkP(alHead(bs))) {
		return xaMpatBndsOkP(alTail(bs))
	} else {
		return nil
	}
}

// Normalizes the binding spec of `if-some` / `when-some` into a binding list, or raises the shape diagnostic.
func xaMpatSomeBnds(nm any, spec any) any {
	if (pairp(spec) && symbolp(alHead(spec)) && alTruthy(xaMpatBndOkP(spec))) {
		return []any{spec}
	} else if (pairp(spec) && pairp(alHead(spec)) && alTruthy(xaMpatBndsOkP(spec))) {
		return spec
	} else {
		panic(alCat(nm, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
	}
}

// Binder of entry `b` as written (`x` or `(x T)`) bound to `e` in a `let` binding.
func xaMpatBndAs(b any, e any) any {
	return []any{alHead(b), e}
}

// `let` bindings of entries `bs` to gensyms `gs`: every binder reads its gensym through an `__xa_nn` (non-nil)
// marker, which both the generic checker and Pass B's local inferencer type as the non-`nil` part.
func xaMpatSomeBinds(bs any, gs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		return xaMpatSomeBinds(
			alTail(bs),
			alTail(gs),
			alCons(xaMpatBndAs(alHead(bs), xaMpatMark(alHead(gs), []any{alSym("__xa_nn")})), acc),
		)
	}
}

// The `let*` chain of gensyms: g1 = e1, gi = (if (null g{i-1}) nil (let (<b1..b{i-1}>) ei)).
func xaMpatSomeChain(bs any, gs any, done any, dgs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		g := alHead(gs)
		init := func() any {
			if (done == nil) {
				return nth(1, b)
			} else {
				return []any{
					alSym("if"),
					[]any{alSym("__xa_b_null"), alHead(dgs)},
					nil,
					[]any{alSym("let*"), xaMpatSomeBinds(reverse(done), reverse(dgs), nil), nth(1, b)},
				}
			}
		}()
		return xaMpatSomeChain(
			alTail(bs),
			alTail(gs),
			alCons(b, done),
			alCons(g, dgs),
			alCons([]any{g, init}, acc),
		)
	}
}

// Expands `if-some` (and `when-some` via `then`): one `else`, typed binders at every placement.
func xaMpatIfSome(nm any, spec any, then any, else_ any, gid any) any {
	bs := xaMpatSomeBnds(nm, spec)
	gsr := xaMpatGensyms(xaListLen(bs), gid, nil)
	gs := alHead(gsr)
	chain := xaMpatSomeChain(bs, gs, nil, nil, nil)
	last := nth((xaListLen(gs) - 1), gs)
	return alCons([]any{
		alSym("let*"),
		chain,
		[]any{
			alSym("if"),
			[]any{alSym("__xa_b_null"), last},
			else_,
			[]any{alSym("let*"), xaMpatSomeBinds(bs, gs, nil), then},
		},
	}, alTail(gsr))
}

// Rewrites one of the four binding forms into core forms (`let*` / `if` / `match`); returns `(form . gid)`.
func xaMpatBindingForm(hn any, args any, gid any) any {
	n := xaChkPlen(args, 0)
	if alEqual(hn, "if-some") {
		if (n < 2) {
			panic("if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
		} else if (n > 3) {
			panic("if-some: expected at most 1 else expression")
		} else {
			return xaMpatIfSome(
				"if-some",
				alHead(args),
				nth(1, args),
				func() any { if alEqual(n, 3) { return nth(2, args) }; return nil }(),
				gid,
			)
		}
	} else if alEqual(hn, "when-some") {
		if (n < 2) {
			panic("when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
		} else {
			return xaMpatIfSome("when-some", alHead(args), xaMacMkProgn(alTail(args)), nil, gid)
		}
	} else if alEqual(hn, "if-match") {
		if ((n < 3) || (n > 4)) {
			panic("if-match: expected (if-match pattern expr then [else])")
		} else {
			return alCons([]any{
				alSym("match"),
				nth(1, args),
				[]any{alHead(args), nth(2, args)},
				[]any{alSym("__xa_msyn"), func() any { if alEqual(n, 4) { return nth(3, args) }; return nil }()},
			}, gid)
		}
	} else {
		if (n < 3) {
			panic("when-match: expected (when-match pattern expr body ...)")
		} else {
			return alCons([]any{
				alSym("match"),
				nth(1, args),
				[]any{alHead(args), xaMacMkProgn(alTail(alTail(args)))},
				[]any{alSym("__xa_msyn"), nil},
			}, gid)
		}
	}
}

// True when a pattern holds a type or a record pattern (so it may carry slots).
func xaMpatPslotsP(p any) any {
	return xaMpatRichP(p)
}

// Pushes record field items as `(item . "f")` frames, first item on top.
func xaMpatPushItems(ritems any, rem any) any {
	if (ritems == nil) {
		return rem
	} else {
		return xaMpatPushItems(alTail(ritems), alCons(alCons(alHead(ritems), "f"), rem))
	}
}

// Slot of one record field item: a default `("D" e)` (also pushing its binder sub-pattern in full mode), a pun
// `("B" sym)` in full mode, or nil after pushing the field's sub-pattern; returns `(slot . stk)`.
func xaMpatPslotItem(it any, rem any, full any) any {
	if (xaProperListP(it) == nil) {
		return alCons(nil, rem)
	} else if alEqual(xaListLen(it), 4) {
		return alCons([]any{"D", nth(3, it)}, func() any { if alTruthy(full) { return alCons(alCons(nth(2, it), "p"), rem) }; return rem }())
	} else if alEqual(xaListLen(it), 3) {
		return alCons(nil, alCons(alCons(nth(2, it), "p"), rem))
	} else if alEqual(xaListLen(it), 2) {
		return alCons(nil, alCons(alCons(nth(1, it), "p"), rem))
	} else if (alTruthy(full) && alEqual(xaListLen(it), 1) && alTruthy(xaRecKwName(alHead(it)))) {
		return alCons([]any{"B", alSym(alSub(xaRecKwName(alHead(it)), 1, alLen(xaRecKwName(alHead(it)))))}, rem)
	} else {
		return alCons(nil, rem)
	}
}

// Explicit-stack pre-order collection of the type and default slots of a pattern; in `full` mode every maximal
// record-and-type-free sub-pattern is a `("P" p)` slot (not descended) and every pun a `("B" sym)` slot.
func xaMpatPslotsLoop(stk any, acc any, full any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		if alEqual(alTail(top), "f") {
			r := xaMpatPslotItem(alHead(top), rem, full)
			return xaMpatPslotsLoop(
				alTail(r),
				func() any { if (alHead(r) == nil) { return acc }; return alCons(alHead(r), acc) }(),
				full,
			)
		} else {
			p := alHead(top)
			hn := xaMpatHn(p)
			if (alTruthy(full) && (xaMpatRichP(p) == nil)) {
				return xaMpatPslotsLoop(rem, alCons([]any{"P", p}, acc), full)
			} else if (alEqual(hn, "") ||
				alEqual(hn, "quote") ||
				alEqual(hn, "__xa_vec_lit") ||
				(xaProperListP(p) == nil)) {
				return xaMpatPslotsLoop(rem, acc, full)
			} else if alEqual(hn, ":") {
				if alEqual(xaListLen(p), 3) {
					return xaMpatPslotsLoop(alCons(alCons(nth(1, p), "p"), rem), alCons([]any{"T", nth(2, p)}, acc), full)
				} else {
					return xaMpatPslotsLoop(rem, acc, full)
				}
			} else if alEqual(hn, "record") {
				return xaMpatPslotsLoop(xaMpatPushItems(reverse(alTail(p)), rem), acc, full)
			} else {
				return xaMpatPslotsLoop(xaMpatPushKids(reverse(alTail(p)), "p", rem), acc, full)
			}
		}
	}
}

// Type and default slots of a pattern, pre-order.
func xaMpatPslots(p any) any {
	return xaMpatPslotsLoop([]any{alCons(p, "p")}, nil, nil)
}

// Full slots of a pattern (types, defaults, puns and maximal plain sub-patterns), pre-order.
func xaMpatPslotsFull(p any) any {
	return xaMpatPslotsLoop([]any{alCons(p, "p")}, nil, true)
}

// Rebuilds a record field item, taking a new default (and its binder sub-pattern in full mode) or a pun slot in full
// mode from `vals`, or rebuilding its sub-pattern; returns `(item . vals)`.
func xaMpatPfillItem(it any, vals any, full any) any {
	if (xaProperListP(it) == nil) {
		return alCons(it, vals)
	} else if alEqual(xaListLen(it), 4) {
		if alTruthy(full) {
			r := xaMpatPfillEval(nth(2, it), alTail(vals), nil, full)
			return alCons([]any{nth(0, it), nth(1, it), alHead(r), alHead(vals)}, alTail(r))
		} else {
			return alCons([]any{nth(0, it), nth(1, it), nth(2, it), alHead(vals)}, alTail(vals))
		}
	} else if alEqual(xaListLen(it), 3) {
		r := xaMpatPfillEval(nth(2, it), vals, nil, full)
		return alCons([]any{nth(0, it), nth(1, it), alHead(r)}, alTail(r))
	} else if alEqual(xaListLen(it), 2) {
		r := xaMpatPfillEval(nth(1, it), vals, nil, full)
		return alCons([]any{nth(0, it), alHead(r)}, alTail(r))
	} else if (alTruthy(full) && alEqual(xaListLen(it), 1) && alTruthy(xaRecKwName(alHead(it)))) {
		return alCons(it, alTail(vals))
	} else {
		return alCons(it, vals)
	}
}

// Rebuilds record items in order; returns `(items . vals)`.
func xaMpatPfillItems(items any, vals any, acc any, full any) any {
	if (items == nil) {
		return alCons(reverse(acc), vals)
	} else {
		r := xaMpatPfillItem(alHead(items), vals, full)
		return xaMpatPfillItems(alTail(items), alTail(r), alCons(alHead(r), acc), full)
	}
}

// Explicit-stack pattern rebuild consuming new slot values in pre-order; returns `(pattern . vals)`.
func xaMpatPfillEval(p any, vals any, kstk any, full any) any {
	hn := xaMpatHn(p)
	if (alTruthy(full) && (xaMpatRichP(p) == nil)) {
		return xaMpatPfillCont(alHead(vals), alTail(vals), kstk, full)
	} else if (alEqual(hn, "") ||
		alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		(xaProperListP(p) == nil)) {
		return xaMpatPfillCont(p, vals, kstk, full)
	} else if alEqual(hn, ":") {
		if alEqual(xaListLen(p), 3) {
			return xaMpatPfillEval(
				nth(1, p),
				alTail(vals),
				alCons([]any{":", alHead(p), alHead(vals)}, kstk),
				full,
			)
		} else {
			return xaMpatPfillCont(p, vals, kstk, full)
		}
	} else if alEqual(hn, "record") {
		r := xaMpatPfillItems(alTail(p), vals, nil, full)
		return xaMpatPfillCont(alCons(alHead(p), alHead(r)), alTail(r), kstk, full)
	} else if (alTail(p) == nil) {
		return xaMpatPfillCont(p, vals, kstk, full)
	} else {
		return xaMpatPfillEval(
			nth(1, p),
			vals,
			alCons([]any{"l", []any{alHead(p)}, alTail(alTail(p))}, kstk),
			full,
		)
	}
}

// Continuation of `xa-mpat-pfill-eval`.
func xaMpatPfillCont(val any, vals any, kstk any, full any) any {
	if (kstk == nil) {
		return alCons(val, vals)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		if alEqual(alHead(fr), ":") {
			return xaMpatPfillCont([]any{nth(1, fr), val, nth(2, fr)}, vals, rem, full)
		} else {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if pairp(todo) {
				return xaMpatPfillEval(alHead(todo), vals, alCons([]any{"l", ndone, alTail(todo)}, rem), full)
			} else {
				return xaMpatPfillCont(reverse(ndone), vals, rem, full)
			}
		}
	}
}

// Rebuilds pattern `p` with new slot values `vals` (same order as `xa-mpat-pslots`).
func xaMpatPfill(p any, vals any) any {
	return alHead(xaMpatPfillEval(p, vals, nil, nil))
}

// Rebuilds pattern `p` with new full-slot values (same order as `xa-mpat-pslots-full`).
func xaMpatPfillFull(p any, vals any) any {
	return alHead(xaMpatPfillEval(p, vals, nil, true))
}

// Default expressions of a pattern's record fields (pre-order), for walkers that only need the expressions.
func xaMpatDfltExprs(p any) any {
	if (xaMpatPslotsP(p) == nil) {
		return nil
	} else {
		return xaMpatDfltExprsLoop(xaMpatPslots(p), nil)
	}
}

// Keeps the values of `("D" e)` slots.
func xaMpatDfltExprsLoop(slots any, acc any) any {
	if (slots == nil) {
		return reverse(acc)
	} else if alEqual(alHead(alHead(slots)), "D") {
		return xaMpatDfltExprsLoop(alTail(slots), alCons(nth(1, alHead(slots)), acc))
	} else {
		return xaMpatDfltExprsLoop(alTail(slots), acc)
	}
}

// Values of slots, without their tags.
func xaMpatSlotVals(slots any, acc any) any {
	if (slots == nil) {
		return reverse(acc)
	} else {
		return xaMpatSlotVals(alTail(slots), alCons(nth(1, alHead(slots)), acc))
	}
}

// Refined-alias marking for `xa-ref-desugar`: wraps the type of every type pattern that names a refined alias in
// `(__xa_refined T)`, since refined aliases are erased to their base type before the checker sees the pattern.
func xaMpatRefMarkSlots(slots any, rtab any, acc any) any {
	if (slots == nil) {
		return reverse(acc)
	} else {
		s := alHead(slots)
		v := nth(1, s)
		return xaMpatRefMarkSlots(
			alTail(slots),
			rtab,
			alCons(func() any { if (alEqual(alHead(s), "T") && alTruthy(xaMpatNamesRefinedP([]any{v}, rtab))) { return []any{alSym("__xa_refined"), v, formatSexp(v)} }; return v }(), acc),
		)
	}
}

// True when a raw type mentions a refined alias name of `rtab` (outside quotes).
func xaMpatNamesRefinedP(stk any, rtab any) any {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(!(xaAvlGet(stringDowncase(alStr(alHead(stk))), rtab) == nil))) {
		return true
	} else if (pairp(alHead(stk)) && alEqual(xaMpatHn(alHead(stk)), "quote")) {
		return xaMpatNamesRefinedP(alTail(stk), rtab)
	} else if pairp(alHead(stk)) {
		return xaMpatNamesRefinedP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), rtab)
	} else {
		return xaMpatNamesRefinedP(alTail(stk), rtab)
	}
}

// Marks refined-alias pattern types in the clauses of every `match` in `forms` (explicit-stack tree rebuild).
func xaMpatRefMarkEval(e any, rtab any, kstk any) any {
	if (pairp(e) == nil) {
		return xaMpatRefMarkCont(e, rtab, kstk)
	} else if alEqual(xaMpatHn(e), "quote") {
		return xaMpatRefMarkCont(e, rtab, kstk)
	} else if (alEqual(xaMpatHn(e), "match") && pairp(alTail(e)) && alTruthy(xaProperListP(e))) {
		return xaMpatRefMarkEval(
			alCons(alSym("__xa_mrm_match"), alCons(nth(1, e), xaMpatRefMarkCls(alTail(alTail(e)), rtab, nil))),
			rtab,
			kstk,
		)
	} else if (alTruthy(xaStrIn(xaMpatHn(e), "if-match", "when-match")) &&
		pairp(alTail(e)) &&
		alTruthy(xaProperListP(e))) {
		p := nth(1, e)
		return xaMpatRefMarkEval(
			alCons(func() any { if alEqual(xaMpatHn(e), "if-match") { return alSym("__xa_mrm_if_match") }; return alSym("__xa_mrm_when_match") }(), alCons(func() any { if alTruthy(xaMpatPslotsP(p)) { return xaMpatPfill(p, xaMpatRefMarkSlots(xaMpatPslots(p), rtab, nil)) }; return p }(), alTail(alTail(e)))),
			rtab,
			kstk,
		)
	} else {
		return xaMpatRefMarkEval(alHead(e), rtab, alCons([]any{nil, alTail(e)}, kstk))
	}
}

// Continuation of `xa-mpat-ref-mark-eval`; restores the `match` head after its clauses were marked.
func xaMpatRefMarkCont(val any, rtab any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		ndone := alCons(val, nth(0, fr))
		todo := nth(1, fr)
		if pairp(todo) {
			return xaMpatRefMarkEval(alHead(todo), rtab, alCons([]any{ndone, alTail(todo)}, alTail(kstk)))
		} else {
			r := xaRevPrepend(ndone, todo)
			return xaMpatRefMarkCont(xaMpatRefUnsentinel(r), rtab, alTail(kstk))
		}
	}
}

// Restores the head a marking sentinel stands for.
func xaMpatRefUnsentinel(r any) any {
	if alEq(alHead(r), alSym("__xa_mrm_match")) {
		return alCons(alSym("match"), alTail(r))
	} else if alEq(alHead(r), alSym("__xa_mrm_if_match")) {
		return alCons(alSym("if-match"), alTail(r))
	} else if alEq(alHead(r), alSym("__xa_mrm_when_match")) {
		return alCons(alSym("when-match"), alTail(r))
	} else {
		return r
	}
}

// Marks the patterns of match clauses.
func xaMpatRefMarkCls(cls any, rtab any, acc any) any {
	if (pairp(cls) == nil) {
		return xaRevPrepend(acc, cls)
	} else if (pairp(alHead(cls)) && alTruthy(xaMpatPslotsP(alHead(alHead(cls))))) {
		p := alHead(alHead(cls))
		return xaMpatRefMarkCls(
			alTail(cls),
			rtab,
			alCons(alCons(xaMpatPfill(p, xaMpatRefMarkSlots(xaMpatPslots(p), rtab, nil)), alTail(alHead(cls))), acc),
		)
	} else {
		return xaMpatRefMarkCls(alTail(cls), rtab, alCons(alHead(cls), acc))
	}
}

// Entry point used by `xa-ref-desugar` when the unit declares refined aliases; aliases whose bodies mention a
// refined alias (`(type PosRec (record (:x Pos)))`) count as refined too.
func xaMpatRefMark(forms any, rtab any) any {
	if (rtab == nil) {
		return forms
	} else {
		return xaMpatRefMarkEval(forms, xaMpatRefClosure(xaMpatAliasDefs(forms, nil, 0), rtab, 0), nil)
	}
}

// `(name . target)` of every plain or generic `(type Name Target)` / `(type (Name a ...) Target)` alias at top level
// or in a module body.
func xaMpatAliasDefs(stk any, acc any, n any) any {
	if ((stk == nil) || (n > 1000000)) {
		return acc
	} else {
		f := alHead(stk)
		if (pairp(f) &&
			alEqual(xaMpatHn(f), "type") &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f))) &&
			alTruthy(func() any {
				nm := xaDefHdrName(nth(1, f))
				return (symbolp(nm) && (!(nm == nil)))
			}())) {
			return xaMpatAliasDefs(
				alTail(stk),
				alCons(alCons(stringDowncase(alStr(xaDefHdrName(nth(1, f)))), nth(2, f)), acc),
				(n + 1),
			)
		} else if (pairp(f) && alEqual(xaMpatHn(f), "module") && alTruthy(xaProperListP(f))) {
			return xaMpatAliasDefs(xaAppendFast(alTail(f), alTail(stk)), acc, (n + 1))
		} else {
			return xaMpatAliasDefs(alTail(stk), acc, (n + 1))
		}
	}
}

// Fixpoint: adds every alias whose target mentions a refined name until nothing changes.
func xaMpatRefClosure(defs any, rtab any, n any) any {
	r := xaMpatRefClosureStep(defs, rtab, nil)
	if ((alTail(r) == nil) || (n > 256)) {
		return alHead(r)
	} else {
		return xaMpatRefClosure(defs, alHead(r), (n + 1))
	}
}

// One closure pass; returns `(rtab . changed-p)`.
func xaMpatRefClosureStep(defs any, rtab any, changed any) any {
	if (defs == nil) {
		return alCons(rtab, changed)
	} else if ((xaAvlGet(alHead(alHead(defs)), rtab) == nil) &&
		alTruthy(xaMpatNamesRefinedP([]any{alTail(alHead(defs))}, rtab))) {
		return xaMpatRefClosureStep(alTail(defs), xaAvlPut(alHead(alHead(defs)), true, rtab), true)
	} else {
		return xaMpatRefClosureStep(alTail(defs), rtab, changed)
	}
}

