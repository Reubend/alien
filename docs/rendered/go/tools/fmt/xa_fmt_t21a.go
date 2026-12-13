// [Alien pure view (go) | 6 fns, 0 structs | 1 effectful]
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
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
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Construct a rebuilt newtype CST list node tagged `'t21a-newtype` for custom layout emission.
// local
func xafT21aMkNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("t21a-newtype")}
}

// Register a newtype's type name and generated helper names (`make-<n>`, `<n>-p`, `<n>-<field>`, `<n>-with-<field>`) in topdefs.
func xafT21aAddNewtypeDefs(sn string, r2 any, topdefs XafStrset) XafStrset {
	fStr := func() any {
		if (pairp(r2) && pairp(alTail(r2))) {
			fn := xafSymLow(xafItemNode(alHead(alTail(r2))))
			if (fn == nil) {
				return "val"
			} else {
				return fn
			}
		} else {
			return "val"
		}
	}()
	t1 := alPut(alPut(alPut(topdefs, sn, true), alCat("make-", sn), true), alCat(sn, "-p"), true)
	return alNarrow[XafStrset](alPut(alPut(t1, alCat(sn, "-", fStr), true), alCat(sn, "-with-", fStr), true))
}

// Render a comment-free item inline at `col` within bounded single-line budget, or nil when multiline or over budget.
// local
func xafT21aInlineItem(src string, it []any, col int64) any {
	if ((!(xafItemTriv(it) == nil)) || (alLen(xafItemEol(it)) > 0)) {
		return nil
	} else {
		return xafTryEmitSingle(src, xafItemNode(it), col, -1)
	}
}

// Emit a `(newtype Hdr Base [field])` node: one line when it fits (<= 88 cols), else header + base then field.
func xafT21aEmitNewtype(src string, nd []any, hdS string, args [][]any, trail any, col int64) string {
	n := xafListLen(args)
	if ((n < 2) || (n > 3)) {
		return xafEmitClose(
			alCat("(", hdS, func() any { if (args == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)) }()),
			trail,
			alWrap((col + 2)),
		)
	} else {
		hdrIt := alHead(args)
		baseIt := alHead(alTail(args))
		hasF := (n == 3)
		fIt := func() any { if alTruthy(hasF) { return nth(2, args) }; return nil }()
		hcol := alWrap((col + alWrap((alLen(hdS) + 2))))
		hdrInl := xafT21aInlineItem(src, hdrIt, hcol)
		bcol := func() any { if (hdrInl == nil) { return alWrap((col + 2)) }; return alWrap((hcol + alWrap((alLen(hdrInl) + 1)))) }()
		baseInl := func() any { if (hdrInl == nil) { return nil }; return xafT21aInlineItem(src, baseIt, bcol) }()
		fcol := func() any { if (baseInl == nil) { return alWrap((col + 2)) }; return alWrap((bcol + alWrap((alLen(baseInl) + 1)))) }()
		fInl := func() any { if (alTruthy(hasF) && (!(baseInl == nil))) { return xafT21aInlineItem(src, fIt, fcol) }; return nil }()
		oneLine := func() any {
			if (!(trail == nil)) {
				return nil
			} else if ((hdrInl == nil) || (baseInl == nil)) {
				return nil
			} else if (alTruthy(hasF) && (fInl == nil)) {
				return nil
			} else {
				s := func() any { if alTruthy(hasF) { return alCat("(", hdS, " ", hdrInl, " ", baseInl, " ", fInl, ")") }; return alCat("(", hdS, " ", hdrInl, " ", baseInl, ")") }()
				if (alWrap((col + alLen(s))) <= 88) {
					return s
				} else {
					return nil
				}
			}
		}()
		if (!(oneLine == nil)) {
			return oneLine
		} else if (alTruthy(hasF) &&
			(!(hdrInl == nil)) &&
			(!(baseInl == nil)) &&
			(alWrap((col + alWrap((alLen(hdS) + alWrap((alLen(hdrInl) + alWrap((alLen(baseInl) + 4)))))))) <= 88)) {
			return xafEmitClose(
				alCat("(", hdS, " ", hdrInl, " ", baseInl, "\n", xafEmitLinesLoop(src, []any{fIt}, alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		} else if (!(hdrInl == nil)) {
			return xafEmitClose(
				alCat("(", hdS, " ", hdrInl, "\n", xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		} else {
			return xafEmitClose(
				alCat("(", hdS, "\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		}
	}
}

// Transform a `(newtype Hdr Base [field])` declaration: transform its base type and canonicalize layout when needed.
func xafT21aXformNewtype(nd []any, items [][]any, bound map[any]any, flags []any) (any, any) {
	n := xafListLen(items)
	if ((n < 3) || (n > 4)) {
		return nil, nd
	} else {
		hdIt := alHead(items)
		hdrIt := alHead(alTail(items))
		baseIt := nth(2, items)
		hdrNd := xafItemNode(hdrIt)
		b1 := func() any {
			if (alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)) && pairp(alTail(alAt(hdrNd, 1)))) {
				return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(
					alTail(alAt(hdrNd, 1)),
					alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{}),
				))
			} else {
				return bound
			}
		}()
		bchg, bnd2 := xafXformTypeNode(xafItemNode(baseIt), b1, flags)
		baseIt2 := func() any { if alTruthy(bchg) { return xafItemWithNode(baseIt, bnd2) }; return baseIt }()
		items2 := func() any { if (n == 4) { return []any{hdIt, hdrIt, baseIt2, nth(3, items)} }; return []any{hdIt, hdrIt, baseIt2} }()
		cand := xafT21aMkNode(items2, alAt(nd, 2))
		src := alMapGetOr(bound, "__xaf_src__", "")
		st := xafNodeStart(nd)
		en := xafNodeEnd(nd)
		if (alTruthy(bchg) || (st < 0) || (alLen(src) == 0)) {
			return true, cand
		} else {
			col := xafNodeCol(nd)
			hdS := xafEmitNode(src, xafItemNode(hdIt), alWrap((col + 1)))
			emitted := xafT21aEmitNewtype(src, cand, hdS, alTail(items2), alAt(nd, 2), col)
			if alEqual(emitted, alSub(src, st, en)) {
				return nil, nd
			} else {
				return true, cand
			}
		}
	}
}

// Exercise one-line fitting, header+base then field wrapping, module nesting, `->>` guard, and idempotence for newtype.
// !caps: (!io !fs !exec)
func xafRunWaveT21aSelfTests() any {
	flags := []any{true, true, true, true, nil, nil}
	return xafAllPass(
		xafStCase(
			"t21a-newtype-collapse-short",
			alCat("(newtype UserId\n", "  i64)\n", "(newtype Price\n", "  f64\n", "  amount)\n"),
			alCat("(newtype UserId i64)\n", "(newtype Price f64 amount)\n"),
			flags,
		),
		xafStUnchanged(
			"t21a-newtype-one-line-and-module",
			alCat("(newtype UserId i64)\n", "(newtype (Id a) i64)\n", "(newtype (Cb !e) (fn (i64) i64 !e))\n", "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(newtype Buf (!vec i64))\n", "(module acct\n", "  (export UserId make-userid userid-val)\n", "  (newtype UserId i64))\n"),
			flags,
		),
		xafStCase(
			"t21a-newtype-wrap-field-over-88",
			"(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999))) transaction-id)\n",
			alCat("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n", "  transaction-id)\n"),
			flags,
		),
		xafStCase(
			"t21a-newtype-wrap-base-and-field-over-88",
			"(newtype VeryLongAccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999999))) transaction-id)\n",
			alCat("(newtype VeryLongAccountTransactionIdentifier\n", "  (i64 p (and (>= p 1) (<= p 999999999999)))\n", "  transaction-id)\n"),
			flags,
		),
		func() any {
			s1 := alCat("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n", "  transaction-id)\n")
			okIdem := xafStUnchanged("t21a-newtype-wrap-idempotent", s1, flags)
			okBad := xafThreadBadHeadP("newtype")
			print(alCat(func() any { if alTruthy(okBad) { return "  [PASS] " }; return "[FAIL] " }(), "t21a-newtype-thread-bad-head"))
			return alAnd(okIdem, func() any { return okBad })
		}(),
	)
}

