// [Alien pure view (go) | 120 fns, 0 structs | 2 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alValues(xs ...any) []any { return xs }

// Lexicographically compare two strings byte-by-byte for deterministic candidate tie-breaking.
func xafDiscStrCmpLoop(a string, b string, i int64, na int64, nb int64) int64 {
	if ((i >= na) && (i >= nb)) {
		return 0
	} else if (i >= na) {
		return -1
	} else if (i >= nb) {
		return 1
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return -1
		} else if (ca > cb) {
			return 1
		} else {
			return xafDiscStrCmpLoop(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Compare two canonical template strings to guarantee deterministic MDL ranking order.
func xafDiscStrCmp(a string, b string) int64 {
	return xafDiscStrCmpLoop(a, b, 0, alLen(a), alLen(b))
}

// Check that a CLI argument consists solely of ASCII decimal digits.
func xafDiscAllDigitsP(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xafDiscAllDigitsP(s, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Parse a bounded non-negative CLI integer (<= 9 digits, rejecting BigInt overflow).
func xafDiscParseNonnegInt(s any) (any, any) {
	n := alLen(s)
	if ((n > 0) && (n <= 9) && alTruthy(xafDiscAllDigitsP(s, 0, n))) {
		return true, alInt(s)
	} else {
		return nil, 0
	}
}

// Verify that a `--discover-prefix` string contains only printable non-delimiter, non-slash ASCII bytes.
func xafDiscValidPrefixCharsP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c > 32) && (c < 127) && (!alTruthy(xafDelimP(c))) && (!(c == 47))) {
			return xafDiscValidPrefixCharsP(s, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Validate `--discover-prefix` so generated macro names are legal, non-reserved, non-gensym identifiers.
func xafDiscValidPrefixP(pfx any) any {
	n := alLen(pfx)
	if ((n == 0) || (!(alTruthy(xafDiscValidPrefixCharsP(pfx, 0, n))))) {
		return nil
	} else {
		sample := alCat(pfx, "1")
		low := stringDowncase(sample)
		return alAnd(
			(!alTruthy(xafAtomIsNumP(sample))),
			func() any {
				return alAnd(
					xafValidMacroBinderP(low),
					func() any {
						return ((!alTruthy(xafT2ReservedNameP(low))) && (!alTruthy(xafIsGsSymP(low))))
					},
				)
			},
		)
	}
}

// Explicit-stack node counter that stops early once a subtree exceeds the size cap.
func xafDiscNodeCountLoop(stk any, acc any, cap_2 any) any {
	if (stk == nil) {
		return acc
	} else if (acc > cap_2) {
		return acc
	} else {
		nd := alHead(stk)
		rem := alTail(stk)
		k := alAt(nd, 0)
		acc1 := alWrap((acc + 1))
		if alEq(k, alSym("atom")) {
			return xafDiscNodeCountLoop(rem, acc1, cap_2)
		} else if alEq(k, alSym("quote")) {
			return xafDiscNodeCountLoop(alCons(xafItemNode(alAt(nd, 2)), rem), acc1, cap_2)
		} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
			return xafDiscNodeCountLoop(xafPushItemNodes(alAt(nd, 1), rem), acc1, cap_2)
		} else if alEq(k, alSym("dot")) {
			return xafDiscNodeCountLoop(
				alCons(xafItemNode(alAt(nd, 2)), xafPushItemNodes(alAt(nd, 1), rem)),
				acc1,
				cap_2,
			)
		} else {
			return xafDiscNodeCountLoop(rem, acc1, cap_2)
		}
	}
}

// Measure AST node count up to a cap to filter out tiny or oversized discovery sites quickly.
func xafDiscNodeCountCapped(nd any, cap_2 any) any {
	return xafDiscNodeCountLoop([]any{nd}, 0, cap_2)
}

// Strip source spans and trivia from a list of CST items.
func xafDiscStripSpansItems(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		nd2 := xafDiscStripSpans(xafItemNode(alHead(items)))
		return xafDiscStripSpansItems(alTail(items), alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Remove original source spans and comments from a CST node to produce a clean synthetic template.
func xafDiscStripSpans(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return []any{alSym("atom"), alAt(nd, 1), alAt(nd, 2), -1, -1, -1, alAt(nd, 6)}
	} else if alEq(k, alSym("quote")) {
		return []any{
			alSym("quote"),
			alAt(nd, 1),
			xafMkItem(nil, xafDiscStripSpans(xafItemNode(alAt(nd, 2))), ""),
			-1,
			-1,
			-1,
		}
	} else if alEq(k, alSym("list")) {
		return xafMkListNode(xafDiscStripSpansItems(alAt(nd, 1), nil), nil)
	} else if alEq(k, alSym("vec")) {
		return []any{alSym("vec"), xafDiscStripSpansItems(alAt(nd, 1), nil), nil, -1, -1, -1}
	} else if alEq(k, alSym("dot")) {
		return []any{
			alSym("dot"),
			xafDiscStripSpansItems(alAt(nd, 1), nil),
			xafMkItem(nil, xafDiscStripSpans(xafItemNode(alAt(nd, 2))), ""),
			nil,
			-1,
			-1,
			-1,
		}
	} else {
		return nd
	}
}

// Render list items into a canonical single-spaced string for template deduplication.
func xafDiscCanonItems(items any, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := xafDiscCanonStr(xafItemNode(alHead(items)))
		acc2 := func() any { if (acc == nil) { return []any{s} }; return alCons(s, alCons(" ", acc)) }()
		return xafDiscCanonItems(alTail(items), acc2)
	}
}

// Serialize a normalized AST/template into a canonical string key for dedup and tie-breaking.
func xafDiscCanonStr(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return alAt(nd, 1)
	} else if alEq(k, alSym("quote")) {
		return alCat(alAt(nd, 1), xafDiscCanonStr(xafItemNode(alAt(nd, 2))))
	} else if alEq(k, alSym("list")) {
		return alCat("(", xafDiscCanonItems(alAt(nd, 1), nil), ")")
	} else if alEq(k, alSym("vec")) {
		return alCat("#(", xafDiscCanonItems(alAt(nd, 1), nil), ")")
	} else if alEq(k, alSym("dot")) {
		return alCat("(", xafDiscCanonItems(alAt(nd, 1), nil), " . ", xafDiscCanonStr(xafItemNode(alAt(nd, 2))), ")")
	} else {
		return ""
	}
}

// Remove a shadowed symbol from an alpha-renaming map if present.
func xafDiscDelIfHas(m any, k any) any {
	if ((!(k == nil)) && alHas(m, k)) {
		return alDel(m, k)
	} else {
		return m
	}
}

// Check whether a local binder node can be safely alpha-renamed to a fresh `vN#` auto-gensym.
func xafDiscFreshBinderP(nd any, used any) any {
	return alAnd(
		xafIsSymNode(nd),
		func() any {
			return alAnd(
				xafValidMacroBinderP(alAt(nd, 2)),
				func() any {
					return ((!(alTruthy(xafIsCoreSymP(alAt(nd, 2))))) &&
						(!alTruthy(xafIsGsNodeP(nd))) &&
						(!(alHas(used, alAt(nd, 2)))))
				},
			)
		},
	)
}

// Alpha-normalize `lambda`/`bind` parameter lists (renaming binders when scoped discovery is active).
func xafDiscAlphaParams(pitems any, rmap any, used any, gcnt any, acc any) (any, any, any, any) {
	if (pitems == nil) {
		return xafMkListNode(reverse(acc), nil), rmap, used, gcnt
	} else {
		pn := xafItemNode(alHead(pitems))
		nm := xafParamLhsSym(pn)
		if (alHas(rmap, alSym("scoped-binders")) && alTruthy(xafDiscFreshBinderP(pn, used))) {
			gs := alCat("v", alStr(gcnt), "#")
			return xafDiscAlphaParams(
				alTail(pitems),
				alPut(rmap, nm, gs),
				alPut(used, nm, true),
				alWrap((gcnt + 1)),
				alCons(xafMkSymItem(gs), acc),
			)
		} else {
			return xafDiscAlphaParams(
				alTail(pitems),
				xafDiscDelIfHas(rmap, nm),
				used,
				gcnt,
				alCons(xafMkItem(nil, xafDiscStripSpans(pn), ""), acc),
			)
		}
	}
}

// Drop pattern-bound symbols across a list of sub-patterns from the alpha-renaming map.
func xafDiscDelPatVarsItems(items any, rmap any) any {
	if (items == nil) {
		return rmap
	} else {
		return xafDiscDelPatVarsItems(alTail(items), xafDiscDelPatVars(xafItemNode(alHead(items)), rmap))
	}
}

// Remove `match` pattern binders from the alpha-renaming map so inner references stay unrenamed.
func xafDiscDelPatVars(patNd any, rmap any) any {
	k := alAt(patNd, 0)
	if alEq(k, alSym("atom")) {
		if alTruthy(xafIsSymNode(patNd)) {
			low := alAt(patNd, 2)
			if (alEqual(low, "_") || alEqual(low, "nil") || ((alLen(low) > 0) && (alAt(low, 0) == 58))) {
				return rmap
			} else {
				return xafDiscDelIfHas(rmap, low)
			}
		} else {
			return rmap
		}
	} else if alEq(k, alSym("quote")) {
		return rmap
	} else if alEq(k, alSym("vec")) {
		return xafDiscDelPatVarsItems(alAt(patNd, 1), rmap)
	} else if alEq(k, alSym("dot")) {
		return xafDiscDelPatVars(xafItemNode(alAt(patNd, 2)), xafDiscDelPatVarsItems(alAt(patNd, 1), rmap))
	} else if alEq(k, alSym("list")) {
		items := alAt(patNd, 1)
		if (items == nil) {
			return rmap
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				return rmap
			} else if (alEqual(hn, ":") && pairp(alTail(items))) {
				return xafDiscDelPatVars(xafItemNode(alHead(alTail(items))), rmap)
			} else if alEqual(hn, "record") {
				return xafT18DelRecPatVars(alTail(items), rmap)
			} else {
				return xafDiscDelPatVarsItems(alTail(items), rmap)
			}
		}
	} else {
		return rmap
	}
}

// Alpha-rename fresh `let`/`let*` binders to canonical `v0#`, `v1#`, ... auto-gensyms.
func xafDiscAlphaLetBnds(bitems any, outerRmap any, curRmap any, usedOrig any, gcnt any, seqP any, acc any) (any, any, any, any) {
	if (bitems == nil) {
		return reverse(acc), curRmap, usedOrig, gcnt
	} else {
		bi := alHead(bitems)
		bnd := xafItemNode(bi)
		if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
			lhs := xafItemNode(alHead(alAt(bnd, 1)))
			rhs := xafItemNode(alHead(alTail(alAt(bnd, 1))))
			evalRmap := func() any { if alTruthy(seqP) { return curRmap }; return outerRmap }()
			rhs2, u1, g1 := xafDiscAlphaNode(rhs, evalRmap, usedOrig, gcnt)
			if alTruthy(xafDiscFreshBinderP(lhs, u1)) {
				sym := alAt(lhs, 2)
				gs := alCat("v", alStr(g1), "#")
				lhs2 := []any{alSym("atom"), gs, gs, -1, -1, -1, true}
				nbnd := xafMkListNode([]any{xafMkItem(nil, lhs2, ""), xafMkItem(nil, rhs2, "")}, nil)
				return xafDiscAlphaLetBnds(
					alTail(bitems),
					outerRmap,
					alPut(curRmap, sym, gs),
					alPut(u1, sym, true),
					alWrap((g1 + 1)),
					seqP,
					alCons(xafMkItem(nil, nbnd, ""), acc),
				)
			} else {
				nm := xafBndLhsSym(bnd)
				lhs2 := xafDiscStripSpans(lhs)
				nbnd := xafMkListNode([]any{xafMkItem(nil, lhs2, ""), xafMkItem(nil, rhs2, "")}, nil)
				return xafDiscAlphaLetBnds(
					alTail(bitems),
					outerRmap,
					xafDiscDelIfHas(curRmap, nm),
					u1,
					g1,
					seqP,
					alCons(xafMkItem(nil, nbnd, ""), acc),
				)
			}
		} else {
			return xafDiscAlphaLetBnds(
				alTail(bitems),
				outerRmap,
				curRmap,
				usedOrig,
				gcnt,
				seqP,
				alCons(xafMkItem(nil, xafDiscStripSpans(bnd), ""), acc),
			)
		}
	}
}

// Alpha-normalize every item in a list, threading the fresh-gensym counter.
func xafDiscAlphaItems(items any, rmap any, usedOrig any, gcnt any, acc any) (any, any, any) {
	if (items == nil) {
		return reverse(acc), usedOrig, gcnt
	} else {
		nd2, u1, g1 := xafDiscAlphaNode(xafItemNode(alHead(items)), rmap, usedOrig, gcnt)
		return xafDiscAlphaItems(alTail(items), rmap, u1, g1, alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Alpha-normalize `case` clause bodies while preserving literal datum keys verbatim.
func xafDiscAlphaCaseCls(cls any, rmap any, usedOrig any, gcnt any, acc any) (any, any, any) {
	if (cls == nil) {
		return reverse(acc), usedOrig, gcnt
	} else {
		cnd := xafItemNode(alHead(cls))
		if (alEq(alAt(cnd, 0), alSym("list")) && pairp(alAt(cnd, 1))) {
			k2 := xafDiscStripSpans(xafItemNode(alHead(alAt(cnd, 1))))
			b2, u1, g1 := xafDiscAlphaItems(alTail(alAt(cnd, 1)), rmap, usedOrig, gcnt, nil)
			nc := xafMkListNode(alCons(xafMkItem(nil, k2, ""), b2), nil)
			return xafDiscAlphaCaseCls(alTail(cls), rmap, u1, g1, alCons(xafMkItem(nil, nc, ""), acc))
		} else {
			return xafDiscAlphaCaseCls(
				alTail(cls),
				rmap,
				usedOrig,
				gcnt,
				alCons(xafMkItem(nil, xafDiscStripSpans(cnd), ""), acc),
			)
		}
	}
}

// Alpha-normalize `match`/`recv-match` clause guards and bodies while respecting pattern shadowing.
func xafDiscAlphaMatchCls(cls any, rmap any, usedOrig any, gcnt any, acc any) (any, any, any) {
	if (cls == nil) {
		return reverse(acc), usedOrig, gcnt
	} else {
		cnd := xafItemNode(alHead(cls))
		if (alEq(alAt(cnd, 0), alSym("list")) && pairp(alAt(cnd, 1)) && pairp(alTail(alAt(cnd, 1)))) {
			pat := xafItemNode(alHead(alAt(cnd, 1)))
			rmap2 := xafDiscDelPatVars(pat, rmap)
			rest := alTail(alAt(cnd, 1))
			pat2, u0, gc0 := xafT18DiscAlphaPat(pat, rmap, usedOrig, gcnt)
			if (alEqual(xafSymLow(xafItemNode(alHead(rest))), ":when") &&
				pairp(alTail(rest)) &&
				pairp(alTail(alTail(rest)))) {
				g2, u1, gc1 := xafDiscAlphaNode(xafItemNode(alHead(alTail(rest))), rmap2, u0, gc0)
				bd2, u2, gc2 := xafDiscAlphaItems(alTail(alTail(rest)), rmap2, u1, gc1, nil)
				nc := xafMkListNode(
					alCons(xafMkItem(nil, pat2, ""), alCons(xafMkSymItem(":when"), alCons(xafMkItem(nil, g2, ""), bd2))),
					nil,
				)
				return xafDiscAlphaMatchCls(alTail(cls), rmap, u2, gc2, alCons(xafMkItem(nil, nc, ""), acc))
			} else {
				bd2, u1, gc1 := xafDiscAlphaItems(rest, rmap2, u0, gc0, nil)
				nc := xafMkListNode(alCons(xafMkItem(nil, pat2, ""), bd2), nil)
				return xafDiscAlphaMatchCls(alTail(cls), rmap, u1, gc1, alCons(xafMkItem(nil, nc, ""), acc))
			}
		} else {
			return xafDiscAlphaMatchCls(
				alTail(cls),
				rmap,
				usedOrig,
				gcnt,
				alCons(xafMkItem(nil, xafDiscStripSpans(cnd), ""), acc),
			)
		}
	}
}

// Normalize local binders to canonical `vN#` names so structurally identical expressions cluster together.
func xafDiscAlphaNode(nd any, rmap any, usedOrig any, gcnt any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		if (alTruthy(xafIsSymNode(nd)) && alHas(rmap, alAt(nd, 2))) {
			gs := alGet(rmap, alAt(nd, 2))
			return alValues([]any{alSym("atom"), gs, gs, -1, -1, -1, true}, usedOrig, gcnt)
		} else {
			return alValues([]any{alSym("atom"), alAt(nd, 1), alAt(nd, 2), -1, -1, -1, alAt(nd, 6)}, usedOrig, gcnt)
		}
	} else if alEq(k, alSym("quote")) {
		return alValues(xafDiscStripSpans(nd), usedOrig, gcnt)
	} else if alEq(k, alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return alValues(xafMkListNode(nil, nil), usedOrig, gcnt)
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				return alValues(xafDiscStripSpans(nd), usedOrig, gcnt)
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				b2, r2, u1, g1 := xafDiscAlphaLetBnds(
	alAt(xafItemNode(alHead(alTail(items))), 1),
	rmap,
	rmap,
	usedOrig,
	gcnt,
	alEqual(hn, "let*"),
	nil,
)
				bd2, u2, g2 := xafDiscAlphaItems(alTail(alTail(items)), r2, u1, g1, nil)
				return alValues(xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), alCons(xafMkItem(nil, xafMkListNode(b2, nil), ""), bd2)),
					nil,
				), u2, g2)
			} else if (alEqual(hn, "lambda") &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				ps2, rmap2, u1, g1 := xafDiscAlphaParams(alAt(xafItemNode(alHead(alTail(items))), 1), rmap, usedOrig, gcnt, nil)
				lhdr, lbody := xafSkipLambdaHeader(alTail(alTail(items)))
				lhdr2 := xafDiscStripSpansItems(lhdr, nil)
				bd2, u2, g2 := xafDiscAlphaItems(lbody, rmap2, u1, g1, nil)
				return alValues(xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), alCons(xafMkItem(nil, ps2, ""), xafAppend(lhdr2, bd2))),
					nil,
				), u2, g2)
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
				(xafListLen(items) >= 4) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				p2, u1, g1 := xafDiscAlphaNode(xafItemNode(nth(2, items)), rmap, usedOrig, gcnt)
				vs2, rmap2, u2, g2 := xafDiscAlphaParams(alAt(xafItemNode(alHead(alTail(items))), 1), rmap, u1, g1, nil)
				bd2, u3, g3 := xafDiscAlphaItems(alTail(alTail(alTail(items))), rmap2, u2, g2, nil)
				return alValues(xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), alCons(xafMkItem(nil, vs2, ""), alCons(xafMkItem(nil, p2, ""), bd2))),
					nil,
				), u3, g3)
			} else if (alEqual(hn, "case") && (xafListLen(items) >= 2)) {
				k2, u1, g1 := xafDiscAlphaNode(xafItemNode(alHead(alTail(items))), rmap, usedOrig, gcnt)
				c2, u2, g2 := xafDiscAlphaCaseCls(alTail(alTail(items)), rmap, u1, g1, nil)
				return alValues(xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), alCons(xafMkItem(nil, k2, ""), c2)),
					nil,
				), u2, g2)
			} else if (alEqual(hn, "match") && (xafListLen(items) >= 2)) {
				s2, u1, g1 := xafDiscAlphaNode(xafItemNode(alHead(alTail(items))), rmap, usedOrig, gcnt)
				c2, u2, g2 := xafDiscAlphaMatchCls(alTail(alTail(items)), rmap, u1, g1, nil)
				return alValues(xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), alCons(xafMkItem(nil, s2, ""), c2)),
					nil,
				), u2, g2)
			} else if alEqual(hn, "recv-match") {
				c2, u1, g1 := xafDiscAlphaMatchCls(alTail(items), rmap, usedOrig, gcnt, nil)
				return alValues(xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), c2),
					nil,
				), u1, g1)
			} else if (alEqual(hn, "if-some") ||
				alEqual(hn, "when-some") ||
				alEqual(hn, "if-match") ||
				alEqual(hn, "when-match")) {
				return xafT18DiscAlphaForm(hn, items, rmap, usedOrig, gcnt)
			} else {
				xs2, u1, g1 := xafDiscAlphaItems(items, rmap, usedOrig, gcnt, nil)
				return alValues(xafMkListNode(xs2, nil), u1, g1)
			}
		}
	} else {
		return alValues(xafDiscStripSpans(nd), usedOrig, gcnt)
	}
}

// Entry point for alpha-normalizing a candidate site (optionally renaming lambda/bind parameters in scoped mode).
func xafDiscAlphaNorm(nd any, scopedP any) any {
	nd2, _, _ := xafDiscAlphaNode(
	nd,
	func() any { if alTruthy(scopedP) { return alPut(map[any]any{}, alSym("scoped-binders"), true) }; return map[any]any{} }(),
	map[any]any{},
	0,
)
	return nd2
}

// Push reversed items as `'enter` frames onto the discovery DFS stack in source order.
func xafDiscPushRevFrames(ritems any, bound any, fctx any, stk any) any {
	if (ritems == nil) {
		return stk
	} else {
		return xafDiscPushRevFrames(
			alTail(ritems),
			bound,
			fctx,
			alCons([]any{alSym("enter"), xafItemNode(alHead(ritems)), bound, fctx}, stk),
		)
	}
}

// Schedule a list of expression items for left-to-right preorder DFS site extraction.
func xafDiscPushItems(items any, bound any, fctx any, stk any) any {
	return xafDiscPushRevFrames(reverse(items), bound, fctx, stk)
}

// Collect `(rhs . eval-bound)` pairs and the body scope for `let`/`let*`/`par-let` during site extraction.
func xafDiscPrepLetBnds(bitems any, evalBound any, curBound any, seqP any, acc any) (any, any) {
	if (bitems == nil) {
		return reverse(acc), curBound
	} else {
		bnd := xafItemNode(alHead(bitems))
		if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
			lhsIt := alHead(alAt(bnd, 1))
			rhsNd := xafItemNode(alHead(alTail(alAt(bnd, 1))))
			nm := xafBndLhsSym(bnd)
			tag := func() any { if alTruthy(xafLhsIsUniqP(xafItemNode(lhsIt), curBound)) { return alSym("uniq") }; return true }()
			eb := func() any { if alTruthy(seqP) { return curBound }; return evalBound }()
			nb := func() any { if (nm == nil) { return curBound }; return alPut(curBound, nm, tag) }()
			return xafDiscPrepLetBnds(alTail(bitems), evalBound, nb, seqP, alCons(alCons(rhsNd, eb), acc))
		} else {
			return xafDiscPrepLetBnds(alTail(bitems), evalBound, curBound, seqP, acc)
		}
	}
}

// Push reversed `(node . bound)` pairs onto the discovery DFS stack.
func xafDiscPushPairsRev(rpairs any, fctx any, stk any) any {
	if (rpairs == nil) {
		return stk
	} else {
		p := alHead(rpairs)
		return xafDiscPushPairsRev(
			alTail(rpairs),
			fctx,
			alCons([]any{alSym("enter"), alHead(p), alTail(p), fctx}, stk),
		)
	}
}

// Schedule `case` clause body expressions onto the discovery DFS stack.
func xafDiscPushCaseCls(rcls any, bound any, fctx any, stk any) any {
	if (rcls == nil) {
		return stk
	} else {
		cnd := xafItemNode(alHead(rcls))
		if (alEq(alAt(cnd, 0), alSym("list")) && pairp(alAt(cnd, 1))) {
			return xafDiscPushCaseCls(
				alTail(rcls),
				bound,
				fctx,
				xafDiscPushItems(alTail(alAt(cnd, 1)), bound, fctx, stk),
			)
		} else {
			return xafDiscPushCaseCls(alTail(rcls), bound, fctx, stk)
		}
	}
}

// Schedule `match`/`recv-match` clause guards and bodies with pattern variables bound.
func xafDiscPushMatchCls(rcls any, bound any, fctx any, stk any) any {
	if (rcls == nil) {
		return stk
	} else {
		cnd := xafItemNode(alHead(rcls))
		if (alEq(alAt(cnd, 0), alSym("list")) && pairp(alAt(cnd, 1)) && pairp(alTail(alAt(cnd, 1)))) {
			patNd := xafItemNode(alHead(alAt(cnd, 1)))
			b1 := xafBindPatSpecials(patNd, bound)
			b2 := xafBindPatVars(patNd, b1)
			dflts := reverse(xafT18PatDfltItems(patNd, nil))
			rest := alTail(alAt(cnd, 1))
			if (alEqual(xafSymLow(xafItemNode(alHead(rest))), ":when") &&
				pairp(alTail(rest)) &&
				pairp(alTail(alTail(rest)))) {
				__th_1 := stk
				__th_2 := xafDiscPushItems(alTail(alTail(rest)), b2, fctx, __th_1)
				__th_3 := alCons([]any{alSym("enter"), xafItemNode(alHead(alTail(rest))), b2, fctx}, __th_2)
				__th_4 := xafDiscPushItems(dflts, bound, fctx, __th_3)
				return xafDiscPushMatchCls(alTail(rcls), bound, fctx, __th_4)
			} else {
				return xafDiscPushMatchCls(
					alTail(rcls),
					bound,
					fctx,
					xafDiscPushItems(dflts, bound, fctx, xafDiscPushItems(rest, b2, fctx, stk)),
				)
			}
		} else {
			return xafDiscPushMatchCls(alTail(rcls), bound, fctx, stk)
		}
	}
}

// Schedule all test and body expressions of `cond` clauses onto the discovery DFS stack.
func xafDiscPushCondCls(rcls any, bound any, fctx any, stk any) any {
	if (rcls == nil) {
		return stk
	} else {
		cnd := xafItemNode(alHead(rcls))
		if alEq(alAt(cnd, 0), alSym("list")) {
			return xafDiscPushCondCls(alTail(rcls), bound, fctx, xafDiscPushItems(alAt(cnd, 1), bound, fctx, stk))
		} else {
			return xafDiscPushCondCls(alTail(rcls), bound, fctx, stk)
		}
	}
}

// ->> steps: the expander never macro-expands a symbol step head, so never record
// the step node itself as a fold site; only its argument subtrees.
func xafDiscPushThreadSteps(rsteps any, bound any, fctx any, stk any) any {
	if (rsteps == nil) {
		return stk
	} else {
		snd := xafItemNode(alHead(rsteps))
		if (alEq(alAt(snd, 0), alSym("list")) &&
			pairp(alAt(snd, 1)) &&
			alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(snd, 1)))))) {
			return xafDiscPushThreadSteps(
				alTail(rsteps),
				bound,
				fctx,
				xafDiscPushItems(alTail(alAt(snd, 1)), bound, fctx, stk),
			)
		} else if alEq(alAt(snd, 0), alSym("list")) {
			return xafDiscPushThreadSteps(
				alTail(rsteps),
				bound,
				fctx,
				alCons([]any{alSym("enter"), snd, bound, fctx}, stk),
			)
		} else {
			return xafDiscPushThreadSteps(alTail(rsteps), bound, fctx, stk)
		}
	}
}

// Skip non-expression forms, quotes, contracts, defs, trait/impl declarations, and user/Tier-1 macros during discovery site extraction.
func xafDiscSkipFormP(hn any, bound any) any {
	return alOr(
		alEqual(hn, "quote"),
		func() any {
			return alOr(
				alEqual(hn, "quasiquote"),
				func() any {
					return alOr(
						alEqual(hn, "unquote"),
						func() any {
							return alOr(
								alEqual(hn, "unquote-splicing"),
								func() any {
									return alOr(
										alEqual(hn, "defmacro"),
										func() any {
											return alOr(
												alEqual(hn, "__xa_vec_lit"),
												func() any {
													return alOr(
														alEqual(hn, "struct"),
														func() any {
															return alOr(
																alEqual(hn, "defstruct"),
																func() any {
																	return alOr(
																		alEqual(hn, "data"),
																		func() any {
																			return alOr(
																				alEqual(hn, "export"),
																				func() any {
																					return alOr(
																						alEqual(hn, "import"),
																						func() any {
																							return alOr(
																								alEqual(hn, "extern-c"),
																								func() any {
																									return alOr(
																										alEqual(hn, "export-c"),
																										func() any {
																											return alOr(
																												alEqual(hn, "law"),
																												func() any {
																													return alOr(
																														alEqual(hn, "bidi-law"),
																														func() any {
																															return alOr(
																																alEqual(hn, "verify-theorem"),
																																func() any {
																																	return alOr(
																																		alEqual(hn, "requires"),
																																		func() any {
																																			return alOr(
																																				alEqual(hn, "ensures"),
																																				func() any {
																																					return alOr(
																																						alEqual(hn, "decreases"),
																																						func() any {
																																							return alOr(
																																								alEqual(hn, "invariant"),
																																								func() any {
																																									return alOr(
																																										alEqual(hn, "def"),
																																										func() any {
																																											return alOr(
																																												alEqual(hn, "defun"),
																																												func() any {
																																													return alOr(
																																														alEqual(hn, "def-"),
																																														func() any {
																																															return alOr(
																																																alEqual(hn, "defun-local"),
																																																func() any {
																																																	return alOr(
																																																		alAnd(xafTraitImplHeadP(hn), func() any { return (alGet(bound, hn) == nil) }),
																																																		func() any {
																																																			return alOr(xafIsUserMacP(hn, bound), func() any { return xafIsT1ActiveHeadP(hn, bound) })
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
						},
					)
				},
			)
		},
	)
}

// Explicit-stack DFS over expressions inside a file.
// Records raw sites #(file-idx in-id nd bound fctx fn-has-cmts file-has-int) in sites-rev and out-id in out-map[in-id].
func xafDiscWalkLoop(stk any, fileIdx any, fnHasCmts any, fileHasInt any, seq any, sitesRev any, outMap any) (any, any, any) {
	if (stk == nil) {
		return seq, sitesRev, outMap
	} else {
		fr := alHead(stk)
		rem := alTail(stk)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("exit")) {
			return xafDiscWalkLoop(
				rem,
				fileIdx,
				fnHasCmts,
				fileHasInt,
				seq,
				sitesRev,
				alPut(outMap, alAt(fr, 1), seq),
			)
		} else {
			nd := alAt(fr, 1)
			bound := alAt(fr, 2)
			fctx := alAt(fr, 3)
			k := alAt(nd, 0)
			if (!(alEq(k, alSym("list")))) {
				return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, outMap)
			} else {
				items := alAt(nd, 1)
				if (items == nil) {
					return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, outMap)
				} else {
					hd := xafItemNode(alHead(items))
					hn := xafSymLow(hd)
					if alTruthy(xafDiscSkipFormP(hn, bound)) {
						return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, outMap)
					} else {
						inId := alWrap((seq + 1))
						recOk := ((!(hn == nil)) && (!alTruthy(xafT2BadTmplHeadP(hd))))
						sites2 := func() any { if alTruthy(recOk) { return alCons([]any{fileIdx, inId, nd, bound, fctx, fnHasCmts, fileHasInt}, sitesRev) }; return sitesRev }()
						rem1 := alCons([]any{alSym("exit"), inId}, rem)
						stk2 := func() any {
							if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
								(xafListLen(items) >= 3) &&
								alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
								rhsPairs, nb := xafDiscPrepLetBnds(
							alAt(xafItemNode(alHead(alTail(items))), 1),
							bound,
							bound,
							alEqual(hn, "let*"),
							nil,
						)
								s1 := xafDiscPushItems(alTail(alTail(items)), nb, fctx, rem1)
								return xafDiscPushPairsRev(reverse(rhsPairs), fctx, s1)
							} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
								(xafListLen(items) >= 4) &&
								alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
								b2 := xafBindParamsMap(alAt(xafItemNode(alHead(alTail(items))), 1), bound)
								s1 := xafDiscPushItems(alTail(alTail(alTail(items))), b2, fctx, rem1)
								return alCons([]any{alSym("enter"), xafItemNode(nth(2, items)), bound, fctx}, s1)
							} else if (alEqual(hn, "lambda") &&
								(xafListLen(items) >= 3) &&
								alTruthy(xafParamSpecNodeP(xafItemNode(alHead(alTail(items)))))) {
								b2 := xafBindParamSpec(xafItemNode(alHead(alTail(items))), bound)
								_, lbody := xafSkipLambdaHeader(alTail(alTail(items)))
								return xafDiscPushItems(lbody, b2, fctx, rem1)
							} else if (alEqual(hn, "case") && (xafListLen(items) >= 2)) {
								s1 := xafDiscPushCaseCls(reverse(alTail(alTail(items))), bound, fctx, rem1)
								return alCons([]any{alSym("enter"), xafItemNode(alHead(alTail(items))), bound, fctx}, s1)
							} else if (alEqual(hn, "match") && (xafListLen(items) >= 2)) {
								s1 := xafDiscPushMatchCls(reverse(alTail(alTail(items))), bound, fctx, rem1)
								return alCons([]any{alSym("enter"), xafItemNode(alHead(alTail(items))), bound, fctx}, s1)
							} else if alEqual(hn, "recv-match") {
								return xafDiscPushMatchCls(reverse(alTail(items)), bound, fctx, rem1)
							} else if (alEqual(hn, "if-some") ||
								alEqual(hn, "when-some") ||
								alEqual(hn, "if-match") ||
								alEqual(hn, "when-match")) {
								return xafT18DiscPushForm(hn, items, bound, fctx, rem1)
							} else if alEqual(hn, "cond") {
								return xafDiscPushCondCls(reverse(alTail(items)), bound, fctx, rem1)
							} else if (alEqual(hn, "->>") && pairp(alTail(items))) {
								s1 := xafDiscPushThreadSteps(reverse(alTail(alTail(items))), bound, fctx, rem1)
								return alCons([]any{alSym("enter"), xafItemNode(alHead(alTail(items))), bound, fctx}, s1)
							} else {
								return xafDiscPushItems(
									func() any { if (hn == nil) { return items }; return alTail(items) }(),
									bound,
									fctx,
									rem1,
								)
							}
						}()
						return xafDiscWalkLoop(stk2, fileIdx, fnHasCmts, fileHasInt, inId, sites2, outMap)
					}
				}
			}
		}
	}
}

// Attach each site's DFS exit timestamp (`out-id`) for O(1) non-overlapping match skipping.
func xafDiscFinalizeSites(rawSites any, outMap any, acc any) any {
	if (rawSites == nil) {
		return acc
	} else {
		s := alHead(rawSites)
		inId := alAt(s, 1)
		outId := alGet(outMap, inId)
		return xafDiscFinalizeSites(
			alTail(rawSites),
			outMap,
			alCons([]any{
				alAt(s, 0),
				inId,
				func() any { if (outId == nil) { return inId }; return outId }(),
				alAt(s, 2),
				alAt(s, 3),
				alAt(s, 4),
				alAt(s, 5),
				alAt(s, 6),
				0,
			}, acc),
		)
	}
}

// Collect every symbol occurring anywhere in a file so generated macro names never collide.
func xafDiscCollectSymsLoop(stk any, used any) any {
	if (stk == nil) {
		return used
	} else {
		nd := alHead(stk)
		rem := alTail(stk)
		k := alAt(nd, 0)
		if alEq(k, alSym("atom")) {
			if alTruthy(xafIsSymNode(nd)) {
				return xafDiscCollectSymsLoop(rem, alPut(used, alAt(nd, 2), true))
			} else {
				return xafDiscCollectSymsLoop(rem, used)
			}
		} else if alEq(k, alSym("quote")) {
			return xafDiscCollectSymsLoop(alCons(xafItemNode(alAt(nd, 2)), rem), used)
		} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
			return xafDiscCollectSymsLoop(xafPushItemNodes(alAt(nd, 1), rem), used)
		} else if alEq(k, alSym("dot")) {
			return xafDiscCollectSymsLoop(
				xafPushItemNodes(alAt(nd, 1), alCons(xafItemNode(alAt(nd, 2)), rem)),
				used,
			)
		} else {
			return xafDiscCollectSymsLoop(rem, used)
		}
	}
}

// Walk top-level definitions in a file, updating import fold contexts and extracting expression sites from function bodies.
func xafDiscCollectTopForms(items any, bound any, fctx any, mmods any, mexports any, aconf any, fileIdx any, seq any, sitesRev any, outMap any) (any, any, any) {
	if (items == nil) {
		return seq, sitesRev, outMap
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if alEqual(hn, "import") {
				fctx2 := xafApplyImportToFctx(nd, fctx, mmods, mexports, aconf)
				b2 := alPut(bound, "__xaf_fold_ctx__", fctx2)
				return xafDiscCollectTopForms(
					alTail(items),
					b2,
					fctx2,
					mmods,
					mexports,
					aconf,
					fileIdx,
					seq,
					sitesRev,
					outMap,
				)
			} else if (alTruthy(xafDefunHeadP(hn)) &&
				(xafListLen(xs) >= 4) &&
				alTruthy(xafParamSpecNodeP(xafItemNode(nth(2, xs))))) {
				hdrNd := xafItemNode(alHead(alTail(xs)))
				pNd := xafItemNode(nth(2, xs))
				b1 := func() any { if alEq(alAt(hdrNd, 0), alSym("list")) { return alPut(bound, "__xaf_fn_tparams__", xafTypeHdrTparams(hdrNd)) }; return bound }()
				b2 := xafBindParamSpec(pNd, b1)
				fnHasCmts := xafCstHasCmtsP(nd)
				fnHasInt := xafHasInternalSymLoop([]any{nd})
				_, rest1 := xafSkipDefunHeader(alTail(alTail(alTail(xs))))
				_, body := xafSkipDefunContracts(rest1, nil)
				stk0 := xafDiscPushItems(body, b2, fctx, nil)
				seq2, sites2, om2 := xafDiscWalkLoop(stk0, fileIdx, fnHasCmts, fnHasInt, seq, sitesRev, outMap)
				return xafDiscCollectTopForms(
					alTail(items),
					bound,
					fctx,
					mmods,
					mexports,
					aconf,
					fileIdx,
					seq2,
					sites2,
					om2,
				)
			} else {
				return xafDiscCollectTopForms(
					alTail(items),
					bound,
					fctx,
					mmods,
					mexports,
					aconf,
					fileIdx,
					seq,
					sitesRev,
					outMap,
				)
			}
		} else {
			return xafDiscCollectTopForms(
				alTail(items),
				bound,
				fctx,
				mmods,
				mexports,
				aconf,
				fileIdx,
				seq,
				sitesRev,
				outMap,
			)
		}
	}
}

// Parse all input files, extract expression sites with lexical contexts, and collect all used symbol names.
func xafDiscParseAllFiles(srcPairs any, fileIdx any, accSites any, used any) (any, any, any) {
	if (srcPairs == nil) {
		return true, reverse(accSites), used
	} else {
		pair := alHead(srcPairs)
		path := alHead(pair)
		src := alTail(pair)
		ok, items, _ := xafParseCst(src)
		if (ok == nil) {
			return nil, alCat("alien-fmt parse error in ", path, ": ", items), used
		} else {
			hasUq := xafItemsHaveUqOrImpLoop(items, nil)
			initB := func() any { if alTruthy(hasUq) { return alPut(map[any]any{}, "__xaf_uq_file__", true) }; return map[any]any{} }()
			b0, mmods, mexports := xafCollectMacrosWithMods(items, initB)
			fctx0 := xafBuildFoldCtxInit(items, nil, nil)
			aconf := xafCollectAliasConflicts(items, mmods, map[any]any{})
			b1 := alPut(alPut(alPut(alPut(b0, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", alAt(fctx0, 2)), "__xaf_fold_ctx__", fctx0)
			u1 := xafPutStrList(
				mapKeys(alAt(fctx0, 2)),
				xafPutStrList(mapKeys(alAt(fctx0, 3)), xafPutStrList(mapKeys(mmods), used)),
			)
			u2 := xafDiscCollectSymsLoop(xafPushItemNodes(items, nil), u1)
			_, sitesRev, outMap := xafDiscCollectTopForms(items, b1, fctx0, mmods, mexports, aconf, fileIdx, 0, nil, map[any]any{})
			fsites := xafDiscFinalizeSites(sitesRev, outMap, nil)
			acc2 := xafRevAppend(fsites, accSites)
			return xafDiscParseAllFiles(alTail(srcPairs), alWrap((fileIdx + 1)), acc2, u2)
		}
	}
}

// Produce the skeleton token for an atom (preserving gensyms, booleans, keywords, and optionally short literals).
func xafDiscSkelAtom(nd any, exactLitP any) any {
	raw := alAt(nd, 1)
	low := alAt(nd, 2)
	if alTruthy(xafIsGsNodeP(nd)) {
		return low
	} else if (alEqual(low, "nil") || alEqual(low, "t")) {
		return low
	} else if ((alLen(raw) > 0) && (alAt(raw, 0) == 58)) {
		return low
	} else if ((alLen(raw) > 0) && (alAt(raw, 0) == 34)) {
		if (alTruthy(exactLitP) && (alLen(raw) <= 18)) {
			return raw
		} else {
			return "$S"
		}
	} else if alTruthy(xafAtomIsNumP(raw)) {
		if alTruthy(exactLitP) {
			return raw
		} else {
			return "$N"
		}
	} else {
		return "_"
	}
}

// Build the skeleton string for a `let`/`let*` binding header.
func xafDiscSkelLetBnds(bitems any, d any, exactLitP any, maskRhsP any, acc any) any {
	if (bitems == nil) {
		return bytesConcat(reverse(acc))
	} else {
		bnd := xafItemNode(alHead(bitems))
		s := func() any {
			if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
				lhs := xafItemNode(alHead(alAt(bnd, 1)))
				rhs := xafItemNode(alHead(alTail(alAt(bnd, 1))))
				ls := func() any { if alTruthy(xafIsGsNodeP(lhs)) { return alAt(lhs, 2) }; return "_" }()
				rs := func() any { if alTruthy(maskRhsP) { return "_" }; return xafDiscSkel(rhs, alWrap((d - 1)), exactLitP) }()
				return alCat("(", ls, " ", rs, ")")
			} else {
				return "_"
			}
		}()
		acc2 := func() any { if (acc == nil) { return []any{s} }; return alCons(s, alCons(" ", acc)) }()
		return xafDiscSkelLetBnds(alTail(bitems), d, exactLitP, maskRhsP, acc2)
	}
}

// Build the skeleton string for `cond` clauses at a bounded depth.
func xafDiscSkelCondCls(cls any, d any, exactLitP any, acc any) any {
	if (cls == nil) {
		return bytesConcat(reverse(acc))
	} else {
		cnd := xafItemNode(alHead(cls))
		s := func() any { if alEq(alAt(cnd, 0), alSym("list")) { return alCat("(", xafDiscSkelItems(alAt(cnd, 1), alWrap((d - 1)), exactLitP, nil), ")") }; return "_" }()
		acc2 := func() any { if (acc == nil) { return []any{s} }; return alCons(s, alCons(" ", acc)) }()
		return xafDiscSkelCondCls(alTail(cls), d, exactLitP, acc2)
	}
}

// Build the space-separated skeleton string for a sequence of CST items.
func xafDiscSkelItems(items any, d any, exactLitP any, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := xafDiscSkel(xafItemNode(alHead(items)), d, exactLitP)
		acc2 := func() any { if (acc == nil) { return []any{s} }; return alCons(s, alCons(" ", acc)) }()
		return xafDiscSkelItems(alTail(items), d, exactLitP, acc2)
	}
}

// Compute a depth-bounded structural skeleton key to bucket potentially anti-unifiable sites.
func xafDiscSkel(nd any, d any, exactLitP any) any {
	k := alAt(nd, 0)
	if (d <= 0) {
		if alEq(k, alSym("atom")) {
			low := alAt(nd, 2)
			if (alTruthy(xafIsGsNodeP(nd)) || alEqual(low, "nil") || alEqual(low, "t")) {
				return low
			} else {
				return "_"
			}
		} else if (alEq(k, alSym("quote")) && alEqual(alAt(nd, 1), "'")) {
			return "'_"
		} else {
			return "_"
		}
	} else if alEq(k, alSym("atom")) {
		return xafDiscSkelAtom(nd, exactLitP)
	} else if alEq(k, alSym("quote")) {
		if alEqual(alAt(nd, 1), "'") {
			in := xafItemNode(alAt(nd, 2))
			if (alEq(alAt(in, 0), alSym("atom")) && (alTruthy(exactLitP) || (d >= 2))) {
				return alCat("'", alAt(in, 1))
			} else {
				return "'_"
			}
		} else {
			return "_"
		}
	} else if alEq(k, alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return "()"
		} else {
			hd := xafItemNode(alHead(items))
			hn := xafSymLow(hd)
			if alEqual(hn, "quote") {
				if ((xafListLen(items) == 2) && alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("atom"))) {
					return alCat("'", alAt(xafItemNode(alHead(alTail(items))), 1))
				} else {
					return "'_"
				}
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				bs := xafDiscSkelLetBnds(alAt(xafItemNode(alHead(alTail(items))), 1), d, exactLitP, nil, nil)
				bds := xafDiscSkelItems(alTail(alTail(items)), alWrap((d - 1)), exactLitP, nil)
				return alCat("(", hn, " (", bs, ") ", bds, ")")
			} else if (alEqual(hn, "cond") && pairp(alTail(items))) {
				return alCat("(cond ", xafDiscSkelCondCls(alTail(items), d, exactLitP, nil), ")")
			} else {
				hs := func() any { if (hn == nil) { return xafDiscSkel(hd, alWrap((d - 1)), exactLitP) }; return alAt(hd, 1) }()
				as := func() any { if (alTail(items) == nil) { return "" }; return alCat(" ", xafDiscSkelItems(alTail(items), alWrap((d - 1)), exactLitP, nil)) }()
				return alCat("(", hs, as, ")")
			}
		}
	} else {
		return "_"
	}
}

// Coarse skeleton focusing on let-body or first-child/if-guard shape.
func xafDiscSkelCoarse(nd any) any {
	items := alAt(nd, 1)
	hd := xafItemNode(alHead(items))
	hn := xafSymLow(hd)
	n := xafListLen(items)
	if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
		(n >= 3) &&
		alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
		bs := xafDiscSkelLetBnds(alAt(xafItemNode(alHead(alTail(items))), 1), 1, nil, true, nil)
		bds := xafDiscSkelItems(alTail(alTail(items)), 2, nil, nil)
		return alCat("1:(", hn, " (", bs, ") ", bds, ")")
	} else if (alEqual(hn, "if") && (n == 4)) {
		ts := xafDiscSkel(xafItemNode(alHead(alTail(items))), 1, nil)
		s1 := xafDiscSkel(xafItemNode(nth(2, items)), 0, nil)
		s2 := xafDiscSkel(xafItemNode(nth(3, items)), 0, nil)
		return alCat("1:(if ", ts, " ", s1, " ", s2, ")")
	} else if (n >= 2) {
		a0 := xafDiscSkel(xafItemNode(alHead(alTail(items))), 1, nil)
		return alCat("1:(", alAt(hd, 1), "/", alStr(n), " ", a0, ")")
	} else {
		return nil
	}
}

// Compute an extra shallow skeleton key capturing `let`/`let*` shape and `if`-with-nil/t idioms.
func xafDiscSkelExtra(nd any) any {
	items := alAt(nd, 1)
	hd := xafItemNode(alHead(items))
	hn := xafSymLow(hd)
	n := xafListLen(items)
	if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
		(n >= 3) &&
		alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
		bs := xafDiscSkelLetBnds(alAt(xafItemNode(alHead(alTail(items))), 1), 1, nil, true, nil)
		bds := xafDiscSkelItems(alTail(alTail(items)), 1, nil, nil)
		return alCat("4:(", hn, " (", bs, ") ", bds, ")")
	} else if (alEqual(hn, "if") && (n == 4)) {
		s1 := xafDiscSkel(xafItemNode(nth(2, items)), 0, nil)
		s2 := xafDiscSkel(xafItemNode(nth(3, items)), 0, nil)
		if (alEqual(s1, "nil") || alEqual(s2, "nil") || alEqual(s1, "t") || alEqual(s2, "t")) {
			return alCat("4:(if _ ", s1, " ", s2, ")")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Repeated-arg equality-class key for lists with 2..6 args (catches (* e e) etc.).
// Find the earliest index of a structurally equal argument to assign repetition equivalence classes.
func xafDiscFindEqArg(nd any, seen any, idx any) any {
	if (seen == nil) {
		return -1
	} else if alTruthy(xafNodeStructEq(nd, alHead(seen))) {
		return idx
	} else {
		return xafDiscFindEqArg(nd, alTail(seen), alWrap((idx + 1)))
	}
}

// Encode repeated-argument positions (e.g., `0,0`) for calls with 2-6 arguments, or nil if none repeat.
func xafDiscRepClasses(args any, seen any, nextC any, hasDup any, acc any) any {
	if (args == nil) {
		if alTruthy(hasDup) {
			return bytesConcat(reverse(acc))
		} else {
			return nil
		}
	} else {
		nd := xafItemNode(alHead(args))
		found := xafDiscFindEqArg(nd, seen, 0)
		sep := func() any { if (acc == nil) { return "" }; return "," }()
		if (found >= 0) {
			return xafDiscRepClasses(alTail(args), seen, nextC, true, alCons(alCat(sep, alStr(found)), acc))
		} else {
			return xafDiscRepClasses(
				alTail(args),
				xafAppend(seen, []any{nd}),
				alWrap((nextC + 1)),
				hasDup,
				alCons(alCat(sep, alStr(nextC)), acc),
			)
		}
	}
}

// Build a repeated-argument bucket key (catching patterns like `(* e e)` across distinct subtrees).
func xafDiscSkelRep(nd any) any {
	items := alAt(nd, 1)
	n := xafListLen(items)
	if ((n >= 3) && (n <= 7)) {
		cls := xafDiscRepClasses(alTail(items), nil, 0, nil, nil)
		if (cls == nil) {
			return nil
		} else {
			return alCat("R:", alAt(xafItemNode(alHead(items)), 1), "/", alStr(n), ":", cls)
		}
	} else {
		return nil
	}
}

// Insert an expression instance into a skeleton bucket while preserving first-seen key order.
func xafDiscAddBucket(bmap any, bkeys any, key any, inst any) any {
	if (key == nil) {
		return alValues(bmap, bkeys)
	} else if alHas(bmap, key) {
		return alValues(alPut(bmap, key, alCons(inst, alGet(bmap, key))), bkeys)
	} else {
		return alValues(alPut(bmap, key, []any{inst}), alCons(key, bkeys))
	}
}

// Build a `head#arity` index key to narrow whole-program match counting to compatible sites.
func xafDiscHeadArityKey(nd any) any {
	items := alAt(nd, 1)
	hn := xafSymLow(xafItemNode(alHead(items)))
	return alCat(hn, "#", alStr(xafListLen(items)))
}

// Reverse each accumulated candidate-site list into source order and prepend its count for O(1) bucket pruning during discovery.
func xafDiscFinalizeSiteIdx(ks any, siteIdx any) any {
	if (ks == nil) {
		return siteIdx
	} else {
		k := alHead(ks)
		rs := alGet(siteIdx, k)
		fs := reverse(rs)
		return xafDiscFinalizeSiteIdx(alTail(ks), alPut(siteIdx, k, alCons(xafListLen(fs), fs)))
	}
}

// Secondary exact index key for sites whose child-1 is a non-empty list with symbol head or an atom.
func xafDiscSiteSubkey(hak any, nd any) any {
	its := alAt(nd, 1)
	if (!pairp(alTail(its))) {
		return nil
	} else {
		c1 := xafItemNode(alHead(alTail(its)))
		k := alAt(c1, 0)
		if alEq(k, alSym("atom")) {
			return alCat(hak, ":A:", alAt(c1, 2))
		} else if (alEq(k, alSym("list")) && pairp(alAt(c1, 1))) {
			hd := xafItemNode(alHead(alAt(c1, 1)))
			if alTruthy(xafIsSymNode(hd)) {
				return alCat(hak, ":L:", alStr(xafListLen(alAt(c1, 1))), ":", alAt(hd, 2))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Index extracted sites by `head#arity` and assign medium-sized sites to multi-depth skeleton buckets.
func xafDiscIndexSites(sites any, scopedP any, siteIdx any, bmap any, bkeys any) (any, any, any) {
	if (sites == nil) {
		return xafDiscFinalizeSiteIdx(mapKeys(siteIdx), siteIdx), bmap, reverse(bkeys)
	} else {
		s := alHead(sites)
		nd := alAt(s, 3)
		bound := alAt(s, 4)
		fctx := alAt(s, 5)
		sz := xafDiscNodeCountCapped(nd, 81)
		s2 := func() any { if (sz <= 80) { return []any{alAt(s, 0), alAt(s, 1), alAt(s, 2), nd, bound, fctx, alAt(s, 6), alAt(s, 7), sz} }; return s }()
		hak := xafDiscHeadArityKey(nd)
		siteIdx1 := alPut(siteIdx, hak, alCons(s2, alMapGetOr(siteIdx, hak, nil)))
		subk := xafDiscSiteSubkey(hak, nd)
		siteIdx2 := func() any { if (subk == nil) { return siteIdx1 }; return alPut(siteIdx1, subk, alCons(s2, alMapGetOr(siteIdx1, subk, nil))) }()
		if ((sz < 5) || (sz > 80)) {
			return xafDiscIndexSites(alTail(sites), scopedP, siteIdx2, bmap, bkeys)
		} else {
			anorm := xafDiscAlphaNorm(nd, scopedP)
			inst := []any{anorm, bound, fctx}
			k1 := xafDiscSkelCoarse(anorm)
			k2 := alCat("2:", xafDiscSkel(anorm, 2, nil))
			k3 := alCat("3:", xafDiscSkel(anorm, 3, true))
			k4 := xafDiscSkelExtra(anorm)
			kr := xafDiscSkelRep(anorm)
			bm1, bk1 := xafDiscAddBucket(bmap, bkeys, k1, inst)
			bm2, bk2 := xafDiscAddBucket(bm1, bk1, k2, inst)
			bm3, bk3 := xafDiscAddBucket(bm2, bk2, k3, inst)
			bm4, bk4 := xafDiscAddBucket(bm3, bk3, k4, inst)
			bm5, bk5 := xafDiscAddBucket(bm4, bk4, kr, inst)
			return xafDiscIndexSites(alTail(sites), scopedP, siteIdx2, bm5, bk5)
		}
	}
}

// Compare two item lists for exact raw-text and structure equality during LGG computation.
func xafDiscExactEqList(xs any, ys any) any {
	if ((xs == nil) && (ys == nil)) {
		return true
	} else if ((xs == nil) || (ys == nil)) {
		return nil
	} else if alTruthy(xafDiscExactEq(xafItemNode(alHead(xs)), xafItemNode(alHead(ys)))) {
		return xafDiscExactEqList(alTail(xs), alTail(ys))
	} else {
		return nil
	}
}

// Compare two CST nodes for exact raw-text and tag equality (stricter than case-insensitive structural equality).
func xafDiscExactEq(a any, b any) any {
	ka := alAt(a, 0)
	kb := alAt(b, 0)
	if (!(alEq(ka, kb))) {
		return nil
	} else if alEq(ka, alSym("atom")) {
		return (alEq(xafIsSymNode(a), xafIsSymNode(b)) && alEqual(alAt(a, 1), alAt(b, 1)))
	} else if alEq(ka, alSym("quote")) {
		return alAnd(
			alEqual(alAt(a, 1), alAt(b, 1)),
			func() any {
				return xafDiscExactEq(xafItemNode(alAt(a, 2)), xafItemNode(alAt(b, 2)))
			},
		)
	} else if (alEq(ka, alSym("list")) || alEq(ka, alSym("vec"))) {
		return xafDiscExactEqList(alAt(a, 1), alAt(b, 1))
	} else if alEq(ka, alSym("dot")) {
		return alAnd(
			xafDiscExactEqList(alAt(a, 1), alAt(b, 1)),
			func() any {
				return xafDiscExactEq(xafItemNode(alAt(a, 2)), xafItemNode(alAt(b, 2)))
			},
		)
	} else {
		return nil
	}
}

// Check whether a generalized LGG node is a placeholder `hole`.
func xafDiscIsHoleP(nd any) any {
	return alEq(alAt(nd, 0), alSym("hole"))
}

// Identify AST nodes (vectors, dotted pairs, quotes/unquotes) that cannot appear literally inside a template.
func xafDiscNonTmplNodeP(nd any) any {
	k := alAt(nd, 0)
	return alOr(
		alEq(k, alSym("vec")),
		func() any {
			return alOr(
				alEq(k, alSym("dot")),
				func() any {
					return alOr(
						xafIsAnyQqP(nd),
						func() any {
							return alOr(
								xafIsUnqSpliceP(nd),
								func() any {
									return ((!(xafUnqInner(nd) == nil)) ||
										(alEq(k, alSym("quote")) &&
											(!(alEqual(alAt(nd, 1), "'") && alTruthy(xafT2QuoteLiteralOkP(nd))))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Sanitize a list of CST items by replacing non-template nodes with holes.
func xafDiscSanitizeItems(items any, hcnt any, acc any) (any, any) {
	if (items == nil) {
		return reverse(acc), hcnt
	} else {
		nd2, hc2 := xafDiscSanitizeInit(xafItemNode(alHead(items)), hcnt)
		return xafDiscSanitizeItems(alTail(items), hc2, alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Sanitize `let`/`let*` bindings before starting LGG folding, failing on non-template LHS nodes.
func xafDiscSanitizeLetBnds(bitems any, hcnt any, acc any) (any, any, any) {
	if (bitems == nil) {
		return true, reverse(acc), hcnt
	} else {
		bnd := xafItemNode(alHead(bitems))
		if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
			lhs := xafItemNode(alHead(alAt(bnd, 1)))
			rhs := xafItemNode(alHead(alTail(alAt(bnd, 1))))
			if alTruthy(xafDiscNonTmplNodeP(lhs)) {
				return nil, nil, hcnt
			} else {
				rhs2, hc2 := xafDiscSanitizeInit(rhs, hcnt)
				nb := xafMkListNode([]any{xafMkItem(nil, xafDiscStripSpans(lhs), ""), xafMkItem(nil, rhs2, "")}, nil)
				return xafDiscSanitizeLetBnds(alTail(bitems), hc2, alCons(xafMkItem(nil, nb, ""), acc))
			}
		} else {
			return nil, nil, hcnt
		}
	}
}

// Convert a bucket's first instance into an initial LGG template with non-template subtrees replaced by holes.
func xafDiscSanitizeInit(nd any, hcnt any) any {
	if alTruthy(xafDiscNonTmplNodeP(nd)) {
		return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
	} else if alEq(alAt(nd, 0), alSym("atom")) {
		return alValues([]any{alSym("atom"), alAt(nd, 1), alAt(nd, 2), -1, -1, -1, alAt(nd, 6)}, hcnt)
	} else if alEq(alAt(nd, 0), alSym("quote")) {
		return alValues(xafDiscStripSpans(nd), hcnt)
	} else if alEq(alAt(nd, 0), alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return alValues(xafMkListNode(nil, nil), hcnt)
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				if ((xafListLen(items) == 2) && alTruthy(xafT2QuoteLiteralOkP(xafItemNode(alHead(alTail(items)))))) {
					return alValues(xafDiscStripSpans(nd), hcnt)
				} else {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				}
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				okb, b2, hc1 := xafDiscSanitizeLetBnds(alAt(xafItemNode(alHead(alTail(items))), 1), hcnt, nil)
				if (okb == nil) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					bd2, hc2 := xafDiscSanitizeItems(alTail(alTail(items)), hc1, nil)
					return alValues(xafMkListNode(
						alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), alCons(xafMkItem(nil, xafMkListNode(b2, nil), ""), bd2)),
						nil,
					), hc2)
				}
			} else {
				xs2, hc1 := xafDiscSanitizeItems(items, hcnt, nil)
				return alValues(xafMkListNode(xs2, nil), hc1)
			}
		}
	} else {
		return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
	}
}

// Compute pairwise LGG across two equal-length item lists, aborting if holes exceed 16.
func xafDiscLggItems(aitems any, bitems any, hcnt any, acc any) any {
	if (hcnt > 16) {
		return alValues(nil, nil, hcnt)
	} else if ((aitems == nil) && (bitems == nil)) {
		return alValues(true, reverse(acc), hcnt)
	} else if ((aitems == nil) || (bitems == nil)) {
		return alValues(nil, nil, hcnt)
	} else {
		n2, hc2 := xafDiscLggPair(xafItemNode(alHead(aitems)), xafItemNode(alHead(bitems)), hcnt)
		if (hc2 > 16) {
			return alValues(nil, nil, hc2)
		} else {
			return xafDiscLggItems(alTail(aitems), alTail(bitems), hc2, alCons(xafMkItem(nil, n2, ""), acc))
		}
	}
}

// Compute pairwise LGG across `let`/`let*` bindings, requiring identical binder symbols on the LHS.
func xafDiscLggLetBnds(aitems any, bitems any, hcnt any, acc any) any {
	if (hcnt > 16) {
		return alValues(nil, nil, hcnt)
	} else if ((aitems == nil) && (bitems == nil)) {
		return alValues(true, reverse(acc), hcnt)
	} else if ((aitems == nil) || (bitems == nil)) {
		return alValues(nil, nil, hcnt)
	} else {
		ab := xafItemNode(alHead(aitems))
		bb := xafItemNode(alHead(bitems))
		if ((!(alEq(alAt(ab, 0), alSym("list")))) ||
			(!(alEq(alAt(bb, 0), alSym("list")))) ||
			(!(xafListLen(alAt(ab, 1)) == 2)) ||
			(!(xafListLen(alAt(bb, 1)) == 2))) {
			return alValues(nil, nil, hcnt)
		} else {
			alhs := xafItemNode(alHead(alAt(ab, 1)))
			arhs := xafItemNode(alHead(alTail(alAt(ab, 1))))
			blhs := xafItemNode(alHead(alAt(bb, 1)))
			brhs := xafItemNode(alHead(alTail(alAt(bb, 1))))
			if (!(alEq(alAt(alhs, 0), alSym("atom")) &&
				alEq(alAt(blhs, 0), alSym("atom")) &&
				alEq(xafIsSymNode(alhs), xafIsSymNode(blhs)) &&
				alEqual(alAt(alhs, 1), alAt(blhs, 1)))) {
				return alValues(nil, nil, hcnt)
			} else {
				rhs2, hc2 := xafDiscLggPair(arhs, brhs, hcnt)
				if (hc2 > 16) {
					return alValues(nil, nil, hc2)
				} else {
					nb := xafMkListNode(
						[]any{
							xafMkItem(
								nil,
								[]any{alSym("atom"), alAt(alhs, 1), alAt(alhs, 2), -1, -1, -1, alAt(alhs, 6)},
								"",
							),
							xafMkItem(nil, rhs2, ""),
						},
						nil,
					)
					return xafDiscLggLetBnds(alTail(aitems), alTail(bitems), hc2, alCons(xafMkItem(nil, nb, ""), acc))
				}
			}
		}
	}
}

// Compute pairwise LGG across `cond` clauses of matching length.
func xafDiscLggCondCls(acls any, bcls any, hcnt any, acc any) any {
	if (hcnt > 16) {
		return alValues(nil, nil, hcnt)
	} else if ((acls == nil) && (bcls == nil)) {
		return alValues(true, reverse(acc), hcnt)
	} else if ((acls == nil) || (bcls == nil)) {
		return alValues(nil, nil, hcnt)
	} else {
		ac := xafItemNode(alHead(acls))
		bc := xafItemNode(alHead(bcls))
		if ((!(alEq(alAt(ac, 0), alSym("list")))) ||
			(!(alEq(alAt(bc, 0), alSym("list")))) ||
			(!(xafListLen(alAt(ac, 1)) == xafListLen(alAt(bc, 1))))) {
			return alValues(nil, nil, hcnt)
		} else {
			okc, xs2, hc2 := xafDiscLggItems(alAt(ac, 1), alAt(bc, 1), hcnt, nil)
			if (okc == nil) {
				return alValues(nil, nil, hc2)
			} else {
				return xafDiscLggCondCls(
					alTail(acls),
					alTail(bcls),
					hc2,
					alCons(xafMkItem(nil, xafMkListNode(xs2, nil), ""), acc),
				)
			}
		}
	}
}

// Compute pairwise LGG across `case` clauses, requiring identical datum keys.
func xafDiscLggCaseCls(acls any, bcls any, hcnt any, acc any) any {
	if (hcnt > 16) {
		return alValues(nil, nil, hcnt)
	} else if ((acls == nil) && (bcls == nil)) {
		return alValues(true, reverse(acc), hcnt)
	} else if ((acls == nil) || (bcls == nil)) {
		return alValues(nil, nil, hcnt)
	} else {
		ac := xafItemNode(alHead(acls))
		bc := xafItemNode(alHead(bcls))
		if ((!(alEq(alAt(ac, 0), alSym("list")))) ||
			(!(alEq(alAt(bc, 0), alSym("list")))) ||
			(!(xafListLen(alAt(ac, 1)) == xafListLen(alAt(bc, 1)))) ||
			(alAt(ac, 1) == nil) ||
			(!(alTruthy(xafDiscExactEq(xafItemNode(alHead(alAt(ac, 1))), xafItemNode(alHead(alAt(bc, 1)))))))) {
			return alValues(nil, nil, hcnt)
		} else {
			okb, b2, hc2 := xafDiscLggItems(alTail(alAt(ac, 1)), alTail(alAt(bc, 1)), hcnt, nil)
			if (okb == nil) {
				return alValues(nil, nil, hc2)
			} else {
				nc := xafMkListNode(alCons(alHead(alAt(ac, 1)), b2), nil)
				return xafDiscLggCaseCls(alTail(acls), alTail(bcls), hc2, alCons(xafMkItem(nil, nc, ""), acc))
			}
		}
	}
}

// Compute Plotkin's least general generalization (anti-unification) of two AST nodes with a 16-hole cap.
func xafDiscLggPair(a any, b any, hcnt any) any {
	if alTruthy(xafDiscIsHoleP(a)) {
		return alValues(a, hcnt)
	} else if (alTruthy(xafDiscNonTmplNodeP(a)) || alTruthy(xafDiscNonTmplNodeP(b))) {
		return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
	} else if (!(alEq(alAt(a, 0), alAt(b, 0)))) {
		return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
	} else if alEq(alAt(a, 0), alSym("atom")) {
		if (alEq(xafIsSymNode(a), xafIsSymNode(b)) && alEqual(alAt(a, 1), alAt(b, 1))) {
			return alValues([]any{alSym("atom"), alAt(a, 1), alAt(a, 2), -1, -1, -1, alAt(a, 6)}, hcnt)
		} else {
			return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
		}
	} else if alEq(alAt(a, 0), alSym("quote")) {
		if (alEqual(alAt(a, 1), "'") &&
			alEqual(alAt(b, 1), "'") &&
			alTruthy(xafT2QuoteLiteralOkP(a)) &&
			alTruthy(xafDiscExactEq(a, b))) {
			return alValues(xafDiscStripSpans(a), hcnt)
		} else {
			return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
		}
	} else if alEq(alAt(a, 0), alSym("list")) {
		aitems := alAt(a, 1)
		bitems := alAt(b, 1)
		if ((aitems == nil) && (bitems == nil)) {
			return alValues(xafMkListNode(nil, nil), hcnt)
		} else if ((aitems == nil) || (bitems == nil) || (!(xafListLen(aitems) == xafListLen(bitems)))) {
			return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
		} else {
			ahd := xafItemNode(alHead(aitems))
			bhd := xafItemNode(alHead(bitems))
			ahn := xafSymLow(ahd)
			bhn := xafSymLow(bhd)
			if ((ahn == nil) || (bhn == nil) || (!(alEqual(alAt(ahd, 1), alAt(bhd, 1))))) {
				return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
			} else if alEqual(ahn, "quote") {
				if ((xafListLen(aitems) == 2) &&
					alTruthy(xafT2QuoteLiteralOkP(xafItemNode(alHead(alTail(aitems))))) &&
					alTruthy(xafDiscExactEq(a, b))) {
					return alValues(xafDiscStripSpans(a), hcnt)
				} else {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				}
			} else if ((alEqual(ahn, "let") || alEqual(ahn, "let*") || alEqual(ahn, "par-let")) &&
				(xafListLen(aitems) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(aitems))), 0), alSym("list")) &&
				alEq(alAt(xafItemNode(alHead(alTail(bitems))), 0), alSym("list"))) {
				okb, b2, hc1 := xafDiscLggLetBnds(
	alAt(xafItemNode(alHead(alTail(aitems))), 1),
	alAt(xafItemNode(alHead(alTail(bitems))), 1),
	hcnt,
	nil,
)
				if (okb == nil) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					okbd, bd2, hc2 := xafDiscLggItems(alTail(alTail(aitems)), alTail(alTail(bitems)), hc1, nil)
					if (okbd == nil) {
						return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
					} else {
						return alValues(xafMkListNode(
							alCons(xafMkItem(nil, []any{alSym("atom"), alAt(ahd, 1), ahn, -1, -1, -1, true}, ""), alCons(xafMkItem(nil, xafMkListNode(b2, nil), ""), bd2)),
							nil,
						), hc2)
					}
				}
			} else if (alEqual(ahn, "cond") && pairp(alTail(aitems))) {
				okc, c2, hc1 := xafDiscLggCondCls(alTail(aitems), alTail(bitems), hcnt, nil)
				if (okc == nil) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					return alValues(xafMkListNode(
						alCons(xafMkItem(nil, []any{alSym("atom"), alAt(ahd, 1), ahn, -1, -1, -1, true}, ""), c2),
						nil,
					), hc1)
				}
			} else if (alEqual(ahn, "lambda") &&
				(xafListLen(aitems) >= 3) &&
				alTruthy(xafDiscExactEq(xafItemNode(alHead(alTail(aitems))), xafItemNode(alHead(alTail(bitems)))))) {
				lhdrA, lbodyA := xafSkipLambdaHeader(alTail(alTail(aitems)))
				lhdrB, lbodyB := xafSkipLambdaHeader(alTail(alTail(bitems)))
				if (!(alTruthy(xafDiscExactEqList(lhdrA, lhdrB)))) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					okbd, bd2, hc1 := xafDiscLggItems(lbodyA, lbodyB, hcnt, nil)
					if (okbd == nil) {
						return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
					} else {
						return alValues(xafMkListNode(
							alCons(xafMkItem(nil, []any{alSym("atom"), alAt(ahd, 1), ahn, -1, -1, -1, true}, ""), alCons(alHead(alTail(aitems)), xafAppend(lhdrA, bd2))),
							nil,
						), hc1)
					}
				}
			} else if ((alEqual(ahn, "mv-let") || alEqual(ahn, "bind")) &&
				(xafListLen(aitems) >= 4) &&
				alTruthy(xafDiscExactEq(xafItemNode(alHead(alTail(aitems))), xafItemNode(alHead(alTail(bitems)))))) {
				p2, hc1 := xafDiscLggPair(xafItemNode(nth(2, aitems)), xafItemNode(nth(2, bitems)), hcnt)
				if (hc1 > 16) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					okbd, bd2, hc2 := xafDiscLggItems(alTail(alTail(alTail(aitems))), alTail(alTail(alTail(bitems))), hc1, nil)
					if (okbd == nil) {
						return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
					} else {
						return alValues(xafMkListNode(
							alCons(xafMkItem(nil, []any{alSym("atom"), alAt(ahd, 1), ahn, -1, -1, -1, true}, ""), alCons(alHead(alTail(aitems)), alCons(xafMkItem(nil, p2, ""), bd2))),
							nil,
						), hc2)
					}
				}
			} else if ((alEqual(ahn, "case") || alEqual(ahn, "match")) && (xafListLen(aitems) >= 2)) {
				k2, hc1 := xafDiscLggPair(xafItemNode(alHead(alTail(aitems))), xafItemNode(alHead(alTail(bitems))), hcnt)
				if (hc1 > 16) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					okc, c2, hc2 := xafDiscLggCaseCls(alTail(alTail(aitems)), alTail(alTail(bitems)), hc1, nil)
					if (okc == nil) {
						return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
					} else {
						return alValues(xafMkListNode(
							alCons(xafMkItem(nil, []any{alSym("atom"), alAt(ahd, 1), ahn, -1, -1, -1, true}, ""), alCons(xafMkItem(nil, k2, ""), c2)),
							nil,
						), hc2)
					}
				}
			} else if (alEqual(ahn, "lambda") ||
				alEqual(ahn, "mv-let") ||
				alEqual(ahn, "bind") ||
				alEqual(ahn, "case") ||
				alEqual(ahn, "match") ||
				alEqual(ahn, "recv-match")) {
				return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
			} else {
				oka, as2, hc1 := xafDiscLggItems(alTail(aitems), alTail(bitems), hcnt, nil)
				if (oka == nil) {
					return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
				} else {
					return alValues(xafMkListNode(
						alCons(xafMkItem(nil, []any{alSym("atom"), alAt(ahd, 1), ahn, -1, -1, -1, true}, ""), as2),
						nil,
					), hc1)
				}
			}
		}
	} else {
		return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
	}
}

// Re-index holes in deterministic left-to-right DFS order so hole IDs are contiguous 0..H-1.
func xafDiscReindexHolesItems(items any, hcnt any, acc any) (any, any) {
	if (items == nil) {
		return reverse(acc), hcnt
	} else {
		nd2, hc2 := xafDiscReindexHoles(xafItemNode(alHead(items)), hcnt)
		return xafDiscReindexHolesItems(alTail(items), hc2, alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Relabel LGG holes sequentially (0..H-1) in deterministic left-to-right DFS order.
func xafDiscReindexHoles(nd any, hcnt any) any {
	if alTruthy(xafDiscIsHoleP(nd)) {
		return alValues([]any{alSym("hole"), hcnt}, alWrap((hcnt + 1)))
	} else if alEq(alAt(nd, 0), alSym("list")) {
		xs2, hc2 := xafDiscReindexHolesItems(alAt(nd, 1), hcnt, nil)
		return alValues(xafMkListNode(xs2, nil), hc2)
	} else {
		return alValues(nd, hcnt)
	}
}

// Fold pairwise LGG over all instances in a bucket and reindex the resulting holes.
func xafDiscLggFold(cur any, rest any, hcnt any) any {
	if (alTruthy(xafDiscIsHoleP(cur)) || (hcnt > 16)) {
		return alValues(nil, nil, 0)
	} else if (rest == nil) {
		cur2, hc2 := xafDiscReindexHoles(cur, 0)
		if ((hc2 >= 1) && (hc2 <= 16) && alEq(alAt(cur2, 0), alSym("list")) && pairp(alAt(cur2, 1))) {
			return alValues(true, cur2, hc2)
		} else {
			return alValues(nil, nil, 0)
		}
	} else {
		nxt, hc2 := xafDiscLggPair(cur, alAt(alHead(rest), 0), hcnt)
		return xafDiscLggFold(nxt, alTail(rest), hc2)
	}
}

// Generalize a bucket of alpha-normalized instances into a single hole-bearing template.
func xafDiscLggBucket(insts any) any {
	t0, hc0 := xafDiscSanitizeInit(alAt(alHead(insts), 0), 0)
	return xafDiscLggFold(t0, alTail(insts), hc0)
}

// Track enclosing binding dependencies and exact lexical scope for purity checks.
// Extract hole values and track enclosing gensym/lexical scopes across `let`/`let*` bindings.
func xafDiscExtractLetBnds(titems any, nitems any, gsMap any, outerB any, curB any, seqP any, newGs any, hmap any) any {
	if ((titems == nil) && (nitems == nil)) {
		return alValues(true, hmap, func() any { if alTruthy(seqP) { return gsMap }; return newGs }(), curB)
	} else if ((titems == nil) || (nitems == nil)) {
		return alValues(nil, nil, nil, nil)
	} else {
		tb := xafItemNode(alHead(titems))
		nb := xafItemNode(alHead(nitems))
		if ((!(alEq(alAt(tb, 0), alSym("list")))) ||
			(!(alEq(alAt(nb, 0), alSym("list")))) ||
			(!(xafListLen(alAt(tb, 1)) == 2)) ||
			(!(xafListLen(alAt(nb, 1)) == 2))) {
			return alValues(nil, nil, nil, nil)
		} else {
			tlhs := xafItemNode(alHead(alAt(tb, 1)))
			trhs := xafItemNode(alHead(alTail(alAt(tb, 1))))
			nrhs := xafItemNode(alHead(alTail(alAt(nb, 1))))
			evalB := func() any { if alTruthy(seqP) { return curB }; return outerB }()
			bnm := xafBndLhsSym(nb)
			curB2 := func() any { if (bnm == nil) { return curB }; return alPut(curB, bnm, true) }()
			ok1, hm1 := xafDiscExtractHoles(trhs, nrhs, gsMap, evalB, hmap)
			if (ok1 == nil) {
				return alValues(nil, nil, nil, nil)
			} else if alTruthy(xafIsGsNodeP(tlhs)) {
				gs := alAt(tlhs, 2)
				return xafDiscExtractLetBnds(
					alTail(titems),
					alTail(nitems),
					func() any { if alTruthy(seqP) { return alPut(gsMap, gs, true) }; return gsMap }(),
					outerB,
					curB2,
					seqP,
					alPut(newGs, gs, true),
					hm1,
				)
			} else {
				return xafDiscExtractLetBnds(alTail(titems), alTail(nitems), gsMap, outerB, curB2, seqP, newGs, hm1)
			}
		}
	}
}

// Recursively extract concrete hole expressions across parallel template and instance item lists.
func xafDiscExtractItems(titems any, nitems any, gsMap any, curB any, hmap any) any {
	if ((titems == nil) && (nitems == nil)) {
		return alValues(true, hmap)
	} else if ((titems == nil) || (nitems == nil)) {
		return alValues(nil, nil)
	} else {
		ok1, hm1 := xafDiscExtractHoles(xafItemNode(alHead(titems)), xafItemNode(alHead(nitems)), gsMap, curB, hmap)
		if (ok1 == nil) {
			return alValues(nil, nil)
		} else {
			return xafDiscExtractItems(alTail(titems), alTail(nitems), gsMap, curB, hm1)
		}
	}
}

// Record auto-gensym parameter names from a template `lambda`/`bind` header into the active gensym map.
func xafDiscParamGensyms(items any, gsMap any) any {
	if (items == nil) {
		return gsMap
	} else {
		param := xafItemNode(alHead(items))
		return xafDiscParamGensyms(
			alTail(items),
			func() any { if alTruthy(xafIsGsNodeP(param)) { return alPut(gsMap, alAt(param, 2), true) }; return gsMap }(),
		)
	}
}

// Record any enclosing template gensym symbols referenced inside a hole's concrete expression.
func xafDiscNoteCaptures(names any, nd any, captures any) any {
	if (names == nil) {
		return captures
	} else {
		name := alHead(names)
		return xafDiscNoteCaptures(
			alTail(names),
			nd,
			func() any { if (alHas(captures, name) || (!(alTruthy(xafMentionsSym(nd, name))))) { return captures }; return alPut(captures, name, true) }(),
		)
	}
}

// Extract concrete hole expressions across `match` clauses while extending lexical scope with pattern variables.
func xafDiscExtractMatchCls(tcls any, ncls any, gsMap any, curB any, hmap any) any {
	if ((tcls == nil) && (ncls == nil)) {
		return alValues(true, hmap)
	} else if ((tcls == nil) || (ncls == nil)) {
		return alValues(nil, nil)
	} else {
		tc := xafItemNode(alHead(tcls))
		nc := xafItemNode(alHead(ncls))
		if ((!(alEq(alAt(tc, 0), alSym("list")))) ||
			(!(alEq(alAt(nc, 0), alSym("list")))) ||
			(alAt(tc, 1) == nil) ||
			(alAt(nc, 1) == nil) ||
			(!(xafListLen(alAt(tc, 1)) == xafListLen(alAt(nc, 1))))) {
			return alValues(nil, nil)
		} else {
			tpat := xafItemNode(alHead(alAt(tc, 1)))
			npat := xafItemNode(alHead(alAt(nc, 1)))
			b2 := xafBindPatVars(npat, curB)
			ok0, hm0 := xafT18DiscExtractPat(tpat, npat, gsMap, curB, hmap)
			if (ok0 == nil) {
				return alValues(nil, nil)
			} else {
				ok1, hm1 := xafDiscExtractItems(alTail(alAt(tc, 1)), alTail(alAt(nc, 1)), gsMap, b2, hm0)
				if (ok1 == nil) {
					return alValues(nil, nil)
				} else {
					return xafDiscExtractMatchCls(alTail(tcls), alTail(ncls), gsMap, curB, hm1)
				}
			}
		}
	}
}

// Map each template hole ID to its concrete subtree and lexical bound map, recording any captured template gensyms.
func xafDiscExtractHoles(tnd any, nd any, gsMap any, curB any, hmap any) any {
	if alTruthy(xafDiscIsHoleP(tnd)) {
		next := alPut(hmap, alAt(tnd, 1), alCons(nd, curB))
		captures := alGet(hmap, alSym("captures"))
		return alValues(true, func() any { if alTruthy(xafMentionsAny(nd, gsMap)) { return alPut(next, alSym("captures"), xafDiscNoteCaptures(mapKeys(gsMap), nd, captures)) }; return next }())
	} else if (alEq(alAt(tnd, 0), alSym("list")) && alEq(alAt(nd, 0), alSym("list"))) {
		tits := alAt(tnd, 1)
		nits := alAt(nd, 1)
		if ((tits == nil) || (!(xafListLen(tits) == xafListLen(nits)))) {
			if ((tits == nil) && (nits == nil)) {
				return alValues(true, hmap)
			} else {
				return alValues(nil, nil)
			}
		} else {
			thn := xafSymLow(xafItemNode(alHead(tits)))
			if alEqual(thn, "quote") {
				return alValues(true, hmap)
			} else if ((alEqual(thn, "let") || alEqual(thn, "let*") || alEqual(thn, "par-let")) &&
				(xafListLen(tits) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(tits))), 0), alSym("list")) &&
				alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list"))) {
				okb, hm1, gs2, b2 := xafDiscExtractLetBnds(
	alAt(xafItemNode(alHead(alTail(tits))), 1),
	alAt(xafItemNode(alHead(alTail(nits))), 1),
	gsMap,
	curB,
	curB,
	alEqual(thn, "let*"),
	gsMap,
	hmap,
)
				if (okb == nil) {
					return alValues(nil, nil)
				} else {
					return xafDiscExtractItems(alTail(alTail(tits)), alTail(alTail(nits)), gs2, b2, hm1)
				}
			} else if (alEqual(thn, "lambda") &&
				(xafListLen(tits) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list"))) {
				b2 := xafBindParamsMap(alAt(xafItemNode(alHead(alTail(nits))), 1), curB)
				gs2 := xafDiscParamGensyms(alAt(xafItemNode(alHead(alTail(tits))), 1), gsMap)
				_, lbodyT := xafSkipLambdaHeader(alTail(alTail(tits)))
				_, lbodyN := xafSkipLambdaHeader(alTail(alTail(nits)))
				return xafDiscExtractItems(lbodyT, lbodyN, gs2, b2, hmap)
			} else if ((alEqual(thn, "mv-let") || alEqual(thn, "bind")) &&
				(xafListLen(tits) >= 4) &&
				alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list"))) {
				okp, hm1 := xafDiscExtractHoles(xafItemNode(nth(2, tits)), xafItemNode(nth(2, nits)), gsMap, curB, hmap)
				if (okp == nil) {
					return alValues(nil, nil)
				} else {
					b2 := xafBindParamsMap(alAt(xafItemNode(alHead(alTail(nits))), 1), curB)
					gs2 := xafDiscParamGensyms(alAt(xafItemNode(alHead(alTail(tits))), 1), gsMap)
					return xafDiscExtractItems(alTail(alTail(alTail(tits))), alTail(alTail(alTail(nits))), gs2, b2, hm1)
				}
			} else if (alEqual(thn, "match") && (xafListLen(tits) >= 2)) {
				ok1, hm1 := xafDiscExtractHoles(
	xafItemNode(alHead(alTail(tits))),
	xafItemNode(alHead(alTail(nits))),
	gsMap,
	curB,
	hmap,
)
				if (ok1 == nil) {
					return alValues(nil, nil)
				} else {
					return xafDiscExtractMatchCls(alTail(alTail(tits)), alTail(alTail(nits)), gsMap, curB, hm1)
				}
			} else if (alEqual(thn, "if-some") ||
				alEqual(thn, "when-some") ||
				alEqual(thn, "if-match") ||
				alEqual(thn, "when-match")) {
				return xafT18DiscExtractForm(thn, tits, nits, gsMap, curB, hmap)
			} else {
				return xafDiscExtractItems(tits, nits, gsMap, curB, hmap)
			}
		}
	} else {
		return alValues(true, hmap)
	}
}

// Purity-safe repeated-param collapsing across all instances in the bucket.
// Intersect hole purity flags across instances so only holes pure at every site can be merged.
func xafDiscUpdatePurity(i any, hcnt any, hmap any, fctx any, pmap any) any {
	if (i >= hcnt) {
		return pmap
	} else {
		prev := alGet(pmap, i)
		ent := alGet(hmap, i)
		keep := alAnd(prev, func() any { return xafExprPureP(alHead(ent), alTail(ent), fctx) })
		return xafDiscUpdatePurity(alWrap((i + 1)), hcnt, hmap, fctx, alPut(pmap, i, keep))
	}
}

// Initialize all hole purity flags to `t` before intersecting across bucket instances.
// !unique: pmap: (!map i64 bool), -> (!map i64 bool)
func xafDiscInitPureMap(i int64, hcnt int64, pmap map[int64]bool) map[int64]bool {
	if (i >= hcnt) {
		return pmap
	} else {
		return xafDiscInitPureMap(alWrap((i + 1)), hcnt, alPut(pmap, i, true))
	}
}

// Seed candidate mergeable hole pairs `(i . j)` from the first instance where both holes are pure and identical.
func xafDiscInitPairsInner(i any, j any, hcnt any, hmap any, pmap any, acc any) any {
	if (j >= hcnt) {
		return acc
	} else {
		ok := alAnd(
			alGet(pmap, i),
			func() any {
				return alAnd(
					alGet(pmap, j),
					func() any {
						return xafDiscExactEq(alHead(alGet(hmap, i)), alHead(alGet(hmap, j)))
					},
				)
			},
		)
		return xafDiscInitPairsInner(
			i,
			alWrap((j + 1)),
			hcnt,
			hmap,
			pmap,
			func() any { if alTruthy(ok) { return alCons(alCons(i, j), acc) }; return acc }(),
		)
	}
}

// Collect all initial pure identical hole pairs `(i . j)` across `0 <= i < j < hcnt`.
func xafDiscInitPairsOuter(i any, hcnt any, hmap any, pmap any, acc any) any {
	if (i >= hcnt) {
		return reverse(acc)
	} else {
		return xafDiscInitPairsOuter(
			alWrap((i + 1)),
			hcnt,
			hmap,
			pmap,
			xafDiscInitPairsInner(i, alWrap((i + 1)), hcnt, hmap, pmap, acc),
		)
	}
}

// Retain only hole pairs that remain pure and structurally identical in the current instance.
func xafDiscFilterPairs(pairs any, hmap any, pmap any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		pr := alHead(pairs)
		h1 := alHead(pr)
		h2 := alTail(pr)
		keep := alAnd(
			alGet(pmap, h1),
			func() any {
				return alAnd(
					alGet(pmap, h2),
					func() any {
						return xafDiscExactEq(alHead(alGet(hmap, h1)), alHead(alGet(hmap, h2)))
					},
				)
			},
		)
		return xafDiscFilterPairs(
			alTail(pairs),
			hmap,
			pmap,
			func() any { if alTruthy(keep) { return alCons(pr, acc) }; return acc }(),
		)
	}
}

// Extract holes across every bucket instance to compute mergeable pure pairs and captured binders.
func xafDiscCheckBucketLoop(tnd any, insts any, hcnt any, firstP any, pmap any, pairs any, captures any, scopedP any) (any, any, any) {
	if (insts == nil) {
		return true, pairs, captures
	} else {
		inst := alHead(insts)
		nd := alAt(inst, 0)
		bound := alAt(inst, 1)
		fctx := alAt(inst, 2)
		ok, hmap := xafDiscExtractHoles(
	tnd,
	nd,
	map[any]any{},
	bound,
	alPut(map[any]any{}, alSym("captures"), captures),
)
		if ((ok == nil) || ((!alTruthy(scopedP)) && (!(mapKeys(alGet(hmap, alSym("captures"))) == nil)))) {
			return nil, nil, nil
		} else {
			pmap2 := xafDiscUpdatePurity(0, hcnt, hmap, fctx, pmap)
			pairs2 := func() any { if alTruthy(firstP) { return xafDiscInitPairsOuter(0, hcnt, hmap, pmap2, nil) }; return xafDiscFilterPairs(pairs, hmap, pmap2, nil) }()
			return xafDiscCheckBucketLoop(
				tnd,
				alTail(insts),
				hcnt,
				nil,
				pmap2,
				pairs2,
				alGet(hmap, alSym("captures")),
				scopedP,
			)
		}
	}
}

// Find the earliest canonical hole ID that a repeated pure hole merges into, or -1 if distinct.
func xafDiscFindMergeParent(h any, pairs any) any {
	if (pairs == nil) {
		return -1
	} else if (alTail(alHead(pairs)) == h) {
		return alHead(alHead(pairs))
	} else {
		return xafDiscFindMergeParent(h, alTail(pairs))
	}
}

// Assign parameter names `p0..p5` to unique/merged holes, rejecting templates outside 1..6 parameters.
func xafDiscAssignParamsLoop(h any, hcnt any, pairs any, hToP any, pcnt any, paramsRev any) (any, any, any) {
	if (h >= hcnt) {
		if ((pcnt >= 1) && (pcnt <= 6)) {
			return true, hToP, reverse(paramsRev)
		} else {
			return nil, nil, nil
		}
	} else {
		par := xafDiscFindMergeParent(h, pairs)
		if (par >= 0) {
			return xafDiscAssignParamsLoop(
				alWrap((h + 1)),
				hcnt,
				pairs,
				alPut(hToP, h, alGet(hToP, par)),
				pcnt,
				paramsRev,
			)
		} else if (pcnt >= 6) {
			return nil, nil, nil
		} else {
			pname := alCat("p", alStr(pcnt))
			return xafDiscAssignParamsLoop(
				alWrap((h + 1)),
				hcnt,
				pairs,
				alPut(hToP, h, pname),
				alWrap((pcnt + 1)),
				alCons(pname, paramsRev),
			)
		}
	}
}

// Expose a binder as a syntax argument only when a hole uses it. The macro
// reuses the caller's binder and splices its dependent fragment verbatim.
func xafDiscBinderParams(names any, idx any, lifted any, params any) (any, any) {
	if (names == nil) {
		return lifted, params
	} else {
		pname := alCat("b", alStr(idx))
		return xafDiscBinderParams(
			alTail(names),
			alWrap((idx + 1)),
			alPut(lifted, alHead(names), pname),
			alCons(pname, params),
		)
	}
}

// Build a synthetic `,param` unquote node for inserting a macro parameter into a quasiquote template.
func xafDiscUnquoteParam(name any) any {
	return []any{alSym("quote"), ",", xafMkSymItem(name), -1, -1, -1}
}

// Replace holes and lifted binders with unquoted parameters across a list of template items.
func xafDiscFillHolesItems(items any, hToP any, lifted any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		nd2 := xafDiscFillHoles(xafItemNode(alHead(items)), hToP, lifted)
		return xafDiscFillHolesItems(alTail(items), hToP, lifted, alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Substitute LGG holes and captured scoped binders with `,pN` / `,bN` unquotes to form a macro template.
func xafDiscFillHoles(nd any, hToP any, lifted any) any {
	if alTruthy(xafDiscIsHoleP(nd)) {
		return xafDiscUnquoteParam(alGet(hToP, alAt(nd, 1)))
	} else if (alTruthy(xafIsGsNodeP(nd)) && alHas(lifted, alAt(nd, 2))) {
		return xafDiscUnquoteParam(alGet(lifted, alAt(nd, 2)))
	} else if (alEq(alAt(nd, 0), alSym("list")) && (!(alEqual(xafListHeadLow(nd), "quote")))) {
		return xafMkListNode(xafDiscFillHolesItems(alAt(nd, 1), hToP, lifted, nil), nil)
	} else {
		return nd
	}
}

// Canonical renumbering of surviving auto-gensyms to v0#, v1#, ...
// Renumber surviving auto-gensym binders inside `let`/`let*` headers to canonical `v0#`, `v1#`, ... order.
func xafDiscRenumLetBnds(bitems any, outerRen any, curRen any, gcnt any, seqP any, acc any) (any, any, any) {
	if (bitems == nil) {
		return reverse(acc), curRen, gcnt
	} else {
		bnd := xafItemNode(alHead(bitems))
		if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
			lhs := xafItemNode(alHead(alAt(bnd, 1)))
			rhs := xafItemNode(alHead(alTail(alAt(bnd, 1))))
			evalRen := func() any { if alTruthy(seqP) { return curRen }; return outerRen }()
			rhs2, g1 := xafDiscRenumGs(rhs, evalRen, gcnt)
			if alTruthy(xafIsGsNodeP(lhs)) {
				old := alAt(lhs, 2)
				ngs := alCat("v", alStr(g1), "#")
				lhs2 := []any{alSym("atom"), ngs, ngs, -1, -1, -1, true}
				nb := xafMkListNode([]any{xafMkItem(nil, lhs2, ""), xafMkItem(nil, rhs2, "")}, nil)
				return xafDiscRenumLetBnds(
					alTail(bitems),
					outerRen,
					alPut(curRen, old, ngs),
					alWrap((g1 + 1)),
					seqP,
					alCons(xafMkItem(nil, nb, ""), acc),
				)
			} else {
				nb := xafMkListNode([]any{xafMkItem(nil, lhs, ""), xafMkItem(nil, rhs2, "")}, nil)
				return xafDiscRenumLetBnds(
					alTail(bitems),
					outerRen,
					curRen,
					g1,
					seqP,
					alCons(xafMkItem(nil, nb, ""), acc),
				)
			}
		} else {
			return xafDiscRenumLetBnds(alTail(bitems), outerRen, curRen, gcnt, seqP, alCons(alHead(bitems), acc))
		}
	}
}

// Apply canonical auto-gensym renumbering across a list of template items.
func xafDiscRenumItems(items any, ren any, gcnt any, acc any) (any, any) {
	if (items == nil) {
		return reverse(acc), gcnt
	} else {
		nd2, g1 := xafDiscRenumGs(xafItemNode(alHead(items)), ren, gcnt)
		return xafDiscRenumItems(alTail(items), ren, g1, alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Renumber surviving auto-gensym parameters in `lambda`/`bind` headers to canonical `vN#` names.
func xafDiscRenumParams(items any, ren any, gcnt any, acc any) (any, any, any) {
	if (items == nil) {
		return xafMkListNode(reverse(acc), nil), ren, gcnt
	} else {
		param := xafItemNode(alHead(items))
		if alTruthy(xafIsGsNodeP(param)) {
			gs := alCat("v", alStr(gcnt), "#")
			return xafDiscRenumParams(
				alTail(items),
				alPut(ren, alAt(param, 2), gs),
				alWrap((gcnt + 1)),
				alCons(xafMkSymItem(gs), acc),
			)
		} else {
			return xafDiscRenumParams(alTail(items), ren, gcnt, alCons(alHead(items), acc))
		}
	}
}

// Walk a template to canonically renumber remaining auto-gensyms in deterministic DFS order.
func xafDiscRenumGs(nd any, ren any, gcnt any) any {
	if (!(xafUnqInner(nd) == nil)) {
		return alValues(nd, gcnt)
	} else if alEq(alAt(nd, 0), alSym("atom")) {
		if (alTruthy(xafIsGsNodeP(nd)) && alHas(ren, alAt(nd, 2))) {
			ngs := alGet(ren, alAt(nd, 2))
			return alValues([]any{alSym("atom"), ngs, ngs, -1, -1, -1, true}, gcnt)
		} else {
			return alValues(nd, gcnt)
		}
	} else if alEq(alAt(nd, 0), alSym("quote")) {
		return alValues(nd, gcnt)
	} else if alEq(alAt(nd, 0), alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return alValues(nd, gcnt)
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				return alValues(nd, gcnt)
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				b2, ren2, g1 := xafDiscRenumLetBnds(
	alAt(xafItemNode(alHead(alTail(items))), 1),
	ren,
	ren,
	gcnt,
	alEqual(hn, "let*"),
	nil,
)
				bd2, g2 := xafDiscRenumItems(alTail(alTail(items)), ren2, g1, nil)
				return alValues(xafMkListNode(
					alCons(alHead(items), alCons(xafMkItem(nil, xafMkListNode(b2, nil), ""), bd2)),
					nil,
				), g2)
			} else if (alEqual(hn, "lambda") &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				params, ren2, g1 := xafDiscRenumParams(alAt(xafItemNode(alHead(alTail(items))), 1), ren, gcnt, nil)
				lhdr, lbody := xafSkipLambdaHeader(alTail(alTail(items)))
				body, g2 := xafDiscRenumItems(lbody, ren2, g1, nil)
				return alValues(xafMkListNode(
					alCons(alHead(items), alCons(xafMkItem(nil, params, ""), xafAppend(lhdr, body))),
					nil,
				), g2)
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
				(xafListLen(items) >= 4) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				producer, g1 := xafDiscRenumGs(xafItemNode(nth(2, items)), ren, gcnt)
				params, ren2, g2 := xafDiscRenumParams(alAt(xafItemNode(alHead(alTail(items))), 1), ren, g1, nil)
				body, g3 := xafDiscRenumItems(alTail(alTail(alTail(items))), ren2, g2, nil)
				return alValues(xafMkListNode(
					alCons(alHead(items), alCons(xafMkItem(nil, params, ""), alCons(xafMkItem(nil, producer, ""), body))),
					nil,
				), g3)
			} else {
				xs2, g1 := xafDiscRenumItems(items, ren, gcnt, nil)
				return alValues(xafMkListNode(xs2, nil), g1)
			}
		}
	} else {
		return alValues(nd, gcnt)
	}
}

// Build a lookup map of a candidate template's declared parameter names.
func xafDiscMakePset(params any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		return xafDiscMakePset(alTail(params), alPut(acc, alHead(params), true))
	}
}

// Certify a discovered `(params, tmpl)` pair using the same Tier 2 validator used by `--fold-macros`.
func xafDiscValidateCand(params any, tmpl any) any {
	k := xafListLen(params)
	if ((k < 1) ||
		(k > 6) ||
		(!(alEq(alAt(tmpl, 0), alSym("list")))) ||
		(alAt(tmpl, 1) == nil) ||
		alTruthy(xafT2BadTmplHeadP(xafItemNode(alHead(alAt(tmpl, 1)))))) {
		return nil
	} else {
		pset := xafDiscMakePset(params, map[any]any{})
		fctx0 := []any{
			map[any]any{},
			nil,
			map[any]any{},
			map[any]any{},
			nil,
			map[any]any{},
			map[any]any{},
			nil,
			map[any]any{},
		}
		okt, used := xafT2ValidateTmpl(tmpl, pset, nil, map[any]any{}, fctx0)
		return alAnd(okt, func() any { return xafT2AllParamsUsedP(params, used) })
	}
}

// Collect free literal symbols in a candidate template (for non-anaphoric check)
// Collect free literal symbols from `let`/`let*` binding RHSs while adding LHS binders to template-local scope.
func xafDiscTmplFreeLetBnds(bitems any, outerL any, curL any, seqP any, acc any) (any, any) {
	if (bitems == nil) {
		return curL, acc
	} else {
		bnd := xafItemNode(alHead(bitems))
		if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
			lhs := xafItemNode(alHead(alAt(bnd, 1)))
			rhs := xafItemNode(alHead(alTail(alAt(bnd, 1))))
			acc1 := xafDiscTmplFreeSyms(rhs, func() any { if alTruthy(seqP) { return curL }; return outerL }(), acc)
			bnm := xafBndLhsSym(bnd)
			curL2 := func() any { if (bnm == nil) { return curL }; return alPut(curL, bnm, true) }()
			return xafDiscTmplFreeLetBnds(alTail(bitems), outerL, curL2, seqP, acc1)
		} else {
			return xafDiscTmplFreeLetBnds(alTail(bitems), outerL, curL, seqP, acc)
		}
	}
}

// Accumulate free literal symbols across a list of template items.
func xafDiscTmplFreeItems(items any, tloc any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xafDiscTmplFreeItems(
			alTail(items),
			tloc,
			xafDiscTmplFreeSyms(xafItemNode(alHead(items)), tloc, acc),
		)
	}
}

// Collect all free literal symbols in a candidate template to filter out anaphoric captures.
func xafDiscTmplFreeSyms(nd any, tloc any, acc any) any {
	if (!(xafUnqInner(nd) == nil)) {
		return acc
	} else if alEq(alAt(nd, 0), alSym("quote")) {
		return acc
	} else if alEq(alAt(nd, 0), alSym("atom")) {
		if (alTruthy(xafIsSymNode(nd)) && (!alTruthy(xafIsGsNodeP(nd)))) {
			low := alAt(nd, 2)
			if (alEqual(low, "nil") ||
				alEqual(low, "t") ||
				(alAt(low, 0) == 58) ||
				(alAt(low, 0) == 33) ||
				alHas(tloc, low)) {
				return acc
			} else {
				return alCons(low, acc)
			}
		} else {
			return acc
		}
	} else if alEq(alAt(nd, 0), alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return acc
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				return acc
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				tloc2, acc1 := xafDiscTmplFreeLetBnds(
	alAt(xafItemNode(alHead(alTail(items))), 1),
	tloc,
	tloc,
	alEqual(hn, "let*"),
	acc,
)
				return xafDiscTmplFreeItems(alTail(alTail(items)), tloc2, acc1)
			} else if (alEqual(hn, "lambda") &&
				(xafListLen(items) >= 3) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				_, lbody := xafSkipLambdaHeader(alTail(alTail(items)))
				return xafDiscTmplFreeItems(
					lbody,
					xafBindParamsMap(alAt(xafItemNode(alHead(alTail(items))), 1), tloc),
					acc,
				)
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
				(xafListLen(items) >= 4) &&
				alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
				acc1 := xafDiscTmplFreeSyms(xafItemNode(nth(2, items)), tloc, acc)
				return xafDiscTmplFreeItems(
					alTail(alTail(alTail(items))),
					xafBindParamsMap(alAt(xafItemNode(alHead(alTail(items))), 1), tloc),
					acc1,
				)
			} else {
				return xafDiscTmplFreeItems(items, tloc, acc)
			}
		}
	} else {
		return acc
	}
}

// Test whether any free literal symbol in a template is shadowed by a site's lexical bindings.
func xafDiscCapturesBoundP(fsyms any, bound any) any {
	if (fsyms == nil) {
		return nil
	} else if alHas(bound, alHead(fsyms)) {
		return true
	} else {
		return xafDiscCapturesBoundP(alTail(fsyms), bound)
	}
}

// Exact O(1) structural pre-filter on child 1 & child 2 of a template list.
// Returns nil (wildcard) or #(list len head-low) / #(list-len len) / #(atom low).
func xafDiscChildFlt(tc any) any {
	if (!(xafUnqInner(tc) == nil)) {
		return nil
	} else if alEq(alAt(tc, 0), alSym("atom")) {
		if alTruthy(xafIsGsNodeP(tc)) {
			return nil
		} else {
			return []any{alSym("atom"), alAt(tc, 2)}
		}
	} else if alEq(alAt(tc, 0), alSym("list")) {
		its := alAt(tc, 1)
		if (its == nil) {
			return []any{alSym("list-len"), 0}
		} else {
			hd := xafItemNode(alHead(its))
			if ((xafUnqInner(hd) == nil) && alTruthy(xafIsSymNode(hd)) && (!alTruthy(xafIsGsNodeP(hd)))) {
				return []any{alSym("list"), xafListLen(its), alAt(hd, 2)}
			} else {
				return []any{alSym("list-len"), xafListLen(its)}
			}
		}
	} else {
		return nil
	}
}

// Evaluate a precomputed O(1) structural child filter (`'atom`, `'list`, or `'list-len`) against a candidate CST child node.
func xafDiscChildMatchP(flt any, nc any) any {
	if (flt == nil) {
		return true
	} else {
		fk := alAt(flt, 0)
		if alEq(fk, alSym("atom")) {
			return (alEq(alAt(nc, 0), alSym("atom")) && alEqual(alAt(nc, 2), alAt(flt, 1)))
		} else if alEq(fk, alSym("list")) {
			return alAnd(
				alEq(alAt(nc, 0), alSym("list")),
				func() any {
					return func() any {
						its := alAt(nc, 1)
						return alAnd(
							pairp(its),
							func() any {
								return func() any {
									hd := xafItemNode(alHead(its))
									return alAnd(
										xafIsSymNode(hd),
										func() any {
											return (alEqual(alAt(hd, 2), alAt(flt, 2)) && (xafListLen(its) == alAt(flt, 1)))
										},
									)
								}()
							},
						)
					}()
				},
			)
		} else {
			return (alEq(alAt(nc, 0), alSym("list")) && (xafListLen(alAt(nc, 1)) == alAt(flt, 1)))
		}
	}
}

// Apply child-1 and child-2 structural pre-filters to reject non-matching macro sites before running the full Tier 2 matcher.
func xafDiscNodeFltOk(f1 any, f2 any, nd any) any {
	its := alAt(nd, 1)
	return alAnd(
		alOr(
			(f1 == nil),
			func() any {
				return xafDiscChildMatchP(f1, xafItemNode(alHead(alTail(its))))
			},
		),
		func() any {
			return alOr((f2 == nil), func() any { return xafDiscChildMatchP(f2, xafItemNode(nth(2, its))) })
		},
	)
}

// Count non-overlapping Tier 2 foldable matches and exact AST node savings across candidate sites.
func xafDiscCountMatchesLoop(spec any, fsyms any, f1 any, f2 any, sites any, remCnt any, minNeed any, curFile any, skipUntil any, cnt any, savings any) any {
	if (sites == nil) {
		return alValues(cnt, savings)
	} else if (alWrap((cnt + remCnt)) < minNeed) {
		return alValues(0, 0)
	} else {
		s := alHead(sites)
		fidx := alAt(s, 0)
		inId := alAt(s, 1)
		outId := alAt(s, 2)
		nd := alAt(s, 3)
		bound := alAt(s, 4)
		fctx := alAt(s, 5)
		sk := func() any { if (fidx == curFile) { return skipUntil }; return -1 }()
		if ((inId <= sk) ||
			(!(alTruthy(xafDiscNodeFltOk(f1, f2, nd)))) ||
			alTruthy(xafDiscCapturesBoundP(fsyms, bound))) {
			return xafDiscCountMatchesLoop(
				spec,
				fsyms,
				f1,
				f2,
				alTail(sites),
				alWrap((remCnt - 1)),
				minNeed,
				fidx,
				sk,
				cnt,
				savings,
			)
		} else {
			ok, _, ncnt := xafTryOneT2Core(spec, nd, bound, fctx, true, alAt(s, 7), alAt(s, 6), alAt(s, 8))
			if alTruthy(ok) {
				oldSz := func() any { if (alAt(s, 8) > 0) { return alAt(s, 8) }; return xafAstNodeCount(nd) }()
				return xafDiscCountMatchesLoop(
					spec,
					fsyms,
					f1,
					f2,
					alTail(sites),
					alWrap((remCnt - 1)),
					minNeed,
					fidx,
					outId,
					alWrap((cnt + 1)),
					alWrap((savings + alWrap((oldSz - ncnt)))),
				)
			} else {
				return xafDiscCountMatchesLoop(
					spec,
					fsyms,
					f1,
					f2,
					alTail(sites),
					alWrap((remCnt - 1)),
					minNeed,
					fidx,
					sk,
					cnt,
					savings,
				)
			}
		}
	}
}

// Build the secondary site-index key (`:A:<atom>` or `:L:<len>:<head>`) from a template's child-1 filter to narrow candidate site lookups.
func xafDiscTmplSubkey(hak any, f1 any) any {
	if (f1 == nil) {
		return nil
	} else if alEq(alAt(f1, 0), alSym("atom")) {
		return alCat(hak, ":A:", alAt(f1, 1))
	} else if alEq(alAt(f1, 0), alSym("list")) {
		return alCat(hak, ":L:", alStr(alAt(f1, 1)), ":", alAt(f1, 2))
	} else {
		return nil
	}
}

// Measure true non-overlapping match count and AST savings for a candidate template using the Tier 2 matcher.
func xafDiscCountMatches(params any, tmpl any, siteIdx any, minNeed any) (any, any) {
	hak := xafDiscHeadArityKey(tmpl)
	tits := alAt(tmpl, 1)
	f1 := func() any { if pairp(alTail(tits)) { return xafDiscChildFlt(xafItemNode(alHead(alTail(tits)))) }; return nil }()
	subk := xafDiscTmplSubkey(hak, f1)
	ent := alGet(siteIdx, func() any { if (subk == nil) { return hak }; return subk }())
	if ((ent == nil) || (alHead(ent) < minNeed) || alTruthy(xafHasInternalSymLoop([]any{tmpl}))) {
		return 0, 0
	} else {
		tot := alHead(ent)
		sites := alTail(ent)
		f1Chk := func() any { if (subk == nil) { return f1 }; return nil }()
		f2 := func() any { if (pairp(alTail(tits)) && pairp(alTail(alTail(tits)))) { return xafDiscChildFlt(xafItemNode(nth(2, tits))) }; return nil }()
		fsyms := xafDiscTmplFreeSyms(tmpl, map[any]any{}, nil)
		spec := []any{"__xaf_disc_cand__", "__xaf_disc_cand__", params, tmpl}
		return xafDiscCountMatchesLoop(spec, fsyms, f1Chk, f2, sites, tot, minNeed, -1, -1, 0, 0)
	}
}

// Validate, deduplicate, and score a candidate template by MDL net node gain (`savings - def_overhead`).
func xafDiscScoreTemplate(params any, tmpl any, siteIdx any, minGain any, scopedP any, seen any, cands any) (any, any) {
	if (!(alTruthy(xafDiscValidateCand(params, tmpl)))) {
		return seen, cands
	} else {
		canon := xafDiscCanonStr(tmpl)
		if alHas(seen, canon) {
			return seen, cands
		} else {
			seen2 := alPut(seen, canon, true)
			arity := xafListLen(params)
			tmplSz := xafAstNodeCount(tmpl)
			unitSavings := alWrap((tmplSz - alWrap((1 + arity))))
			defOv := alWrap((func() any { if alTruthy(scopedP) { return 5 }; return 4 }() + alWrap((arity + tmplSz))))
			if ((!alTruthy(scopedP)) && (unitSavings <= 0)) {
				return seen2, cands
			} else {
				needGain := alWrap((minGain + defOv))
				minNeed := func() any {
					if (alTruthy(scopedP) || (needGain <= 0)) {
						return 3
					} else {
						ceilM := alWrap(alDiv(alWrap((needGain + alWrap((unitSavings - 1)))), unitSavings))
						if (ceilM > 3) {
							return ceilM
						} else {
							return 3
						}
					}
				}()
				matches, savings := xafDiscCountMatches(params, tmpl, siteIdx, minNeed)
				gain := alWrap((func() any { if alTruthy(scopedP) { return savings }; return alWrap((matches * unitSavings)) }() - defOv))
				if ((matches >= 3) && (gain >= minGain)) {
					return seen2, alCons([]any{gain, matches, arity, tmplSz, canon, params, tmpl}, cands)
				} else {
					return seen2, cands
				}
			}
		}
	}
}

// Generalize a family of instances via LGG, collapse pure repeated holes, renumber gensyms, and score the candidate.
func xafDiscEvalFamily(insts any, siteIdx any, minGain any, scopedP any, seen any, cands any) (any, any) {
	okl, tnd, hcnt := xafDiscLggBucket(insts)
	if (okl == nil) {
		return seen, cands
	} else {
		okp, pairs, captures := xafDiscCheckBucketLoop(
	tnd,
	insts,
	hcnt,
	true,
	xafDiscInitPureMap(0, hcnt, map[any]any{}),
	nil,
	map[any]any{},
	scopedP,
)
		if (okp == nil) {
			return seen, cands
		} else {
			oka, hToP, params := xafDiscAssignParamsLoop(0, hcnt, pairs, map[any]any{}, 0, nil)
			if (oka == nil) {
				return seen, cands
			} else {
				lifted, binders := xafDiscBinderParams(mapKeys(captures), 0, map[any]any{}, nil)
				tmpl0 := xafDiscFillHoles(tnd, hToP, lifted)
				allParams := xafRevAppend(binders, params)
				tmpl, _ := xafDiscRenumGs(tmpl0, map[any]any{}, 0)
				return xafDiscScoreTemplate(allParams, tmpl, siteIdx, minGain, scopedP, seen, cands)
			}
		}
	}
}

// Use at most five evenly spaced seeds, including the endpoints. Each pair
// proposes a template whose support is checked against all eligible sites.
func xafDiscSampleSeeds(insts any, last any, pos any, picked any, acc any) any {
	if (picked == 5) {
		return reverse(acc)
	} else if (pos == alWrap(alDiv(alWrap((last * picked)), 4))) {
		return xafDiscSampleSeeds(
			alTail(insts),
			last,
			alWrap((pos + 1)),
			alWrap((picked + 1)),
			alCons(alHead(insts), acc),
		)
	} else {
		return xafDiscSampleSeeds(alTail(insts), last, alWrap((pos + 1)), picked, acc)
	}
}

// Propose pairwise higher-order templates between one seed and remaining seeds to overcome noisy buckets.
func xafDiscEvalSeedPairs(seed any, rest any, siteIdx any, minGain any, seen any, cands any) (any, any) {
	if (rest == nil) {
		return seen, cands
	} else {
		seen2, cands2 := xafDiscEvalFamily([]any{seed, alHead(rest)}, siteIdx, minGain, true, seen, cands)
		return xafDiscEvalSeedPairs(seed, alTail(rest), siteIdx, minGain, seen2, cands2)
	}
}

// Evaluate all unordered pairs of sampled bucket seeds in higher-order discovery mode.
func xafDiscEvalSeeds(seeds any, siteIdx any, minGain any, seen any, cands any) (any, any) {
	if (alTail(seeds) == nil) {
		return seen, cands
	} else {
		seen2, cands2 := xafDiscEvalSeedPairs(alHead(seeds), alTail(seeds), siteIdx, minGain, seen, cands)
		return xafDiscEvalSeeds(alTail(seeds), siteIdx, minGain, seen2, cands2)
	}
}

// Run template generalization and scoring over every skeleton bucket with at least 3 instances.
func xafDiscEvalBuckets(bkeys any, bmap any, siteIdx any, minGain any, scopedP any, seen any, cands any) any {
	if (bkeys == nil) {
		return cands
	} else {
		rinsts := alGet(bmap, alHead(bkeys))
		if ((rinsts == nil) || (alTail(rinsts) == nil) || (alTail(alTail(rinsts)) == nil)) {
			return xafDiscEvalBuckets(alTail(bkeys), bmap, siteIdx, minGain, scopedP, seen, cands)
		} else {
			insts := reverse(rinsts)
			seen2, cands2 := xafDiscEvalFamily(insts, siteIdx, minGain, scopedP, seen, cands)
			if (alTruthy(scopedP) && pairp(alTail(alTail(alTail(insts))))) {
				size := xafListLen(insts)
				seeds := func() any { if (size <= 5) { return insts }; return xafDiscSampleSeeds(insts, alWrap((size - 1)), 0, 0, nil) }()
				seen3, cands3 := xafDiscEvalSeeds(seeds, siteIdx, minGain, seen2, cands2)
				return xafDiscEvalBuckets(alTail(bkeys), bmap, siteIdx, minGain, scopedP, seen3, cands3)
			} else {
				return xafDiscEvalBuckets(alTail(bkeys), bmap, siteIdx, minGain, scopedP, seen2, cands2)
			}
		}
	}
}

// Total order comparator ranking candidates by MDL gain DESC, match count DESC, then canonical string ASC.
func xafDiscCandBetterP(a []any, b []any) bool {
	ga := alAt(a, 0)
	gb := alAt(b, 0)
	if (ga > gb) {
		return true
	} else if (ga < gb) {
		return nil
	} else {
		ma := alAt(a, 1)
		mb := alAt(b, 1)
		if (ma > mb) {
			return true
		} else if (ma < mb) {
			return nil
		} else {
			return (xafDiscStrCmp(alAt(a, 4), alAt(b, 4)) < 0)
		}
	}
}

// Split a list into two alternating halves for deterministic merge sort.
func xafDiscSplitLoop[A any](xs []A, left []A, right []A, toggle bool) any {
	if (xs == nil) {
		return alValues(left, right)
	} else if alTruthy(toggle) {
		return xafDiscSplitLoop(alTail(xs), alCons(alHead(xs), left), right, nil)
	} else {
		return xafDiscSplitLoop(alTail(xs), left, alCons(alHead(xs), right), true)
	}
}

// Merge two sorted lists under a checked binary comparator.
func xafDiscMergeLoop[A any](xs []A, ys []A, cmp XafCmp[A], acc []A) []A {
	if (xs == nil) {
		return xafRevAppend(acc, ys)
	} else if (ys == nil) {
		return xafRevAppend(acc, xs)
	} else if alTruthy(cmp(alHead(xs), alHead(ys))) {
		return xafDiscMergeLoop(alTail(xs), ys, cmp, alCons(alHead(xs), acc))
	} else {
		return xafDiscMergeLoop(xs, alTail(ys), cmp, alCons(alHead(ys), acc))
	}
}

// Generic deterministic merge sort parameterized by a checked binary comparator.
func xafDiscMergeSort[A any](xs []A, cmp XafCmp[A]) []A {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		l, r := xafDiscSplitLoop(xs, nil, nil, true)
		return xafDiscMergeLoop(xafDiscMergeSort(l, cmp), xafDiscMergeSort(r, cmp), cmp, nil)
	}
}

// Deterministically merge-sort discovered macro candidates.
func xafDiscSortCands(xs [][]any) [][]any {
	return xafDiscMergeSort(xs, xafDiscCandBetterP)
}

// Take the top-N highest-ranked items from a list.
func xafDiscTakeLoop[A any](xs []A, n int64, acc []A) []A {
	if ((xs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xafDiscTakeLoop(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Format a macro parameter list as space-separated names.
func xafDiscJoinParams(params XafStrlist, acc XafStrlist) string {
	if (params == nil) {
		return bytesConcat(reverse(acc))
	} else {
		acc2 := func() any { if (acc == nil) { return []any{alHead(params)} }; return alCons(alHead(params), alCons(" ", acc)) }()
		return xafDiscJoinParams(alTail(params), acc2)
	}
}

// Allocate the next `<prefix><idx>` macro name unused anywhere in the input files.
func xafDiscNextFreeName(prefix string, idx int64, used XafStrset) (any, any, any) {
	cand := alCat(prefix, alStr(idx))
	low := stringDowncase(cand)
	if alHas(used, low) {
		return xafDiscNextFreeName(prefix, alWrap((idx + 1)), used)
	} else {
		return cand, alWrap((idx + 1)), alPut(used, low, true)
	}
}

// Pretty-print ranked macro candidates as ready-to-paste `(defmacro ...)` blocks with MDL stats.
func xafDiscFormatCands(cands any, prefix any, rank any, nameIdx any, used any, acc any) any {
	if (cands == nil) {
		return bytesConcat(reverse(acc))
	} else {
		c := alHead(cands)
		gain := alAt(c, 0)
		matches := alAt(c, 1)
		arity := alAt(c, 2)
		tmplSz := alAt(c, 3)
		params := alAt(c, 5)
		tmpl := alAt(c, 6)
		mname, nextIdx, used2 := xafDiscNextFreeName(prefix, nameIdx, used)
		pstr := xafDiscJoinParams(params, nil)
		qqNd := []any{alSym("quote"), "`", xafMkItem(nil, tmpl, ""), -1, -1, -1}
		bodyS := xafEmitNode("", qqNd, 2)
		block := alCat("\n\n;; [", alStr(rank), "] gain=", alStr(gain), " matches=", alStr(matches), " arity=", alStr(arity), " tmpl_nodes=", alStr(tmplSz), "\n(defmacro ", mname, " (", pstr, ")\n  ", bodyS, ")")
		return xafDiscFormatCands(
			alTail(cands),
			prefix,
			alWrap((rank + 1)),
			nextIdx,
			used2,
			alCons(block, acc),
		)
	}
}

// End-to-end macro discovery pipeline over `(path . src)` pairs returning formatted `defmacro` suggestions.
func xafDiscoverSources(srcPairs []struct{ Head string; Tail string }, dcfg []any) (any, any, any) {
	prefix := alVecGetOr(dcfg, 1, "auto-mac-")
	minGain := alVecGetOr(dcfg, 2, 25)
	maxCnt := alVecGetOr(dcfg, 3, 15)
	scopedP := alVecGetOr(dcfg, 4, nil)
	if (!alTruthy(xafDiscValidPrefixP(prefix))) {
		return nil, alCat("alien-fmt: invalid --discover-prefix: ", prefix), nil
	} else {
		ok, sites, used := xafDiscParseAllFiles(srcPairs, 0, nil, map[any]any{})
		if (ok == nil) {
			return nil, sites, nil
		} else {
			siteIdx, bmap, bkeys := xafDiscIndexSites(sites, scopedP, map[any]any{}, map[any]any{}, nil)
			rawCands := xafDiscEvalBuckets(bkeys, bmap, siteIdx, minGain, scopedP, map[any]any{}, nil)
			sorted := xafDiscSortCands(rawCands)
			top := xafDiscTakeLoop(sorted, maxCnt, nil)
			mode := func() any { if alTruthy(scopedP) { return "--discover-higher-order" }; return "--discover-macros" }()
			hdr := alCat(";; alien-fmt ", mode, ": ", alStr(xafListLen(top)), " candidate(s) (files=", alStr(xafListLen(srcPairs)), " min_gain=", alStr(minGain), " max=", alStr(maxCnt), ")")
			out := alCat(hdr, xafDiscFormatCands(top, prefix, 1, 1, used, nil))
			return true, out, top
		}
	}
}

// Read all input file paths into `(path . content)` pairs for multi-file macro discovery, failing cleanly on I/O errors.
// !caps: (!fs-ro !try)
func xafDiscReadFiles(files XafStrlist, acc []struct{ Head string; Tail string }) (any, any) {
	if (files == nil) {
		return true, reverse(acc)
	} else {
		path := alHead(files)
		rok, src := xafReadSourceSafe(path)
		if (rok == nil) {
			return nil, src
		} else {
			return xafDiscReadFiles(alTail(files), alCons(alCons(path, src), acc))
		}
	}
}

// CLI runner for `--discover-macros` / `--discover-higher-order` that reads files and prints candidates.
// !caps: (!io !fs-ro !try)
func xafDiscoverFiles(files XafStrlist, dcfg []any) int64 {
	rok, srcPairs := xafDiscReadFiles(files, nil)
	if (rok == nil) {
		printErr(alCat("alien-fmt: ", srcPairs))
		return 1
	} else {
		ok, out, _ := xafDiscoverSources(srcPairs, dcfg)
		if (ok == nil) {
			printErr(out)
			return 1
		} else {
			print(out)
			return 0
		}
	}
}

