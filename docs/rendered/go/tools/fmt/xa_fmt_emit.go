// [Alien pure view (go) | 77 fns, 0 structs | 0 effectful]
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
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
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
func alValues(xs ...any) []any { return xs }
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

// Scan string literal state across [i, end)
// Tail-recursive counter for leading ASCII spaces on a line.
// local
func xafCountLeadSpacesLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else if (alAt(s, i) == 32) {
		return xafCountLeadSpacesLoop(s, alWrap((i + 1)), n, alWrap((acc + 1)))
	} else {
		return acc
	}
}

// Count leading ASCII space characters on a line to compute relative indentation shifts.
func xafCountLeadSpaces(s any, i any, n any) any {
	return xafCountLeadSpacesLoop(s, i, n, 0)
}

// Shift indentation of subsequent lines in a verbatim span while leaving multi-line string/|symbol| bodies
// and blank/whitespace-only (including CRLF) lines untouched.
func xafReindentLines(s any, i any, n any, delta any, instr any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		nl := bytesFindByte(s, i, 10)
		lend := func() any { if (nl < 0) { return n }; return nl }()
		nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
		line := alSub(s, i, lend)
		nlS := func() any { if (nl < 0) { return "" }; return "\n" }()
		instr2 := xafScanMode(s, i, lend, instr, nil)
		hwsEnd := xafSkipHorizWs(s, i, lend)
		if (alTruthy(xafLitP(instr)) || (hwsEnd >= lend)) {
			return xafReindentLines(s, nxt, n, delta, instr2, alCons(alCat(line, nlS), acc))
		} else {
			lsp := xafCountLeadSpaces(s, i, lend)
			nind := alWrap((lsp + delta))
			cind := func() any { if (nind < 0) { return 0 }; return nind }()
			rest := alSub(s, alWrap((i + lsp)), lend)
			return xafReindentLines(s, nxt, n, delta, instr2, alCons(alCat(xafSpaces(cind), rest, nlS), acc))
		}
	}
}

// Emit an untouched source span verbatim, reindenting continuation lines only when its starting column changed.
func xafReindentSpan(src any, st any, en any, oldCol any, newCol any) any {
	raw := alSub(src, st, en)
	if ((oldCol == newCol) || (!alTruthy(xafHasNl(raw)))) {
		return raw
	} else {
		nl := bytesFindByte(raw, 0, 10)
		first := alSub(raw, 0, alWrap((nl + 1)))
		instr1 := xafScanMode(raw, 0, nl, nil, nil)
		delta := alWrap((newCol - oldCol))
		return alCat(first, xafReindentLines(raw, alWrap((nl + 1)), alLen(raw), delta, instr1, nil))
	}
}

// Render leading blank lines and `;` comments aligned to the target column.
func xafEmitTriv(triv any, col any, acc any) any {
	if (triv == nil) {
		return bytesConcat(reverse(acc))
	} else {
		t0 := alHead(triv)
		if alEq(alHead(t0), alSym("blank")) {
			return xafEmitTriv(alTail(triv), col, alCons("\n", acc))
		} else {
			return xafEmitTriv(alTail(triv), col, alCons(alCat(xafSpaces(col), alTail(t0), "\n"), acc))
		}
	}
}

// Close a formatted S-expression, breaking onto a new indented line if trailing comments are present.
func xafEmitClose(bodyS any, trail any, col any) any {
	trS := xafEmitTriv(xafStripBlankTriv(trail, nil), col, nil)
	needNl := alOr((alLen(trS) > 0), func() any { return xafHasTrailingLineCmt(bodyS) })
	if alTruthy(needNl) {
		return alCat(bodyS, "\n", trS, xafSpaces(col), ")")
	} else {
		return alCat(bodyS, ")")
	}
}

// Emit a CST item's node followed by any attached same-line EOL comment.
func xafEmitItemBody(src any, it any, col any) any {
	s := xafEmitNode(src, xafItemNode(it), col)
	eol := xafItemEol(it)
	if (alLen(eol) > 0) {
		return alCat(s, " ", eol)
	} else {
		return s
	}
}

// Render a sequence of CST items one per line aligned to a common column.
func xafEmitLinesLoop(src any, items any, col any, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := alHead(items)
		tr := xafEmitTriv(xafItemTriv(it), col, nil)
		bs := xafEmitItemBody(src, it, col)
		sep := func() any { if (alTail(items) == nil) { return "" }; return "\n" }()
		return xafEmitLinesLoop(src, alTail(items), col, alCons(alCat(tr, xafSpaces(col), bs, sep), acc))
	}
}

// Render `let`/`let*` binding pairs aligned under the opening binding paren, keeping comments intact.
func xafEmitLetBnds(src any, bitems any, bcol any, acc any, firstp any) any {
	if (bitems == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := alHead(bitems)
		tr := xafEmitTriv(xafItemTriv(it), bcol, nil)
		bs := xafEmitItemBody(src, it, bcol)
		sep := func() any { if (alTail(bitems) == nil) { return "" }; return "\n" }()
		if (alTruthy(firstp) && (alLen(tr) == 0)) {
			return xafEmitLetBnds(src, alTail(bitems), bcol, alCons(alCat(bs, sep), acc), nil)
		} else {
			pfx := func() any { if alTruthy(firstp) { return alCat("\n", tr, xafSpaces(bcol)) }; return alCat(tr, xafSpaces(bcol)) }()
			return xafEmitLetBnds(src, alTail(bitems), bcol, alCons(alCat(pfx, bs, sep), acc), nil)
		}
	}
}

// Return the tighter of two column caps, where a negative cap means unbounded.
// local
func xafMinEnd(a int64, b int64) int64 {
	if (a < 0) {
		return b
	} else if (b < 0) {
		return a
	} else if (a < b) {
		return a
	} else {
		return b
	}
}

// Return true when `end-col` fits within optional column cap `max-end` (negative means unbounded).
// local
func xafFitsEndP(endCol int64, maxEnd int64) bool {
	return ((maxEnd < 0) || (endCol <= maxEnd))
}

// Render a single CST item onto one line within `max-end`, or nil if multiline, over budget, or disallowed EOL comment.
func xafTryEmitItemSingle(src any, it any, col int64, maxEnd int64, allowEol bool) any {
	eol := xafItemEol(it)
	el := alLen(eol)
	if ((!alTruthy(allowEol)) && (el > 0)) {
		return nil
	} else {
		ndMax := func() any { if ((maxEnd < 0) || (el == 0)) { return maxEnd }; return alWrap((maxEnd - alWrap((el + 1)))) }()
		s := xafTryEmitSingle(src, xafItemNode(it), col, ndMax)
		if (s == nil) {
			return nil
		} else if (el > 0) {
			return alCat(s, " ", eol)
		} else {
			return s
		}
	}
}

// Render call arguments onto one line with bounded column budget `max-end`, returning nil in O(1) once exceeded.
func xafTryEmitInlineArgs(src any, items any, col int64, maxEnd int64, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := alHead(items)
		tr := xafItemTriv(it)
		eol := xafItemEol(it)
		if ((!(tr == nil)) || (alLen(eol) > 0) || ((maxEnd >= 0) && (col >= maxEnd))) {
			return nil
		} else {
			itemMax := func() any { if (maxEnd < 0) { return -1 }; return alWrap((maxEnd - 1)) }()
			s := xafTryEmitSingle(src, xafItemNode(it), col, itemMax)
			if (s == nil) {
				return nil
			} else {
				return xafTryEmitInlineArgs(
					src,
					alTail(items),
					(col + 1 + alLen(s)),
					maxEnd,
					alCons(alCat(" ", s), acc),
				)
			}
		}
	}
}

// True when a synthetic list node's special-form layout always emits at least one newline.
// local
func xafListAlwaysMlP(hn any, args any) bool {
	if (hn == nil) {
		return nil
	} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(alAt(xafItemNode(alHead(args)), 0), alSym("list"))) {
		return true
	} else if (alEqual(hn, "->>") && pairp(args) && pairp(alTail(args))) {
		return true
	} else if (alEqual(hn, "cond") && pairp(args)) {
		return true
	} else if (alEqual(hn, "if") && (xafListLen(args) >= 2)) {
		return true
	} else if (alTruthy(xafDefunHeadP(hn)) &&
		(xafListLen(args) >= 3) &&
		(!alTruthy(xafItemHasCmtsP(alHead(args)))) &&
		(!alTruthy(xafItemHasCmtsP(alHead(alTail(args)))))) {
		return true
	} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
		(xafListLen(args) >= 3) &&
		(!alTruthy(xafItemHasCmtsP(alHead(args))))) {
		return true
	} else if (alEqual(hn, "lambda") && pairp(args) && (!alTruthy(xafItemHasCmtsP(alHead(args))))) {
		_, lbody := xafSkipLambdaHeader(alTail(args))
		return (!(lbody == nil))
	} else if (pairp(args) &&
		pairp(alTail(args)) &&
		(alEqual(hn, "case") || alEqual(hn, "match") || alEqual(hn, "module")) &&
		(!alTruthy(xafItemHasCmtsP(alHead(args))))) {
		return true
	} else if (pairp(args) &&
		alTruthy(xafTraitImplHeadP(hn)) &&
		alEq(alAt(xafItemNode(alHead(args)), 0), alSym("list"))) {
		_, members := xafSplitTraitImplHdr(hn, args)
		return (!(members == nil))
	} else if (pairp(args) &&
		(alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "recv-match"))) {
		return true
	} else if alTruthy(func() any {
		bn := xafBaseSymName(hn)
		return (pairp(args) &&
			(xafListLen(args) >= 3) &&
			(alEqual(bn, "if-let") ||
				alEqual(bn, "when") ||
				alEqual(bn, "unless") ||
				alEqual(bn, "when-let")))
	}()) {
		return true
	} else {
		return nil
	}
}

// Emit a synthetic `(hd arg ...)` list onto one line within `lim`, or nil if it wraps or exceeds budget.
// local
func xafTryEmitListInline(src any, hdNd any, args any, trail any, col int64, lim int64) any {
	if ((lim >= 0) && (alWrap((col + 2)) >= lim)) {
		return nil
	} else {
		hdMax := func() any { if (lim < 0) { return -1 }; return alWrap((lim - func() any { if (args == nil) { return 1 }; return 2 }())) }()
		hdS := xafTryEmitSingle(src, hdNd, alWrap((col + 1)), hdMax)
		if (hdS == nil) {
			return nil
		} else if (args == nil) {
			if ((!(xafStripBlankTriv(trail, nil) == nil)) ||
				alTruthy(xafHasTrailingLineCmt(hdS)) ||
				(!(alTruthy(xafFitsEndP((col + 2 + alLen(hdS)), lim))))) {
				return nil
			} else {
				return alCat("(", hdS, ")")
			}
		} else if (!(trail == nil)) {
			return nil
		} else {
			inl := xafTryEmitInlineArgs(
				src,
				args,
				(col + 1 + alLen(hdS)),
				func() any { if (lim < 0) { return -1 }; return alWrap((lim - 1)) }(),
				nil,
			)
			if ((!(inl == nil)) && alTruthy(xafFitsEndP((col + 2 + alLen(hdS) + alLen(inl)), lim))) {
				return alCat("(", hdS, inl, ")")
			} else {
				return nil
			}
		}
	}
}

// Emit a synthetic list CST node onto one line within `max-end`, returning nil in O(1) when multiline.
// local
func xafTryEmitListSingle(src any, nd any, col int64, maxEnd int64) any {
	items := alAt(nd, 1)
	trail := alAt(nd, 2)
	if (items == nil) {
		if ((xafStripBlankTriv(trail, nil) == nil) && alTruthy(xafFitsEndP(alWrap((col + 2)), maxEnd))) {
			return "()"
		} else {
			return nil
		}
	} else {
		hdIt := alHead(items)
		hdNd := xafItemNode(hdIt)
		hn := xafSymLow(hdNd)
		args := alTail(items)
		tag := alVecGetOr(nd, 6, nil)
		if (alTruthy(xafItemHasCmtsP(hdIt)) || alTruthy(xafListAlwaysMlP(hn, args))) {
			return nil
		} else if (alEqual(hn, "->>") && pairp(args)) {
			initIt := alHead(args)
			if ((!(xafStripBlankTriv(xafItemTriv(initIt), nil) == nil)) ||
				(!(xafStripBlankTriv(trail, nil) == nil))) {
				return nil
			} else {
				is := xafTryEmitItemSingle(
					src,
					initIt,
					alWrap((col + 5)),
					func() any { if (maxEnd < 0) { return -1 }; return alWrap((maxEnd - 1)) }(),
					nil,
				)
				if ((!(is == nil)) &&
					(!alTruthy(xafHasTrailingLineCmt(is))) &&
					alTruthy(xafFitsEndP((col + 6 + alLen(is)), maxEnd))) {
					return alCat("(->> ", is, ")")
				} else {
					return nil
				}
			}
		} else if (alEqual(hn, "cond") && (args == nil)) {
			if ((xafStripBlankTriv(trail, nil) == nil) && alTruthy(xafFitsEndP(alWrap((col + 6)), maxEnd))) {
				return "(cond)"
			} else {
				return nil
			}
		} else if ((alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "recv-match")) &&
			(args == nil)) {
			return xafTryEmitListInline(src, hdNd, nil, trail, col, maxEnd)
		} else if (pairp(args) &&
			(alTail(args) == nil) &&
			(alEqual(hn, "case") || alEqual(hn, "match") || alEqual(hn, "module") || alEqual(hn, "lambda")) &&
			(!alTruthy(xafItemHasCmtsP(alHead(args))))) {
			if (!(xafStripBlankTriv(trail, nil) == nil)) {
				return nil
			} else {
				hdS := xafTryEmitSingle(
					src,
					hdNd,
					alWrap((col + 1)),
					func() any { if (maxEnd < 0) { return -1 }; return alWrap((maxEnd - 2)) }(),
				)
				a0S := func() any {
					if (hdS == nil) {
						return nil
					} else {
						return xafTryEmitItemSingle(
							src,
							alHead(args),
							(col + alLen(hn) + 2),
							func() any { if (maxEnd < 0) { return -1 }; return alWrap((maxEnd - 1)) }(),
							nil,
						)
					}
				}()
				if ((!(a0S == nil)) &&
					(!alTruthy(xafHasTrailingLineCmt(a0S))) &&
					alTruthy(xafFitsEndP((col + 3 + alLen(hdS) + alLen(a0S)), maxEnd))) {
					return alCat("(", hdS, " ", a0S, ")")
				} else {
					return nil
				}
			}
		} else if (pairp(args) &&
			alTruthy(xafTraitImplHeadP(hn)) &&
			alEq(alAt(xafItemNode(alHead(args)), 0), alSym("list"))) {
			return nil
		} else if alEq(tag, alSym("type-rec")) {
			return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, 88))
		} else if alEq(tag, alSym("t15-where-hdr")) {
			lim := xafMinEnd(maxEnd, 80)
			flat := xafT18bFlatEffectHeader(src, nd, col)
			if ((!(flat == nil)) &&
				(!alTruthy(xafHasNl(flat))) &&
				alTruthy(xafFitsEndP(alWrap((col + alLen(flat))), lim))) {
				return flat
			} else if (!(trail == nil)) {
				return nil
			} else {
				inl := xafTryEmitInlineArgs(src, items, alWrap((col + 1)), lim, nil)
				if ((!(inl == nil)) && alTruthy(xafFitsEndP((col + 1 + alLen(inl)), lim))) {
					return alCat("(", alSub(inl, 1, alLen(inl)), ")")
				} else {
					return nil
				}
			}
		} else if alEq(tag, alSym("t18-ty-pat")) {
			return xafTryEmitListInline(src, hdNd, args, trail, col, maxEnd)
		} else if alEq(tag, alSym("t18-bind-form")) {
			return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, 80))
		} else if alEq(tag, alSym("t21-len")) {
			flat := xafT21FlatLenNode(src, nd, col)
			if (!(flat == nil)) {
				if ((!alTruthy(xafHasNl(flat))) && alTruthy(xafFitsEndP(alWrap((col + alLen(flat))), maxEnd))) {
					return flat
				} else {
					return nil
				}
			} else {
				return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, 80))
			}
		} else if alEq(tag, alSym("t21a-newtype")) {
			lim := xafMinEnd(maxEnd, 88)
			n := xafListLen(args)
			if ((trail == nil) && ((n == 2) || (n == 3))) {
				return xafTryEmitListInline(src, hdNd, args, nil, col, lim)
			} else {
				return nil
			}
		} else {
			budget := func() any { if alEq(tag, alSym("type-or")) { return 88 }; return 80 }()
			return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, budget))
		}
	}
}

// Emit a synthetic dotted-pair CST node onto one line within `max-end`, or nil if multiline or over budget.
// local
func xafTryEmitDotSingle(src any, nd any, col int64, maxEnd int64) any {
	items := alAt(nd, 1)
	tailIt := alAt(nd, 2)
	trail := alAt(nd, 3)
	if ((!(trail == nil)) || (!(xafItemTriv(tailIt) == nil)) || (alLen(xafItemEol(tailIt)) > 0)) {
		return nil
	} else {
		dotLim := xafMinEnd(func() any { if (maxEnd < 0) { return 80 }; return alWrap((maxEnd + 1)) }(), 80)
		inlHd := xafTryEmitInlineArgs(src, items, alWrap((col + 1)), alWrap((dotLim - 4)), nil)
		if (inlHd == nil) {
			return nil
		} else {
			tCol := (col + 4 + alLen(inlHd))
			tS := xafTryEmitSingle(src, xafItemNode(tailIt), tCol, alWrap((dotLim - 1)))
			if ((!(tS == nil)) &&
				((col + 5 + alLen(inlHd) + alLen(tS)) <= 80) &&
				alTruthy(xafFitsEndP((col + 4 + alLen(inlHd) + alLen(tS)), maxEnd))) {
				return alCat("(", alSub(inlHd, 1, alLen(inlHd)), " . ", tS, ")")
			} else {
				return nil
			}
		}
	}
}

// Emit a CST node onto a single line within optional column cap `max-end`, or return nil in O(<=88) steps.
func xafTryEmitSingle(src any, nd any, col int64, maxEnd int64) any {
	st := xafNodeStart(nd)
	if (st >= 0) {
		en := xafNodeEnd(nd)
		n := alWrap((en - st))
		if ((!(alTruthy(xafFitsEndP(alWrap((col + n)), maxEnd)))) ||
			(bytesFindByteIn(src, st, en, 10) >= 0)) {
			return nil
		} else {
			return alSub(src, st, en)
		}
	} else {
		k := alAt(nd, 0)
		if alEq(k, alSym("atom")) {
			raw := alAt(nd, 1)
			if ((!(alTruthy(xafFitsEndP(alWrap((col + alLen(raw))), maxEnd)))) || alTruthy(xafHasNl(raw))) {
				return nil
			} else {
				return raw
			}
		} else if alEq(k, alSym("quote")) {
			qi := alAt(nd, 2)
			qstr := alAt(nd, 1)
			qtr := xafStripBlankTriv(xafItemTriv(qi), nil)
			if (!(qtr == nil)) {
				return nil
			} else {
				s := xafTryEmitItemSingle(src, qi, alWrap((col + alLen(qstr))), maxEnd, true)
				if (s == nil) {
					return nil
				} else {
					return alCat(qstr, s)
				}
			}
		} else if alEq(k, alSym("dot")) {
			return xafTryEmitDotSingle(src, nd, col, maxEnd)
		} else if alEq(k, alSym("vec")) {
			items := alAt(nd, 1)
			trail := alAt(nd, 2)
			if (items == nil) {
				if ((xafStripBlankTriv(trail, nil) == nil) && alTruthy(xafFitsEndP(alWrap((col + 3)), maxEnd))) {
					return "#()"
				} else {
					return nil
				}
			} else if (!(trail == nil)) {
				return nil
			} else {
				lim := xafMinEnd(maxEnd, 78)
				inl := xafTryEmitInlineArgs(src, items, alWrap((col + 2)), lim, nil)
				if ((!(inl == nil)) && alTruthy(xafFitsEndP((col + 2 + alLen(inl)), lim))) {
					return alCat("#(", alSub(inl, 1, alLen(inl)), ")")
				} else {
					return nil
				}
			}
		} else if alEq(k, alSym("list")) {
			return xafTryEmitListSingle(src, nd, col, maxEnd)
		} else {
			return nil
		}
	}
}

// Render one `cond` clause inline if short and comment-free, otherwise as a multi-line indented block.
func xafEmitCondClause(src any, ci any, col any) any {
	cnd := xafItemNode(ci)
	tr := xafEmitTriv(xafItemTriv(ci), col, nil)
	eol := xafItemEol(ci)
	eolS := func() any { if (alLen(eol) > 0) { return alCat(" ", eol) }; return "" }()
	if (!(alEq(alAt(cnd, 0), alSym("list")))) {
		return alCat(tr, xafSpaces(col), xafEmitNode(src, cnd, col), eolS)
	} else {
		citems := alAt(cnd, 1)
		if ((citems == nil) || (xafNodeStart(cnd) >= 0)) {
			return alCat(tr, xafSpaces(col), xafEmitNode(src, cnd, col), eolS)
		} else if (xafListLen(citems) == 2) {
			tIt := alHead(citems)
			bIt := alHead(alTail(citems))
			tTr := xafStripBlankTriv(xafItemTriv(tIt), nil)
			ts := xafEmitItemBody(src, tIt, alWrap((col + 1)))
			bTr := xafItemTriv(bIt)
			bsInline := func() any {
				if ((tTr == nil) &&
					(bTr == nil) &&
					(alAt(cnd, 2) == nil) &&
					(!alTruthy(xafHasNl(ts))) &&
					(!alTruthy(xafHasTrailingLineCmt(ts)))) {
					return xafTryEmitItemSingle(src, bIt, (col + 2 + alLen(ts)), 77, nil)
				} else {
					return nil
				}
			}()
			if ((!(bsInline == nil)) &&
				(!alTruthy(xafHasTrailingLineCmt(bsInline))) &&
				((col + 3 + alLen(ts) + alLen(bsInline)) <= 78)) {
				return alCat(tr, xafSpaces(col), "(", ts, " ", bsInline, ")", eolS)
			} else {
				bcol := alWrap((col + 1))
				ttrS := xafEmitTriv(tTr, bcol, nil)
				tHdr := func() any { if (tTr == nil) { return alCat("(", ts) }; return alCat("(\n", ttrS, xafSpaces(bcol), ts) }()
				btrS := xafEmitTriv(bTr, bcol, nil)
				bs := xafEmitItemBody(src, bIt, bcol)
				inner := alCat(tHdr, "\n", btrS, xafSpaces(bcol), bs)
				return alCat(tr, xafSpaces(col), xafEmitClose(inner, alAt(cnd, 2), bcol), eolS)
			}
		} else {
			tIt := alHead(citems)
			tTr := xafStripBlankTriv(xafItemTriv(tIt), nil)
			bcol := alWrap((col + 1))
			ts := xafEmitItemBody(src, tIt, bcol)
			tHdr := func() any { if (tTr == nil) { return alCat("(", ts) }; return alCat("(\n", xafEmitTriv(tTr, bcol, nil), xafSpaces(bcol), ts) }()
			restS := xafEmitLinesLoop(src, alTail(citems), bcol, nil)
			inner := alCat(tHdr, "\n", restS)
			return alCat(tr, xafSpaces(col), xafEmitClose(inner, alAt(cnd, 2), bcol), eolS)
		}
	}
}

// Render all clauses of a `cond` form separated by newlines.
func xafEmitCondClauses(src any, cls any, col any, acc any) any {
	if (cls == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := xafEmitCondClause(src, alHead(cls), col)
		sep := func() any { if (alTail(cls) == nil) { return "" }; return "\n" }()
		return xafEmitCondClauses(src, alTail(cls), col, alCons(alCat(s, sep), acc))
	}
}

// Scan backward for `/` to separate module prefixes from base symbol names.
func xafFindLastSlash(s any, i any) any {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xafFindLastSlash(s, alWrap((i - 1)))
	}
}

// Strip any `mod/` qualifier from a symbol to recognize aliased Tier 1 layout forms.
func xafBaseSymName(hn any) any {
	if (hn == nil) {
		return nil
	} else {
		sl := xafFindLastSlash(hn, alWrap((alLen(hn) - 1)))
		if (sl < 0) {
			return hn
		} else {
			return alSub(hn, alWrap((sl + 1)), alLen(hn))
		}
	}
}

// Try rendering call arguments onto one line; return nil if any argument has comments or newlines.
func xafEmitInlineArgs(src any, items any, col any, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := alHead(items)
		tr := xafItemTriv(it)
		eol := xafItemEol(it)
		s := xafEmitNode(src, xafItemNode(it), col)
		if ((!(tr == nil)) || (alLen(eol) > 0) || alTruthy(xafHasNl(s))) {
			return nil
		} else {
			return xafEmitInlineArgs(src, alTail(items), (col + 1 + alLen(s)), alCons(alCat(" ", s), acc))
		}
	}
}

// Compute the ending column of the final line of a rendered string that starts at `start-col`.
// local
func xafLastLineCol(s string, startCol int64) int64 {
	nl := xafFindLastNl(s, alWrap((alLen(s) - 1)))
	if (nl < 0) {
		return alWrap((startCol + alLen(s)))
	} else {
		return alWrap((alWrap((alLen(s) - nl)) - 1))
	}
}

// Render a function definition's optional `-> RetType` and `!cap` annotations inline when single-line, or cleanly aligned when multiline.
func xafEmitDefunHdr(src any, hdr any, col any, hdrCol any) any {
	if (hdr == nil) {
		return ""
	} else {
		lim := func() any { if alEq(alVecGetOr(xafItemNode(alHead(hdr)), 7, nil), alSym("t12-ret")) { return 88 }; return -1 }()
		hs := xafTryEmitInlineArgs(src, hdr, hdrCol, lim, nil)
		if ((!(hs == nil)) && ((lim < 0) || (alWrap((hdrCol + alLen(hs))) <= 88))) {
			return hs
		} else {
			hcol := alWrap((col + 2))
			aIt := alHead(hdr)
			if (pairp(alTail(hdr)) &&
				alEqual(xafSymLow(xafItemNode(aIt)), "->") &&
				(alLen(xafItemEol(aIt)) == 0) &&
				(xafItemTriv(alHead(alTail(hdr))) == nil)) {
				aTr := xafEmitTriv(xafItemTriv(aIt), hcol, nil)
				rS := xafEmitItemBody(src, alHead(alTail(hdr)), alWrap((hcol + 3)))
				rest := alTail(alTail(hdr))
				restS := func() any { if (rest == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, rest, hcol, nil)) }()
				return alCat("\n", aTr, xafSpaces(hcol), "-> ", rS, restS)
			} else {
				return alCat("\n", xafEmitLinesLoop(src, hdr, hcol, nil))
			}
		}
	}
}

// Render additional `trait` (`:super <arg>`) or parameterized `impl` (`<trait-app>`) header items
// on the opening line when comment-free, breaking to `col + 2` only for leading trivia or prior EOL comments.
// local
func xafEmitTraitHdrRest(src string, items [][]any, col int64, curCol int64, acc XafStrlist) string {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := alHead(items)
		tr := xafItemTriv(it)
		eol := xafItemEol(it)
		needNl := ((curCol < 0) || (!(tr == nil)))
		icol := func() any { if alTruthy(needNl) { return alWrap((col + 2)) }; return alWrap((curCol + 1)) }()
		pfx := func() any { if alTruthy(needNl) { return alCat("\n", xafEmitTriv(tr, icol, nil), xafSpaces(icol)) }; return " " }()
		bs := xafT18bEmitTraitHdrItem(src, it, icol)
		nextCol := func() any { if ((alLen(eol) > 0) || alTruthy(xafHasNl(bs))) { return -1 }; return alWrap((icol + alLen(bs))) }()
		return xafEmitTraitHdrRest(src, alTail(items), col, nextCol, alCons(alCat(pfx, bs), acc))
	}
}

// Wave-T11 trait and impl arm of `xaf-emit-node`: lays out a `trait`/`impl` form's header items and its members,
// keeping the first header item on the head line when it carries no leading trivia.
func xafEmitTraitImpl(src any, hn any, args any, hdS any, trail any, col any) any {
	hdr, members := xafSplitTraitImplHdr(hn, args)
	a0 := alHead(hdr)
	hdrS := func() any {
		if (xafItemTriv(a0) == nil) {
			a0Col := (col + alLen(hn) + 2)
			a0S := xafT18bEmitTraitHdrItem(src, a0, a0Col)
			endCol := func() any { if ((alLen(xafItemEol(a0)) > 0) || alTruthy(xafHasNl(a0S))) { return -1 }; return alWrap((a0Col + alLen(a0S))) }()
			return alCat(" ", a0S, xafEmitTraitHdrRest(src, alTail(hdr), col, endCol, nil))
		} else {
			return xafEmitTraitHdrRest(src, hdr, col, -1, nil)
		}
	}()
	restS := func() any { if (members == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, members, alWrap((col + 2)), nil)) }()
	return xafEmitClose(alCat("(", hdS, hdrS, restS), trail, alWrap((col + 2)))
}

// Pretty-print a dotted-pair CST node inline when short and comment-free, else multi-line.
// local
func xafEmitDotNode(src any, nd any, col any) any {
	inl := xafTryEmitDotSingle(src, nd, col, 80)
	if (!(inl == nil)) {
		return inl
	} else {
		items := alAt(nd, 1)
		tailIt := alAt(nd, 2)
		trail := alAt(nd, 3)
		bcol := alWrap((col + 2))
		hdS := xafEmitLinesLoop(src, items, bcol, nil)
		tTrS := xafEmitTriv(xafItemTriv(tailIt), bcol, nil)
		tBs := xafEmitItemBody(src, tailIt, alWrap((bcol + 2)))
		return xafEmitClose(alCat("(\n", hdS, "\n", tTrS, xafSpaces(bcol), ". ", tBs), trail, bcol)
	}
}

// Pretty-print a `let`/`let*`/`par-let` list node with aligned bindings and body lines.
// local
func xafEmitListLet(src any, hdS any, hn any, args any, trail any, col any) any {
	bndsIt := alHead(args)
	bndsNd := xafItemNode(bndsIt)
	bitems := alAt(bndsNd, 1)
	bndsTr := xafStripBlankTriv(xafItemTriv(bndsIt), nil)
	bndsEol := xafItemEol(bndsIt)
	bndsEolS := func() any { if (alLen(bndsEol) > 0) { return alCat(" ", bndsEol) }; return "" }()
	bcol := func() any { if (bndsTr == nil) { return (col + alLen(hn) + 3) }; return alWrap((col + 3)) }()
	bstr := func() any { if (bitems == nil) { return xafEmitClose("(", alAt(bndsNd, 2), bcol) }; return xafEmitClose(alCat("(", xafEmitLetBnds(src, bitems, bcol, nil, true)), alAt(bndsNd, 2), bcol) }()
	bodyS := xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)
	inner := func() any { if (bndsTr == nil) { return alCat("(", hdS, " ", bstr, bndsEolS, "\n", bodyS) }; return alCat("(", hdS, "\n", xafEmitTriv(bndsTr, alWrap((col + 2)), nil), xafSpaces(alWrap((col + 2))), bstr, bndsEolS, "\n", bodyS) }()
	return xafEmitClose(inner, trail, alWrap((col + 2)))
}

// Pretty-print a `(->> init step ...)` thread form with one step per indented line.
// local
func xafEmitListThread(src any, args any, trail any, col any) any {
	initIt := alHead(args)
	steps := alTail(args)
	initTr := xafStripBlankTriv(xafItemTriv(initIt), nil)
	if (steps == nil) {
		if (initTr == nil) {
			return xafEmitClose(
				alCat("(->> ", xafEmitItemBody(src, initIt, alWrap((col + 5)))),
				trail,
				alWrap((col + 2)),
			)
		} else {
			return xafEmitClose(
				alCat("(->>\n", xafEmitTriv(initTr, alWrap((col + 2)), nil), xafSpaces(alWrap((col + 2))), xafEmitItemBody(src, initIt, alWrap((col + 2)))),
				trail,
				alWrap((col + 2)),
			)
		}
	} else {
		stS := xafEmitLinesLoop(src, steps, alWrap((col + 2)), nil)
		initInl := func() any { if (initTr == nil) { return xafTryEmitItemSingle(src, initIt, alWrap((col + 5)), -1, true) }; return nil }()
		hdr := func() any { if (!(initInl == nil)) { return alCat("(->> ", initInl, "\n") }; return alCat("(->>\n", xafEmitTriv(initTr, alWrap((col + 2)), nil), xafSpaces(alWrap((col + 2))), xafEmitItemBody(src, initIt, alWrap((col + 2))), "\n") }()
		return xafEmitClose(alCat(hdr, stS), trail, alWrap((col + 2)))
	}
}

// Pretty-print a `def`/`def-`/`defun`/`defun-local` form with its header, return type, and body.
// local
func xafEmitListDefun(src any, hdS any, hn any, args any, trail any, col any) any {
	hdr, body := xafSkipDefunHeader(alTail(alTail(args)))
	nmCol := (col + alLen(hn) + 2)
	nmS := xafEmitItemBody(src, alHead(args), nmCol)
	nmMl := xafHasNl(nmS)
	psCol := func() any { if alTruthy(nmMl) { return alWrap((col + 2)) }; return alWrap((alWrap((nmCol + alLen(nmS))) + 1)) }()
	psSep := func() any { if alTruthy(nmMl) { return alCat("\n", xafSpaces(psCol)) }; return " " }()
	psS := xafEmitItemBody(src, alHead(alTail(args)), psCol)
	hdrCol := alWrap((xafLastLineCol(psS, psCol) + 1))
	hdrS := xafEmitDefunHdr(src, hdr, col, hdrCol)
	bS := xafEmitLinesLoop(src, body, alWrap((col + 2)), nil)
	return xafEmitClose(alCat("(", hdS, " ", nmS, psSep, psS, hdrS, "\n", bS), trail, alWrap((col + 2)))
}

// Pretty-print a `mv-let` or `bind` form, breaking the producer onto its own line when wide.
// local
func xafEmitListMvlet(src any, hdS any, hn any, args any, trail any, col any) any {
	vsS := xafEmitItemBody(src, alHead(args), (col + alLen(hn) + 2))
	prIt := alHead(alTail(args))
	prCol := (col + alLen(hn) + 3 + alLen(vsS))
	prInl := func() any { if (xafItemTriv(prIt) == nil) { return xafTryEmitItemSingle(src, prIt, prCol, 83, true) }; return nil }()
	bS := xafEmitLinesLoop(src, alTail(alTail(args)), alWrap((col + 2)), nil)
	hdr := func() any { if ((!(prInl == nil)) && ((prCol + 1 + alLen(prInl)) <= 84)) { return alCat("(", hdS, " ", vsS, " ", prInl, "\n") }; return alCat("(", hdS, " ", vsS, "\n", xafEmitTriv(xafItemTriv(prIt), alWrap((col + 2)), nil), xafSpaces(alWrap((col + 2))), xafEmitItemBody(src, prIt, alWrap((col + 2))), "\n") }()
	return xafEmitClose(alCat(hdr, bS), trail, alWrap((col + 2)))
}

// Pretty-print a general call list inline when within budget (88 cols for tagged type-position singleton unions, 80 otherwise), else one arg per line.
// local
func xafEmitListDefault(src any, nd any, hdS any, args any, trail any, col any) any {
	budget := func() any { if alEq(alVecGetOr(nd, 6, nil), alSym("type-or")) { return 88 }; return 80 }()
	inl := func() any { if ((trail == nil) && (!alTruthy(xafHasNl(hdS)))) { return xafTryEmitInlineArgs(src, args, (col + 1 + alLen(hdS)), alWrap((budget - 1)), nil) }; return nil }()
	if ((!(inl == nil)) && ((col + 2 + alLen(hdS) + alLen(inl)) <= budget)) {
		return alCat("(", hdS, inl, ")")
	} else if (args == nil) {
		return xafEmitClose(alCat("(", hdS), trail, alWrap((col + 2)))
	} else {
		a0It := alHead(args)
		a0Col := (col + 2 + alLen(hdS))
		a0S := func() any { if (xafItemTriv(a0It) == nil) { return xafTryEmitItemSingle(src, a0It, a0Col, 75, true) }; return nil }()
		if ((!(a0S == nil)) && ((col + 3 + alLen(hdS) + alLen(a0S)) <= 76)) {
			restS := func() any { if (alTail(args) == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)) }()
			return xafEmitClose(alCat("(", hdS, " ", a0S, restS), trail, alWrap((col + 2)))
		} else {
			return xafEmitClose(
				alCat("(", hdS, "\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		}
	}
}

// Pretty-print a list CST node by dispatching special forms and macro layouts to focused emitters.
// local
func xafEmitListNode(src any, nd any, col any) any {
	items := alAt(nd, 1)
	trail := alAt(nd, 2)
	if (items == nil) {
		return xafEmitClose("(", trail, alWrap((col + 2)))
	} else {
		hdIt := alHead(items)
		hdNd := xafItemNode(hdIt)
		hn := xafSymLow(hdNd)
		args := alTail(items)
		hdS := xafEmitNode(src, hdNd, alWrap((col + 1)))
		if alTruthy(xafItemHasCmtsP(hdIt)) {
			hdTr := xafStripBlankTriv(xafItemTriv(hdIt), nil)
			hdB := xafEmitItemBody(
				src,
				hdIt,
				func() any { if (hdTr == nil) { return alWrap((col + 1)) }; return alWrap((col + 2)) }(),
			)
			pfx := func() any { if (hdTr == nil) { return alCat("(", hdB) }; return alCat("(\n", xafEmitTriv(hdTr, alWrap((col + 2)), nil), xafSpaces(alWrap((col + 2))), hdB) }()
			restS := func() any { if (args == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)) }()
			return xafEmitClose(alCat(pfx, restS), trail, alWrap((col + 2)))
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(alAt(xafItemNode(alHead(args)), 0), alSym("list"))) {
			return xafEmitListLet(src, hdS, hn, args, trail, col)
		} else if (alEqual(hn, "->>") && pairp(args)) {
			return xafEmitListThread(src, args, trail, col)
		} else if alEqual(hn, "cond") {
			if (args == nil) {
				return xafEmitClose("(cond", trail, alWrap((col + 2)))
			} else {
				cs := xafEmitCondClauses(src, args, alWrap((col + 2)), nil)
				return xafEmitClose(alCat("(cond\n", cs), trail, alWrap((col + 2)))
			}
		} else if (alEqual(hn, "if") && (xafListLen(args) >= 2)) {
			tIt := alHead(args)
			tTr := xafStripBlankTriv(xafItemTriv(tIt), nil)
			bS := xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)
			hdr := func() any { if (tTr == nil) { return alCat("(if ", xafEmitItemBody(src, tIt, alWrap((col + 4))), "\n") }; return alCat("(if\n", xafEmitTriv(tTr, alWrap((col + 2)), nil), xafSpaces(alWrap((col + 2))), xafEmitItemBody(src, tIt, alWrap((col + 2))), "\n") }()
			return xafEmitClose(alCat(hdr, bS), trail, alWrap((col + 2)))
		} else if (alTruthy(xafDefunHeadP(hn)) &&
			(xafListLen(args) >= 3) &&
			(!alTruthy(xafItemHasCmtsP(alHead(args)))) &&
			(!alTruthy(xafItemHasCmtsP(alHead(alTail(args)))))) {
			return xafEmitListDefun(src, hdS, hn, args, trail, col)
		} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
			(xafListLen(args) >= 3) &&
			(!alTruthy(xafItemHasCmtsP(alHead(args))))) {
			return xafEmitListMvlet(src, hdS, hn, args, trail, col)
		} else if (alEqual(hn, "lambda") && pairp(args) && (!alTruthy(xafItemHasCmtsP(alHead(args))))) {
			lhdr, lbody := xafSkipLambdaHeader(alTail(args))
			psCol := (col + alLen(hn) + 2)
			psS := xafEmitItemBody(src, alHead(args), psCol)
			hdrCol := alWrap((xafLastLineCol(psS, psCol) + 1))
			hdrS := xafEmitDefunHdr(src, lhdr, col, hdrCol)
			restS := func() any { if (lbody == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, lbody, alWrap((col + 2)), nil)) }()
			return xafEmitClose(alCat("(", hdS, " ", psS, hdrS, restS), trail, alWrap((col + 2)))
		} else if (pairp(args) &&
			(alEqual(hn, "case") || alEqual(hn, "match") || alEqual(hn, "module")) &&
			(!alTruthy(xafItemHasCmtsP(alHead(args))))) {
			a0S := xafEmitItemBody(src, alHead(args), (col + alLen(hn) + 2))
			restS := func() any { if (alTail(args) == nil) { return "" }; return alCat("\n", xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)) }()
			return xafEmitClose(alCat("(", hdS, " ", a0S, restS), trail, alWrap((col + 2)))
		} else if (pairp(args) &&
			alTruthy(xafTraitImplHeadP(hn)) &&
			alEq(alAt(xafItemNode(alHead(args)), 0), alSym("list"))) {
			return xafEmitTraitImpl(src, hn, args, hdS, trail, col)
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "recv-match")) {
			if (args == nil) {
				return xafEmitClose(alCat("(", hdS), trail, alWrap((col + 2)))
			} else {
				return xafEmitClose(
					alCat("(", hdS, "\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)),
					trail,
					alWrap((col + 2)),
				)
			}
		} else if alTruthy(func() any {
			bn := xafBaseSymName(hn)
			return (pairp(args) &&
				(xafListLen(args) >= 3) &&
				(alEqual(bn, "if-let") ||
					alEqual(bn, "when") ||
					alEqual(bn, "unless") ||
					alEqual(bn, "when-let")))
		}()) {
			a0It := alHead(args)
			a0S := func() any { if (xafItemTriv(a0It) == nil) { return xafTryEmitItemSingle(src, a0It, (col + 2 + alLen(hdS)), 75, true) }; return nil }()
			if ((!(a0S == nil)) && ((col + 3 + alLen(hdS) + alLen(a0S)) <= 76)) {
				restS := xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)
				return xafEmitClose(alCat("(", hdS, " ", a0S, "\n", restS), trail, alWrap((col + 2)))
			} else {
				return xafEmitClose(
					alCat("(", hdS, "\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)),
					trail,
					alWrap((col + 2)),
				)
			}
		} else if alEq(alVecGetOr(nd, 6, nil), alSym("type-rec")) {
			return xafT15EmitRecord(src, nd, hdS, args, trail, col)
		} else if alEq(alVecGetOr(nd, 6, nil), alSym("t15-where-hdr")) {
			return xafT15EmitWhereHdr(src, nd, col)
		} else if alEq(alVecGetOr(nd, 6, nil), alSym("t18-ty-pat")) {
			return xafT18EmitTyPat(src, nd, hdS, args, trail, col)
		} else if alEq(alVecGetOr(nd, 6, nil), alSym("t18-bind-form")) {
			return xafT18EmitBindForm(src, nd, hdS, hn, args, trail, col)
		} else if alEq(alVecGetOr(nd, 6, nil), alSym("t21-len")) {
			flat := xafT21FlatLenNode(src, nd, col)
			if (!(flat == nil)) {
				return flat
			} else {
				return xafEmitListDefault(src, nd, hdS, args, trail, col)
			}
		} else if alEq(alVecGetOr(nd, 6, nil), alSym("t21a-newtype")) {
			return xafT21aEmitNewtype(src, nd, hdS, args, trail, col)
		} else {
			return xafEmitListDefault(src, nd, hdS, args, trail, col)
		}
	}
}

// Pretty-print a CST node: verbatim-reindent unmodified spans and lay out rewritten forms cleanly.
func xafEmitNode(src any, nd any, col any) any {
	st := xafNodeStart(nd)
	if (st >= 0) {
		return xafReindentSpan(src, st, xafNodeEnd(nd), xafNodeCol(nd), col)
	} else {
		k := alAt(nd, 0)
		if alEq(k, alSym("atom")) {
			return alAt(nd, 1)
		} else if alEq(k, alSym("quote")) {
			qi := alAt(nd, 2)
			qtr := xafStripBlankTriv(xafItemTriv(qi), nil)
			if (qtr == nil) {
				return alCat(alAt(nd, 1), xafEmitItemBody(src, qi, alWrap((col + alLen(alAt(nd, 1))))))
			} else {
				return alCat(alAt(nd, 1), "\n", xafEmitTriv(qtr, col, nil), xafSpaces(col), xafEmitItemBody(src, qi, col))
			}
		} else if alEq(k, alSym("dot")) {
			return xafEmitDotNode(src, nd, col)
		} else if alEq(k, alSym("vec")) {
			items := alAt(nd, 1)
			trail := alAt(nd, 2)
			if (items == nil) {
				return xafEmitClose("#(", trail, alWrap((col + 2)))
			} else {
				inl := func() any { if (trail == nil) { return xafTryEmitInlineArgs(src, items, alWrap((col + 2)), 78, nil) }; return nil }()
				if ((!(inl == nil)) && ((col + 2 + alLen(inl)) <= 78)) {
					return alCat("#(", alSub(inl, 1, alLen(inl)), ")")
				} else {
					return xafEmitClose(
						alCat("#(\n", xafEmitLinesLoop(src, items, alWrap((col + 2)), nil)),
						trail,
						alWrap((col + 2)),
					)
				}
			}
		} else if alEq(k, alSym("list")) {
			return xafEmitListNode(src, nd, col)
		} else {
			return ""
		}
	}
}

// Render top-level CST items as fragments for a single final join with the shebang and trailing trivia.
func xafEmitTopLoop(src any, items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		tr := xafEmitTriv(xafItemTriv(it), 0, nil)
		bs := xafEmitItemBody(src, it, 0)
		return xafEmitTopLoop(src, alTail(items), alCons("\n", alCons(bs, alCons(tr, acc))))
	}
}

// Join formatted fragments once before checking the output against the compiler reader.
func xafEmitChecked(src string, sbPfx string, items any, trail any) any {
	gitems := xafGuardLeadShebang(sbPfx, items)
	body := xafEmitTopLoop(src, gitems, []any{sbPfx})
	tailS := xafEmitTriv(trail, 0, nil)
	return xafCheckedOut(sbPfx, bytesConcat(reverse(alCons(tailS, body))))
}

// The compiler's own reader (pure builtin try-parse-lisp) is the oracle for what is valid source. Run it inside
// an arena and drop the parsed AST immediately on ok so large files never pin tens of MB on the GC heap.
func xafRefParse(src string) XafParseres {
	// with-arena
	r := tryParseLisp(src)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alCons(true, nil)
	} else {
		return alCons(nil, alAt(r, 1))
	}
}

// Bar-quote a bare atom (escaping '|' and '\') so a leading `#!` symbol cannot become a byte-0 shebang.
func xafBarEscapeAtom(s string, i int64, n int64, acc XafStrlist) string {
	if (i >= n) {
		return bytesConcat(reverse(alCons("|", acc)))
	} else {
		c := alAt(s, i)
		if (c == 124) {
			return xafBarEscapeAtom(s, alWrap((i + 1)), n, alCons("\\|", acc))
		} else if (c == 92) {
			return xafBarEscapeAtom(s, alWrap((i + 1)), n, alCons("\\\\", acc))
		} else {
			return xafBarEscapeAtom(s, alWrap((i + 1)), n, alCons(alSub(s, i, alWrap((i + 1))), acc))
		}
	}
}

// Guard the first top-level item against starting at byte offset 0 with `#!` when the input had no shebang.
func xafGuardLeadShebang(sbPfx string, items any) any {
	if ((alLen(sbPfx) > 0) || (items == nil)) {
		return items
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		if ((xafItemTriv(it) == nil) &&
			alEq(alAt(nd, 0), alSym("atom")) &&
			alTruthy(func() any {
				raw := alAt(nd, 1)
				return ((alLen(raw) >= 2) && (alAt(raw, 0) == 35) && (alAt(raw, 1) == 33))
			}())) {
			raw := alAt(nd, 1)
			qraw := xafBarEscapeAtom(raw, 0, alLen(raw), []any{"|"})
			nnd := []any{alSym("atom"), qraw, alAt(nd, 2), -1, -1, 0, true}
			return alCons(xafMkItem(nil, nnd, xafItemEol(it)), alTail(items))
		} else {
			return items
		}
	}
}

// Advance past ASCII whitespace and `;`-to-newline comments during zero-CST raw prescanning.
// local
func xafRawSkipWs(src string, i int64, n int64) int64 {
	p := bytesSkipWs(src, i)
	if (p >= n) {
		return n
	} else if (alAt(src, p) == 59) {
		nl := bytesFindByte(src, alWrap((p + 1)), 10)
		if (nl < 0) {
			return n
		} else {
			return xafRawSkipWs(src, alWrap((nl + 1)), n)
		}
	} else {
		return p
	}
}

// Skip a balanced S-expression starting with `depth >= 1`, returning `(values 'fb p)` early if it passes `limit`.
// local
func xafRawSkipBalancedLim(src string, i int64, n int64, limit int64, depth int64) (any, any) {
	if (i >= n) {
		return nil, n
	} else {
		c0 := alAt(src, i)
		p := func() any {
			if ((c0 == 41) || (c0 == 40)) {
				return i
			} else if (c0 == 32) {
				j := alWrap((i + 1))
				if ((j < n) &&
					alTruthy(func() any {
						c1 := alAt(src, j)
						return ((c1 > 32) && (!(c1 == 59)))
					}())) {
					return j
				} else {
					return xafRawSkipWs(src, j, n)
				}
			} else if ((c0 > 32) && (!(c0 == 59))) {
				return i
			} else {
				return xafRawSkipWs(src, i, n)
			}
		}()
		if (p >= n) {
			return nil, n
		} else if (p > limit) {
			return alSym("fb"), p
		} else {
			c := alAt(src, p)
			if (c == 41) {
				if (depth <= 1) {
					return true, alWrap((p + 1))
				} else {
					return xafRawSkipBalancedLim(src, alWrap((p + 1)), n, limit, alWrap((depth - 1)))
				}
			} else if (c == 40) {
				return xafRawSkipBalancedLim(src, alWrap((p + 1)), n, limit, alWrap((depth + 1)))
			} else if ((c == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
				return xafRawSkipBalancedLim(src, alWrap((p + 2)), n, limit, alWrap((depth + 1)))
			} else if ((c == 34) || (c == 124)) {
				ok, endPos, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, c, -1)
				if (ok == nil) {
					return nil, n
				} else {
					return xafRawSkipBalancedLim(src, endPos, n, limit, depth)
				}
			} else if ((c == 39) || (c == 96)) {
				return xafRawSkipBalancedLim(src, alWrap((p + 1)), n, limit, depth)
			} else if (c == 44) {
				step := func() any { if ((alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
				return xafRawSkipBalancedLim(src, alWrap((p + step)), n, limit, depth)
			} else {
				end := bytesScanAtom(src, p)
				return xafRawSkipBalancedLim(
					src,
					func() any { if (end <= p) { return alWrap((p + 1)) }; return end }(),
					n,
					limit,
					depth,
				)
			}
		}
	}
}

// Skip a balanced S-expression starting with `depth >= 1` after `(` or `#(`, returning `(values ok next-pos)` without CST allocation.
// local
func xafRawSkipBalanced(src string, i int64, n int64, depth int64) (any, any) {
	if (i >= n) {
		return nil, n
	} else {
		c0 := alAt(src, i)
		p := func() any {
			if ((c0 == 41) || (c0 == 40)) {
				return i
			} else if (c0 == 32) {
				j := alWrap((i + 1))
				if ((j < n) &&
					alTruthy(func() any {
						c1 := alAt(src, j)
						return ((c1 > 32) && (!(c1 == 59)))
					}())) {
					return j
				} else {
					return xafRawSkipWs(src, j, n)
				}
			} else if ((c0 > 32) && (!(c0 == 59))) {
				return i
			} else {
				return xafRawSkipWs(src, i, n)
			}
		}()
		if (p >= n) {
			return nil, n
		} else {
			c := alAt(src, p)
			if (c == 41) {
				if (depth <= 1) {
					return true, alWrap((p + 1))
				} else {
					return xafRawSkipBalanced(src, alWrap((p + 1)), n, alWrap((depth - 1)))
				}
			} else if (c == 40) {
				return xafRawSkipBalanced(src, alWrap((p + 1)), n, alWrap((depth + 1)))
			} else if ((c == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
				return xafRawSkipBalanced(src, alWrap((p + 2)), n, alWrap((depth + 1)))
			} else if ((c == 34) || (c == 124)) {
				ok, endPos, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, c, -1)
				if (ok == nil) {
					return nil, n
				} else {
					return xafRawSkipBalanced(src, endPos, n, depth)
				}
			} else if ((c == 39) || (c == 96)) {
				return xafRawSkipBalanced(src, alWrap((p + 1)), n, depth)
			} else if (c == 44) {
				step := func() any { if ((alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
				return xafRawSkipBalanced(src, alWrap((p + step)), n, depth)
			} else {
				end := bytesScanAtom(src, p)
				return xafRawSkipBalanced(
					src,
					func() any { if (end <= p) { return alWrap((p + 1)) }; return end }(),
					n,
					depth,
				)
			}
		}
	}
}

// Skip one single raw datum (used for quoted forms that `xaf-items-have-uq-or-imp-loop` does not descend into).
// local
func xafRawSkipDatum(src string, i int64, n int64) (any, any) {
	p := xafRawSkipWs(src, i, n)
	if (p >= n) {
		return nil, n
	} else {
		c := alAt(src, p)
		if (c == 41) {
			return nil, p
		} else if (c == 40) {
			return xafRawSkipBalanced(src, alWrap((p + 1)), n, 1)
		} else if ((c == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
			return xafRawSkipBalanced(src, alWrap((p + 2)), n, 1)
		} else if ((c == 34) || (c == 124)) {
			ok, endPos, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, c, -1)
			if (ok == nil) {
				return nil, n
			} else {
				return true, endPos
			}
		} else if ((c == 39) || (c == 96)) {
			return xafRawSkipDatum(src, alWrap((p + 1)), n)
		} else if (c == 44) {
			step := func() any { if ((alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
			return xafRawSkipDatum(src, alWrap((p + step)), n)
		} else {
			end := bytesScanAtom(src, p)
			return true, func() any { if (end <= p) { return alWrap((p + 1)) }; return end }()
		}
	}
}

// Scan a balanced list body (`depth >= 1`) without building CST nodes, tracking whether any unquoted `(import ...)` or non-cap `!Type` appears.
// local
func xafScanUqAndSkip(src string, i int64, n int64, depth int64, atHead bool, hasUq bool) (any, any, any) {
	p := xafRawSkipWs(src, i, n)
	if (p >= n) {
		return nil, n, hasUq
	} else {
		c := alAt(src, p)
		if (c == 41) {
			if (depth <= 1) {
				return true, alWrap((p + 1)), hasUq
			} else {
				return xafScanUqAndSkip(src, alWrap((p + 1)), n, alWrap((depth - 1)), nil, hasUq)
			}
		} else if (c == 40) {
			if alTruthy(hasUq) {
				ok, end := xafRawSkipBalanced(src, alWrap((p + 1)), n, alWrap((depth + 1)))
				return ok, end, true
			} else {
				return xafScanUqAndSkip(src, alWrap((p + 1)), n, alWrap((depth + 1)), true, nil)
			}
		} else if ((c == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
			ok, end := xafRawSkipBalanced(src, alWrap((p + 2)), n, 1)
			if (ok == nil) {
				return nil, n, hasUq
			} else {
				return xafScanUqAndSkip(src, end, n, depth, nil, hasUq)
			}
		} else if ((c == 39) || (c == 96) || (c == 44)) {
			step := func() any { if ((c == 44) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
			ok, end := xafRawSkipDatum(src, alWrap((p + step)), n)
			if (ok == nil) {
				return nil, n, hasUq
			} else {
				return xafScanUqAndSkip(src, end, n, depth, nil, hasUq)
			}
		} else if (c == 34) {
			ok, end, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, 34, -1)
			if (ok == nil) {
				return nil, n, hasUq
			} else {
				return xafScanUqAndSkip(src, end, n, depth, nil, hasUq)
			}
		} else if (c == 124) {
			ok, end, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, 124, -1)
			if (ok == nil) {
				return nil, n, hasUq
			} else {
				nuq := func() any {
					if alTruthy(hasUq) {
						return true
					} else {
						low := xafBarLow(alSub(src, p, end))
						return alOr(
							alAnd(atHead, func() any { return alEqual(low, "import") }),
							func() any {
								return ((alLen(low) > 1) && (alAt(low, 0) == 33) && (!alTruthy(xafCapSymP(low))))
							},
						)
					}
				}()
				if alTruthy(nuq) {
					ok2, end2 := xafRawSkipBalanced(src, end, n, depth)
					return ok2, end2, true
				} else {
					return xafScanUqAndSkip(src, end, n, depth, nil, nil)
				}
			}
		} else {
			end := bytesScanAtom(src, p)
			nuq := func() any {
				if alTruthy(hasUq) {
					return true
				} else if ((c == 33) && (alWrap((end - p)) > 1)) {
					return (!(alTruthy(xafCapSymP(stringDowncase(alSub(src, p, end))))))
				} else if (alTruthy(atHead) && (alWrap((end - p)) == 6) && ((c == 105) || (c == 73))) {
					return alEqual(stringDowncase(alSub(src, p, end)), "import")
				} else {
					return nil
				}
			}()
			if alTruthy(nuq) {
				ok2, end2 := xafRawSkipBalanced(src, end, n, depth)
				return ok2, end2, true
			} else {
				return xafScanUqAndSkip(src, end, n, depth, nil, nil)
			}
		}
	}
}

// Extract the lowercased function name (second token or `(name ...)` head) from a raw `(def* ...)` header.
// local
func xafRawPeekDefunName(src string, i int64, n int64) any {
	p0 := xafRawSkipWs(src, i, n)
	if (p0 >= n) {
		return nil
	} else {
		c0 := alAt(src, p0)
		p := func() any { if (c0 == 40) { return xafRawSkipWs(src, alWrap((p0 + 1)), n) }; return p0 }()
		if (p >= n) {
			return nil
		} else {
			c := alAt(src, p)
			if ((c == 40) || (c == 41) || (c == 34) || (c == 39) || (c == 96) || (c == 44)) {
				return nil
			} else if (c == 124) {
				ok, end, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, 124, -1)
				if alTruthy(ok) {
					return xafBarLow(alSub(src, p, end))
				} else {
					return nil
				}
			} else {
				end := bytesScanAtom(src, p)
				raw := alSub(src, p, end)
				if ((c <= 57) && ((c >= 48) || (c == 45) || (c == 43)) && alTruthy(xafAtomIsNumP(raw))) {
					return nil
				} else {
					return stringDowncase(raw)
				}
			}
		}
	}
}

// Confirm a raw `has-uq` hit on one top-level form at offset `p` via exact CST `xaf-items-have-uq-or-imp-loop` inside an arena.
// local
func xafStreamConfirmUq(src string, p int64, n int64) AlSym {
	// with-arena
	st, it, _, _ := xafParseOneLoop(src, p, n, 0, nil, nil, nil)
	if (!(alEq(st, alSym("ok")))) {
		return alSym("err")
	} else if alTruthy(xafItemsHaveUqOrImpLoop([]any{it}, nil)) {
		return alSym("yes")
	} else {
		return alSym("no")
	}
}

// Preserve declarations for scope analysis instead of skipping them as raw data.
// local
func xafPrescanDecl(src string, pos int64, n int64, decls [][]any, ldefs map[any]any, hasUq bool) (any, any, any, any) {
	st, item, end, _ := xafParseOneLoop(src, pos, n, 0, nil, nil, nil)
	if alEq(st, alSym("ok")) {
		return xafStreamPrescan(src, end, n, alCons(item, decls), ldefs, hasUq)
	} else {
		return alSym("err"), nil, ldefs, hasUq
	}
}

// Skip a non-declaration list, confirming the first suspected unique type or import against exact CST syntax.
// local
func xafPrescanListBody(src string, start int64, body int64, n int64, decls [][]any, ldefs map[any]any, hasUq bool, scanUq bool) any {
	if alTruthy(scanUq) {
		ok, end := xafRawSkipBalanced(src, body, n, 1)
		if (ok == nil) {
			return alValues(alSym("err"), nil, ldefs, hasUq)
		} else if (!alTruthy(hasUq)) {
			cf := xafStreamConfirmUq(src, start, n)
			if alEq(cf, alSym("err")) {
				return alValues(alSym("err"), nil, ldefs, hasUq)
			} else {
				return xafStreamPrescan(src, end, n, decls, ldefs, alEq(cf, alSym("yes")))
			}
		} else {
			return xafStreamPrescan(src, end, n, decls, ldefs, true)
		}
	} else {
		ok, end, foundUq := xafScanUqAndSkip(src, body, n, 1, nil, nil)
		if (ok == nil) {
			return alValues(alSym("err"), nil, ldefs, hasUq)
		} else if ((!alTruthy(hasUq)) && alTruthy(foundUq)) {
			cf := xafStreamConfirmUq(src, start, n)
			if alEq(cf, alSym("err")) {
				return alValues(alSym("err"), nil, ldefs, hasUq)
			} else {
				return xafStreamPrescan(src, end, n, decls, ldefs, alEq(cf, alSym("yes")))
			}
		} else {
			return xafStreamPrescan(src, end, n, decls, ldefs, hasUq)
		}
	}
}

// Pass 1 of streaming formatter: scan top-level forms collecting declaration CST items, local def names, and `!Type`/`import` presence.
// local
func xafStreamPrescan(src string, i int64, n int64, decls [][]any, ldefs map[any]any, hasUq bool) (any, any, any, any) {
	p := xafRawSkipWs(src, i, n)
	if (p >= n) {
		return alSym("ok"), reverse(decls), ldefs, hasUq
	} else {
		c := alAt(src, p)
		if (c == 41) {
			return alSym("err"), nil, ldefs, hasUq
		} else if ((c == 39) || (c == 96) || (c == 44)) {
			step := func() any { if ((c == 44) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
			ok, end := xafRawSkipDatum(src, alWrap((p + step)), n)
			if (ok == nil) {
				return alSym("err"), nil, ldefs, hasUq
			} else {
				return xafStreamPrescan(src, end, n, decls, ldefs, hasUq)
			}
		} else if ((c == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
			ok, end := xafRawSkipBalanced(src, alWrap((p + 2)), n, 1)
			if (ok == nil) {
				return alSym("err"), nil, ldefs, hasUq
			} else {
				return xafStreamPrescan(src, end, n, decls, ldefs, hasUq)
			}
		} else if (c == 34) {
			ok, end, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, 34, -1)
			if (ok == nil) {
				return alSym("err"), nil, ldefs, hasUq
			} else {
				return xafStreamPrescan(src, end, n, decls, ldefs, hasUq)
			}
		} else if (c == 124) {
			ok, end, _ := xafSkipLitLoop(src, alWrap((p + 1)), n, 124, -1)
			if (ok == nil) {
				return alSym("err"), nil, ldefs, hasUq
			} else {
				nuq := alOr(
					hasUq,
					func() any {
						return func() any {
							low := xafBarLow(alSub(src, p, end))
							return ((alLen(low) > 1) && (alAt(low, 0) == 33) && (!alTruthy(xafCapSymP(low))))
						}()
					},
				)
				return xafStreamPrescan(src, end, n, decls, ldefs, nuq)
			}
		} else if (c == 40) {
			hp := xafRawSkipWs(src, alWrap((p + 1)), n)
			if (hp >= n) {
				return alSym("err"), nil, ldefs, hasUq
			} else {
				hc := alAt(src, hp)
				if (hc == 41) {
					return xafStreamPrescan(src, alWrap((hp + 1)), n, decls, ldefs, hasUq)
				} else if (hc == 124) {
					return xafPrescanDecl(src, p, n, decls, ldefs, hasUq)
				} else if ((hc == 40) ||
					(hc == 34) ||
					(hc == 39) ||
					(hc == 96) ||
					(hc == 44) ||
					((hc == 35) && (alWrap((hp + 1)) < n) && (alAt(src, alWrap((hp + 1))) == 40))) {
					return xafPrescanListBody(src, p, hp, n, decls, ldefs, hasUq, hasUq)
				} else {
					hend := bytesScanAtom(src, hp)
					hlen := alWrap((hend - hp))
					hn := stringDowncase(alSub(src, hp, hend))
					if alEqual(hn, "module") {
						ok, end := xafRawSkipBalancedLim(src, hend, n, alWrap((p + alShr(n, 2))), 1)
						if (ok == nil) {
							return alSym("err"), nil, ldefs, hasUq
						} else if (alEq(ok, alSym("fb")) || (alWrap((alWrap((end - p)) * 4)) > n)) {
							return alSym("fallback"), nil, ldefs, hasUq
						} else {
							return xafPrescanDecl(src, p, n, decls, ldefs, hasUq)
						}
					} else if (alEqual(hn, "defmacro") ||
						alEqual(hn, "import") ||
						alEqual(hn, "type") ||
						alEqual(hn, "struct") ||
						alEqual(hn, "defstruct") ||
						alEqual(hn, "data") ||
						alEqual(hn, "newtype") ||
						alEqual(hn, "trait") ||
						alEqual(hn, "impl")) {
						return xafPrescanDecl(src, p, n, decls, ldefs, hasUq)
					} else if alTruthy(xafDefunHeadP(hn)) {
						hp2 := xafRawSkipWs(src, hend, n)
						polyHdr := ((hp2 < n) && (alAt(src, hp2) == 40))
						fn := xafRawPeekDefunName(src, hend, n)
						ldefs2 := func() any { if (fn == nil) { return ldefs }; return alPut(ldefs, fn, true) }()
						if alTruthy(polyHdr) {
							return xafPrescanDecl(src, p, n, decls, ldefs2, hasUq)
						} else {
							return xafPrescanListBody(src, p, hend, n, decls, ldefs2, hasUq, hasUq)
						}
					} else {
						nuq0 := alOr(hasUq, func() any { return ((hc == 33) && (hlen > 1) && (!alTruthy(xafCapSymP(hn)))) })
						return xafPrescanListBody(src, p, hend, n, decls, ldefs, hasUq, nuq0)
					}
				}
			}
		} else {
			end := bytesScanAtom(src, p)
			nuq := alOr(
				hasUq,
				func() any {
					return ((c == 33) &&
						(alWrap((end - p)) > 1) &&
						(!(alTruthy(xafCapSymP(stringDowncase(alSub(src, p, end)))))))
				},
			)
			return xafStreamPrescan(src, end, n, decls, ldefs, nuq)
		}
	}
}

// Pass 2 of streaming formatter: parse, check structural indentation (when `chk-ind`), and check flattening one top-level form at a time inside its own arena.
// local
func xafStreamCheckLoop(src string, pos int64, n int64, ls int64, b0 map[any]any, flags []any, chkInd bool) AlSym {
	step := func() any {
		// with-arena
		st, it, nextPos, nextLs := xafParseOneLoop(src, pos, n, ls, nil, nil, nil)
		if alEq(st, alSym("eof")) {
			if (alTruthy(chkInd) && (!(xafIndGapEdits(src, pos, n, 0, 0, nil) == nil))) {
				return []any{alSym("changed"), nextPos, nextLs}
			} else {
				return []any{alSym("eof"), nextPos, nextLs}
			}
		} else if alEq(st, alSym("err")) {
			return []any{alSym("err"), 0, 0}
		} else {
			nd := xafItemNode(it)
			if (alTruthy(chkInd) &&
				((!(xafIndGapEdits(src, pos, xafNodeStart(nd), 0, 0, nil) == nil)) ||
					(!(xafIndTopEdits(src, nd) == nil)))) {
				return []any{alSym("changed"), nextPos, nextLs}
			} else if alTruthy(xafNodeDepthGtP(nd, 2048)) {
				return []any{alSym("ok"), nextPos, nextLs}
			} else if alEqual(xafListHeadLow(nd), "type") {
				chg, _ := xafXformTypeDeclNode(nd, b0, flags)
				return []any{
					func() any { if alTruthy(chg) { return alSym("changed") }; return alSym("ok") }(),
					nextPos,
					nextLs,
				}
			} else {
				chg, _ := xafXformNode(nd, b0, flags)
				return []any{
					func() any { if alTruthy(chg) { return alSym("changed") }; return alSym("ok") }(),
					nextPos,
					nextLs,
				}
			}
		}
	}()
	st := alAt(step, 0)
	if alEq(st, alSym("ok")) {
		return xafStreamCheckLoop(src, alAt(step, 1), n, alAt(step, 2), b0, flags, chkInd)
	} else if alEq(st, alSym("eof")) {
		return alSym("clean")
	} else if alEq(st, alSym("changed")) {
		return alSym("changed")
	} else {
		return alSym("err")
	}
}

// Format already-parsed CST items (building scope tables, transforming, emitting, and checking rewritten output).
// local
func xafFormatParsed(src string, flags []any, items any, trail any) (any, any, any) {
	sbPfx := alSub(src, 0, xafShebangEnd(src))
	hasUq := xafItemsHaveUqOrImpLoop(items, nil)
	initB0 := alPut(map[any]any{}, "__xaf_src__", src)
	initB := func() any { if alTruthy(hasUq) { return alPut(initB0, "__xaf_uq_file__", true) }; return initB0 }()
	b0, mmods, mexports := xafCollectMacrosWithMods(items, initB)
	if alTruthy(alVecGetOr(flags, 4, nil)) {
		fctx0 := xafBuildFoldCtxInit(items, nil, nil)
		aconf := xafCollectAliasConflicts(items, mmods, map[any]any{})
		tim := xafCollectTraitImplDefs(items, map[any]any{})
		b0t := func() any { if (alLen(tim) == 0) { return b0 }; return alPut(b0, "__xaf_tim_defs__", tim) }()
		b1 := alPut(alPut(alPut(alPut(b0t, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", alAt(fctx0, 2)), "__xaf_fold_ctx__", fctx0)
		chg, items2 := xafXformScopeItems(items, b1, flags, mmods, mexports, aconf, nil, nil)
		if (!alTruthy(chg)) {
			return true, nil, src
		} else {
			return xafEmitChecked(src, sbPfx, items2, trail)
		}
	} else {
		chg, items2 := xafXformDeclItems(items, b0, flags, nil, nil)
		if (!alTruthy(chg)) {
			return true, nil, src
		} else {
			return xafEmitChecked(src, sbPfx, items2, trail)
		}
	}
}

// Parse, collect scope/macro tables, transform, emit, and re-parse-check a source string.
func xafFormatChecked(src string, flags []any) (any, any, any) {
	ok, items, trail := xafParseCst(src)
	if (ok == nil) {
		return nil, alCat("internal reader disagreement (parse-lisp accepts this source): ", items), nil
	} else {
		return xafFormatParsed(src, flags, items, trail)
	}
}

// Re-run formatting up to `rem` times on rewritten output so any Wave-T12 type shifted past 88 cols
// by an outer rewrite (such as `let` -> `let*`) wraps in the same call and guarantees fixed-point idempotence.
// local
func xafStabilizeOut(orig string, cur string, flags []any, rem int64) (any, any, any) {
	if ((rem <= 0) || alTruthy(alVecGetOr(flags, 5, nil))) {
		return true, (!(alEqual(orig, cur))), cur
	} else {
		res := func() any {
			// with-arena
			ok, items, trail := xafParseCst(cur)
			if (ok == nil) {
				return []any{alSym("err"), items, nil}
			} else {
				fok, chg, out := xafFormatParsed(cur, flags, items, trail)
				return []any{fok, chg, out}
			}
		}()
		if (alEq(alAt(res, 0), alSym("err")) || (alAt(res, 0) == nil)) {
			return nil, alAt(res, 1), nil
		} else if (alAt(res, 1) == nil) {
			return true, (!(alEqual(orig, cur))), cur
		} else {
			return xafStabilizeOut(orig, alAt(res, 2), flags, alWrap((rem - 1)))
		}
	}
}

// Run full-file CST formatting inside an arena, deferring `xaf-ref-parse` to syntax-error fallback and rewritten-output validation.
// local
func xafFormatFull(src string, flags []any) any {
	res := func() any {
		// with-arena
		ok, items, trail := xafParseCst(src)
		if (ok == nil) {
			return []any{alSym("parse-err"), items, nil}
		} else {
			fok, chg, out := xafFormatParsed(src, flags, items, trail)
			return []any{fok, chg, out}
		}
	}()
	if alEq(alAt(res, 0), alSym("parse-err")) {
		ref := xafRefParse(src)
		if alTruthy(alHead(ref)) {
			return alValues(nil, alCat("internal reader disagreement (parse-lisp accepts this source): ", alAt(res, 1)), nil)
		} else {
			return alValues(nil, alTail(ref), nil)
		}
	} else if (alTruthy(alAt(res, 0)) && alTruthy(alAt(res, 1))) {
		return xafStabilizeOut(src, alAt(res, 2), flags, 3)
	} else {
		return alValues(alAt(res, 0), alAt(res, 1), alAt(res, 2))
	}
}

// Verify rewritten output still parses and preserves the exact byte-0 shebang prefix (fail closed).
func xafCheckedOut(sbPfx string, out string) any {
	chk := xafRefParse(out)
	outSb := alSub(out, 0, xafShebangEnd(out))
	if (alHead(chk) == nil) {
		return alValues(nil, alCat("internal error: rewritten output does not parse: ", alTail(chk)), nil)
	} else if (!(alEqual(outSb, sbPfx))) {
		return alValues(nil, "internal error: rewritten output altered byte-0 shebang prefix", nil)
	} else {
		return alValues(true, true, out)
	}
}

// Leading horizontal whitespace bytes (space, tab, CR) that indentation replaces.
// local
func xafIndHwsP(c int64) bool {
	return ((c == 32) || (c == 9) || (c == 13))
}

// True when only horizontal whitespace separates offset `pos` from the start of its line.
// local
func xafIndLeadP(src string, pos int64) bool {
	if (pos <= 0) {
		return true
	} else if (alAt(src, alWrap((pos - 1))) == 10) {
		return true
	} else if alTruthy(xafIndHwsP(alAt(src, alWrap((pos - 1))))) {
		return xafIndLeadP(src, alWrap((pos - 1)))
	} else {
		return nil
	}
}

// First offset in [i, end) that is not horizontal whitespace, or `end`.
// local
func xafIndSkipHws(src string, i int64, end int64) int64 {
	if ((i < end) && alTruthy(xafIndHwsP(alAt(src, i)))) {
		return xafIndSkipHws(src, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Return column of `pos` when only horizontal whitespace precedes it on its line, or -1 otherwise.
// local
func xafIndLeadColLoop(src string, i int64, pos int64) int64 {
	if (i <= 0) {
		return pos
	} else if (alAt(src, alWrap((i - 1))) == 10) {
		return alWrap((pos - i))
	} else if alTruthy(xafIndHwsP(alAt(src, alWrap((i - 1))))) {
		return xafIndLeadColLoop(src, alWrap((i - 1)), pos)
	} else {
		return -1
	}
}

// Shift spans for the line-leading `;` comments in the gap [i, end) between items: each moves to `target` unless the
// shift `pd` of the enclosing span already puts it there. Uses bounded SIMD scan to skip comment-free gaps immediately.
// local
func xafIndGapEdits(src string, i int64, end int64, target int64, pd int64, acc [][]any) [][]any {
	p := bytesFindByteIn(src, i, end, 59)
	if (p < 0) {
		if (acc == nil) {
			return nil
		} else {
			return reverse(acc)
		}
	} else {
		nl := bytesFindByteIn(src, p, end, 10)
		eol := func() any { if (nl < 0) { return end }; return nl }()
		col := xafIndLeadColLoop(src, p, p)
		delta := alWrap((target - col))
		rec := ((col >= 0) && (!(delta == pd)))
		return xafIndGapEdits(
			src,
			eol,
			end,
			target,
			pd,
			func() any { if alTruthy(rec) { return alCons([]any{p, eol, delta}, acc) }; return acc }(),
		)
	}
}

// Shift spans for the body items of a module (`mod-p`) or definition and the comments around them, in source order:
// each line-leading item goes to `target` unless the enclosing shift `pd` already puts it there, and a module's
// definitions recurse with their own shift. `prev` ends the preceding item; `close` is the closing paren.
// local
func xafIndItemsLoop(src string, items any, prev int64, close_2 int64, target int64, pd int64, modP bool, acc [][]any) [][]any {
	if (items == nil) {
		return xafRevAppend(acc, xafIndGapEdits(src, prev, close_2, target, pd, nil))
	} else {
		nd := xafItemNode(alHead(items))
		st := xafNodeStart(nd)
		cm := xafIndGapEdits(src, prev, st, target, pd, nil)
		lead := xafIndLeadP(src, st)
		delta := alWrap((target - xafNodeCol(nd)))
		own := func() any { if (alTruthy(lead) && (!(delta == pd))) { return []any{[]any{st, xafNodeEnd(nd), delta}} }; return nil }()
		inner := func() any { if (alTruthy(lead) && alTruthy(modP)) { return xafIndBodyEdits(src, nd, target, delta, nil) }; return nil }()
		return xafIndItemsLoop(
			src,
			alTail(items),
			xafNodeEnd(nd),
			close_2,
			target,
			pd,
			modP,
			xafRevAppend(xafAppend(own, inner), xafRevAppend(cm, acc)),
		)
	}
}

// Shift spans for the body of a definition, or of a `(module ...)` when `top-p`, whose head now starts at column
// `ncol` after its own lines moved by `pd`; any other form yields none.
// local
func xafIndBodyEdits(src string, nd []any, ncol int64, pd int64, topP bool) [][]any {
	hn := xafListHeadLow(nd)
	items := func() any { if (hn == nil) { return nil }; return alAt(nd, 1) }()
	close_2 := alWrap((xafNodeEnd(nd) - 1))
	if ((items == nil) || (alTail(items) == nil) || (alTail(alTail(items)) == nil)) {
		return nil
	} else if alEqual(hn, "module") {
		if alTruthy(topP) {
			return xafIndItemsLoop(
				src,
				alTail(alTail(items)),
				xafNodeEnd(xafItemNode(alHead(alTail(items)))),
				close_2,
				alWrap((ncol + 2)),
				pd,
				true,
				nil,
			)
		} else {
			panic("non-exhaustive")
		}
	} else if (alTruthy(xafDefunHeadP(hn)) || alEqual(hn, "defmacro")) {
		params := alHead(alTail(alTail(items)))
		rest := alTail(alTail(alTail(items)))
		hdr, body := func() any { if alEqual(hn, "defmacro") { return alValues(nil, rest) }; return xafSkipDefunHeader(rest) }()
		lastHdr := func() any { if (hdr == nil) { return params }; return alHead(reverse(hdr)) }()
		return xafIndItemsLoop(
			src,
			body,
			xafNodeEnd(xafItemNode(lastHdr)),
			close_2,
			alWrap((ncol + 2)),
			pd,
			nil,
			nil,
		)
	} else {
		return nil
	}
}

// Shift spans for one top-level item that starts its line: the item moves to column 0, then its body is checked. An
// atom on the first line that starts with `#!` stays put, since at byte 0 it would become a shebang.
// local
func xafIndTopEdits(src string, nd []any) [][]any {
	st := xafNodeStart(nd)
	col := xafNodeCol(nd)
	if ((!(alTruthy(xafIndLeadP(src, st)))) ||
		((st == col) &&
			(alWrap((st + 1)) < alLen(src)) &&
			(alAt(src, st) == 35) &&
			(alAt(src, alWrap((st + 1))) == 33))) {
		return nil
	} else {
		return xafAppend(
			func() any { if (col == 0) { return nil }; return []any{[]any{st, xafNodeEnd(nd), alWrap((0 - col))}} }(),
			xafIndBodyEdits(src, nd, 0, alWrap((0 - col)), true),
		)
	}
}

// Record `delta` for every line that starts in [ls, end).
// local
func xafIndMarkLines(src string, ls int64, end int64, delta int64, m map[int64]int64) map[int64]int64 {
	if (ls >= end) {
		return m
	} else {
		nl := bytesFindByte(src, ls, 10)
		if (nl < 0) {
			return alNarrow[map[int64]int64](alPut(m, ls, delta))
		} else {
			return xafIndMarkLines(src, alWrap((nl + 1)), end, delta, alPut(m, ls, delta))
		}
	}
}

// Fold shift spans (outer before inner, so a nested span wins) into a map from line start offset to delta.
// local
func xafIndLineMap(src string, spans [][]any, m map[int64]int64) map[int64]int64 {
	if (spans == nil) {
		return m
	} else {
		sp := alHead(spans)
		return xafIndLineMap(
			src,
			alTail(spans),
			xafIndMarkLines(
				src,
				alWrap((xafFindLastNl(src, alWrap((alAt(sp, 0) - 1))) + 1)),
				alAt(sp, 1),
				alAt(sp, 2),
				m,
			),
		)
	}
}

// Collect the line deltas of every top-level form and comment, parsing one form at a time inside its own arena so
// large files never hold a whole CST; the symbol err on a reader error.
// local
func xafIndScanLoop(src string, pos int64, n int64, ls int64, m map[int64]int64) any {
	step := func() any {
		// with-arena
		st, it, nextPos, nextLs := xafParseOneLoop(src, pos, n, ls, nil, nil, nil)
		if alEq(st, alSym("eof")) {
			return []any{alSym("eof"), xafIndGapEdits(src, pos, n, 0, 0, nil), 0, 0}
		} else if alEq(st, alSym("err")) {
			return []any{alSym("err"), nil, 0, 0}
		} else {
			nd := xafItemNode(it)
			return []any{
				alSym("ok"),
				xafAppend(xafIndGapEdits(src, pos, xafNodeStart(nd), 0, 0, nil), xafIndTopEdits(src, nd)),
				nextPos,
				nextLs,
			}
		}
	}()
	if alEq(alAt(step, 0), alSym("err")) {
		return alSym("err")
	} else if alEq(alAt(step, 0), alSym("eof")) {
		return xafIndLineMap(src, alAt(step, 1), m)
	} else {
		return xafIndScanLoop(src, alAt(step, 2), n, alAt(step, 3), xafIndLineMap(src, alAt(step, 1), m))
	}
}

// Rewrite the leading whitespace of each line in `m` by its delta (clamped at column 0). Lines that start inside a
// multi-line string or |symbol| literal and whitespace-only lines stay byte-identical.
// local
func xafIndApplyLoop(src string, i int64, n int64, m map[int64]int64, instr any, acc XafStrlist) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		nl := bytesFindByte(src, i, 10)
		lend := func() any { if (nl < 0) { return n }; return nl }()
		nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
		instr2 := xafScanMode(src, i, lend, instr, nil)
		d := func() any { if alTruthy(xafLitP(instr)) { return 0 }; return alMapGetOr(m, i, 0) }()
		p := func() any { if (d == 0) { return lend }; return xafIndSkipHws(src, i, lend) }()
		if (p >= lend) {
			return xafIndApplyLoop(src, nxt, n, m, instr2, alCons(alSub(src, i, nxt), acc))
		} else {
			w := alWrap((alWrap((p - i)) + d))
			return xafIndApplyLoop(
				src,
				nxt,
				n,
				m,
				instr2,
				alCons(alCat(xafSpaces(func() any { if (w < 0) { return 0 }; return w }()), alSub(src, p, nxt)), acc),
			)
		}
	}
}

// Push element pairs of equal-length vectors `a` and `b` onto explicit structural-equality worklist `stk`.
// local
func xafAstEqPushVec(a any, b any, i int64, n int64, stk any) any {
	if (i >= n) {
		return stk
	} else {
		return xafAstEqPushVec(a, b, alWrap((i + 1)), n, alCons(alCons(alAt(a, i), alAt(b, i)), stk))
	}
}

// Explicit-stack O(1)-call-stack structural equality over reader ASTs (pairs, vectors, atoms) so deep nesting never traps.
// local
func xafAstEqLoop(stk any) bool {
	if (stk == nil) {
		return true
	} else {
		pr := alHead(stk)
		a := alHead(pr)
		b := alTail(pr)
		rem := alTail(stk)
		if alEq(a, b) {
			return xafAstEqLoop(rem)
		} else if (pairp(a) && pairp(b)) {
			return xafAstEqLoop(alCons(alCons(alHead(a), alHead(b)), alCons(alCons(alTail(a), alTail(b)), rem)))
		} else if (vecp(a) && vecp(b)) {
			na := alLen(a)
			if (!(na == alLen(b))) {
				return nil
			} else {
				return xafAstEqLoop(xafAstEqPushVec(a, b, 0, na, rem))
			}
		} else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
			return nil
		} else {
			if alEqual(a, b) {
				return xafAstEqLoop(rem)
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// One-Reader backstop for Section 5c: true when the re-indented text reads to exactly the forms of the source under the
// builtin reader (both parse, same AST), so a scanner/reader disagreement can never silently change a literal.
func xafIndSameFormsP(a string, b string) bool {
	// with-arena
	ra := tryParseLisp(a)
	rb := tryParseLisp(b)
	return (alEq(alAt(ra, 0), alSym("ok")) &&
		alEq(alAt(rb, 0), alSym("ok")) &&
		alTruthy(xafAstEqLoop([]any{alCons(alAt(ra, 1), alAt(rb, 1))})))
}

// Canonicalize structural indentation: nil when `src` already conforms (no byte would change), the symbol err when it
// does not parse, the symbol drift when re-indenting would change what the reader sees (fail closed), else the
// re-indented text (identical tokens, comments and literals; only line-leading whitespace changes).
func xafIndentNormalize(src string) any {
	n := alLen(src)
	sbEnd := xafShebangEnd(src)
	start := func() any { if ((sbEnd > 0) && (alAt(src, alWrap((sbEnd - 1))) == 10)) { return alWrap((sbEnd - 1)) }; return sbEnd }()
	m := xafIndScanLoop(src, start, n, sbEnd, map[any]any{})
	if alEq(m, alSym("err")) {
		return alSym("err")
	} else if (alLen(m) == 0) {
		return nil
	} else {
		out := xafIndApplyLoop(src, sbEnd, n, m, nil, []any{alSub(src, 0, sbEnd)})
		if alEqual(out, src) {
			return nil
		} else if alTruthy(xafIndSameFormsP(src, out)) {
			return out
		} else {
			return alSym("drift")
		}
	}
}

// Check whether every top-level item and comment gap in already-parsed `items` already conforms to structural indentation.
// local
func xafIndItemsCleanP(src string, pos int64, n int64, items [][]any) bool {
	if (items == nil) {
		return (xafIndGapEdits(src, pos, n, 0, 0, nil) == nil)
	} else {
		nd := xafItemNode(alHead(items))
		if ((!(xafIndGapEdits(src, pos, xafNodeStart(nd), 0, 0, nil) == nil)) ||
			(!(xafIndTopEdits(src, nd) == nil))) {
			return nil
		} else {
			return xafIndItemsCleanP(src, xafNodeEnd(nd), n, alTail(items))
		}
	}
}

// Full two-phase fallback: canonicalize structural indentation, then flatten the normalized text.
// local
func xafFormatSourceSlow(src string, flags []any) any {
	norm := xafIndentNormalize(src)
	if alEq(norm, alSym("drift")) {
		return alValues(nil, "internal error: indentation normalization would change the program (scanner/reader disagreement)", nil)
	} else if ((norm == nil) || alEq(norm, alSym("err"))) {
		return xafFormatFlatten(src, flags)
	} else {
		ok, chg, out := xafFormatFlatten(norm, flags)
		if (ok == nil) {
			return alValues(ok, chg, out)
		} else {
			return alValues(true, (!(alEqual(src, out))), out)
		}
	}
}

// Single-parse fast path for small or `--fold-macros` inputs: check indentation on the parsed CST before formatting.
// local
func xafFormatSourceSmall(src string, flags []any) any {
	n := alLen(src)
	sbEnd := xafShebangEnd(src)
	start := func() any { if ((sbEnd > 0) && (alAt(src, alWrap((sbEnd - 1))) == 10)) { return alWrap((sbEnd - 1)) }; return sbEnd }()
	res := func() any {
		// with-arena
		ok, items, trail := xafParseCst(src)
		if (ok == nil) {
			return []any{alSym("parse-err"), items, nil}
		} else if (!(alTruthy(xafIndItemsCleanP(src, start, n, items)))) {
			return []any{alSym("ind-dirty"), nil, nil}
		} else {
			fok, chg, out := xafFormatParsed(src, flags, items, trail)
			return []any{fok, chg, out}
		}
	}()
	if alEq(alAt(res, 0), alSym("ind-dirty")) {
		return xafFormatSourceSlow(src, flags)
	} else if alEq(alAt(res, 0), alSym("parse-err")) {
		ref := xafRefParse(src)
		if alTruthy(alHead(ref)) {
			return alValues(nil, alCat("internal reader disagreement (parse-lisp accepts this source): ", alAt(res, 1)), nil)
		} else {
			return alValues(nil, alTail(ref), nil)
		}
	} else if (alTruthy(alAt(res, 0)) && alTruthy(alAt(res, 1))) {
		return xafStabilizeOut(src, alAt(res, 2), flags, 3)
	} else {
		return alValues(alAt(res, 0), alAt(res, 1), alAt(res, 2))
	}
}

// Public formatting pipeline: fuse structural indentation checks with the single streaming/full CST pass on clean inputs,
// falling back to full two-phase indent normalization + flattening whenever any indentation or flattening edit triggers.
func xafFormatSource(src string, flags []any) any {
	n := alLen(src)
	if (alTruthy(alVecGetOr(flags, 4, nil)) || (n <= 4096)) {
		return xafFormatSourceSmall(src, flags)
	} else {
		sbEnd := xafShebangEnd(src)
		start := func() any { if ((sbEnd > 0) && (alAt(src, alWrap((sbEnd - 1))) == 10)) { return alWrap((sbEnd - 1)) }; return sbEnd }()
		pst, decls, ldefs, hasUq0 := xafStreamPrescan(src, sbEnd, n, nil, map[any]any{}, nil)
		if alEq(pst, alSym("fallback")) {
			return xafFormatSourceSmall(src, flags)
		} else if alEq(pst, alSym("err")) {
			return xafFormatSourceSlow(src, flags)
		} else {
			hasUq := alOr(hasUq0, func() any { return xafItemsHaveUqOrImpLoop(decls, nil) })
			initB00 := alPut(map[any]any{}, "__xaf_src__", src)
			initB0 := func() any { if alTruthy(hasUq) { return alPut(initB00, "__xaf_uq_file__", true) }; return initB00 }()
			initB := func() any { if (alLen(ldefs) > 0) { return alPut(initB0, "__xaf_ldef_set__", ldefs) }; return initB0 }()
			b0, _, _ := xafCollectMacrosWithMods(decls, initB)
			res := xafStreamCheckLoop(src, start, n, sbEnd, b0, flags, true)
			if alEq(res, alSym("clean")) {
				return alValues(true, nil, src)
			} else {
				return xafFormatSourceSlow(src, flags)
			}
		}
	}
}

// Flattening pipeline: use per-form arena streaming on large standard-mode inputs, falling back to full-file CST emit on edits or `try-parse-lisp` on parse errors.
// local
func xafFormatFlatten(src string, flags []any) any {
	n := alLen(src)
	if (alTruthy(alVecGetOr(flags, 4, nil)) || (n <= 4096)) {
		return xafFormatFull(src, flags)
	} else {
		sbEnd := xafShebangEnd(src)
		start := func() any { if ((sbEnd > 0) && (alAt(src, alWrap((sbEnd - 1))) == 10)) { return alWrap((sbEnd - 1)) }; return sbEnd }()
		pst, decls, ldefs, hasUq0 := xafStreamPrescan(src, sbEnd, n, nil, map[any]any{}, nil)
		if alEq(pst, alSym("err")) {
			return xafFormatFull(src, flags)
		} else if alEq(pst, alSym("fallback")) {
			return xafFormatFull(src, flags)
		} else {
			hasUq := alOr(hasUq0, func() any { return xafItemsHaveUqOrImpLoop(decls, nil) })
			initB00 := alPut(map[any]any{}, "__xaf_src__", src)
			initB0 := func() any { if alTruthy(hasUq) { return alPut(initB00, "__xaf_uq_file__", true) }; return initB00 }()
			initB := func() any { if (alLen(ldefs) > 0) { return alPut(initB0, "__xaf_ldef_set__", ldefs) }; return initB0 }()
			b0, _, _ := xafCollectMacrosWithMods(decls, initB)
			res := xafStreamCheckLoop(src, start, n, sbEnd, b0, flags, nil)
			if alEq(res, alSym("clean")) {
				return alValues(true, nil, src)
			} else {
				return xafFormatFull(src, flags)
			}
		}
	}
}

