// [Alien pure view (go) | 125 fns, 0 structs | 2 effectful]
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Pack a file index and a 1-based line into a source position.
func xaDwsSrc(file any, line any) any {
	return alWrap((alWrap((file * 16777216)) + line))
}

// Raw packed position of a plain fixnum `src` or an inlined `#(inl pos chain)` vector.
func xaDwsSrcPos(src any) any {
	if numberp(src) {
		return src
	} else if (vecp(src) && alEq(alAt(src, 0), alSym("inl"))) {
		return alAt(src, 1)
	} else {
		return 0
	}
}

// Outermost-to-innermost inline chain `((callee . call-pos) ...)` of `src`, or nil when not inlined.
func xaDwsSrcChain(src any) any {
	if (vecp(src) && alEq(alAt(src, 0), alSym("inl"))) {
		return alAt(src, 2)
	} else {
		return nil
	}
}

// File index of a source position.
func xaDwsSrcFile(src any) any {
	return alShr(xaDwsSrcPos(src), 24)
}

// Line of a source position.
func xaDwsSrcLine(src any) any {
	return (xaDwsSrcPos(src) & 16777215)
}

// Wrap call-site `call-src` with `callee-name` and per-site `site-id` for AIR-H inlining; skips compiler-internal
// wrapper names (`__*`) and returns nil when `-g` is off.
func xaDwsInlCtx(callSrc any, calleeName any, siteId any) any {
	if (callSrc == nil) {
		return nil
	} else if ((!stringp(calleeName)) ||
		alTruthy(xaDwPrefixP(calleeName, "__air_lam_")) ||
		alTruthy(xaDwPrefixP(calleeName, "__"))) {
		return callSrc
	} else {
		return []any{alSym("inl-site"), calleeName, callSrc, siteId}
	}
}

// Merge a cloned callee instruction's `inst-src` with `call-src` (nil, plain pos, or `#(inl-site callee orig site)`).
func xaDwsInlMerge(instSrc any, callSrc any) any {
	if (callSrc == nil) {
		return instSrc
	} else if (vecp(callSrc) && alEq(alAt(callSrc, 0), alSym("inl-site"))) {
		callee := alAt(callSrc, 1)
		orig := alAt(callSrc, 2)
		sid := func() any { if (alLen(callSrc) > 3) { return alAt(callSrc, 3) }; return 0 }()
		cpos := xaDwsSrcPos(orig)
		outer := xaDwsSrcChain(orig)
		ipos := func() any { if (instSrc == nil) { return cpos }; return xaDwsSrcPos(instSrc) }()
		__th_1 := func() any { if (instSrc == nil) { return nil }; return xaDwsSrcChain(instSrc) }()
		__th_2 := alCons([]any{callee, cpos, sid}, __th_1)
		__th_3 := append(outer, __th_2)
		return []any{alSym("inl"), ipos, __th_3}
	} else {
		if (instSrc == nil) {
			return callSrc
		} else {
			return instSrc
		}
	}
}

// Number of elements of the proper part of a list.
func xaDwsPlen(xs any, n any) any {
	if pairp(xs) {
		return xaDwsPlen(alTail(xs), alWrap((n + 1)))
	} else {
		return n
	}
}

// Bucket key of a list form: `(head-name length signature)`, head-name "" for a non-symbol head, the signature
// summarizing its first four arguments (symbols by name, numbers, a marker for anything else), so the structurally
// equal forms the lookup needs share a key while unrelated forms of one shape (a deep `(fx+ (fx+ ...) v)` chain)
// mostly do not.
func xaDwsKey(form any) any {
	return []any{
		func() any { if symbolp(alHead(form)) { return alStr(alHead(form)) }; return "" }(),
		xaDwsPlen(form, 0),
		xaDwsSig(alTail(form), 4, nil),
	}
}

// Signature string of up to `k` elements of `xs`.
func xaDwsSig(xs any, k any, acc any) any {
	if ((k <= 0) || (!pairp(xs))) {
		return xaDwJoin(reverse(acc))
	} else {
		x := alHead(xs)
		return xaDwsSig(
			alTail(xs),
			alWrap((k - 1)),
			alCons(func() any {
				if symbolp(x) {
					return alCat(alStr(x), " ")
				} else if numberp(x) {
					return alCat(alStr(x), " ")
				} else if pairp(x) {
					return "( "
				} else if (x == nil) {
					return "n "
				} else {
					return "? "
				}
			}(), acc),
		)
	}
}

// True when forms `a` and `b` are structurally equal, compared level by level (the atoms of a list before its
// sublists, so unrelated deep chains differ at once) with an explicit worklist and at most 4096 compared nodes
// (nil beyond that: such a form keeps the enclosing position). Never recurses on the depth of the forms.
func xaDwsSameP(a any, b any) any {
	return xaDwsSameLoop([]any{alCons(a, b)}, 4096)
}

// Compare the pairs of the worklist `wl` within `budget` nodes.
func xaDwsSameLoop(wl any, budget any) any {
	if (wl == nil) {
		return true
	} else if (budget <= 0) {
		return nil
	} else {
		x := alHead(alHead(wl))
		y := alTail(alHead(wl))
		if alEq(x, y) {
			return xaDwsSameLoop(alTail(wl), alWrap((budget - 1)))
		} else if (pairp(x) && pairp(y)) {
			r := xaDwsSameLevel(x, y, alTail(wl), alWrap((budget - 1)))
			if (r == nil) {
				return nil
			} else {
				return xaDwsSameLoop(alHead(r), alTail(r))
			}
		} else if (pairp(x) || pairp(y) || vecp(x) || vecp(y)) {
			return nil
		} else if alEqual(x, y) {
			return xaDwsSameLoop(alTail(wl), alWrap((budget - 1)))
		} else {
			return nil
		}
	}
}

// Match the elements of lists `x` and `y` one level deep: atoms now, sublist pairs queued onto `wl`. Returns
// `(worklist . budget)`, or nil on a mismatch (different lengths, an atom against a list, unequal atoms).
func xaDwsSameLevel(x any, y any, wl any, budget any) any {
	if (budget < 0) {
		return nil
	} else if (pairp(x) && pairp(y)) {
		a := alHead(x)
		b := alHead(y)
		if (pairp(a) && pairp(b)) {
			return xaDwsSameLevel(alTail(x), alTail(y), alCons(alCons(a, b), wl), alWrap((budget - 1)))
		} else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
			if (vecp(a) && vecp(b) && alEqual(a, b)) {
				return xaDwsSameLevel(alTail(x), alTail(y), wl, alWrap((budget - 1)))
			} else {
				return nil
			}
		} else if (alEq(a, b) || alEqual(a, b)) {
			return xaDwsSameLevel(alTail(x), alTail(y), wl, alWrap((budget - 1)))
		} else {
			return nil
		}
	} else if (pairp(x) || pairp(y)) {
		return nil
	} else if (alEq(x, y) || alEqual(x, y)) {
		return alCons(wl, budget)
	} else {
		return nil
	}
}

// Line of offset `to` given that offset `from` is on line `line` (counts the newlines in between).
func xaDwsLineAt(s any, from any, to any, line any) any {
	nl := stringFind(s, "\n", from)
	if ((nl < 0) || (nl >= to)) {
		return line
	} else {
		return xaDwsLineAt(s, alWrap((nl + 1)), to, alWrap((line + 1)))
	}
}

// Lowercased name of a symbol, or nil.
func xaDwsSymName(x any) any {
	if symbolp(x) {
		return stringDowncase(alStr(x))
	} else {
		return nil
	}
}

// The defined name of a `def`-like form: its plain symbol, or the first symbol of a generic header list.
func xaDwsDefName(form any) any {
	h := func() any { if pairp(alTail(form)) { return alHead(alTail(form)) }; return nil }()
	if symbolp(h) {
		return xaDwsSymName(h)
	} else if pairp(h) {
		return xaDwsSymName(alHead(h))
	} else {
		return nil
	}
}

// Context for the elements of list form `form` met in context `ctx`: inside a function (a name string) everything
// stays in it; at top level, or in a module or impl body (`#(mod pfx)` / `#(impl tr ty)`), a definition opens its
// function, `module` and `impl` forms open their bodies, and anything else records nothing.
func xaDwsChildCtx(form any, ctx any) any {
	hd := xaDwsSymName(alHead(form))
	if stringp(ctx) {
		return ctx
	} else if (hd == nil) {
		return nil
	} else if alTruthy(xaDwDefHeadP(hd)) {
		nm := xaDwsDefName(form)
		if (nm == nil) {
			return nil
		} else if (ctx == nil) {
			return nm
		} else if alEq(alAt(ctx, 0), alSym("mod")) {
			return alCat(alAt(ctx, 1), nm)
		} else {
			return xaTrImplName(alAt(ctx, 1), alAt(ctx, 2), nm)
		}
	} else if (alEqual(hd, "module") && (ctx == nil)) {
		m := xaDwsDefName(form)
		if (m == nil) {
			return nil
		} else {
			return []any{alSym("mod"), alCat(m, "/")}
		}
	} else if (alEqual(hd, "impl") &&
		pairp(alTail(form)) &&
		pairp(alHead(alTail(form))) &&
		pairp(alTail(alHead(alTail(form))))) {
		tr := xaDwsSymName(alHead(alHead(alTail(form))))
		ty := xaDwsSymName(alHead(alTail(alHead(alTail(form)))))
		if (alTruthy(tr) && alTruthy(ty)) {
			return []any{alSym("impl"), tr, ty}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `form` is the reader's expansion of the quote prefix at `q` (`'x`, backquote, `,x`, `,@x`).
func xaDwsQuoteP(form any, c any) any {
	hd := xaDwsSymName(alHead(form))
	return (pairp(alTail(form)) &&
		(alTail(alTail(form)) == nil) &&
		(((c == 39) && alEqual(hd, "quote")) ||
			((c == 96) && alEqual(hd, "quasiquote")) ||
			((c == 44) && (alEqual(hd, "unquote") || alEqual(hd, "unquote-splicing")))))
}

// Visit datum `form` of context `ctx` whose text starts at or after `p` (`stk` the open frames, `lp`/`ln` the last
// offset whose line is known, `acc` the reversed records `(owner form src)`, a def's own record having form nil).
// Returns `#(end lp ln acc)` once the frames close, or nil when the text and the forms disagree.
func xaDwsVisit(form any, ctx any, s any, n any, fi any, p any, stk any, lp any, ln any, acc any) any {
	q := xaDwSkipWs(s, p, n)
	if (q >= n) {
		return nil
	} else {
		c := alAt(s, q)
		if (!pairp(form)) {
			return xaDwsStep(s, n, fi, xaDwSkipDatum(s, q, n, 0), stk, lp, ln, acc)
		} else if (c == 40) {
			ln2 := xaDwsLineAt(s, lp, q, ln)
			src := xaDwsSrc(fi, ln2)
			cctx := xaDwsChildCtx(form, ctx)
			acc1 := func() any { if stringp(ctx) { return alCons([]any{ctx, form, src}, acc) }; return acc }()
			acc2 := func() any { if (stringp(cctx) && (!stringp(ctx))) { return alCons([]any{cctx, nil, src}, acc1) }; return acc1 }()
			return xaDwsStep(s, n, fi, alWrap((q + 1)), alCons([]any{0, form, cctx}, stk), q, ln2, acc2)
		} else if alTruthy(xaDwsQuoteP(form, c)) {
			ln2 := xaDwsLineAt(s, lp, q, ln)
			acc1 := func() any { if stringp(ctx) { return alCons([]any{ctx, form, xaDwsSrc(fi, ln2)}, acc) }; return acc }()
			w := func() any { if ((c == 44) && (alWrap((q + 1)) < n) && (alAt(s, alWrap((q + 1))) == 64)) { return 2 }; return 1 }()
			return xaDwsVisit(
				alHead(alTail(form)),
				ctx,
				s,
				n,
				fi,
				alWrap((q + w)),
				alCons([]any{1, nil, ctx}, stk),
				q,
				ln2,
				acc1,
			)
		} else {
			return nil
		}
	}
}

// Continue the walk after a datum ends at `p`: the next element of the innermost open list, its closing
// parenthesis, the dotted tail before it, or the end of a quote wrapper. A bare `.` is checked first: the reader
// folds `(a . nil)` into `(a)`, `(a . (b c))` into `(a b c)` and `(a . ,x)` into `(a unquote x)`, so the datum after
// the dot is the whole remaining list (or atom), whatever shape it now has.
func xaDwsStep(s any, n any, fi any, p any, stk any, lp any, ln any, acc any) any {
	if (stk == nil) {
		return []any{p, lp, ln, acc}
	} else {
		fr := alHead(stk)
		if (alAt(fr, 0) == 1) {
			return xaDwsStep(s, n, fi, p, alTail(stk), lp, ln, acc)
		} else {
			rest := alAt(fr, 1)
			q := xaDwSkipWs(s, p, n)
			if (q >= n) {
				return nil
			} else if alTruthy(xaDwsBareDotP(s, q, n)) {
				return xaDwsVisit(
					rest,
					alAt(fr, 2),
					s,
					n,
					fi,
					alWrap((q + 1)),
					alCons([]any{0, nil, alAt(fr, 2)}, alTail(stk)),
					lp,
					ln,
					acc,
				)
			} else if pairp(rest) {
				return xaDwsVisit(
					alHead(rest),
					alAt(fr, 2),
					s,
					n,
					fi,
					p,
					alCons([]any{0, alTail(rest), alAt(fr, 2)}, alTail(stk)),
					lp,
					ln,
					acc,
				)
			} else if (rest == nil) {
				if (alAt(s, q) == 41) {
					return xaDwsStep(s, n, fi, alWrap((q + 1)), alTail(stk), lp, ln, acc)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// True when the token at `q` is a bare `.` (the dotted-pair marker): a dot followed by a delimiter or the end.
func xaDwsBareDotP(s any, q any, n any) any {
	return alAnd(
		(alAt(s, q) == 46),
		func() any {
			return alOr(
				(alWrap((q + 1)) >= n),
				func() any {
					return func() any {
						c := alAt(s, alWrap((q + 1)))
						return ((c <= 32) ||
							(c == 40) ||
							(c == 41) ||
							(c == 34) ||
							(c == 59) ||
							(c == 39) ||
							(c == 96) ||
							(c == 44))
					}()
				},
			)
		},
	)
}

// Walk the top-level forms of one source text from offset `p`; the reversed records. A top-level form the walk
// cannot follow keeps no records of its own and the text is skipped one datum ahead, so the other forms keep theirs.
func xaDwsWalkTop(forms any, s any, n any, fi any, p any, lp any, ln any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		r := xaDwsVisit(alHead(forms), nil, s, n, fi, p, nil, lp, ln, acc)
		if (r == nil) {
			q := xaDwSkipWs(s, p, n)
			if (q >= n) {
				return acc
			} else {
				return xaDwsWalkTop(alTail(forms), s, n, fi, xaDwSkipDatum(s, q, n, 0), lp, ln, acc)
			}
		} else {
			return xaDwsWalkTop(alTail(forms), s, n, fi, alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3))
		}
	}
}

// Position records of source text `s` (file index `fi`): reversed `(owner form src)`, nil when unreadable.
func xaDwsSourceRecs(s any, fi any) any {
	n := alLen(s)
	start := func() any { if ((n >= 2) && alTruthy(stringEqAt(s, 0, "#!"))) { return xaStdTokComment(s, 2, n) }; return 0 }()
	pr := xaStdParseLispTry(s)
	if (!(alEq(alVecRef(pr, 0), alSym("ok")))) {
		return nil
	} else {
		return xaDwsWalkTop(alVecRef(pr, 1), s, n, fi, start, 0, 1, nil)
	}
}

// Add the records `recs` (latest first) to the tables `tb`: a def record sets the function's def position (the
// earliest record wins, i.e. the later definition, as the compiler keeps it), a form record joins its bucket.
func xaDwsAddRecs(recs any, tb any) any {
	if (recs == nil) {
		return tb
	} else {
		r := alHead(recs)
		owner := alHead(r)
		form := alHead(alTail(r))
		src := nth(2, r)
		cur := alGet(tb, owner)
		dsrc := func() any { if (cur == nil) { return nil }; return alAt(cur, 0) }()
		km := func() any { if (cur == nil) { return map[any]any{} }; return alAt(cur, 1) }()
		return xaDwsAddRecs(
			alTail(recs),
			alPut(tb, owner, func() any {
				if (form == nil) {
					return []any{func() any { if (dsrc == nil) { return src }; return dsrc }(), km}
				} else {
					k := xaDwsKey(form)
					return []any{dsrc, alPut(km, k, alCons(alCons(form, src), alGet(km, k)))}
				}
			}()),
		)
	}
}

// Read every program source of `paths` (file indices from 1) into the function -> `#(def-src keymap)` tables.
// !caps: (!fs-ro !try)
func xaDwsTables(paths any, fi any, tb any) any {
	if (paths == nil) {
		return tb
	} else {
		r := xaTry(
			func() any {
				return readFile(alHead(paths))
			},
		)
		txt := func() any { if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) { return alAt(r, 1) }; return nil }()
		return xaDwsTables(
			alTail(paths),
			alWrap((fi + 1)),
			func() any { if (txt == nil) { return tb }; return xaDwsAddRecs(xaDwsSourceRecs(txt, fi), tb) }(),
		)
	}
}

// The `-g` debug context stored on the compiler module: `#(xa-dwarf tables checkpoints inl-ctx fn-locals)` for `paths`.
// !caps: (!fs-ro !try)
func xaDwsCtx(paths any) any {
	return []any{
		alSym("xa-dwarf"),
		xaDwsTables(paths, 1, map[any]any{}),
		nil,
		[]any{1, map[any]any{}, map[any]any{}},
		map[any]any{},
	}
}

// Rebuild the 5-slot `:dbg` vector preserving slots 3 (`inl-ctx`) and 4 (`fn-locals`) when present.
func xaDwsDbgWithCkpts(d any, ckpts any) any {
	return []any{
		alAt(d, 0),
		alAt(d, 1),
		ckpts,
		func() any { if (alLen(d) > 3) { return alAt(d, 3) }; return []any{1, map[any]any{}, map[any]any{}} }(),
		func() any { if (alLen(d) > 4) { return alAt(d, 4) }; return map[any]any{} }(),
	}
}

// Initialize a worker chunk's `:dbg` vector with a disjoint `inl-ctx` id range starting at `base-id + 1`.
func xaDwsDbgWorker(d any, baseId any) any {
	if (!vecp(d)) {
		return d
	} else {
		return []any{
			alAt(d, 0),
			alAt(d, 1),
			nil,
			[]any{alWrap((baseId + 1)), map[any]any{}, map[any]any{}},
			map[any]any{},
		}
	}
}

// Copy all key/value pairs from map `src` into map `dst`.
func xaDwsMergeMapLoop(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaDwsMergeMapLoop(alTail(ks), src, alPut(dst, alHead(ks), alGet(src, alHead(ks))))
	}
}

// Merge map `src` into map `dst` (nil-safe).
func xaDwsMergeMap(src any, dst any) any {
	if ((!mapp(src)) || (alLen(src) == 0)) {
		if mapp(dst) {
			return dst
		} else {
			return map[any]any{}
		}
	} else {
		return xaDwsMergeMapLoop(
			mapKeys(src),
			src,
			func() any { if mapp(dst) { return dst }; return map[any]any{} }(),
		)
	}
}

// True when `d` is a genuine `'xa-dwarf` `:dbg` metadata vector.
func xaDwsDbgVecP(d any) any {
	return (vecp(d) && (alLen(d) > 0) && alEq(alAt(d, 0), alSym("xa-dwarf")))
}

// Merge worker `:dbg` vector `d2` (slots 3 `id->chain` and 4 `fn-locals`) into master `:dbg` vector `d1`.
func xaDwsMergeDbg(d1 any, d2 any) any {
	if ((!alTruthy(xaDwsDbgVecP(d1))) || (!alTruthy(xaDwsDbgVecP(d2)))) {
		return d1
	} else {
		ic1 := func() any { if (alLen(d1) > 3) { return alAt(d1, 3) }; return []any{1, map[any]any{}, map[any]any{}} }()
		ic2 := func() any { if (alLen(d2) > 3) { return alAt(d2, 3) }; return nil }()
		icm := func() any {
			if vecp(ic2) {
				return []any{
					func() any { if (alAt(ic2, 0) > alAt(ic1, 0)) { return alAt(ic2, 0) }; return alAt(ic1, 0) }(),
					xaDwsMergeMap(alAt(ic2, 1), alAt(ic1, 1)),
					xaDwsMergeMap(alAt(ic2, 2), alAt(ic1, 2)),
				}
			} else {
				return ic1
			}
		}()
		fl1 := func() any { if (alLen(d1) > 4) { return alAt(d1, 4) }; return map[any]any{} }()
		fl2 := func() any { if (alLen(d2) > 4) { return alAt(d2, 4) }; return nil }()
		return []any{alAt(d1, 0), alAt(d1, 1), alAt(d1, 2), icm, xaDwsMergeMap(fl2, fl1)}
	}
}

// Merge worker `cmod`'s `:dbg` into master `mod` (no-op when `-g` is off).
func xaDwsMergeDbgCm(mod any, cm any) any {
	d1 := xaCmodXcmdbg(mod)
	d2 := xaCmodXcmdbg(cm)
	if ((!alTruthy(xaDwsDbgVecP(d1))) || (!alTruthy(xaDwsDbgVecP(d2)))) {
		return mod
	} else {
		return xaCmodUpd(mod, _dbg, xaDwsMergeDbg(d1, d2))
	}
}

// Merge element `idx` (worker `:dbg`) of chunk result `cres` into master `mod` (no-op when `-g` is off).
func xaDwsMergeDbgCmod(mod any, cres any, idx any) any {
	if ((!alTruthy(xaDwsDbgVecP(xaCmodXcmdbg(mod)))) || (xaListLen(cres) <= idx)) {
		return mod
	} else {
		d2 := nth(idx, cres)
		if (!alTruthy(xaDwsDbgVecP(d2))) {
			return mod
		} else {
			return xaCmodUpd(mod, _dbg, xaDwsMergeDbg(xaCmodXcmdbg(mod), d2))
		}
	}
}

// Intern an inline chain `chain` in `inl-ctx` (`#(next-id id->chain chain->id)`), returning `(id . new-inl-ctx)`.
func xaDwsInternInl(chain any, inlCtx any) any {
	hit := alGet(alAt(inlCtx, 2), chain)
	if (!(hit == nil)) {
		return alCons(hit, inlCtx)
	} else {
		id := alAt(inlCtx, 0)
		return alCons(id, []any{alWrap((id + 1)), alPut(alAt(inlCtx, 1), id, chain), alPut(alAt(inlCtx, 2), chain, id)})
	}
}

// True when lexical binding name `nm` is a user-authored local variable (not a compiler-generated temp or gensym).
func xaDwsLUserLocalP(nm any) any {
	return (stringp(nm) &&
		(alLen(nm) > 0) &&
		(!(alEqual(nm, "_"))) &&
		(!(alTruthy(xaDwPrefixP(nm, "__")))) &&
		(!(alTruthy(xaDwPrefixP(nm, "_xa_")))) &&
		(!(alTruthy(xaDwPrefixP(nm, "tcd_")))) &&
		(stringFind(nm, "#", 0) < 0) &&
		(stringFind(nm, "@", 0) < 0))
}

// Record a named `let`/`let*`/`mv-let` binding on the lowering state's `-g` debug slot (no-op without `-g`),
// using the just-finished binding initializer's line when available.
func xaDwsLRecordLocal(st any, nm any, ssaVar any) any {
	d := xaAirLStDbg(st)
	if ((d == nil) || (!stringp(ssaVar)) || (!alTruthy(xaDwsLUserLocalP(nm)))) {
		return st
	} else {
		locs := func() any { if (alLen(d) > 2) { return alAt(d, 2) }; return nil }()
		dsrc := func() any { if ((alLen(d) > 3) && numberp(alAt(d, 3))) { return alAt(d, 3) }; return alAt(d, 0) }()
		return xaAirLStSetDbg(
			st,
			[]any{alAt(d, 0), alAt(d, 1), alCons([]any{nm, dsrc, ssaVar, "val"}, locs), nil},
		)
	}
}

// Remap `"dbg-locals"` SSA names through H2L's `f64map` so unboxed `f64` locals track their `f64` vreg.
func xaDwsH2lRemapLocs(locs any, f64map any, acc any) any {
	if (locs == nil) {
		return reverse(acc)
	} else {
		it := alHead(locs)
		v := alAt(it, 2)
		hit := alGet(f64map, v)
		return xaDwsH2lRemapLocs(
			alTail(locs),
			f64map,
			alCons(func() any { if stringp(hit) { return []any{alAt(it, 0), alAt(it, 1), hit, "f64"} }; return it }(), acc),
		)
	}
}

// Update the `"dbg-locals"` attribute in `attrs` using H2L's `f64map` (O(1) no-op when `-g` is off or `f64map` empty).
func xaDwsH2lRemapAttrs(attrs any, f64map any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		a := alHead(attrs)
		if (pairp(a) && alEqual(alHead(a), "dbg-locals") && pairp(alTail(a))) {
			return xaDwsH2lRemapAttrs(
				alTail(attrs),
				f64map,
				alCons([]any{"dbg-locals", xaDwsH2lRemapLocs(alHead(alTail(a)), f64map, nil)}, acc),
			)
		} else {
			return xaDwsH2lRemapAttrs(alTail(attrs), f64map, alCons(a, acc))
		}
	}
}

// Remap `"dbg-locals"` function attribute entries when `f64map` is non-empty (no-op without `-g`).
func xaDwsH2lRemapLocals(attrs any, f64map any) any {
	if ((attrs == nil) ||
		(!mapp(f64map)) ||
		(alLen(f64map) == 0) ||
		(xaAirVGetAttr(attrs, "dbg-locals") == nil)) {
		return attrs
	} else {
		return xaDwsH2lRemapAttrs(attrs, f64map, nil)
	}
}

// Deduplicate recorded `(name, ssa-var)` local entries in program order, keeping the first declaration per pair.
func xaDwsLDedupLocals(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		k := alCons(alAt(it, 0), alAt(it, 2))
		if alHas(seen, k) {
			return xaDwsLDedupLocals(alTail(xs), seen, acc)
		} else {
			return xaDwsLDedupLocals(alTail(xs), alPut(seen, k, true), alCons(it, acc))
		}
	}
}

// Attach recorded `-g` local bindings as a `"dbg-locals"` function attribute when present (unchanged without `-g`).
func xaDwsLAttachLocals(st any, attrs any) any {
	d := xaAirLStDbg(st)
	if ((d == nil) || (alLen(d) <= 2) || (alAt(d, 2) == nil)) {
		return attrs
	} else {
		return alCons([]any{"dbg-locals", xaDwsLDedupLocals(reverse(alAt(d, 2)), map[any]any{}, nil)}, attrs)
	}
}

// Debug info of definition `fname` under `-g`: its own table, else that of its source owner (lambda owner or generic
// function of a trait specialization); nil without `-g` or when the function has no table.
func xaDwsDefInfo(fname any, cmod any) any {
	d := xaCmodXcmdbg(cmod)
	if (!vecp(d)) {
		return nil
	} else {
		hit := alGet(alAt(d, 1), fname)
		if (hit == nil) {
			return alGet(alAt(d, 1), xaDwLineKey(fname))
		} else {
			return hit
		}
	}
}

// Definition record `def` with field 13 set to the `-g` debug info of `fname` (unchanged when there is none).
func xaDwsDefWithInfo(def any, fname any, cmod any) any {
	info := xaDwsDefInfo(fname, cmod)
	if ((info == nil) || (alAt(info, 0) == nil)) {
		return def
	} else {
		return append(def, []any{info})
	}
}

// Rebuilt definition record `nd` with the debug field 13 of the original record `d` carried over (fields up to 12
// padded with nil), for the passes that keep only the first fields.
func xaDwsDefKeep(d any, nd any) any {
	if (xaListLen(d) > 13) {
		return xaDwsPad13(nd, 0, nth(13, d), nil)
	} else {
		return nd
	}
}

// The first 13 fields of `xs` (nil-padded) followed by `info`.
func xaDwsPad13(xs any, i any, info any, acc any) any {
	if (i >= 13) {
		return reverse(alCons(info, acc))
	} else {
		return xaDwsPad13(
			func() any { if pairp(xs) { return alTail(xs) }; return nil }(),
			alWrap((i + 1)),
			info,
			alCons(func() any { if pairp(xs) { return alHead(xs) }; return nil }(), acc),
		)
	}
}

// Best candidate position of `form` among `cs`: the nearest at or after the current position `cur`, else the
// nearest before it; nil when no candidate is structurally equal.
func xaDwsPick(cs any, form any, cur any, after any, before any) any {
	if (cs == nil) {
		if (after == nil) {
			return before
		} else {
			return after
		}
	} else {
		c := alHead(cs)
		if (!(alTruthy(xaDwsSameP(alHead(c), form)))) {
			return xaDwsPick(alTail(cs), form, cur, after, before)
		} else {
			s := alTail(c)
			if (s >= cur) {
				return xaDwsPick(
					alTail(cs),
					form,
					cur,
					func() any { if ((after == nil) || (s < after)) { return s }; return after }(),
					before,
				)
			} else {
				return xaDwsPick(
					alTail(cs),
					form,
					cur,
					after,
					func() any { if ((before == nil) || (s > before)) { return s }; return before }(),
				)
			}
		}
	}
}

// Source position of list form `form` for the debug slot `d`, or nil when it has no different known line.
func xaDwsLSrc(form any, d any) any {
	cs := alGet(alAt(d, 1), xaDwsKey(form))
	s := func() any { if (cs == nil) { return nil }; return xaDwsPick(cs, form, alAt(d, 0), nil, nil) }()
	if ((s == nil) || (s == alAt(d, 0))) {
		return nil
	} else {
		return s
	}
}

// `-g` twin of the list arm of `xa-air-l-eval`: lower `expr` at its own line when it has one.
func xaDwsLEvalCall(expr any, env any, inTail any, wantMv any, kstk any, st any) any {
	d := xaAirLStDbg(st)
	s := xaDwsLSrc(expr, d)
	if (s == nil) {
		return xaAirLEvalCall(expr, env, inTail, wantMv, kstk, st)
	} else {
		return xaAirLEvalCall(
			expr,
			env,
			inTail,
			wantMv,
			alCons([]any{alSym("dbg-src"), alAt(d, 0)}, kstk),
			xaAirLStSetDbg(
				st,
				[]any{s, alAt(d, 1), func() any { if (alLen(d) > 2) { return alAt(d, 2) }; return nil }(), nil},
			),
		)
	}
}

// `-g` twin of `xa-air-l-eval-cond`: lower a branch condition at its own line when it has one.
func xaDwsLEvalCond(test any, env any, trueBlk any, falseBlk any, allowT any, allowF any, kstk any, st any) any {
	d := xaAirLStDbg(st)
	s := func() any { if pairp(test) { return xaDwsLSrc(test, d) }; return nil }()
	if (s == nil) {
		return xaAirLEvalCondAt(test, env, trueBlk, falseBlk, allowT, allowF, kstk, st)
	} else {
		return xaAirLEvalCondAt(
			test,
			env,
			trueBlk,
			falseBlk,
			allowT,
			allowF,
			alCons([]any{alSym("dbg-src"), alAt(d, 0)}, kstk),
			xaAirLStSetDbg(
				st,
				[]any{s, alAt(d, 1), func() any { if (alLen(d) > 2) { return alAt(d, 2) }; return nil }(), nil},
			),
		)
	}
}

// Restore the current source position `src` saved by a `dbg-src` frame, remembering the popped child line in slot 3.
func xaDwsLRestore(st any, src any) any {
	d := xaAirLStDbg(st)
	if (d == nil) {
		return st
	} else {
		return xaAirLStSetDbg(
			st,
			[]any{
				src,
				alAt(d, 1),
				func() any { if (alLen(d) > 2) { return alAt(d, 2) }; return nil }(),
				alAt(d, 0),
			},
		)
	}
}

// Instruction `ins` stamped with the current position of debug slot `d` when it has no `src` yet.
func xaDwsLStamp(ins any, d any) any {
	isInst := func() any { if vecp(ins) { return alEq(alVecRef(ins, 0), alSym("air-inst")) }; return (pairp(ins) && alEq(alHead(ins), alSym("air-inst"))) }()
	if ((!alTruthy(isInst)) || (alAt(d, 0) == nil) || (!(xaAirInstSrc(ins) == nil))) {
		return ins
	} else {
		return xaAirMkInst(
			xaAirInstDsts(ins),
			xaAirInstOp(ins),
			xaAirInstArgs(ins),
			xaAirInstFacts(ins),
			alAt(d, 0),
			xaAirInstAttrs(ins),
		)
	}
}

// Terminator `term` stamped with the current position of debug slot `d` when it has no `src` yet.
func xaDwsLStampTerm(term any, d any) any {
	isTerm := func() any { if vecp(term) { return alEq(alVecRef(term, 0), alSym("air-term")) }; return (pairp(term) && alEq(alHead(term), alSym("air-term"))) }()
	if ((!alTruthy(isTerm)) || (alAt(d, 0) == nil) || (!(xaAirTermSrc(term) == nil))) {
		return term
	} else {
		return xaAirMkTerm(xaAirTermOp(term), xaAirTermArgs(term), alAt(d, 0), xaAirTermAttrs(term))
	}
}

// Compiler module `cmod` with an empty checkpoint list (unchanged when `-g` is off or the list is empty).
func xaDwsX64Reset(cmod any) any {
	d := xaCmodXcmdbg(cmod)
	if ((!vecp(d)) || (alAt(d, 2) == nil)) {
		return cmod
	} else {
		return xaCmodUpd(cmod, _dbg, xaDwsDbgWithCkpts(d, nil))
	}
}

// Destination vreg names of an AIR-L instruction's `dsts` list.
func xaDwsDstNames(dsts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		nm := xaAirVDstName(alHead(dsts))
		return xaDwsDstNames(
			alTail(dsts),
			func() any { if stringp(nm) { return alCons(nm, acc) }; return acc }(),
		)
	}
}

// Codegen state `st` with a checkpoint for AIR-L instruction `i` of `insts` (unchanged without `-g`).
func xaDwsX64CkptAt(insts any, i any, st any) any {
	d := xaCmodXcmdbg(nth(2, st))
	if (!vecp(d)) {
		return st
	} else {
		ins := xaAirVInstAt(insts, i)
		src := xaAirInstSrc(ins)
		dns := xaDwsDstNames(xaAirInstDsts(ins), nil)
		if ((src == nil) && (dns == nil)) {
			return st
		} else {
			return []any{
				nth(0, st),
				nth(1, st),
				xaCmodUpd(
					nth(2, st),
					_dbg,
					xaDwsDbgWithCkpts(d, alCons([]any{nth(0, st), nth(1, st), src, dns}, alAt(d, 2))),
				),
			}
		}
	}
}

// Checkpoint at the end of a block's separately lowered instructions: the first instruction fused into the
// terminator, when there is one.
func xaDwsX64CkptEnd(insts any, n any, st any) any {
	if ((!(vecp(xaCmodXcmdbg(nth(2, st))))) || (n >= xaAirVNinsts(insts))) {
		return st
	} else {
		return xaDwsX64CkptAt(insts, n, st)
	}
}

// `(instruction . (src . dst-names))` pairs of the reversed IR list `pos`, split by the checkpoints `ks` (latest
// first) whose list `w` (0 hot, 1 cold) marks where each one began; prepended to `acc` in program order.
// Cold slow-path stubs (`w = 1`) keep `src` for lines/inlines but drop `dst-names` so they never hijack hot local defs.
func xaDwsX64Assign(pos any, ks any, w any, acc any) any {
	if ((ks == nil) || (!pairp(pos))) {
		return acc
	} else if alEq(pos, nth(w, alHead(ks))) {
		return xaDwsX64Assign(pos, alTail(ks), w, acc)
	} else {
		return xaDwsX64Assign(
			alTail(pos),
			ks,
			w,
			alCons(alCons(alHead(pos), alCons(nth(2, alHead(ks)), func() any { if (w == 0) { return nth(3, alHead(ks)) }; return nil }())), acc),
		)
	}
}

// Bucket the `(instruction . info)` pairs `rev` (reverse program order) by instruction content.
func xaDwsX64Bucket(rev any, m any) any {
	if (rev == nil) {
		return m
	} else {
		ins := alHead(alHead(rev))
		return xaDwsX64Bucket(alTail(rev), alPut(m, ins, alCons(alHead(rev), alGet(m, ins))))
	}
}

// The content -> `(object . (src . dst-names))` map of one function's freshly lowered IR `st3`, or nil without `-g`.
func xaDwsX64Map(st3 any) any {
	d := xaCmodXcmdbg(nth(2, st3))
	if ((!vecp(d)) || (alAt(d, 2) == nil)) {
		return nil
	} else {
		hot := xaDwsX64Assign(nth(0, st3), alAt(d, 2), 0, nil)
		cold := xaDwsX64Assign(nth(1, st3), alAt(d, 2), 1, nil)
		return xaDwsX64Bucket(reverse(append(hot, cold)), map[any]any{})
	}
}

// Remove the entry for object `ins` from bucket `es`: `(info . remaining)`, or nil when absent.
func xaDwsTakeEq(es any, ins any, pre any) any {
	if (es == nil) {
		return nil
	} else if alEq(alHead(alHead(es)), ins) {
		return alCons(alTail(alHead(es)), xaRevPrepend(pre, alTail(es)))
	} else {
		return xaDwsTakeEq(alTail(es), ins, alCons(alHead(es), pre))
	}
}

// True when GPR id `r` is callee-saved on `a64` (x19..x25, x28) or x86-64 (rbx=3, r14=14, r15=15).
func xaDwsCsGprP(r any, a64 any) any {
	if alTruthy(a64) {
		return (((r >= 19) && (r <= 25)) || (r == 28))
	} else {
		return ((r == 3) || (r == 14) || (r == 15))
	}
}

// True when final backend IR instruction `ins` does not fall through (jump, branch-reg, return, trap).
func xaDwsNofallIrP(ins any, a64 any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		op := alHead(ins)
		if alTruthy(a64) {
			return (alEq(op, alSym("b")) ||
				alEq(op, alSym("b-far")) ||
				alEq(op, alSym("br")) ||
				alEq(op, alSym("ret")) ||
				alEq(op, alSym("brk")) ||
				alEq(op, alSym("udf")))
		} else {
			return (numberp(op) && ((op == 7) || (op == 8) || (op == 21) || (op == 60) || (op == 115)))
		}
	}
}

// Scan one AIR-L block's instructions for `f64` boxing (`l.store f64` + `l.tag 5`), `i64` fixnum tagging
// (`l.shl 3` + `l.fix.word`), and tagged-fixnum `l.fix.word` aliases, recording `boxed-var -> (var ty primary-p)` in `ubm`.
func xaDwsUnboxScanInsts(insts any, i any, n any, f64p any, shl3 any, ubm any) any {
	if (i >= n) {
		return []any{f64p, shl3, ubm}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (alEqual(op, "l.store") &&
			(xaListLen(args) == 4) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, args))), "f64") &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i")) &&
			(xaAirVOpArg1(nth(2, args)) == 8)) {
			return xaDwsUnboxScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(f64p, xaAirVOpArg1(nth(1, args)), xaAirVOpArg1(nth(3, args))),
				shl3,
				ubm,
			)
		} else if (alEqual(op, "l.tag") &&
			stringp(d0) &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			(xaAirVOpArg1(nth(1, args)) == 5) &&
			alHas(f64p, xaAirVOpArg1(nth(0, args)))) {
			return xaDwsUnboxScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				f64p,
				shl3,
				alPut(ubm, d0, []any{alGet(f64p, xaAirVOpArg1(nth(0, args))), "f64", true}),
			)
		} else if (alEqual(op, "l.shl") &&
			stringp(d0) &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			(xaAirVOpArg1(nth(1, args)) == 3)) {
			return xaDwsUnboxScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				f64p,
				alPut(shl3, d0, xaAirVOpArg1(nth(0, args))),
				ubm,
			)
		} else if (alEqual(op, "l.fix.word") &&
			stringp(d0) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			srcv := xaAirVOpArg1(alHead(args))
			return xaDwsUnboxScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				f64p,
				shl3,
				func() any { if alHas(shl3, srcv) { return alPut(ubm, d0, []any{alGet(shl3, srcv), "i64", true}) }; return alPut(ubm, d0, []any{srcv, "val", nil}) }(),
			)
		} else {
			return xaDwsUnboxScanInsts(insts, alWrap((i + 1)), n, f64p, shl3, ubm)
		}
	}
}

// Scan all blocks of AIR-L function `fn` to recover unboxed `f64`/`i64` and tagged-fixnum SSA vars for boxed `val` locals.
func xaDwsUnboxScanBlks(blocks any, b any, nb any, f64p any, shl3 any, ubm any) any {
	if (b >= nb) {
		return ubm
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blocks, b))
		r := xaDwsUnboxScanInsts(insts, 0, xaAirVNinsts(insts), f64p, shl3, ubm)
		return xaDwsUnboxScanBlks(blocks, alWrap((b + 1)), nb, alAt(r, 0), alAt(r, 1), alAt(r, 2))
	}
}

// Build `boxed-vname -> (unboxed-vname ty primary-p)` map for an AIR-L function.
func xaDwsUnboxScan(airLFn any) any {
	blocks := xaAirFnBlocks(airLFn)
	return xaDwsUnboxScanBlks(blocks, 0, xaAirVNblks(blocks), map[any]any{}, map[any]any{}, map[any]any{})
}

// Remap `"dbg-locals"` entries with pre-DCE `ubm` so dead `l.tag`/`l.fix.word` boxing never drops `-g` local bindings.
func xaDwsAirlRemapLocs(locs any, ubm any, acc any, chg any) any {
	if (locs == nil) {
		return alCons(reverse(acc), chg)
	} else {
		it := alHead(locs)
		v := alAt(it, 2)
		hit := alGet(ubm, v)
		if (pairp(hit) && stringp(alHead(hit)) && (!(alEqual(alHead(hit), v)))) {
			u := alHead(hit)
			uty := alHead(alTail(hit))
			pri := nth(2, hit)
			nit := func() any {
				if alTruthy(pri) {
					return []any{alAt(it, 0), alAt(it, 1), u, uty, v, alAt(it, 3)}
				} else if (alLen(it) > 4) {
					return it
				} else {
					return []any{alAt(it, 0), alAt(it, 1), v, alAt(it, 3), u, uty}
				}
			}()
			return xaDwsAirlRemapLocs(
				alTail(locs),
				ubm,
				alCons(nit, acc),
				alOr(chg, func() any { return (!(alEq(nit, it))) }),
			)
		} else {
			return xaDwsAirlRemapLocs(alTail(locs), ubm, alCons(it, acc), chg)
		}
	}
}

// Follow `ret-subst` (`vname -> (var next)`) up to `lim` hops to find the surviving SSA variable name.
func xaDwsHSubstOne(v any, retSubst any, lim any) any {
	if ((lim <= 0) || (!stringp(v))) {
		return v
	} else {
		hit := alGet(retSubst, v)
		if (pairp(hit) &&
			alEq(alHead(hit), alSym("var")) &&
			stringp(alHead(alTail(hit))) &&
			(!(alEqual(alHead(alTail(hit)), v)))) {
			return xaDwsHSubstOne(alHead(alTail(hit)), retSubst, alWrap((lim - 1)))
		} else {
			return v
		}
	}
}

// Remap `"dbg-locals"` SSA names through AIR-H inliner `ret-subst`: `(new-locs . chg-p)`.
func xaDwsHSubstLocs(locs any, retSubst any, acc any, chg any) any {
	if (locs == nil) {
		return alCons(reverse(acc), chg)
	} else {
		it := alHead(locs)
		v := alAt(it, 2)
		nv := xaDwsHSubstOne(v, retSubst, 8)
		if alEqual(nv, v) {
			return xaDwsHSubstLocs(alTail(locs), retSubst, alCons(it, acc), chg)
		} else {
			return xaDwsHSubstLocs(
				alTail(locs),
				retSubst,
				alCons([]any{alAt(it, 0), alAt(it, 1), nv, alAt(it, 3)}, acc),
				true,
			)
		}
	}
}

// Preserve `-g` `"dbg-locals"` bindings across AIR-H single-block inlining `ret-subst` (O(1) no-op without `-g`).
func xaDwsHSubstLocals(fn any, retSubst any) any {
	attrs := xaAirFnAttrs(fn)
	dl := func() any { if ((attrs == nil) || (!mapp(retSubst)) || (alLen(retSubst) == 0)) { return nil }; return xaAirVGetAttr(attrs, "dbg-locals") }()
	if ((dl == nil) || (!pairp(alTail(dl)))) {
		return fn
	} else {
		r := xaDwsHSubstLocs(alTail(dl), retSubst, nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirFnBlocks(fn),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				xaDwsAirlSetLocs(attrs, alHead(r), nil),
			)
		}
	}
}

// Replace the `"dbg-locals"` attribute in `attrs` with `nlocs`.
func xaDwsAirlSetLocs(attrs any, nlocs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		a := alHead(attrs)
		if (pairp(a) && alEqual(alHead(a), "dbg-locals")) {
			return xaDwsAirlSetLocs(alTail(attrs), nlocs, alCons([]any{"dbg-locals", nlocs}, acc))
		} else {
			return xaDwsAirlSetLocs(alTail(attrs), nlocs, alCons(a, acc))
		}
	}
}

// Preserve `-g` `"dbg-locals"` bindings across AIR-L DCE by recording unboxed `f64`/`i64` and tagged-fixnum aliases
// before dead `l.tag`/`l.fix.word` instructions are removed; O(1) no-op when `-g` is off.
func xaDwsAirlUnboxLocals(fn any) any {
	attrs := xaAirFnAttrs(fn)
	dl := func() any { if (attrs == nil) { return nil }; return xaAirVGetAttr(attrs, "dbg-locals") }()
	if ((dl == nil) || (!pairp(alTail(dl)))) {
		return fn
	} else {
		ubm := xaDwsUnboxScan(fn)
		r := func() any { if (alLen(ubm) == 0) { return alCons(nil, nil) }; return xaDwsAirlRemapLocs(alTail(dl), ubm, nil, nil) }()
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirFnBlocks(fn),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				xaDwsAirlSetLocs(attrs, alHead(r), nil),
			)
		}
	}
}

// True when AIR type string `ty` is a supported DWARF base type (`val`, `i64`, `f64`, `b1`).
func xaDwsDwarfType(ty any) any {
	if alEqual(ty, "i64") {
		return "i64"
	} else if alEqual(ty, "f64") {
		return "f64"
	} else if alEqual(ty, "b1") {
		return "b1"
	} else {
		return "val"
	}
}

// Resolve one SSA variable `vname` of DWARF type `vty` to a backend location `xloc`, or nil when ineligible.
func xaDwsResolveOneXloc(vname any, vty any, locMap any, vmap any, fr any, a64 any, skipCsP any, skipRawP any) any {
	vid := func() any { if mapp(vmap) { return xaAirRaVmapGet(vmap, vname) }; return nil }()
	loc := func() any { if (numberp(vid) && mapp(locMap)) { return alGet(locMap, vid) }; return nil }()
	frameless := func() any { if alTruthy(a64) { return xaBeA64FrFramelessP(fr) }; return xaBeX64FrFramelessP(fr) }()
	rawP := (pairp(loc) && alEq(alHead(loc), alSym("raw-slot")))
	ok0 := ((!(loc == nil)) &&
		(!(alTruthy(skipRawP) && alTruthy(rawP))) &&
		(!(pairp(loc) &&
			(alEq(alHead(loc), alSym("simd-slot")) ||
				alEq(alHead(loc), alSym("scratch-slot")) ||
				alEq(alHead(loc), alSym("fp-tmp")) ||
				alEq(alHead(loc), alSym("fp-tmp2")) ||
				alEq(alHead(loc), alSym("simd-tmp")) ||
				alEq(alHead(loc), alSym("simd-tmp2")) ||
				alEq(alHead(loc), alSym("ymm-tmp"))))))
	xloc := func() any { if alTruthy(ok0) { return func() any { if alTruthy(a64) { return xaBeA64ResolveLoc(loc, fr) }; return xaBeX64ResolveLoc(loc, fr) }() }; return nil }()
	if (pairp(xloc) &&
		(!(alEq(alHead(xloc), alSym("mem")) && alTruthy(frameless))) &&
		(!(alEq(alHead(xloc), alSym("gpr")) &&
			alTruthy(skipCsP) &&
			alTruthy(xaDwsCsGprP(alTail(xloc), a64)))) &&
		(!(alEq(alHead(xloc), alSym("ymm")))) &&
		(alEq(alHead(xloc), alSym("gpr")) ||
			alEq(alHead(xloc), alSym("mem")) ||
			(alEqual(vty, "f64") && (alEq(alHead(xloc), alSym("xmm")) || alEq(alHead(xloc), alSym("fpr")))))) {
		return xloc
	} else {
		return nil
	}
}

// Pick primary and fallback `(var . ty)` pair for one `"dbg-locals"` item using `ubm` and any pre-DCE slot 4/5 fallback.
func xaDwsLocalCands(it any, v0 any, vty0 any, ubm any) any {
	uh := func() any { if mapp(ubm) { return alGet(ubm, v0) }; return nil }()
	priU := alAnd(
		pairp(uh),
		func() any {
			return alAnd(nth(2, uh), func() any { return (!(alEqual(alHead(uh), v0))) })
		},
	)
	fbU := (pairp(uh) && (!(alTruthy(nth(2, uh)))) && (!(alEqual(alHead(uh), v0))))
	hasS4 := ((alLen(it) > 5) && stringp(alAt(it, 4)) && (!(alEqual(alAt(it, 4), v0))))
	if alTruthy(priU) {
		return []any{alHead(uh), alHead(alTail(uh)), v0, vty0}
	} else if alTruthy(fbU) {
		return []any{v0, vty0, alHead(uh), alHead(alTail(uh))}
	} else if alTruthy(hasS4) {
		return []any{v0, vty0, alAt(it, 4), xaDwsDwarfType(alAt(it, 5))}
	} else {
		return []any{v0, vty0, nil, nil}
	}
}

// Resolve a function's recorded `"dbg-locals"` against RA `loc-map`, `vmap`, and frame `fr`.
// Returns `(resolved-list . vname->idxs-map)` where each resolved entry is `#(idx nm file line vty xloc ssa-var fb)`.
func xaDwsResolveLocals(locs any, locMap any, vmap any, fr any, valtbl any, ubm any, a64 any, skipCsP any, skipRawP any, idx any, acc any, vm any) any {
	if (locs == nil) {
		return alCons(reverse(acc), vm)
	} else {
		it := alHead(locs)
		nm := alAt(it, 0)
		dsrc := alAt(it, 1)
		fi := xaDwsSrcFile(dsrc)
		ln := xaDwsSrcLine(dsrc)
		v0 := alAt(it, 2)
		vty00 := func() any { if mapp(valtbl) { return xaAirVValType(v0, valtbl) }; return alAt(it, 3) }()
		vty0 := xaDwsDwarfType(func() any { if stringp(vty00) { return vty00 }; return alAt(it, 3) }())
		cs := xaDwsLocalCands(it, v0, vty0, ubm)
		vp := nth(0, cs)
		tp := nth(1, cs)
		vf := nth(2, cs)
		tf := nth(3, cs)
		xp := xaDwsResolveOneXloc(vp, tp, locMap, vmap, fr, a64, skipCsP, skipRawP)
		xf := func() any { if stringp(vf) { return xaDwsResolveOneXloc(vf, tf, locMap, vmap, fr, a64, skipCsP, skipRawP) }; return nil }()
		if (!(xp == nil)) {
			hasFb := (!(xf == nil))
			fbIdx := alWrap((idx + 1))
			fb := func() any { if alTruthy(hasFb) { return []any{fbIdx, nm, fi, ln, tf, xf, vf, nil} }; return nil }()
			rec := []any{idx, nm, fi, ln, tp, xp, vp, fb}
			vm1 := alPut(vm, vp, alCons(idx, alGet(vm, vp)))
			vm2 := func() any { if alTruthy(hasFb) { return alPut(vm1, vf, alCons(fbIdx, alGet(vm1, vf))) }; return vm1 }()
			return xaDwsResolveLocals(
				alTail(locs),
				locMap,
				vmap,
				fr,
				valtbl,
				ubm,
				a64,
				skipCsP,
				skipRawP,
				func() any { if alTruthy(hasFb) { return alWrap((idx + 2)) }; return alWrap((idx + 1)) }(),
				alCons(rec, acc),
				vm2,
			)
		} else if (!(xf == nil)) {
			rec := []any{idx, nm, fi, ln, tf, xf, vf, nil}
			return xaDwsResolveLocals(
				alTail(locs),
				locMap,
				vmap,
				fr,
				valtbl,
				ubm,
				a64,
				skipCsP,
				skipRawP,
				alWrap((idx + 1)),
				alCons(rec, acc),
				alPut(vm, vf, alCons(idx, alGet(vm, vf))),
			)
		} else {
			return xaDwsResolveLocals(
				alTail(locs),
				locMap,
				vmap,
				fr,
				valtbl,
				ubm,
				a64,
				skipCsP,
				skipRawP,
				idx,
				acc,
				vm,
			)
		}
	}
}

// Update `last-def` map (`vname -> seq`) for all names in `dnames` that appear in `vm`.
func xaDwsMarkDefs(dnames any, vm any, seq any, lastDef any) any {
	if (dnames == nil) {
		return lastDef
	} else {
		v := alHead(dnames)
		return xaDwsMarkDefs(
			alTail(dnames),
			vm,
			seq,
			func() any { if alHas(vm, v) { return alPut(lastDef, v, seq) }; return lastDef }(),
		)
	}
}

// Match every instruction in `xs` against `dm`, producing `(list matched-list last-def-map rem-dm)` in program order.
func xaDwsMatchIrEx(xs any, dm any, vm any, a64 any, seq any, acc any, lastDef any) any {
	if (xs == nil) {
		return []any{reverse(acc), lastDef, dm}
	} else {
		ins := alHead(xs)
		if alTruthy(func() any { if alTruthy(a64) { return xaDwsA64NonInsP(ins) }; return ((!pairp(ins)) || alEq(alHead(ins), 0)) }()) {
			return xaDwsMatchIrEx(
				alTail(xs),
				dm,
				vm,
				a64,
				alWrap((seq + 1)),
				alCons(alCons(ins, nil), acc),
				lastDef,
			)
		} else {
			hit := xaDwsTakeEq(alGet(dm, ins), ins, nil)
			info := func() any { if (hit == nil) { return nil }; return alHead(hit) }()
			dm1 := func() any { if (hit == nil) { return dm }; return alPut(dm, ins, alTail(hit)) }()
			ld1 := func() any {
				if (pairp(info) &&
					pairp(alTail(info)) &&
					(!(vm == nil)) &&
					(!(alTruthy(xaDwsNofallIrP(ins, a64))))) {
					return xaDwsMarkDefs(alTail(info), vm, seq, lastDef)
				} else {
					return lastDef
				}
			}()
			return xaDwsMatchIrEx(alTail(xs), dm1, vm, a64, alWrap((seq + 1)), alCons(alCons(ins, info), acc), ld1)
		}
	}
}

// Match every instruction in `xs` against `dm`, producing `(matched-list . last-def-map)` in program order.
func xaDwsMatchIr(xs any, dm any, vm any, a64 any, seq any, acc any, lastDef any) any {
	r := xaDwsMatchIrEx(xs, dm, vm, a64, seq, acc, lastDef)
	return alCons(nth(0, r), nth(1, r))
}

// Return destination register key `(kind . reg)` (`'gpr` or `'fpr`) of an AArch64 IR instruction, or nil.
func xaDwsA64DstReg(ins any) any {
	if ((!pairp(ins)) || (!pairp(alTail(ins))) || (!(numberp(nth(1, ins))))) {
		return nil
	} else {
		op := alHead(ins)
		rd := nth(1, ins)
		if (alEq(op, alSym("ldur-d")) ||
			alEq(op, alSym("ldr-d")) ||
			alEq(op, alSym("ldr-d-rx")) ||
			alEq(op, alSym("ldr-d-sx")) ||
			alEq(op, alSym("fmov-dd")) ||
			alEq(op, alSym("fmov-dx")) ||
			alEq(op, alSym("fadd-d")) ||
			alEq(op, alSym("fsub-d")) ||
			alEq(op, alSym("fmul-d")) ||
			alEq(op, alSym("fdiv-d")) ||
			alEq(op, alSym("fsqrt-d")) ||
			alEq(op, alSym("fneg-d")) ||
			alEq(op, alSym("fabs-d")) ||
			alEq(op, alSym("fmadd-d")) ||
			alEq(op, alSym("fmsub-d")) ||
			alEq(op, alSym("scvtf-dx")) ||
			alEq(op, alSym("fcsel-d")) ||
			alEq(op, alSym("fcvt-ds"))) {
			return alCons(alSym("fpr"), rd)
		} else if (alEq(op, alSym("add-r")) ||
			alEq(op, alSym("sub-r")) ||
			alEq(op, alSym("and-r")) ||
			alEq(op, alSym("orr-r")) ||
			alEq(op, alSym("eor-r")) ||
			alEq(op, alSym("add-i")) ||
			alEq(op, alSym("sub-i")) ||
			alEq(op, alSym("mov-rr")) ||
			alEq(op, alSym("movz")) ||
			alEq(op, alSym("movn")) ||
			alEq(op, alSym("mul")) ||
			alEq(op, alSym("madd")) ||
			alEq(op, alSym("msub")) ||
			alEq(op, alSym("ubfm")) ||
			alEq(op, alSym("sbfm")) ||
			alEq(op, alSym("ldur-x")) ||
			alEq(op, alSym("ldr-x")) ||
			alEq(op, alSym("ldursw")) ||
			alEq(op, alSym("ldrsw-rx")) ||
			alEq(op, alSym("ldr-rx")) ||
			alEq(op, alSym("add-r-lsl")) ||
			alEq(op, alSym("add-r-lsr")) ||
			alEq(op, alSym("add-r-asr")) ||
			alEq(op, alSym("sub-r-lsl")) ||
			alEq(op, alSym("sub-r-lsr")) ||
			alEq(op, alSym("sub-r-asr")) ||
			alEq(op, alSym("and-r-lsl")) ||
			alEq(op, alSym("and-r-lsr")) ||
			alEq(op, alSym("and-r-asr")) ||
			alEq(op, alSym("orr-r-lsl")) ||
			alEq(op, alSym("orr-r-lsr")) ||
			alEq(op, alSym("orr-r-asr")) ||
			alEq(op, alSym("eor-r-lsl")) ||
			alEq(op, alSym("eor-r-lsr")) ||
			alEq(op, alSym("eor-r-asr"))) {
			return alCons(alSym("gpr"), rd)
		} else {
			return nil
		}
	}
}

// Return destination location key `(kind . loc)` (`'mem`, `'gpr`, or `'xmm`) of an x86-64 IR instruction, or nil.
func xaDwsX64DstLoc(ins any) any {
	if ((!pairp(ins)) || (!numberp(alHead(ins))) || (!pairp(alTail(ins)))) {
		return nil
	} else {
		op := alHead(ins)
		a1 := nth(1, ins)
		if (((op == 3) || (op == 96) || (op == 115) || (op == 136) || (op == 142)) &&
			numberp(a1) &&
			(a1 == 5) &&
			pairp(alTail(alTail(ins))) &&
			numberp(nth(2, ins))) {
			return alCons(alSym("mem"), nth(2, ins))
		} else if ((op == 76) && pairp(alTail(alTail(ins))) && numberp(nth(2, ins))) {
			return alCons(alSym("gpr"), nth(2, ins))
		} else if (!numberp(a1)) {
			return nil
		} else if ((op == 79) ||
			(op == 86) ||
			(op == 87) ||
			(op == 88) ||
			(op == 89) ||
			(op == 90) ||
			(op == 92) ||
			(op == 94) ||
			(op == 95) ||
			(op == 114) ||
			(op == 116) ||
			(op == 117) ||
			(op == 118) ||
			(op == 119) ||
			(op == 152) ||
			(op == 161) ||
			(op == 168) ||
			(op == 184) ||
			(op == 185) ||
			(op == 215)) {
			return alCons(alSym("xmm"), a1)
		} else if ((op == 1) ||
			(op == 2) ||
			(op == 4) ||
			(op == 11) ||
			(op == 12) ||
			(op == 14) ||
			(op == 15) ||
			(op == 16) ||
			(op == 23) ||
			(op == 24) ||
			(op == 25) ||
			(op == 26) ||
			(op == 27) ||
			(op == 31) ||
			(op == 32) ||
			(op == 33) ||
			(op == 34) ||
			(op == 35) ||
			(op == 36) ||
			(op == 37) ||
			(op == 38) ||
			(op == 56) ||
			(op == 61) ||
			(op == 62) ||
			(op == 77) ||
			(op == 80) ||
			(op == 93) ||
			(op == 120) ||
			(op == 135) ||
			(op == 141) ||
			(op == 145) ||
			(op == 148)) {
			return alCons(alSym("gpr"), a1)
		} else {
			return nil
		}
	}
}

// Return target-appropriate destination location key for `ins` (`a64` selects AArch64 vs x86-64).
func xaDwsDstKey(ins any, a64 any) any {
	if alTruthy(a64) {
		return xaDwsA64DstReg(ins)
	} else {
		return xaDwsX64DstLoc(ins)
	}
}

// Build `vname -> xloc` map from resolved local records `rlocs` (including slot-7 fallbacks) so fused-def recovery
// only matches instructions writing a variable's actual resolved home (`(mem . off)` / `(gpr . r)` / `(fpr|xmm . r)`).
func xaDwsVlocMap(rlocs any, m any) any {
	if (rlocs == nil) {
		return m
	} else {
		rec := alHead(rlocs)
		m1 := alPut(m, alAt(rec, 6), alAt(rec, 5))
		fb := func() any { if (alLen(rec) > 7) { return alAt(rec, 7) }; return nil }()
		m2 := func() any { if vecp(fb) { return alPut(m1, alAt(fb, 6), alAt(fb, 5)) }; return m1 }()
		return xaDwsVlocMap(alTail(rlocs), m2)
	}
}

// Collect missing `(src . vname)` pairs from `dnames` (in `vm`, absent from `last-def`, matching `rk`) onto `acc`.
func xaDwsA64MissDnames(dnames any, src any, vm any, lastDef any, vlocM any, rk any, acc any) any {
	if (dnames == nil) {
		return acc
	} else {
		v := alHead(dnames)
		return xaDwsA64MissDnames(
			alTail(dnames),
			src,
			vm,
			lastDef,
			vlocM,
			rk,
			func() any { if (alHas(vm, v) && (!(alHas(lastDef, v))) && ((vlocM == nil) || alEqual(alGet(vlocM, v), rk))) { return alCons(alCons(src, v), acc) }; return acc }(),
		)
	}
}

// Collect missing `(src . vname)` entries from remaining unmatched `dm` bucket `es` onto `acc`.
func xaDwsA64RemBucket(es any, vm any, lastDef any, vlocM any, rk any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		info := alTail(alHead(es))
		src := func() any { if pairp(info) { return alHead(info) }; return nil }()
		ms := func() any { if (pairp(info) && pairp(alTail(info))) { return xaDwsA64MissDnames(alTail(info), src, vm, lastDef, vlocM, rk, nil) }; return nil }()
		return xaDwsA64RemBucket(alTail(es), vm, lastDef, vlocM, rk, append(ms, acc))
	}
}

// Index remaining unmatched defining instructions in `rem-dm` by destination key `(kind . loc)`.
func xaDwsA64RemByReg(ks any, remDm any, vm any, lastDef any, vlocM any, a64 any, m any) any {
	if (ks == nil) {
		return m
	} else {
		ins := alHead(ks)
		es := alGet(remDm, ins)
		rk := func() any { if pairp(es) { return xaDwsDstKey(ins, a64) }; return nil }()
		if (!(rk == nil)) {
			ms := xaDwsA64RemBucket(es, vm, lastDef, vlocM, rk, nil)
			return xaDwsA64RemByReg(
				alTail(ks),
				remDm,
				vm,
				lastDef,
				vlocM,
				a64,
				func() any { if (ms == nil) { return m }; return alPut(m, rk, append(ms, alGet(m, rk))) }(),
			)
		} else {
			return xaDwsA64RemByReg(alTail(ks), remDm, vm, lastDef, vlocM, a64, m)
		}
	}
}

// Collect variable names from `(src . vname)` list `ms` whose `src` falls in same file and `[lo-ln, hi-ln]` inclusive.
func xaDwsA64PickInSpan(ms any, curSrc any, nextSrc any, acc any) any {
	if ((ms == nil) || (curSrc == nil) || (nextSrc == nil)) {
		return acc
	} else {
		it := alHead(ms)
		s := alHead(it)
		cf := xaDwsSrcFile(curSrc)
		nf := xaDwsSrcFile(nextSrc)
		cl := xaDwsSrcLine(curSrc)
		nl := xaDwsSrcLine(nextSrc)
		ok := ((!(s == nil)) &&
			(cf == nf) &&
			(xaDwsSrcFile(s) == cf) &&
			(cl <= nl) &&
			(xaDwsSrcLine(s) >= cl) &&
			(xaDwsSrcLine(s) <= nl))
		return xaDwsA64PickInSpan(
			alTail(ms),
			curSrc,
			nextSrc,
			func() any { if alTruthy(ok) { return alCons(alTail(it), acc) }; return acc }(),
		)
	}
}

// Pick a unique matching variable from `(src . vname)` candidates `ms` using surrounding source locations `cur-src`
// and `next-src`, preferring an exact file+line match, else a unique candidate within `[cur-line, next-line]`.
func xaDwsA64PickMiss(ms any, curSrc any, nextSrc any) any {
	if (ms == nil) {
		return nil
	} else if (alTail(ms) == nil) {
		return alTail(alHead(ms))
	} else {
		h1 := xaDwsA64PickBySrc(ms, curSrc, nil)
		if (pairp(h1) && (alTail(h1) == nil)) {
			return alHead(h1)
		} else {
			h2 := xaDwsA64PickBySrc(ms, nextSrc, nil)
			if (pairp(h2) && (alTail(h2) == nil)) {
				return alHead(h2)
			} else {
				h3 := xaDwsA64PickInSpan(ms, curSrc, nextSrc, nil)
				if (pairp(h3) && (alTail(h3) == nil)) {
					return alHead(h3)
				} else {
					return nil
				}
			}
		}
	}
}

// Collect variable names from `(src . vname)` list `ms` whose `src` matches `want` (same file and line).
func xaDwsA64PickBySrc(ms any, want any, acc any) any {
	if ((ms == nil) || (want == nil)) {
		return acc
	} else {
		it := alHead(ms)
		s := alHead(it)
		ok := ((!(s == nil)) &&
			(xaDwsSrcFile(s) == xaDwsSrcFile(want)) &&
			(xaDwsSrcLine(s) == xaDwsSrcLine(want)))
		return xaDwsA64PickBySrc(
			alTail(ms),
			want,
			func() any { if alTruthy(ok) { return alCons(alTail(it), acc) }; return acc }(),
		)
	}
}

// Nearest non-nil statement `src` within the next `k` matched pairs.
func xaDwsA64NextSrc(pairs any, k any) any {
	if ((pairs == nil) || (k <= 0)) {
		return nil
	} else if (pairp(alTail(alHead(pairs))) && (!(alHead(alTail(alHead(pairs))) == nil))) {
		return alHead(alTail(alHead(pairs)))
	} else {
		return xaDwsA64NextSrc(alTail(pairs), alWrap((k - 1)))
	}
}

// Walk matched `(ins . info)` pairs to recover `last-def` entries for peephole-rewritten/fused defining ops.
func xaDwsA64FusedWalk(pairs any, byReg any, curSrc any, seq any, a64 any, lastDef any) any {
	if (pairs == nil) {
		return lastDef
	} else {
		p := alHead(pairs)
		ins := alHead(p)
		info := alTail(p)
		cur1 := func() any { if (pairp(info) && (!(alHead(info) == nil))) { return alHead(info) }; return curSrc }()
		rk := func() any { if (info == nil) { return xaDwsDstKey(ins, a64) }; return nil }()
		ms := func() any { if (rk == nil) { return nil }; return alGet(byReg, rk) }()
		v := func() any { if (ms == nil) { return nil }; return xaDwsA64PickMiss(ms, cur1, xaDwsA64NextSrc(alTail(pairs), 4)) }()
		ld1 := func() any { if stringp(v) { return alPut(lastDef, v, seq) }; return lastDef }()
		return xaDwsA64FusedWalk(alTail(pairs), byReg, cur1, alWrap((seq + 1)), a64, ld1)
	}
}

// Recover `last-def` positions for locals whose defining instruction was copy-forwarded or fused by peephole.
func xaDwsRecoverFused(pairs any, remDm any, vm any, lastDef any, rlocs any, a64 any) any {
	if ((vm == nil) || (!mapp(remDm)) || (alLen(remDm) == 0)) {
		return lastDef
	} else {
		vlocM := func() any { if (rlocs == nil) { return nil }; return xaDwsVlocMap(rlocs, map[any]any{}) }()
		byReg := xaDwsA64RemByReg(mapKeys(remDm), remDm, vm, lastDef, vlocM, a64, map[any]any{})
		if (alLen(byReg) == 0) {
			return lastDef
		} else {
			return xaDwsA64FusedWalk(pairs, byReg, nil, 0, a64, lastDef)
		}
	}
}

// Recover `last-def` positions for AArch64 locals whose defining instruction was copy-forwarded or fused by peephole.
func xaDwsA64RecoverFused(pairs any, remDm any, vm any, lastDef any) any {
	return xaDwsRecoverFused(pairs, remDm, vm, lastDef, nil, true)
}

// Build `seq -> (list of var-idxs)` map from `last-def` (`vname -> seq`) and `vm` (`vname -> idxs`).
func xaDwsSeqVars(vnames any, vm any, lastDef any, m any) any {
	if (vnames == nil) {
		return m
	} else {
		v := alHead(vnames)
		s := alGet(lastDef, v)
		return xaDwsSeqVars(
			alTail(vnames),
			vm,
			lastDef,
			func() any { if (s == nil) { return m }; return alPut(m, s, append(alGet(vm, v), alGet(m, s))) }(),
		)
	}
}

// Prepend `xdbg_vs_<fl>_<idx>` label instructions for each index in `idxs` onto reversed `acc`.
func xaDwsEmitVsLbls(idxs any, fl any, a64 any, acc any) any {
	if (idxs == nil) {
		return acc
	} else {
		lbl := xaDwJoin([]any{"xdbg_vs_", fl, "_", alStr(alHead(idxs))})
		return xaDwsEmitVsLbls(
			alTail(idxs),
			fl,
			a64,
			alCons(func() any { if alTruthy(a64) { return []any{alSym("lbl"), lbl} }; return []any{0, lbl} }(), acc),
		)
	}
}

// Build a statement or inline-site label name for `src`, updating `inl-ctx`: `(label-name . new-inl-ctx)`.
func xaDwsMkStmtLbl(fl any, k any, src any, inlCtx any) any {
	chain := xaDwsSrcChain(src)
	if (chain == nil) {
		return alCons(xaDwJoin([]any{"xdbg_", fl, "_", alStr(k), "_", alStr(xaDwsSrcPos(src))}), inlCtx)
	} else {
		ir := xaDwsInternInl(chain, inlCtx)
		return alCons(xaDwJoin([]any{"xdbg_", fl, "_", alStr(k), "_", alStr(xaDwsSrcPos(src)), "_i", alStr(alHead(ir))}), alTail(ir))
	}
}

// Walk matched `(ins . info)` pairs, emitting statement/inline labels before instructions and `xdbg_vs_*` labels
// after fall-through defining instructions. Resets inline chain when a real AIR-L instruction has `src = nil`
// or when an unlabeled backend stub (`info = nil`) follows a no-fall-through terminator (`after-nf`).
func xaDwsEmitLabels(pairs any, fl any, cur any, k any, seq any, svM any, inlCtx any, a64 any, afterNf any, acc any) any {
	if (pairs == nil) {
		return alCons(reverse(acc), inlCtx)
	} else {
		p := alHead(pairs)
		ins := alHead(p)
		info := alTail(p)
		isNon := func() any { if alTruthy(a64) { return xaDwsA64NonInsP(ins) }; return ((!pairp(ins)) || alEq(alHead(ins), 0)) }()
		src0 := func() any { if pairp(info) { return alHead(info) }; return nil }()
		curCh := xaDwsSrcChain(cur)
		closeInl := alAnd(
			(!alTruthy(isNon)),
			func() any {
				return alAnd(
					pairp(curCh),
					func() any {
						return alOr(
							(pairp(info) && (src0 == nil)),
							func() any {
								return alAnd(afterNf, func() any { return (info == nil) })
							},
						)
					},
				)
			},
		)
		src := func() any { if alTruthy(closeInl) { return nth(1, alHead(curCh)) }; return src0 }()
		skipPre := ((!alTruthy(a64)) && pairp(ins) && alEq(alHead(ins), 150))
		emitS := ((!alTruthy(skipPre)) && (!(src == nil)) && (!(alEqual(src, cur))))
		sr := func() any { if alTruthy(emitS) { return xaDwsMkStmtLbl(fl, k, src, inlCtx) }; return nil }()
		acc1 := func() any { if alTruthy(emitS) { return alCons(ins, alCons(func() any { if alTruthy(a64) { return []any{alSym("lbl"), alHead(sr)} }; return []any{0, alHead(sr)} }(), acc)) }; return alCons(ins, acc) }()
		inl1 := func() any { if alTruthy(emitS) { return alTail(sr) }; return inlCtx }()
		cur1 := func() any { if alTruthy(emitS) { return src }; return cur }()
		k1 := func() any { if alTruthy(emitS) { return alWrap((k + 1)) }; return k }()
		nfP := alAnd((!alTruthy(isNon)), func() any { return xaDwsNofallIrP(ins, a64) })
		vidxs := func() any { if ((svM == nil) || alTruthy(nfP)) { return nil }; return alGet(svM, seq) }()
		next150 := ((!alTruthy(a64)) &&
			pairp(alTail(pairs)) &&
			pairp(alHead(alHead(alTail(pairs)))) &&
			alEq(alHead(alHead(alHead(alTail(pairs)))), 150))
		acc2 := func() any { if (pairp(vidxs) && (!alTruthy(next150))) { return xaDwsEmitVsLbls(vidxs, fl, a64, acc1) }; return acc1 }()
		return xaDwsEmitLabels(
			alTail(pairs),
			fl,
			cur1,
			k1,
			alWrap((seq + 1)),
			svM,
			inl1,
			a64,
			func() any { if alTruthy(isNon) { return afterNf }; return nfP }(),
			acc2,
		)
	}
}

// Final x86-64 IR labeling & `-g` metadata capture for one function: emits statement, inline-site, and local-var
// start labels, stores resolved locals and interned inline chains in `cmod`'s `:dbg`, and resets checkpoints.
func xaDwsX64FinishFn(ir any, dm any, fnLbl any, airLFn any, locMap any, vmap any, fr any, skipCsP any, skipRawP any, cmod any) any {
	d := xaCmodXcmdbg(cmod)
	if ((!vecp(d)) || (dm == nil) || (!pairp(ir))) {
		return alCons(ir, xaDwsX64Reset(cmod))
	} else {
		fl := func() any { if stringp(fnLbl) { return fnLbl }; return formatSexp(fnLbl) }()
		lattr := xaAirVGetAttr(xaAirFnAttrs(airLFn), "dbg-locals")
		ubm := func() any { if (lattr == nil) { return nil }; return xaDwsUnboxScan(airLFn) }()
		lr := func() any {
			if (lattr == nil) {
				return alCons(nil, nil)
			} else {
				return xaDwsResolveLocals(
					alTail(lattr),
					locMap,
					vmap,
					fr,
					xaAirFnValtbl(airLFn),
					ubm,
					nil,
					skipCsP,
					skipRawP,
					0,
					nil,
					map[any]any{},
				)
			}
		}()
		rlocs := alHead(lr)
		vm := alTail(lr)
		mr := xaDwsMatchIrEx(alTail(ir), dm, vm, nil, 0, nil, map[any]any{})
		ld := xaDwsRecoverFused(nth(0, mr), nth(2, mr), vm, nth(1, mr), rlocs, nil)
		svM := func() any { if (vm == nil) { return nil }; return xaDwsSeqVars(mapKeys(vm), vm, ld, map[any]any{}) }()
		inl0 := func() any { if (alLen(d) > 3) { return alAt(d, 3) }; return []any{1, map[any]any{}, map[any]any{}} }()
		er := xaDwsEmitLabels(nth(0, mr), fl, nil, 0, 0, svM, inl0, nil, nil, nil)
		flm0 := func() any { if (alLen(d) > 4) { return alAt(d, 4) }; return map[any]any{} }()
		flm1 := func() any { if (rlocs == nil) { return flm0 }; return alPut(flm0, fl, rlocs) }()
		cmod1 := xaCmodUpd(cmod, _dbg, []any{alAt(d, 0), alAt(d, 1), nil, alTail(er), flm1})
		return alCons(alCons(alHead(ir), alCons([]any{0, xaDwJoin([]any{"xdbg_", fl, "_m"})}, alHead(er))), cmod1)
	}
}

// Final AArch64 IR labeling & `-g` metadata capture for one function (twin of `xa-dws-x64-finish-fn`).
func xaDwsA64FinishFn(ir any, dmCmod any, fnLbl any, airLFn any, locMap any, vmap any, fr any, skipCsP any, skipRawP any, cmod any, evP any) any {
	d0 := xaCmodXcmdbg(dmCmod)
	dm := func() any { if (vecp(d0) && mapp(alAt(d0, 2))) { return alAt(d0, 2) }; return nil }()
	d := xaCmodXcmdbg(cmod)
	if (alTruthy(evP) || (!vecp(d)) || (dm == nil) || (!pairp(ir))) {
		return alCons(ir, xaDwsX64Reset(cmod))
	} else {
		fl := func() any { if stringp(fnLbl) { return fnLbl }; return formatSexp(fnLbl) }()
		lattr := xaAirVGetAttr(xaAirFnAttrs(airLFn), "dbg-locals")
		ubm := func() any { if (lattr == nil) { return nil }; return xaDwsUnboxScan(airLFn) }()
		lr := func() any {
			if (lattr == nil) {
				return alCons(nil, nil)
			} else {
				return xaDwsResolveLocals(
					alTail(lattr),
					locMap,
					vmap,
					fr,
					xaAirFnValtbl(airLFn),
					ubm,
					true,
					skipCsP,
					skipRawP,
					0,
					nil,
					map[any]any{},
				)
			}
		}()
		rlocs := alHead(lr)
		vm := alTail(lr)
		mr := xaDwsMatchIrEx(alTail(ir), dm, vm, true, 0, nil, map[any]any{})
		ld := xaDwsRecoverFused(nth(0, mr), nth(2, mr), vm, nth(1, mr), rlocs, true)
		svM := func() any { if (vm == nil) { return nil }; return xaDwsSeqVars(mapKeys(vm), vm, ld, map[any]any{}) }()
		inl0 := func() any { if (alLen(d) > 3) { return alAt(d, 3) }; return []any{1, map[any]any{}, map[any]any{}} }()
		er := xaDwsEmitLabels(nth(0, mr), fl, nil, 0, 0, svM, inl0, true, nil, nil)
		flm0 := func() any { if (alLen(d) > 4) { return alAt(d, 4) }; return map[any]any{} }()
		flm1 := func() any { if (rlocs == nil) { return flm0 }; return alPut(flm0, fl, rlocs) }()
		cmod1 := xaCmodUpd(cmod, _dbg, []any{alAt(d, 0), alAt(d, 1), nil, alTail(er), flm1})
		return alCons(alCons(alHead(ir), alHead(er)), cmod1)
	}
}

// True for a `-g` statement or marker label instruction.
func xaDwsDbgLabelP(ins any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				alEq(alHead(ins), 0),
				func() any {
					return alAnd(
						pairp(alTail(ins)),
						func() any {
							return alAnd(
								stringp(alHead(alTail(ins))),
								func() any {
									return xaDwPrefixP(alHead(alTail(ins)), "xdbg_")
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when function IR `insts` carries `-g` statement labels (the marker label right after its entry label, which
// may follow an entry align16/align32).
func xaDwsIrMarkedP(insts any) any {
	if (pairp(insts) &&
		pairp(alHead(insts)) &&
		(alEqual(alHead(insts), []any{51}) || alEqual(alHead(insts), []any{191}))) {
		return xaDwsIrMarkedP(alTail(insts))
	} else {
		return alAnd(
			pairp(insts),
			func() any {
				return alAnd(pairp(alTail(insts)), func() any { return xaDwsDbgLabelP(alHead(alTail(insts))) })
			},
		)
	}
}

// True when the first non-`xdbg_*` item in `xs` is label `(0 lbl)`.
func xaDwsNextIsLblP(xs any, lbl any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaDwsDbgLabelP(alHead(xs))) {
		return xaDwsNextIsLblP(alTail(xs), lbl)
	} else {
		return (pairp(alHead(xs)) &&
			alEq(alHead(alHead(xs)), 0) &&
			pairp(alTail(alHead(xs))) &&
			alEqual(alHead(alTail(alHead(xs))), lbl))
	}
}

// True when `ins` is a fallthrough jump `(7|8 L)` targeting the immediately following label `(0 L)`,
// which `xa-peephole` / `xa-peephole-o2` elides so `-g` labels must anchor to the post-label instruction instead.
func xaDwsFallJmpP(ins any, rest any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				(alEq(alHead(ins), 7) || alEq(alHead(ins), 8)),
				func() any {
					return alAnd(pairp(alTail(ins)), func() any { return xaDwsNextIsLblP(rest, alHead(alTail(ins))) })
				},
			)
		},
	)
}

// Remove the statement labels of `xs`: `(stripped . anchors)`, anchors mapping instruction content to the
// `(object . labels)` entries (program order) of the instructions they preceded.
func xaDwsSplit(xs any, pend any, acc any, m any) any {
	if (xs == nil) {
		return alCons(reverse(acc), m)
	} else if alTruthy(xaDwsDbgLabelP(alHead(xs))) {
		return xaDwsSplit(alTail(xs), alCons(alHead(xs), pend), acc, m)
	} else if ((pend == nil) ||
		(!pairp(alHead(xs))) ||
		alEq(alHead(alHead(xs)), 0) ||
		alTruthy(xaDwsFallJmpP(alHead(xs), alTail(xs)))) {
		return xaDwsSplit(alTail(xs), pend, alCons(alHead(xs), acc), m)
	} else {
		ins := alHead(xs)
		return xaDwsSplit(
			alTail(xs),
			nil,
			alCons(ins, acc),
			alPut(m, ins, append(alGet(m, ins), []any{alCons(ins, reverse(pend))})),
		)
	}
}

// Put the anchored labels of `m` back before their instruction objects in the peephole output `xs`.
func xaDwsMerge(xs any, m any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((!pairp(ins)) || alEq(alHead(ins), 0)) {
			return xaDwsMerge(alTail(xs), m, alCons(ins, acc))
		} else {
			hit := xaDwsTakeEq(alGet(m, ins), ins, nil)
			if (hit == nil) {
				return xaDwsMerge(alTail(xs), m, alCons(ins, acc))
			} else {
				return xaDwsMerge(alTail(xs), alPut(m, ins, alTail(hit)), alCons(ins, xaRevPrepend(alHead(hit), acc)))
			}
		}
	}
}

// Split leading `(51)`/`(191)` alignment ops off `insts`, returning `(rev-lead . rest)`.
func xaDwsSplitAlignPrefix(insts any, acc any) any {
	if (pairp(insts) &&
		pairp(alHead(insts)) &&
		(alEqual(alHead(insts), []any{51}) || alEqual(alHead(insts), []any{191}))) {
		return xaDwsSplitAlignPrefix(alTail(insts), alCons(alHead(insts), acc))
	} else {
		return alCons(acc, insts)
	}
}

// The `-O2` (`o2` true) or `-O1` production peephole of marked IR `insts`, statement labels kept in place.
func xaDwsPeep(insts any, o2 any) any {
	ap := xaDwsSplitAlignPrefix(insts, nil)
	lead := alHead(ap)
	body := alTail(ap)
	sp := xaDwsSplit(alTail(alTail(body)), nil, nil, map[any]any{})
	plain := alCons(alHead(body), alHead(sp))
	res := func() any { if alTruthy(o2) { return xaPeepholeO2(plain) }; return xaPeephole(plain) }()
	out := func() any { if pairp(res) { return alCons(alHead(res), alCons(alHead(alTail(body)), xaDwsMerge(alTail(res), alTail(sp), nil))) }; return res }()
	return xaRevPrepend(lead, out)
}

// Checkpoint at the end of an AArch64 block's separately lowered instructions: the first instruction fused into the
// terminator when present, else the terminator's own position.
func xaDwsA64CkptEnd(insts any, n any, term any, st any) any {
	d := xaCmodXcmdbg(nth(2, st))
	if (!vecp(d)) {
		return st
	} else {
		inB := (n < xaAirVNinsts(insts))
		ins := func() any { if alTruthy(inB) { return xaAirVInstAt(insts, n) }; return nil }()
		src := func() any {
			if (alTruthy(inB) && (!(xaAirInstSrc(ins) == nil))) {
				return xaAirInstSrc(ins)
			} else if ((!(term == nil)) && (!(xaAirTermSrc(term) == nil))) {
				return xaAirTermSrc(term)
			} else {
				return nil
			}
		}()
		dns := func() any { if alTruthy(inB) { return xaDwsDstNames(xaAirInstDsts(ins), nil) }; return nil }()
		if ((src == nil) && (dns == nil)) {
			return st
		} else {
			return []any{
				nth(0, st),
				nth(1, st),
				xaCmodUpd(
					nth(2, st),
					_dbg,
					xaDwsDbgWithCkpts(d, alCons([]any{nth(0, st), nth(1, st), src, dns}, alAt(d, 2))),
				),
			}
		}
	}
}

// Store the freshly lowered AArch64 instruction -> position map `dm` in slot 2 of `cmod`'s `:dbg` vector so the
// post-peephole pass can attach `xdbg_*` labels without changing `xa-be-a64-emit-fn-body-ex`'s return shape.
func xaDwsA64SaveMap(cmod any, dm any) any {
	d := xaCmodXcmdbg(cmod)
	if (!vecp(d)) {
		return cmod
	} else {
		return xaCmodUpd(cmod, _dbg, xaDwsDbgWithCkpts(d, dm))
	}
}

// True for an AArch64 IR entry that is a label, alignment directive or inline data word rather than an instruction.
func xaDwsA64NonInsP(ins any) any {
	return alOr(
		(!pairp(ins)),
		func() any {
			return func() any {
				op := alHead(ins)
				return (alEq(op, alSym("lbl")) ||
					alEq(op, alSym("align8")) ||
					alEq(op, alSym("align16")) ||
					alEq(op, alSym("align32")) ||
					alEq(op, alSym("zeros")) ||
					alEq(op, alSym("u64")) ||
					alEq(op, alSym("u64-lbl")) ||
					alEq(op, alSym("bytes")) ||
					alEq(op, alSym("air-mark")))
			}()
		},
	)
}

// Parse `xdbg_<fn>_<k>_<src>` or `xdbg_<fn>_<k>_<src>_i<id>`: `#(k src inl-id)`, or nil for any other label.
func xaDwsParseLabel(l any) any {
	if ((!(stringp(l) && alTruthy(xaDwPrefixP(l, "xdbg_")))) || alTruthy(xaDwPrefixP(l, "xdbg_vs_"))) {
		return nil
	} else {
		u2 := xaDwsLastUs(l, alWrap((alLen(l) - 1)))
		hasI := ((u2 > 5) && (alWrap((u2 + 2)) < alLen(l)) && (alAt(l, alWrap((u2 + 1))) == 105))
		inlId := func() any { if alTruthy(hasI) { return xaDwDigits(l, alWrap((u2 + 2))) }; return 0 }()
		endS := func() any { if alTruthy(hasI) { return u2 }; return alLen(l) }()
		us := func() any { if alTruthy(hasI) { return xaDwsLastUs(l, alWrap((u2 - 1))) }; return u2 }()
		uk := func() any { if (us > 0) { return xaDwsLastUs(l, alWrap((us - 1))) }; return -1 }()
		if ((inlId == nil) || (uk < 5)) {
			return nil
		} else {
			k := xaDwDigits(alSub(l, alWrap((uk + 1)), us), 0)
			src := xaDwDigits(alSub(l, alWrap((us + 1)), endS), 0)
			if ((k == nil) || (src == nil)) {
				return nil
			} else {
				return []any{k, src, inlId}
			}
		}
	}
}

// Parse `xdbg_vs_<fn>_<idx>`: `(fn . idx)`, or nil for any other label.
func xaDwsParseVsLabel(l any) any {
	if (!(stringp(l) && alTruthy(xaDwPrefixP(l, "xdbg_vs_")))) {
		return nil
	} else {
		u := xaDwsLastUs(l, alWrap((alLen(l) - 1)))
		if (u <= 8) {
			return nil
		} else {
			idx := xaDwDigits(l, alWrap((u + 1)))
			if (idx == nil) {
				return nil
			} else {
				return alCons(alSub(l, 8, u), idx)
			}
		}
	}
}

// Index of the last `_` at or before `i`, or -1.
func xaDwsLastUs(s any, i any) any {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 95) {
		return i
	} else {
		return xaDwsLastUs(s, alWrap((i - 1)))
	}
}

// Address -> `#(k src inl-id)` map of the `xdbg_*` statement labels of `lbls` in `[lo, hi)`; at one address the
// label with the larger k (the later one, which the following bytes belong to) wins.
func xaDwsLabelMap(lbls any, tbl any, lo any, hi any, m any) any {
	if (lbls == nil) {
		return m
	} else {
		l := alHead(lbls)
		ks := xaDwsParseLabel(l)
		a := func() any { if (ks == nil) { return nil }; return xaDwLblAddr(alGet(tbl, l)) }()
		old := func() any { if numberp(a) { return alGet(m, a) }; return nil }()
		return xaDwsLabelMap(
			alTail(lbls),
			tbl,
			lo,
			hi,
			func() any { if (numberp(a) && (a >= lo) && (a < hi) && ((old == nil) || (alAt(ks, 0) > alAt(old, 0)))) { return alPut(m, a, ks) }; return m }(),
		)
	}
}

// Ascending `(addr . src)` statement rows from the final label table `tbl`, code range `[lo, hi)`.
func xaDwsLabelRows(tbl any, lo any, hi any) any {
	m := xaDwsLabelMap(mapKeys(tbl), tbl, lo, hi, map[any]any{})
	return xaDwsRowsOf(xaDwcIsort(mapKeys(m)), m, nil)
}

// `(addr . src)` of the ascending addresses `as` from the address -> `#(k src inl-id)` map `m`.
func xaDwsRowsOf(as any, m any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		return xaDwsRowsOf(alTail(as), m, alCons(alCons(alHead(as), alAt(alGet(m, alHead(as)), 1)), acc))
	}
}

// Collect `fn-lbl -> (idx -> addr)` map from `xdbg_vs_<fn>_<idx>` labels in `tbl` within `[lo, hi)`.
func xaDwsVarStarts(lbls any, tbl any, lo any, hi any, m any) any {
	if (lbls == nil) {
		return m
	} else {
		l := alHead(lbls)
		vs := xaDwsParseVsLabel(l)
		a := func() any { if (vs == nil) { return nil }; return xaDwLblAddr(alGet(tbl, l)) }()
		if (numberp(a) && (a >= lo) && (a < hi)) {
			fn := alHead(vs)
			sub := alGet(m, fn)
			sub1 := alPut(func() any { if mapp(sub) { return sub }; return map[any]any{} }(), alTail(vs), a)
			return xaDwsVarStarts(alTail(lbls), tbl, lo, hi, alPut(m, fn, sub1))
		} else {
			return xaDwsVarStarts(alTail(lbls), tbl, lo, hi, m)
		}
	}
}

// Build per-function inline span trees from `tbl` and `id->chain` (`inl-map`): returns `fn-start-addr -> tree-list`.
// Each tree node is `#(callee call-file call-line low-pc high-pc children)`.
func xaDwsInlineSpans(tbl any, inlMap any, ufs any, lo any, hi any) any {
	if ((inlMap == nil) || (alLen(inlMap) == 0)) {
		return map[any]any{}
	} else {
		m := xaDwsLabelMap(mapKeys(tbl), tbl, lo, hi, map[any]any{})
		as := xaDwcIsort(mapKeys(m))
		return xaDwsInlFns(ufs, as, m, inlMap, map[any]any{})
	}
}

// Build inline span trees for each user function record `fs`, advancing through ascending label addresses `as`.
func xaDwsInlFns(fs any, as any, m any, inlMap any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		flo := alAt(f, 0)
		fhi := alAt(f, 1)
		as1 := xaDwsSkipBelow(as, flo)
		segs := xaDwsFnInlSegs(as1, fhi, m, inlMap, nil)
		tree := xaDwsInlBuildLevel(segs, 0, nil)
		return xaDwsInlFns(
			alTail(fs),
			as1,
			m,
			inlMap,
			func() any { if (tree == nil) { return acc }; return alPut(acc, flo, tree) }(),
		)
	}
}

// Skip addresses strictly below `lo`.
func xaDwsSkipBelow(as any, lo any) any {
	if (pairp(as) && (alHead(as) < lo)) {
		return xaDwsSkipBelow(alTail(as), lo)
	} else {
		return as
	}
}

// Collect `(seg-lo seg-hi chain)` segments inside one function `[flo, fhi)` from ascending label addresses `as`.
func xaDwsFnInlSegs(as any, fhi any, m any, inlMap any, acc any) any {
	if ((as == nil) || (alHead(as) >= fhi)) {
		return reverse(acc)
	} else {
		a := alHead(as)
		nxt := func() any { if (pairp(alTail(as)) && (alHead(alTail(as)) < fhi)) { return alHead(alTail(as)) }; return fhi }()
		id := alAt(alGet(m, a), 2)
		ch := func() any { if (id > 0) { return alGet(inlMap, id) }; return nil }()
		return xaDwsFnInlSegs(
			alTail(as),
			fhi,
			m,
			inlMap,
			func() any { if (a < nxt) { return alCons([]any{a, nxt, ch}, acc) }; return acc }(),
		)
	}
}

// Build nested inline children at `depth` (capped at depth 8 so nesting always terminates cleanly).
func xaDwsInlBuildKids(gsegs any, depth any) any {
	if (depth >= 8) {
		return nil
	} else {
		return xaDwsInlBuildLevel(gsegs, depth, nil)
	}
}

// Group contiguous segments at inline depth `depth` into `#(callee call-file call-line lo hi children)` nodes.
func xaDwsInlBuildLevel(segs any, depth any, acc any) any {
	if (segs == nil) {
		return reverse(acc)
	} else {
		s := alHead(segs)
		ch := alAt(s, 2)
		frame := xaDwsNthOrNil(ch, depth)
		if (frame == nil) {
			return xaDwsInlBuildLevel(alTail(segs), depth, acc)
		} else {
			grp := xaDwsTakeSameFrame(segs, depth, frame, nil)
			gsegs := alHead(grp)
			rest := alTail(grp)
			glo := alAt(alHead(gsegs), 0)
			ghi := alAt(xaDwLast(gsegs), 1)
			kids := xaDwsInlBuildKids(gsegs, alWrap((depth + 1)))
			cpos := nth(1, frame)
			return xaDwsInlBuildLevel(
				rest,
				depth,
				func() any { if (glo < ghi) { return alCons([]any{alHead(frame), xaDwsSrcFile(cpos), xaDwsSrcLine(cpos), glo, ghi, kids}, acc) }; return acc }(),
			)
		}
	}
}

// Element `n` of list `xs`, or nil if out of range.
func xaDwsNthOrNil(xs any, n any) any {
	if (xs == nil) {
		return nil
	} else if (n == 0) {
		return alHead(xs)
	} else {
		return xaDwsNthOrNil(alTail(xs), alWrap((n - 1)))
	}
}

// Take leading contiguous segments in `segs` whose frame at `depth` equals `frame`: `(taken . remaining)`.
func xaDwsTakeSameFrame(segs any, depth any, frame any, acc any) any {
	if (segs == nil) {
		return alCons(reverse(acc), nil)
	} else {
		s := alHead(segs)
		if (alEqual(xaDwsNthOrNil(alAt(s, 2), depth), frame) &&
			((acc == nil) || (alAt(alHead(acc), 1) == alAt(s, 0)))) {
			return xaDwsTakeSameFrame(alTail(segs), depth, frame, alCons(s, acc))
		} else {
			return alCons(reverse(acc), segs)
		}
	}
}

