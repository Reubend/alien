// [Alien pure view (go) | 220 fns, 0 structs | 39 effectful]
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

// Record `<mod>/<sym>` entries from a module `(export ...)` clause into the unit's exported-symbol AVL set.
func xaXaoAddModExps(mname any, syms any, acc any) any {
	if (pairp(syms) == nil) {
		return acc
	} else {
		s := alHead(syms)
		if symbolp(s) {
			return xaXaoAddModExps(
				mname,
				alTail(syms),
				xaAvlPut(alCat(mname, alCat("/", stringDowncase(alStr(s)))), true, acc),
			)
		} else {
			return xaXaoAddModExps(mname, alTail(syms), acc)
		}
	}
}

// Scan a `(module <name> ...)` body for `(export ...)` clauses to determine which macros are exported.
func xaXaoScanModExps(mname any, body any, acc any) any {
	if (pairp(body) == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "export")) {
			return xaXaoScanModExps(mname, alTail(body), xaXaoAddModExps(mname, alTail(f), acc))
		} else {
			return xaXaoScanModExps(mname, alTail(body), acc)
		}
	}
}

// Collect all exported `<mod>/<sym>` names across every `(module ...)` block in a compilation unit.
func xaXaoUnitModExports(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f))) {
			return xaXaoUnitModExports(
				alTail(forms),
				xaXaoScanModExps(stringDowncase(alStr(nth(1, f))), alTail(alTail(f)), acc),
			)
		} else {
			return xaXaoUnitModExports(alTail(forms), acc)
		}
	}
}

// Build the per-unit mangling map (`name -> __xam_p<uid>_<name>`) for pure private helpers (`def-`/`defun-local`).
func xaXaoCollectPrivRmap(forms any, uid any, rmap any) any {
	if (pairp(forms) == nil) {
		return rmap
	} else {
		f := alHead(forms)
		fn := func() any { if (pairp(f) && alTruthy(xaProperListP(f)) && symbolp(alHead(f)) && (xaListLen(f) >= 4)) { return xaDefHdrName(nth(1, f)) }; return nil }()
		if (!(fn == nil)) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "def-") || alEqual(hn, "defun-local")) {
				sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
				nm := stringDowncase(alStr(fn))
				if alTruthy(nth(2, sig)) {
					return xaXaoCollectPrivRmap(alTail(forms), uid, rmap)
				} else {
					mangled := alSym(alCat("__xam_p", alCat(alStr(uid), alCat("_", nm))))
					return xaXaoCollectPrivRmap(alTail(forms), uid, xaAvlPut(nm, mangled, rmap))
				}
			} else {
				return xaXaoCollectPrivRmap(alTail(forms), uid, rmap)
			}
		} else {
			return xaXaoCollectPrivRmap(alTail(forms), uid, rmap)
		}
	}
}

// CPS helper alpha-renaming elements of a proper or dotted list during cross-unit XAO macro prelude mangling.
func xaXaoArwList(xs any, rmap any, lex any, kstk any) any {
	if (xs == nil) {
		return xaXaoArwCo(nil, kstk)
	} else if pairp(xs) {
		return xaXaoArwEv(alHead(xs), rmap, lex, alCons([]any{0, nil, alTail(xs), rmap, lex}, kstk))
	} else {
		return xaXaoArwEv(xs, rmap, lex, kstk)
	}
}

// Element-by-element XAO alpha-renamer for `__xa_vec_lit` inside quasiquote templates.
func xaXaoArwQqVec(xs any, depth any, rmap any, lex any, kstk any) any {
	if (pairp(xs) == nil) {
		return xaXaoArwCo(xs, kstk)
	} else {
		return xaXaoArwQq(alHead(xs), depth, rmap, lex, alCons([]any{14, alTail(xs), depth, rmap, lex}, kstk))
	}
}

// CPS helper alpha-renaming only unquoted expressions inside `quasiquote` templates for XAO macro preludes.
func xaXaoArwQq(form any, depth any, rmap any, lex any, kstk any) any {
	if (pairp(form) == nil) {
		return xaXaoArwCo(form, kstk)
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
			return xaXaoArwQqVec(tl, depth, rmap, lex, alCons([]any{4, hd}, kstk))
		} else if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "unquote") ||
				alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if alEqual(depth, 0) {
				return xaXaoArwEv(alHead(tl), rmap, lex, alCons([]any{5, hd}, kstk))
			} else {
				return xaXaoArwQq(alHead(tl), (depth - 1), rmap, lex, alCons([]any{5, hd}, kstk))
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaXaoArwQq(alHead(tl), (depth + 1), rmap, lex, alCons([]any{5, hd}, kstk))
		} else {
			return xaXaoArwQq(hd, depth, rmap, lex, alCons([]any{3, tl, depth, rmap, lex}, kstk))
		}
	}
}

// CPS helper alpha-renaming `let`/`let*`/`par-let` binding RHSs and bodies while respecting lexical shadowing.
func xaXaoArwLetStep(hd any, nd any, td any, body any, blex any, isSt any, olex any, rmap any, kstk any) any {
	if (td == nil) {
		return xaXaoArwList(body, rmap, blex, alCons([]any{1, []any{hd, reverse(nd)}}, kstk))
	} else {
		b0 := alHead(td)
		nlex := func() any { if alTruthy(isSt) { return blex }; return olex }()
		if (pairp(b0) && pairp(alTail(b0)) && (alTail(alTail(b0)) == nil)) {
			return xaXaoArwEv(
				nth(1, b0),
				rmap,
				nlex,
				alCons([]any{
					2,
					hd,
					nd,
					alTail(td),
					body,
					alHead(b0),
					xaUmacBindOneAvl(alHead(b0), blex),
					isSt,
					olex,
					rmap,
				}, kstk),
			)
		} else if (pairp(b0) && (alTail(b0) == nil)) {
			return xaXaoArwLetStep(
				hd,
				alCons(b0, nd),
				alTail(td),
				body,
				xaUmacBindOneAvl(alHead(b0), blex),
				isSt,
				olex,
				rmap,
				kstk,
			)
		} else if symbolp(b0) {
			return xaXaoArwLetStep(
				hd,
				alCons(b0, nd),
				alTail(td),
				body,
				xaUmacBindOneAvl(b0, blex),
				isSt,
				olex,
				rmap,
				kstk,
			)
		} else {
			return xaXaoArwList(body, rmap, blex, alCons([]any{1, []any{hd, xaAppendFast(reverse(nd), td)}}, kstk))
		}
	}
}

// CPS helper alpha-renaming `case` clause bodies while leaving datum heads untouched.
func xaXaoArwCase(cls any, rmap any, lex any, kstk any) any {
	if (pairp(cls) == nil) {
		return xaXaoArwCo(cls, kstk)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaXaoArwList(
				alTail(cl),
				rmap,
				lex,
				alCons([]any{6, nil, alTail(cls), alHead(cl), rmap, lex}, kstk),
			)
		} else {
			return xaXaoArwCo(cls, kstk)
		}
	}
}

// CPS helper alpha-renaming `match`/`recv-match` clauses while shadowing pattern-bound variables.
func xaXaoArwMatchCl(cl any, done any, rest any, isrecv any, rmap any, lex any, kstk any) any {
	if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
		return xaXaoArwCo(cl, alCons([]any{8, done, rest, isrecv, rmap, lex}, kstk))
	} else {
		pat := alHead(cl)
		crem := alTail(cl)
		if (alTruthy(isrecv) &&
			pairp(pat) &&
			symbolp(alHead(pat)) &&
			alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
			pairp(alTail(pat))) {
			return xaXaoArwEv(
				nth(1, pat),
				rmap,
				lex,
				alCons([]any{9, done, rest, alHead(pat), crem, isrecv, rmap, lex}, kstk),
			)
		} else {
			nlex := xaUmacClausePatLexAvl(pat, lex)
			return xaXaoArwList(crem, rmap, nlex, alCons([]any{7, done, rest, pat, isrecv, rmap, lex}, kstk))
		}
	}
}

// CPS-style AST alpha-renamer substituting unit-mangled `__xam_p<uid>_<name>` helper names across macro/helper bodies.
func xaXaoArwEv(expr any, rmap any, lex any, kstk any) any {
	if symbolp(expr) {
		sn := stringDowncase(alStr(expr))
		if (xaAvlGet(sn, lex) == nil) {
			hit := xaAvlGet(sn, rmap)
			return xaXaoArwCo(func() any { if (hit == nil) { return expr }; return alTail(hit) }(), kstk)
		} else {
			return xaXaoArwCo(expr, kstk)
		}
	} else if (pairp(expr) == nil) {
		return xaXaoArwCo(expr, kstk)
	} else if (symbolp(alHead(expr)) == nil) {
		return xaXaoArwList(expr, rmap, lex, kstk)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		hn := stringDowncase(alStr(alHead(expr)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaXaoArwCo(expr, kstk)
		} else if (alEqual(hn, "quasiquote") && pairp(args) && (alTail(args) == nil)) {
			return xaXaoArwQq(alHead(args), 0, rmap, lex, alCons([]any{5, hd}, kstk))
		} else if ((alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) && pairp(args)) {
			if pairp(alHead(args)) {
				return xaXaoArwLetStep(hd, nil, alHead(args), alTail(args), lex, alEqual(hn, "let*"), lex, rmap, kstk)
			} else {
				return xaXaoArwList(alTail(args), rmap, lex, alCons([]any{1, []any{hd, alHead(args)}}, kstk))
			}
		} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(args) && pairp(alTail(args))) {
			nlex := xaUmacBindPsAvl(alHead(args), lex)
			return xaXaoArwEv(
				nth(1, args),
				rmap,
				lex,
				alCons([]any{10, hd, alHead(args), alTail(alTail(args)), rmap, nlex}, kstk),
			)
		} else if (alEqual(hn, "lambda") && pairp(args)) {
			nlex := xaUmacBindPsAvl(alHead(args), lex)
			return xaXaoArwList(alTail(args), rmap, nlex, alCons([]any{1, []any{hd, alHead(args)}}, kstk))
		} else if (alEqual(hn, "case") && pairp(args)) {
			return xaXaoArwEv(alHead(args), rmap, lex, alCons([]any{11, hd, alTail(args), rmap, lex}, kstk))
		} else if (alEqual(hn, "match") && pairp(args)) {
			return xaXaoArwEv(alHead(args), rmap, lex, alCons([]any{12, hd, alTail(args), rmap, lex}, kstk))
		} else if alEqual(hn, "recv-match") {
			if pairp(args) {
				return xaXaoArwMatchCl(
					alHead(args),
					nil,
					alTail(args),
					true,
					rmap,
					lex,
					alCons([]any{1, []any{hd}}, kstk),
				)
			} else {
				return xaXaoArwCo(expr, kstk)
			}
		} else {
			hit := func() any { if (xaAvlGet(hn, lex) == nil) { return xaAvlGet(hn, rmap) }; return nil }()
			nhd := func() any { if (hit == nil) { return hd }; return alTail(hit) }()
			return xaXaoArwList(args, rmap, lex, alCons([]any{1, []any{nhd}}, kstk))
		}
	}
}

// Continuation dispatcher for the CPS XAO macro-prelude alpha-renamer.
func xaXaoArwCo(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if alEqual(k, 0) {
			nd := alCons(val, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaXaoArwCo(reverse(nd), rem)
			} else if pairp(td) {
				return xaXaoArwEv(
					alHead(td),
					nth(3, fr),
					nth(4, fr),
					alCons([]any{0, nd, alTail(td), nth(3, fr), nth(4, fr)}, rem),
				)
			} else {
				return xaXaoArwEv(td, nth(3, fr), nth(4, fr), alCons([]any{13, reverse(nd)}, rem))
			}
		} else if alEqual(k, 1) {
			return xaXaoArwCo(xaAppendFast(nth(1, fr), val), rem)
		} else if alEqual(k, 2) {
			return xaXaoArwLetStep(
				nth(1, fr),
				alCons([]any{nth(5, fr), val}, nth(2, fr)),
				nth(3, fr),
				nth(4, fr),
				nth(6, fr),
				nth(7, fr),
				nth(8, fr),
				nth(9, fr),
				rem,
			)
		} else if alEqual(k, 3) {
			return xaXaoArwQq(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), alCons([]any{4, val}, rem))
		} else if alEqual(k, 4) {
			return xaXaoArwCo(alCons(nth(1, fr), val), rem)
		} else if alEqual(k, 5) {
			return xaXaoArwCo([]any{nth(1, fr), val}, rem)
		} else if alEqual(k, 6) {
			nd := alCons(alCons(nth(3, fr), val), nth(1, fr))
			td := nth(2, fr)
			if (pairp(td) == nil) {
				return xaXaoArwCo(reverse(nd), rem)
			} else {
				cl := alHead(td)
				if pairp(cl) {
					return xaXaoArwList(
						alTail(cl),
						nth(4, fr),
						nth(5, fr),
						alCons([]any{6, nd, alTail(td), alHead(cl), nth(4, fr), nth(5, fr)}, rem),
					)
				} else {
					return xaXaoArwCo(xaAppendFast(reverse(nd), td), rem)
				}
			}
		} else if alEqual(k, 7) {
			nd := alCons(alCons(nth(3, fr), val), nth(1, fr))
			td := nth(2, fr)
			if (pairp(td) == nil) {
				return xaXaoArwCo(reverse(nd), rem)
			} else {
				return xaXaoArwMatchCl(alHead(td), nd, alTail(td), nth(4, fr), nth(5, fr), nth(6, fr), rem)
			}
		} else if alEqual(k, 8) {
			nd := alCons(val, nth(1, fr))
			td := nth(2, fr)
			if (pairp(td) == nil) {
				return xaXaoArwCo(reverse(nd), rem)
			} else {
				return xaXaoArwMatchCl(alHead(td), nd, alTail(td), nth(3, fr), nth(4, fr), nth(5, fr), rem)
			}
		} else if alEqual(k, 9) {
			return xaXaoArwList(
				nth(4, fr),
				nth(6, fr),
				nth(7, fr),
				alCons([]any{7, nth(1, fr), nth(2, fr), []any{nth(3, fr), val}, nth(5, fr), nth(6, fr), nth(7, fr)}, rem),
			)
		} else if alEqual(k, 10) {
			return xaXaoArwList(
				nth(3, fr),
				nth(4, fr),
				nth(5, fr),
				alCons([]any{1, []any{nth(1, fr), nth(2, fr), val}}, rem),
			)
		} else if alEqual(k, 11) {
			return xaXaoArwCase(nth(2, fr), nth(3, fr), nth(4, fr), alCons([]any{1, []any{nth(1, fr), val}}, rem))
		} else if alEqual(k, 12) {
			cls := nth(2, fr)
			if pairp(cls) {
				return xaXaoArwMatchCl(
					alHead(cls),
					nil,
					alTail(cls),
					nil,
					nth(3, fr),
					nth(4, fr),
					alCons([]any{1, []any{nth(1, fr), val}}, rem),
				)
			} else {
				return xaXaoArwCo([]any{nth(1, fr), val}, rem)
			}
		} else if alEqual(k, 14) {
			return xaXaoArwQqVec(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), alCons([]any{4, val}, rem))
		} else {
			return xaXaoArwCo(xaXaoAppendDotted(nth(1, fr), val), rem)
		}
	}
}

// Prepend a proper list prefix onto an arbitrary (possibly dotted) tail.
func xaXaoAppendDotted(xs any, tl any) any {
	return xaXaoRevDotted(reverse(xs), tl)
}

// Tail-recursive helper reversing a prefix onto a possibly improper tail.
func xaXaoRevDotted(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaXaoRevDotted(alTail(rxs), alCons(alHead(rxs), acc))
	}
}

// Alpha-rename a sequence of expressions under a unit's mangling map and lexical scope.
func xaXaoArwExprs(exprs any, rmap any, lex any, acc any) any {
	if (exprs == nil) {
		return reverse(acc)
	} else {
		return xaXaoArwExprs(alTail(exprs), rmap, lex, alCons(xaXaoArwEv(alHead(exprs), rmap, lex, nil), acc))
	}
}

// Alpha-rename refinement-predicate expressions inside a parameter list while preserving dotted tails.
func xaXaoArwParamsLoop(ps any, rmap any, lex any, acc any) any {
	if (pairp(ps) == nil) {
		if (ps == nil) {
			return reverse(acc)
		} else {
			return xaXaoAppendDotted(reverse(acc), ps)
		}
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
			np := []any{alHead(p), nth(1, p), xaXaoArwEv(nth(2, p), rmap, lex, nil)}
			return xaXaoArwParamsLoop(alTail(ps), rmap, lex, alCons(np, acc))
		} else {
			return xaXaoArwParamsLoop(alTail(ps), rmap, lex, alCons(p, acc))
		}
	}
}

// Alpha-rename a return-type refinement predicate (with `result` shadowed).
func xaXaoArwRet(rt any, rmap any, lex any) any {
	if alTruthy(xaUmacRetRefP(rt)) {
		return []any{alHead(rt), xaXaoArwEv(nth(1, rt), rmap, xaAvlPut("result", true, lex), nil)}
	} else {
		return rt
	}
}

// Rewrite a unit helper function definition to its mangled `__xam_p<uid>_<name>` symbol and alpha-rename its body.
func xaXaoArwDefForm(f any, rmap any) any {
	if (rmap == nil) {
		return f
	} else {
		hdr := nth(1, f)
		fn := xaDefHdrName(hdr)
		nm := stringDowncase(alStr(fn))
		hit := xaAvlGet(nm, rmap)
		outHd := func() any { if (hit == nil) { return alHead(f) }; return alSym("def") }()
		outHdr := func() any {
			if (hit == nil) {
				return hdr
			} else if pairp(hdr) {
				return alCons(alTail(hit), alTail(hdr))
			} else {
				return alTail(hit)
			}
		}()
		ps := nth(2, f)
		lex := xaUmacBindPsAvl(ps, nil)
		nps := xaXaoArwParamsLoop(ps, rmap, lex, nil)
		sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
		nret := func() any { if alTruthy(alHead(sig)) { return xaXaoArwRet(nth(1, sig), rmap, lex) }; return nil }()
		nbody := xaXaoArwExprs(nth(4, sig), rmap, lex, nil)
		withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), nbody) }; return nbody }()
		nrest := func() any { if alTruthy(alHead(sig)) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
		return alCons(outHd, alCons(outHdr, alCons(nps, nrest)))
	}
}

// Alpha-rename a `defmacro` body so references to unit helpers target their mangled prelude copies.
func xaXaoArwMacForm(mf any, rmap any) any {
	if (rmap == nil) {
		return mf
	} else {
		ps := nth(2, mf)
		lex := xaUmacBindPsAvl(ps, nil)
		nbody := xaXaoArwExprs(alTail(alTail(alTail(mf))), rmap, lex, nil)
		return alCons(alSym("defmacro"), alCons(nth(1, mf), alCons(ps, nbody)))
	}
}

// Check whether a `defmacro` is globally visible (top-level or explicitly exported from its `module`).
func xaXaoMacExportedP(mf any, modExps any) any {
	mnm := stringDowncase(alStr(nth(1, mf)))
	sl := stringFind(mnm, "/", 0)
	if (sl < 0) {
		return true
	} else {
		return (!(xaAvlGet(mnm, modExps) == nil))
	}
}

// Build the mangling map (`name -> __xam_p<uid>_<name>`) for pure public functions across XAO units.
func xaXaoCollectPubRmap(forms any, uid any, rmap any) any {
	if (pairp(forms) == nil) {
		return rmap
	} else {
		f := alHead(forms)
		fn := func() any { if (pairp(f) && alTruthy(xaProperListP(f)) && symbolp(alHead(f)) && (xaListLen(f) >= 4)) { return xaDefHdrName(nth(1, f)) }; return nil }()
		if (!(fn == nil)) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "def") || alEqual(hn, "defun")) {
				sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
				nm := stringDowncase(alStr(fn))
				if alTruthy(nth(2, sig)) {
					return xaXaoCollectPubRmap(alTail(forms), uid, rmap)
				} else {
					mangled := alSym(alCat("__xam_p", alCat(alStr(uid), alCat("_", nm))))
					return xaXaoCollectPubRmap(alTail(forms), uid, xaAvlPut(nm, mangled, rmap))
				}
			} else {
				return xaXaoCollectPubRmap(alTail(forms), uid, rmap)
			}
		} else {
			return xaXaoCollectPubRmap(alTail(forms), uid, rmap)
		}
	}
}

// Copy entries for `ks` from one AVL map into another.
func xaXaoMergeAvlKeys(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		hit := xaAvlGet(k, src)
		return xaXaoMergeAvlKeys(
			alTail(ks),
			src,
			func() any { if (hit == nil) { return dst }; return xaAvlPut(k, alTail(hit), dst) }(),
		)
	}
}

// Overlay a unit's private mangling map on top of the shared public mangling map.
func xaXaoMergeAvl(over any, base any) any {
	if (over == nil) {
		return base
	} else {
		return xaXaoMergeAvlKeys(xaAvlKeysStk([]any{over}, nil), over, base)
	}
}

// Partition a unit's forms into module-private macros, exported macros, and non-macro forms.
func xaXaoSplitUnitMacs(forms any, modExps any, privMacs any, expMacs any, otherForms any) any {
	if (forms == nil) {
		return []any{reverse(privMacs), reverse(expMacs), reverse(otherForms)}
	} else {
		f := alHead(forms)
		if (alTruthy(xaUmacFormIsDefmacroP(f)) &&
			alTruthy(xaProperListP(f)) &&
			(xaListLen(f) >= 4) &&
			symbolp(nth(1, f))) {
			if alTruthy(xaXaoMacExportedP(f, modExps)) {
				return xaXaoSplitUnitMacs(alTail(forms), modExps, privMacs, alCons(f, expMacs), otherForms)
			} else {
				return xaXaoSplitUnitMacs(alTail(forms), modExps, alCons(f, privMacs), expMacs, otherForms)
			}
		} else {
			return xaXaoSplitUnitMacs(alTail(forms), modExps, privMacs, expMacs, alCons(f, otherForms))
		}
	}
}

// Filter a form list down to `defmacro` forms whose names appear in `mset`.
func xaXaoPickMsetMacs(forms any, mset any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (alTruthy(xaUmacFormIsDefmacroP(f)) &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			(!(xaAvlGet(stringDowncase(alStr(nth(1, f))), mset) == nil))) {
			return xaXaoPickMsetMacs(alTail(forms), mset, alCons(f, acc))
		} else {
			return xaXaoPickMsetMacs(alTail(forms), mset, acc)
		}
	}
}

// Iteratively expand a fixed subset (`base-mset`) of macros in sandbox waves until none of them remain active.
// !caps: !jit
func xaXaoRunBaseWaves(forms any, baseMset any, startId any, passNum any, allowPre any, left any) any {
	actMacs := xaXaoPickMsetMacs(forms, baseMset, nil)
	if (actMacs == nil) {
		return alCons(true, forms)
	} else if (passNum >= 16) {
		return alCons(nil, "Macro expansion meta-pass limit exceeded (max 16)")
	} else {
		col := xaUmacCollectMacros(actMacs, nil, nil)
		allMset := alHead(col)
		macs := alTail(col)
		hm := xaUmacIndexHelpersIn(forms, nil, nil, allowPre)
		sp := xaUmacSplitReady(macs, allMset, alHead(hm), alTail(hm), nil, nil, alCons(nil, nil), nil)
		ready := nth(0, sp)
		helpers := nth(2, sp)
		if (ready == nil) {
			return alCons(nil, "Macro dependency cycle: no defmacro can compile without expanding another active defmacro")
		} else {
			_xchk1 := xaUmacChkNoXamIn(ready, allowPre)
			_xchk2 := xaUmacChkNoXamIn(helpers, allowPre)
			pmInfo := xaModFindPrivmeta(forms, nil, nil, nil, nil)
			privmap := nth(1, pmInfo)
			hasauth := nth(2, pmInfo)
			authcounts := func() any { if alTruthy(hasauth) { return nth(3, pmInfo) }; return nil }()
			preMset := func() any { if alTruthy(allowPre) { return xaXaoBeforeSepMacs(forms, nil) }; return nil }()
			crMacs := xaUmacCompileReady(
				ready,
				0,
				nil,
				nil,
				nil,
				nil,
				privmap,
				hasauth,
				authcounts,
				preMset,
				nil,
				xaUmacMresTable(forms, ready, preMset),
			)
			macFns := alHead(crMacs)
			forms2 := func() any { if alTruthy(hasauth) { return xaModUpdatePrivmeta(forms, alTail(crMacs), nil) }; return forms }()
			walker := xaStdParseLisp(xaUmacWalkerSrc())
			bundle := xaAppendFast(helpers, xaAppendFast(macFns, walker))
			rset := xaUmacReadySet(ready, nil)
			part := xaUmacPartition(forms2, rset, 0, nil, nil)
			smgs := xaUmacMgUniqLoop([]any{forms}, nil, nil)
			bres := xaUmacExecBatches(bundle, alTail(part), startId, 0, nil, true, 512, left, rset, smgs)
			if (alHead(bres) == nil) {
				return bres
			} else {
				bo := alTail(bres)
				nforms := xaUmacSpliceSkel(alHead(part), nth(0, bo), nil)
				nid := nth(1, bo)
				return xaXaoRunBaseWaves(nforms, baseMset, nid, (passNum + 1), allowPre, nth(3, bo))
			}
		}
	}
}

// Expand module-private macros inside their defining XAO unit with optional sibling pure helpers (`sib-forms`) bound.
// !caps: !jit
func xaXaoExpandPrivModMacsWith(um any, modExps any, sibForms any) any {
	sp := xaXaoSplitUnitMacs(um, modExps, nil, nil, nil)
	pmacs := nth(0, sp)
	emacs := nth(1, sp)
	others := nth(2, sp)
	if (pmacs == nil) {
		return um
	} else {
		pmset := alHead(xaUmacCollectMacros(pmacs, nil, nil))
		if (alOr(xaUmacMentionsAny(emacs, pmset), func() any { return xaUmacMentionsAny(others, pmset) }) == nil) {
			return um
		} else {
			startId := (xaUmacMaxMgLoop([]any{sibForms, um}, 0) + 1)
			pre := func() any { if (sibForms == nil) { return pmacs }; return xaAppendFast(sibForms, pmacs) }()
			comb := xaAppendFast(pre, alCons([]any{alSym("__xa_xao_unit_sep__")}, xaAppendFast(others, emacs)))
			res := xaXaoRunBaseWaves(comb, pmset, startId, 0, (!(sibForms == nil)), xaUmacTotalFuel())
			if (alHead(res) == nil) {
				panic(alCat("Macro expansion error: ", alTail(res)))
			} else {
				newAfter := xaXaoAfterSep(alTail(res))
				return xaAppendFast(pmacs, newAfter)
			}
		}
	}
}

// Expand module-private macros inside their defining XAO unit before exporting the unit's macros to sibling units.
// !caps: !jit
func xaXaoExpandPrivModMacs(um any, modExps any) any {
	return xaXaoExpandPrivModMacsWith(um, modExps, nil)
}

// Index one XAO unit's mangled `def`/`struct`/`data` helpers and raw alias metadata for cross-unit macro prelude construction.
func xaXaoIndexUnitHelpers(forms any, uid any, rmap any, hmap any, tmap any, privRaw any, pubRaw any) any {
	if (forms == nil) {
		return []any{hmap, tmap, alCons(privRaw, pubRaw)}
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xaProperListP(f)) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				(xaListLen(f) >= 4) &&
				(!(xaDefHdrName(nth(1, f)) == nil))) {
				sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
				if alTruthy(nth(2, sig)) {
					return xaXaoIndexUnitHelpers(alTail(forms), uid, rmap, hmap, tmap, privRaw, pubRaw)
				} else {
					origNm := stringDowncase(alStr(xaDefHdrName(nth(1, f))))
					isPub := (alEqual(hn, "def") || alEqual(hn, "defun"))
					isModPriv := ((isPub == nil) && (stringFind(origNm, "/", 0) >= 0))
					nf := xaXaoArwDefForm(f, rmap)
					nfn := xaDefHdrName(nth(1, nf))
					nm := stringDowncase(alStr(nfn))
					entry := []any{uid, origNm, nth(2, f), nfn}
					pr1 := func() any { if (alTruthy(isPub) || alTruthy(isModPriv)) { return privRaw }; return xaAvlPut(alCat(alStr(uid), alCat(":", origNm)), entry, privRaw) }()
					pu1 := func() any { if alTruthy(isPub) { return xaAvlPut(origNm, entry, pubRaw) }; return pubRaw }()
					return xaXaoIndexUnitHelpers(
						alTail(forms),
						uid,
						rmap,
						xaAvlPut(nm, alCons(uid, nf), hmap),
						tmap,
						pr1,
						pu1,
					)
				}
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sn := nth(0, hinfo)
				tpset := xaStrListToAvl(nth(2, hinfo), nil)
				fields := xaMacStructFieldsInWith(f, nil, tpset)
				tagf := alCons(uid, f)
				h1 := xaAvlPut(alCat("make-", sn), tagf, xaAvlPut(alCat(sn, "-p"), tagf, hmap))
				h2 := xaUmacAddStructOps(sn, fields, tagf, h1)
				t1 := xaAvlPut(sn, tagf, tmap)
				return xaXaoIndexUnitHelpers(alTail(forms), uid, rmap, h2, t1, privRaw, pubRaw)
			} else if (alEqual(hn, "data") &&
				(xaListLen(f) >= 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tn := nth(0, hinfo)
				tagf := alCons(uid, f)
				h1 := xaAvlPut(alCat(tn, "-p"), tagf, hmap)
				h2 := xaUmacAddDataOps(alTail(alTail(f)), tagf, h1)
				t1 := xaAvlPut(tn, tagf, tmap)
				return xaXaoIndexUnitHelpers(alTail(forms), uid, rmap, h2, t1, privRaw, pubRaw)
			} else if (alEqual(hn, "type") &&
				alEqual(xaListLen(f), 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Type error")
				tn := nth(0, hinfo)
				tagf := alCons(uid, f)
				t1 := xaAvlPut(tn, tagf, tmap)
				return xaXaoIndexUnitHelpers(alTail(forms), uid, rmap, hmap, t1, privRaw, pubRaw)
			} else {
				return xaXaoIndexUnitHelpers(alTail(forms), uid, rmap, hmap, tmap, privRaw, pubRaw)
			}
		} else {
			return xaXaoIndexUnitHelpers(alTail(forms), uid, rmap, hmap, tmap, privRaw, pubRaw)
		}
	}
}

// Validate and collect exported `defmacro` definitions from one XAO unit with their bodies alpha-renamed.
func xaXaoCollectUnitMacs(forms any, uid any, modExps any, rmap any, mset any, macsAcc any) any {
	if (forms == nil) {
		return alCons(mset, macsAcc)
	} else {
		f := alHead(forms)
		if alTruthy(xaUmacFormIsDefmacroP(f)) {
			if ((xaProperListP(f) == nil) || (xaListLen(f) < 4) || (symbolp(nth(1, f)) == nil)) {
				panic("Malformed defmacro: expected (defmacro name (params...) body...)")
			} else {
				mnm := stringDowncase(alStr(nth(1, f)))
				body := alTail(alTail(alTail(f)))
				if alTruthy(xaUmacReservedP(mnm)) {
					panic(alCat("Cannot define defmacro with reserved name: ", mnm))
				} else if (!(xaAvlGet(mnm, mset) == nil)) {
					panic(alCat("Duplicate defmacro: ", mnm))
				} else if (pairp(alTail(body)) && alTruthy(xaUmacCapSpecP(alHead(body)))) {
					panic(alCat("defmacro must be pure; capability annotations are not allowed on ", mnm))
				} else {
					_pchk := xaUmacParseParamsLoop(nth(2, f), nil, nil, mnm)
					if alTruthy(xaXaoMacExportedP(f, modExps)) {
						nf := xaXaoArwMacForm(f, rmap)
						return xaXaoCollectUnitMacs(
							alTail(forms),
							uid,
							modExps,
							rmap,
							xaAvlPut(mnm, true, mset),
							alCons(alCons(uid, nf), macsAcc),
						)
					} else {
						return xaXaoCollectUnitMacs(alTail(forms), uid, modExps, rmap, mset, macsAcc)
					}
				}
			}
		} else {
			return xaXaoCollectUnitMacs(alTail(forms), uid, modExps, rmap, mset, macsAcc)
		}
	}
}

// Collect global type headers before the macro pass flattens any unit's modules.
func xaXaoPrescanTypes(units any, acc any) any {
	if (units == nil) {
		return acc
	} else {
		return xaXaoPrescanTypes(alTail(units), xaModPrescanTypes(alHead(units), acc))
	}
}

// Convert a list of `(__xa_mod_meta mname exps typs nullaries macs)` records into prelude-safe tuples without internal symbols.
func xaXaoModMetasToEntries(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		return xaXaoModMetasToEntries(alTail(ms), alCons(alTail(m), acc))
	}
}

// Merge one unit's extracted module interfaces into the manifest-wide `seed-mods` AVL map, rejecting duplicate module names.
func xaXaoMergeUnitMods(ms any, seen any, acc any) any {
	if (ms == nil) {
		return alCons(seen, acc)
	} else {
		m := alHead(ms)
		mnm := stringDowncase(nth(1, m))
		if (!(xaSbHasP(mnm, seen) == nil)) {
			panic(alCat("Module error: duplicate module ", mnm))
		} else {
			return xaXaoMergeUnitMods(alTail(ms), xaAvlPut(mnm, true, seen), alCons(m, acc))
		}
	}
}

// Prescan every unit in a macro-prelude manifest to collect all `(module ...)` interfaces for cross-unit `(import ...)`.
func xaXaoPrescanMods(units any, seen any, acc any) any {
	if (units == nil) {
		return reverse(acc)
	} else {
		u := alHead(units)
		if alTruthy(xaModHasFormsP(u)) {
			uif := xaModUnitIface(u, nil)
			mr := xaXaoMergeUnitMods(alHead(uif), seen, acc)
			return xaXaoPrescanMods(alTail(units), alHead(mr), alTail(mr))
		} else {
			return xaXaoPrescanMods(alTail(units), seen, acc)
		}
	}
}

// Filter `all-mods` to sibling `__xa_mod_meta` records not declared directly in `forms`.
func xaXaoOtherModMetas(forms any, allMods any, acc any) any {
	if (allMods == nil) {
		return reverse(acc)
	} else {
		m := alHead(allMods)
		mnm := stringDowncase(nth(1, m))
		if alTruthy(xaXaoUnitDefinesModP(forms, mnm)) {
			return xaXaoOtherModMetas(forms, alTail(allMods), acc)
		} else {
			return xaXaoOtherModMetas(forms, alTail(allMods), alCons(m, acc))
		}
	}
}

// Build a `seed-mods` AVL map containing every sibling module interface except those defined locally in `forms`.
func xaXaoOtherModsForUnit(forms any, allMods any, acc any) any {
	return xaModIfmMods(xaXaoOtherModMetas(forms, allMods, acc), nil)
}

// Check whether `forms` directly declares a top-level `(module <mnm> ...)`.
func xaXaoUnitDefinesModP(forms any, mnm any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			alEqual(stringDowncase(alStr(nth(1, f))), mnm)) {
			return true
		} else {
			return xaXaoUnitDefinesModP(alTail(forms), mnm)
		}
	}
}

// Collect alpha-renamed module-private `defmacro` definitions from one XAO unit as `(uid . form)` pairs.
func xaXaoCollectUnitPrivMacs(forms any, uid any, modExps any, rmap any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (alTruthy(xaUmacFormIsDefmacroP(f)) &&
			alTruthy(xaProperListP(f)) &&
			(xaListLen(f) >= 4) &&
			symbolp(nth(1, f)) &&
			(xaXaoMacExportedP(f, modExps) == nil)) {
			return xaXaoCollectUnitPrivMacs(
				alTail(forms),
				uid,
				modExps,
				rmap,
				alCons(alCons(uid, xaXaoArwMacForm(f, rmap)), acc),
			)
		} else {
			return xaXaoCollectUnitPrivMacs(alTail(forms), uid, modExps, rmap, acc)
		}
	}
}

// Keep only tagged `(uid . form)` helpers owned by a unit other than `self-uid`.
func xaXaoFilterOtherUid(tforms any, selfUid any, acc any) any {
	if (tforms == nil) {
		return reverse(acc)
	} else {
		it := alHead(tforms)
		return xaXaoFilterOtherUid(
			alTail(tforms),
			selfUid,
			func() any { if alEqual(alHead(it), selfUid) { return acc }; return alCons(it, acc) }(),
		)
	}
}

// Extract the raw `def` form from each `(xao-pre-alias uid name form)` record.
func xaXaoStripAliasDefs(aliases any, acc any) any {
	if (aliases == nil) {
		return reverse(acc)
	} else {
		return xaXaoStripAliasDefs(alTail(aliases), alCons(nth(3, alHead(aliases)), acc))
	}
}

// Deduplicate `(uid . form)` helper entries by `(kind:uid:name)` (separating type and value namespaces) in order.
func xaXaoDedupTaggedHelpers(tforms any, seen any, acc any) any {
	if (tforms == nil) {
		return alCons(seen, reverse(acc))
	} else {
		it := alHead(tforms)
		uid := alHead(it)
		hf := alTail(it)
		hhd := func() any { if (pairp(hf) && symbolp(alHead(hf))) { return stringDowncase(alStr(alHead(hf))) }; return "" }()
		kind := func() any {
			if (alEqual(hhd, "struct") ||
				alEqual(hhd, "defstruct") ||
				alEqual(hhd, "data") ||
				alEqual(hhd, "type")) {
				return "T:"
			} else {
				return "V:"
			}
		}()
		hnm0 := func() any {
			if (pairp(hf) && pairp(alTail(hf))) {
				h1 := nth(1, hf)
				return stringDowncase(alStr(func() any { if pairp(h1) { return alHead(h1) }; return h1 }()))
			} else {
				return ""
			}
		}()
		k := alCat(kind, alCat(alStr(uid), alCat(":", hnm0)))
		if (!(xaAvlGet(k, seen) == nil)) {
			return xaXaoDedupTaggedHelpers(alTail(tforms), seen, acc)
		} else {
			return xaXaoDedupTaggedHelpers(alTail(tforms), xaAvlPut(k, true, seen), alCons(it, acc))
		}
	}
}

// Compute raw sibling pure helper defs + forwarding aliases needed by unit `uid`'s private macros `pmacs`.
func xaXaoSibFormsForUnit(uid any, pmacs any, hmap any, tmap any, pubRaw any) any {
	if (pmacs == nil) {
		return nil
	} else {
		mmap := xaXaoIndexMacMap(pmacs, nil)
		todo := xaXaoSeedMacSyms(pmacs, hmap, tmap, nil)
		h0 := xaXaoReachAll(todo, hmap, tmap, mmap, alCons(nil, nil), alCons(nil, nil), nil, nil)
		sibH := xaXaoFilterOtherUid(h0, uid, nil)
		if (sibH == nil) {
			return nil
		} else {
			pal := alTail(xaXaoCollectPubAliases(sibH, pubRaw, nil, nil))
			return xaAppendFast(xaXaoStripTags(sibH, nil), xaXaoStripAliasDefs(pal, nil))
		}
	}
}

// Pass 1a of XAO macro-prelude extraction: normalize, module-flatten, and collect initial mangling maps without
// expanding private module macros yet (so sibling pure helpers from all units can be indexed first).
func xaXaoPass1aUnits(units any, uid any, pubRmap any, uinfoAcc any, outerTypes any, outerMods any) any {
	if (units == nil) {
		return alCons(pubRmap, reverse(uinfoAcc))
	} else {
		u0 := xaNormVecLits(alHead(units))
		_chk1 := xaCheckNoInternalSymsOnly(u0)
		_chk2 := xaModChkNestedModimp(u0)
		_chk3 := xaUmacChkNoXamPreOnly(u0)
		hasm := xaModHasFormsP(u0)
		modExps := func() any { if alTruthy(hasm) { return xaXaoUnitModExports(u0, nil) }; return nil }()
		seedMods := func() any { if (alTruthy(hasm) && (!(outerMods == nil))) { return xaXaoOtherModsForUnit(u0, outerMods, nil) }; return nil }()
		um0 := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(xaExpandModulesWithModsOpt(u0, outerTypes, seedMods, nil)) }; return u0 }()
		privRmap := xaXaoCollectPrivRmap(um0, uid, nil)
		pubRmap1 := xaXaoCollectPubRmap(um0, uid, pubRmap)
		return xaXaoPass1aUnits(
			alTail(units),
			(uid + 1),
			pubRmap1,
			alCons([]any{uid, modExps, um0, privRmap, hasm}, uinfoAcc),
			outerTypes,
			outerMods,
		)
	}
}

// Index pure helpers across all Pass-1a flattened units so private macros can call imported sibling pure helpers.
func xaXaoIndexPass1a(uinfos any, pubRmap any, hmap any, tmap any, pubRaw any) any {
	if (uinfos == nil) {
		return []any{hmap, tmap, pubRaw}
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		um0 := nth(2, ui)
		rmap := xaXaoMergeAvl(nth(3, ui), pubRmap)
		hr := xaXaoIndexUnitHelpers(um0, uid, rmap, hmap, tmap, nil, pubRaw)
		return xaXaoIndexPass1a(alTail(uinfos), pubRmap, nth(0, hr), nth(1, hr), alTail(nth(2, hr)))
	}
}

// Collect unit ids whose pure helpers are reached by any other unit's macros (exported or private).
func xaXaoMarkUids(tforms any, selfUid any, acc any) any {
	if (tforms == nil) {
		return acc
	} else {
		u := alHead(alHead(tforms))
		return xaXaoMarkUids(
			alTail(tforms),
			selfUid,
			func() any { if alEqual(u, selfUid) { return acc }; return xaAvlPut(alStr(u), true, acc) }(),
		)
	}
}

// Collect every unit id that either exports a macro or supplies a pure helper reached by another unit's macro.
func xaXaoPass1bNeededUids(uinfos any, pubRmap0 any, hmap any, tmap any, acc any) any {
	if (uinfos == nil) {
		return acc
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		modExps := nth(1, ui)
		um0 := nth(2, ui)
		rmap := xaXaoMergeAvl(nth(3, ui), pubRmap0)
		sp := xaXaoSplitUnitMacs(um0, modExps, nil, nil, nil)
		emacsRaw := nth(1, sp)
		acc1 := func() any { if (emacsRaw == nil) { return acc }; return xaAvlPut(alStr(uid), true, acc) }()
		pmacs := xaXaoCollectUnitPrivMacs(um0, uid, modExps, rmap, nil)
		emacs := xaXaoArwMacList(emacsRaw, uid, rmap, nil)
		allm := xaAppendFast(pmacs, emacs)
		if (allm == nil) {
			return xaXaoPass1bNeededUids(alTail(uinfos), pubRmap0, hmap, tmap, acc1)
		} else {
			mmap := xaXaoIndexMacMap(allm, nil)
			todo := xaXaoSeedMacSyms(allm, hmap, tmap, nil)
			h0 := xaXaoReachAll(todo, hmap, tmap, mmap, alCons(nil, nil), alCons(nil, nil), nil, nil)
			return xaXaoPass1bNeededUids(alTail(uinfos), pubRmap0, hmap, tmap, xaXaoMarkUids(h0, uid, acc1))
		}
	}
}

// Alpha-rename a list of `defmacro` forms under `rmap` and tag each with `uid`.
func xaXaoArwMacList(ms any, uid any, rmap any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaXaoArwMacList(
			alTail(ms),
			uid,
			rmap,
			alCons(alCons(uid, xaXaoArwMacForm(alHead(ms), rmap)), acc),
		)
	}
}

// True if any tagged helper in `tforms` is owned by a unit still pending expansion in `pending` (other than `self-uid`).
func xaXaoHasPendingSibP(tforms any, selfUid any, pending any) any {
	if (tforms == nil) {
		return nil
	} else if ((!(alEqual(alHead(alHead(tforms)), selfUid))) &&
		(!(xaAvlGet(alStr(alHead(alHead(tforms))), pending) == nil))) {
		return true
	} else {
		return xaXaoHasPendingSibP(alTail(tforms), selfUid, pending)
	}
}

// Return the subset of `need-uids` whose units actually have module-private macros requiring Pass-1b expansion.
func xaXaoPass1bPendingInit(uinfos any, needUids any, acc any) any {
	if (uinfos == nil) {
		return acc
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		modExps := nth(1, ui)
		um0 := nth(2, ui)
		hasm := nth(4, ui)
		hasPm := alAnd(
			hasm,
			func() any {
				return ((!(xaAvlGet(alStr(uid), needUids) == nil)) &&
					(!(nth(0, xaXaoSplitUnitMacs(um0, modExps, nil, nil, nil)) == nil)))
			},
		)
		return xaXaoPass1bPendingInit(
			alTail(uinfos),
			needUids,
			func() any { if alTruthy(hasPm) { return xaAvlPut(alStr(uid), true, acc) }; return acc }(),
		)
	}
}

// One wave of Pass 1b: expand every pending unit whose sibling helpers are already expanded (or all remaining if `force`).
// Returns `(list uinfos2 new-pending changed-p)`.
// !caps: !jit
func xaXaoPass1bWave(uinfos any, pubRmap0 any, hmap any, tmap any, pubRaw any, pending any, force any, pendAcc any, chg any, acc any) any {
	if (uinfos == nil) {
		return []any{reverse(acc), pendAcc, chg}
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		modExps := nth(1, ui)
		um0 := nth(2, ui)
		privRmap0 := nth(3, ui)
		hasm := nth(4, ui)
		if (xaAvlGet(alStr(uid), pending) == nil) {
			return xaXaoPass1bWave(
				alTail(uinfos),
				pubRmap0,
				hmap,
				tmap,
				pubRaw,
				pending,
				force,
				pendAcc,
				chg,
				alCons(ui, acc),
			)
		} else {
			rmap := xaXaoMergeAvl(privRmap0, pubRmap0)
			pmacs := xaXaoCollectUnitPrivMacs(um0, uid, modExps, rmap, nil)
			mmap := xaXaoIndexMacMap(pmacs, nil)
			todo := xaXaoSeedMacSyms(pmacs, hmap, tmap, nil)
			h0 := alHead(xaXaoReachAllExt(
				todo,
				hmap,
				tmap,
				mmap,
				alCons(nil, nil),
				alCons(nil, nil),
				nil,
				nil,
				nil,
				rmap,
			))
			blocked := alAnd((force == nil), func() any { return xaXaoHasPendingSibP(h0, uid, pending) })
			if alTruthy(blocked) {
				return xaXaoPass1bWave(
					alTail(uinfos),
					pubRmap0,
					hmap,
					tmap,
					pubRaw,
					pending,
					force,
					xaAvlPut(alStr(uid), true, pendAcc),
					chg,
					alCons(ui, acc),
				)
			} else {
				sibH := xaXaoFilterOtherUid(h0, uid, nil)
				sibForms := func() any {
					if (sibH == nil) {
						return nil
					} else {
						pal := alTail(xaXaoCollectPubAliases(sibH, pubRaw, nil, nil))
						return xaAppendFast(xaXaoStripTags(sibH, nil), xaXaoStripAliasDefs(pal, nil))
					}
				}()
				um := xaXaoExpandPrivModMacsWith(um0, modExps, sibForms)
				privRmap1 := func() any { if alEq(um, um0) { return privRmap0 }; return xaXaoCollectPrivRmap(um, uid, nil) }()
				return xaXaoPass1bWave(
					alTail(uinfos),
					pubRmap0,
					hmap,
					tmap,
					pubRaw,
					pending,
					force,
					pendAcc,
					true,
					alCons([]any{uid, modExps, um, privRmap1, hasm}, acc),
				)
			}
		}
	}
}

// Rebuild the shared public mangling map across all units after Pass 1b waves finish.
func xaXaoPass1bFinish(uinfos any, pubRmap any, acc any) any {
	if (uinfos == nil) {
		return alCons(pubRmap, reverse(acc))
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		um := nth(2, ui)
		return xaXaoPass1bFinish(
			alTail(uinfos),
			xaXaoCollectPubRmap(um, uid, pubRmap),
			alCons([]any{uid, nth(1, ui), um, nth(3, ui)}, acc),
		)
	}
}

// Iterate Pass-1b waves in dependency order, re-indexing expanded supplier helpers between waves so a private macro
// can call a sibling helper whose own body relies on that sibling's private macro.
// !caps: !jit
func xaXaoPass1bFixpt(uinfos any, pubRmap0 any, hmap any, tmap any, pubRaw any, pending any, round any) any {
	if ((pending == nil) || (round >= 16)) {
		return uinfos
	} else {
		w := xaXaoPass1bWave(uinfos, pubRmap0, hmap, tmap, pubRaw, pending, nil, nil, nil, nil)
		uinfos1 := nth(0, w)
		pend1 := nth(1, w)
		chg := nth(2, w)
		if (pend1 == nil) {
			return uinfos1
		} else if (chg == nil) {
			return nth(0, xaXaoPass1bWave(uinfos, pubRmap0, hmap, tmap, pubRaw, pending, true, nil, nil, nil))
		} else {
			pub1 := alHead(xaXaoPass1bFinish(uinfos1, nil, nil))
			idx1 := xaXaoIndexPass1a(uinfos1, pub1, nil, nil, nil)
			return xaXaoPass1bFixpt(uinfos1, pub1, nth(0, idx1), nth(1, idx1), nth(2, idx1), pend1, (round + 1))
		}
	}
}

// Pass 1 of XAO macro-prelude extraction: normalize, expand modules and needed private macros in dependency order
// (with cross-unit pure helpers visible), and collect per-unit/public mangling maps.
// !caps: !jit
func xaXaoPass1Units(units any, uid any, pubRmap any, uinfoAcc any, outerTypes any, outerMods any) any {
	p1a := xaXaoPass1aUnits(units, uid, pubRmap, nil, outerTypes, outerMods)
	pub0 := alHead(p1a)
	uinfos0 := alTail(p1a)
	idx := xaXaoIndexPass1a(uinfos0, pub0, nil, nil, nil)
	needUids := xaXaoPass1bNeededUids(uinfos0, pub0, nth(0, idx), nth(1, idx), nil)
	pending0 := xaXaoPass1bPendingInit(uinfos0, needUids, nil)
	uinfos1 := xaXaoPass1bFixpt(uinfos0, pub0, nth(0, idx), nth(1, idx), nth(2, idx), pending0, 0)
	fin := xaXaoPass1bFinish(uinfos1, pubRmap, nil)
	return alCons(alHead(fin), xaAppendFast(reverse(uinfoAcc), alTail(fin)))
}

// Collect deduplicated cross-unit helpers reachable from any unit's module-private `defmacro`s, expanding sibling
// exported macros (`emmap`) a private macro's helpers call while being defined.
func xaXaoCollectPrivExtHelpers(uinfos any, rmaps any, hmap any, tmap any, emmap any, seen any, acc any) any {
	if (uinfos == nil) {
		return acc
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		modExps := nth(1, ui)
		um := nth(2, ui)
		rhit := xaAvlGet(alStr(uid), rmaps)
		rmap := func() any { if (rhit == nil) { return nil }; return alTail(rhit) }()
		pmacs := xaXaoCollectUnitPrivMacs(um, uid, modExps, rmap, nil)
		if (pmacs == nil) {
			return xaXaoCollectPrivExtHelpers(alTail(uinfos), rmaps, hmap, tmap, emmap, seen, acc)
		} else {
			mmap := xaXaoMergeAvl(xaXaoIndexMacMap(pmacs, nil), emmap)
			todo := xaXaoSeedMacSyms(pmacs, hmap, tmap, nil)
			h0 := alHead(xaXaoReachAllExt(
				todo,
				hmap,
				tmap,
				mmap,
				alCons(nil, nil),
				alCons(nil, nil),
				nil,
				nil,
				nil,
				rmap,
			))
			sibH := xaXaoFilterOtherUid(h0, uid, nil)
			dd := xaXaoDedupTaggedHelpers(sibH, seen, nil)
			return xaXaoCollectPrivExtHelpers(
				alTail(uinfos),
				rmaps,
				hmap,
				tmap,
				emmap,
				alHead(dd),
				xaAppendFast(acc, alTail(dd)),
			)
		}
	}
}

// Collect non-local evaluated references of module-private `defmacro`s (and their local pure helpers and reached
// local macros) in one unit, plus whether full-prelude extraction is required; returns `(cons ext-refs need-full)`.
func xaXaoPrivMacExtRefs(u0 any, typesAvl any) any {
	um0 := xaExpandModulesWithModsOpt(u0, typesAvl, nil, true)
	modExps := xaXaoUnitModExports(u0, nil)
	hr := xaXaoIndexUnitHelpers(um0, 0, nil, nil, nil, nil, nil)
	hmap := nth(0, hr)
	tmap := nth(1, hr)
	pmacs := xaXaoCollectUnitPrivMacs(um0, 0, modExps, nil, nil)
	if (pmacs == nil) {
		return alCons(nil, nil)
	} else {
		mmap := xaXaoIndexMacMap(pmacs, nil)
		todo := xaXaoSeedMacSyms(pmacs, hmap, tmap, nil)
		rr := xaXaoReachAllExt(todo, hmap, tmap, mmap, alCons(nil, nil), alCons(nil, nil), nil, nil, nil, nil)
		helpers := alHead(rr)
		ext0 := xaXaoCollectMacTypeExtRefs(pmacs, hmap, tmap, alTail(rr))
		extRefs := xaXaoCollectHelpersExtRefs(helpers, hmap, tmap, mmap, ext0)
		needFull := alOr(
			(!(xaXaoMacgenSet(pmacs, nil) == nil)),
			func() any {
				return alAnd((!(extRefs == nil)), func() any { return xaXaoUnitHasUnqualImportStk([]any{u0}) })
			},
		)
		return alCons(extRefs, needFull)
	}
}

// Tail-recursively test whether a unit contains any unqualified `(import M)` (without `:as` alias).
func xaXaoUnitHasUnqualImportStk(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaXaoUnitHasUnqualImportStk(alTail(stk))
	} else {
		f := alHead(alHead(stk))
		rest := alTail(alHead(stk))
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "import")) {
			if alTruthy(xaXaoImpHasAsP(alTail(alTail(f)))) {
				return xaXaoUnitHasUnqualImportStk(alCons(rest, alTail(stk)))
			} else {
				return true
			}
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f))) {
			return xaXaoUnitHasUnqualImportStk(alCons(alTail(alTail(f)), alCons(rest, alTail(stk))))
		} else {
			return xaXaoUnitHasUnqualImportStk(alCons(rest, alTail(stk)))
		}
	}
}

// True when an `(import M ...)` option list carries `:as`.
func xaXaoImpHasAsP(opts any) any {
	if (pairp(opts) == nil) {
		return nil
	} else if (symbolp(alHead(opts)) && alEqual(stringDowncase(alStr(alHead(opts))), ":as")) {
		return true
	} else {
		return xaXaoImpHasAsP(alTail(opts))
	}
}

// Pass 2 of XAO macro-prelude extraction: index all unit helpers and collect all alpha-renamed exported macros.
func xaXaoPass2Units(uinfos any, pubRmap any, mset any, macsAcc any, hmap any, tmap any, rawPair any, rmapsAcc any) any {
	if (uinfos == nil) {
		return []any{reverse(macsAcc), hmap, tmap, rawPair, rmapsAcc}
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		modExps := nth(1, ui)
		um := nth(2, ui)
		privRmap := nth(3, ui)
		rmap := xaXaoMergeAvl(privRmap, pubRmap)
		hr := xaXaoIndexUnitHelpers(um, uid, rmap, hmap, tmap, alHead(rawPair), alTail(rawPair))
		mr := xaXaoCollectUnitMacs(um, uid, modExps, rmap, mset, macsAcc)
		return xaXaoPass2Units(
			alTail(uinfos),
			pubRmap,
			alHead(mr),
			alTail(mr),
			nth(0, hr),
			nth(1, hr),
			nth(2, hr),
			xaAvlPut(alStr(uid), rmap, rmapsAcc),
		)
	}
}

// Index tagged `(uid . defmacro)` entries by lowercase macro name into an AVL map.
func xaXaoIndexMacMap(tmacs any, acc any) any {
	if (tmacs == nil) {
		return acc
	} else {
		mf := alTail(alHead(tmacs))
		mnm := stringDowncase(alStr(nth(1, mf)))
		return xaXaoIndexMacMap(alTail(tmacs), xaAvlPut(mnm, mf, acc))
	}
}

// Linear membership test checking whether `target` occurs in a list of lowercase symbol strings.
func xaXaoSymInListP(target string, xs XaCompStrList) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), target) {
		return true
	} else {
		return xaXaoSymInListP(target, alTail(xs))
	}
}

// Filter symbols down to ADT constructors registered in the unit-tagged helper map.
func xaXaoFilterTaggedDataSyms(syms any, hmap any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		nm := alHead(syms)
		hit := xaAvlGet(nm, hmap)
		if ((!(hit == nil)) &&
			pairp(alTail(hit)) &&
			pairp(alTail(alTail(hit))) &&
			symbolp(alHead(alTail(alTail(hit)))) &&
			alEqual(stringDowncase(alStr(alHead(alTail(alTail(hit))))), "data")) {
			return xaXaoFilterTaggedDataSyms(alTail(syms), hmap, alCons(alCons(nil, nm), acc))
		} else {
			return xaXaoFilterTaggedDataSyms(alTail(syms), hmap, acc)
		}
	}
}

// Gather initial helper and type-alias dependency symbols from all exported macros (pulling all symbols if a macro generates `defmacro`).
func xaXaoSeedMacSyms(tmacs any, hmap any, tmap any, acc any) any {
	if (tmacs == nil) {
		return acc
	} else {
		mf := alTail(alHead(tmacs))
		body := alTail(alTail(alTail(mf)))
		mlex := xaUmacBindPsAvl(nth(2, mf), nil)
		bsyms := xaUmacScanEvalSyms(xaUmacPushLexList(body, mlex, nil), nil)
		allS := xaUmacAllSymsLoop([]any{body}, nil)
		acc0 := xaUmacTagValSyms(bsyms, acc)
		acc1 := xaXaoFilterTaggedDataSyms(allS, hmap, acc0)
		acc1b := xaUmacFilterTypeSyms(allS, tmap, acc1)
		acc2 := func() any { if alTruthy(xaXaoSymInListP("defmacro", allS)) { return xaUmacTagValSyms(allS, acc1b) }; return acc1b }()
		return xaXaoSeedMacSyms(alTail(tmacs), hmap, tmap, acc2)
	}
}

// Collect type, refinement, and ADT-constructor dependencies for a unit-tagged helper form.
func xaXaoTaggedExtraSyms(hf any, hmap any) any {
	hhd := stringDowncase(alStr(alHead(hf)))
	if (alEqual(hhd, "struct") || alEqual(hhd, "defstruct")) {
		return xaUmacStructFieldTypeSyms(alTail(alTail(hf)), nil)
	} else if alEqual(hhd, "data") {
		return xaUmacDataVarTypeSyms(alTail(alTail(hf)), nil)
	} else if alEqual(hhd, "type") {
		return xaUmacTagTypeSyms(xaUmacAllSymsLoop([]any{nth(2, hf)}, nil), nil)
	} else if (alEqual(hhd, "def") ||
		alEqual(hhd, "defun") ||
		alEqual(hhd, "def-") ||
		alEqual(hhd, "defun-local")) {
		sig := xaSplitDefunSig(alTail(alTail(alTail(hf))))
		hlex := xaUmacBindPsAvl(nth(2, hf), nil)
		ts1 := xaUmacParamTypeSyms(nth(2, hf), nil)
		ts2 := func() any { if alTruthy(alHead(sig)) { return xaUmacRetTypeSyms(nth(1, sig), ts1) }; return ts1 }()
		rstk0 := xaUmacParamRefEvals(nth(2, hf), hlex, nil)
		rstk := func() any { if alTruthy(alHead(sig)) { return xaUmacRetRefEvals(nth(1, sig), hlex, rstk0) }; return rstk0 }()
		rsyms := xaUmacTagValSyms(xaUmacScanEvalSyms(rstk, nil), ts2)
		hbody := nth(4, sig)
		return xaXaoFilterTaggedDataSyms(xaUmacAllSymsLoop([]any{hbody}, nil), hmap, rsyms)
	} else {
		return nil
	}
}

// Record an unresolved type reference into `ext` unless it is a builtin type name.
// local
func xaXaoExtPutType(nm any, ext any) any {
	if alTruthy(xaStrIn(
		nm,
		"i64",
		"f64",
		"bool",
		"str",
		"sym",
		"any",
		"vec",
		"list",
		"map",
		"pair",
		"pvec",
		"slice",
		"fn",
	)) {
		return ext
	} else {
		return xaAvlPut(nm, true, ext)
	}
}

// Record an unresolved value reference into `ext` unless it is a non-overridable special form.
// local
func xaXaoExtPutVal(nm any, ext any) any {
	if alTruthy(xaXaoSpecialFormP(nm)) {
		return ext
	} else {
		return xaAvlPut(nm, true, ext)
	}
}

// Tag macro body symbols as value requirements, resolving unmangled quoted names through `rmap` into `hmap` keys.
// local
func xaXaoTagMacSyms(syms any, mmap any, rmap any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		nm := alHead(syms)
		rhit := func() any { if (rmap == nil) { return nil }; return xaAvlGet(nm, rmap) }()
		if (rhit == nil) {
			return xaXaoTagMacSyms(alTail(syms), mmap, rmap, alCons(alCons(nil, nm), acc))
		} else if (xaAvlGet(nm, mmap) == nil) {
			return xaXaoTagMacSyms(
				alTail(syms),
				mmap,
				rmap,
				alCons(alCons(nil, stringDowncase(alStr(alTail(rhit)))), acc),
			)
		} else {
			return xaXaoTagMacSyms(
				alTail(syms),
				mmap,
				rmap,
				alCons(alCons(nil, stringDowncase(alStr(alTail(rhit)))), alCons(alCons(nil, nm), acc)),
			)
		}
	}
}

// Transitive reachability closure collecting reached helpers/types and all unresolved external refs (including symbols
// surfaced when expanding macros in `mmap`, resolved through `rmap`), returning `(cons helpers ext-avl)`.
func xaXaoReachAllExt(todo any, hmap any, tmap any, mmap any, vseen any, tseen any, mseen any, facc any, ext any, rmap any) any {
	if (todo == nil) {
		return alCons(reverse(facc), ext)
	} else {
		it := alHead(todo)
		isTreq := alHead(it)
		nm := alTail(it)
		rem := alTail(todo)
		if alTruthy(isTreq) {
			tvis := alHead(tseen)
			temit := alTail(tseen)
			if (!(xaAvlGet(nm, tvis) == nil)) {
				return xaXaoReachAllExt(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap)
			} else {
				hit := xaAvlGet(nm, tmap)
				if (hit == nil) {
					return xaXaoReachAllExt(
						rem,
						hmap,
						tmap,
						mmap,
						vseen,
						alCons(xaAvlPut(nm, true, tvis), temit),
						mseen,
						facc,
						xaXaoExtPutType(nm, ext),
						rmap,
					)
				} else {
					tagf := alTail(hit)
					uid := alHead(tagf)
					hf := alTail(tagf)
					hnm0 := stringDowncase(alStr(func() any { if pairp(nth(1, hf)) { return alHead(nth(1, hf)) }; return nth(1, hf) }()))
					tkey := alCat(alStr(uid), alCat(":", hnm0))
					already := (!(xaAvlGet(tkey, temit) == nil))
					tseen1 := alCons(xaAvlPut(nm, true, tvis), xaAvlPut(tkey, true, temit))
					facc1 := func() any { if alTruthy(already) { return facc }; return alCons(tagf, facc) }()
					hsyms := func() any { if alTruthy(already) { return nil }; return xaXaoTaggedExtraSyms(hf, hmap) }()
					return xaXaoReachAllExt(
						xaRevPrepend(hsyms, rem),
						hmap,
						tmap,
						mmap,
						vseen,
						tseen1,
						mseen,
						facc1,
						ext,
						rmap,
					)
				}
			}
		} else {
			vvis := alHead(vseen)
			vemit := alTail(vseen)
			if (!(xaAvlGet(nm, vvis) == nil)) {
				return xaXaoReachAllExt(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap)
			} else {
				mhit := xaAvlGet(nm, mmap)
				if ((!(mhit == nil)) && (xaAvlGet(nm, mseen) == nil)) {
					mf := alTail(mhit)
					msyms := xaXaoTagMacSyms(xaUmacAllSymsLoop([]any{alTail(alTail(alTail(mf)))}, nil), mmap, rmap, nil)
					dhit := xaAvlGet(nm, hmap)
					isData := ((!(dhit == nil)) &&
						pairp(alTail(dhit)) &&
						pairp(alTail(alTail(dhit))) &&
						symbolp(alHead(alTail(alTail(dhit)))) &&
						alEqual(stringDowncase(alStr(alHead(alTail(alTail(dhit))))), "data"))
					todo1 := xaRevPrepend(msyms, rem)
					return xaXaoReachAllExt(
						func() any { if alTruthy(isData) { return alCons(it, todo1) }; return todo1 }(),
						hmap,
						tmap,
						mmap,
						func() any { if alTruthy(isData) { return vseen }; return alCons(xaAvlPut(nm, true, vvis), vemit) }(),
						tseen,
						xaAvlPut(nm, true, mseen),
						facc,
						ext,
						rmap,
					)
				} else {
					hit := xaAvlGet(nm, hmap)
					if (hit == nil) {
						return xaXaoReachAllExt(
							rem,
							hmap,
							tmap,
							mmap,
							alCons(xaAvlPut(nm, true, vvis), vemit),
							tseen,
							mseen,
							facc,
							xaXaoExtPutVal(nm, ext),
							rmap,
						)
					} else {
						tagf := alTail(hit)
						uid := alHead(tagf)
						hf := alTail(tagf)
						hhd := stringDowncase(alStr(alHead(hf)))
						isType := (alEqual(hhd, "struct") ||
							alEqual(hhd, "defstruct") ||
							alEqual(hhd, "data") ||
							alEqual(hhd, "type"))
						hnm0 := stringDowncase(alStr(func() any { if pairp(nth(1, hf)) { return alHead(nth(1, hf)) }; return nth(1, hf) }()))
						fkey := alCat(alStr(uid), alCat(":", hnm0))
						if alTruthy(isType) {
							tvis := alHead(tseen)
							temit := alTail(tseen)
							already := (!(xaAvlGet(fkey, temit) == nil))
							vseen1 := alCons(xaAvlPut(nm, true, vvis), vemit)
							tseen1 := alCons(tvis, xaAvlPut(fkey, true, temit))
							facc1 := func() any { if alTruthy(already) { return facc }; return alCons(tagf, facc) }()
							hsyms := func() any { if alTruthy(already) { return nil }; return xaXaoTaggedExtraSyms(hf, hmap) }()
							return xaXaoReachAllExt(
								xaRevPrepend(hsyms, rem),
								hmap,
								tmap,
								mmap,
								vseen1,
								tseen1,
								mseen,
								facc1,
								ext,
								rmap,
							)
						} else {
							already := (!(xaAvlGet(fkey, vemit) == nil))
							vseen1 := alCons(xaAvlPut(nm, true, vvis), xaAvlPut(fkey, true, vemit))
							facc1 := func() any { if alTruthy(already) { return facc }; return alCons(tagf, facc) }()
							isDef := (alEqual(hhd, "def") ||
								alEqual(hhd, "defun") ||
								alEqual(hhd, "def-") ||
								alEqual(hhd, "defun-local"))
							hbody := func() any { if (alTruthy(isDef) && (already == nil)) { return nth(4, xaSplitDefunSig(alTail(alTail(alTail(hf))))) }; return nil }()
							hlex := func() any { if (alTruthy(isDef) && (already == nil)) { return xaUmacBindPsAvl(nth(2, hf), nil) }; return nil }()
							hsyms0 := func() any { if alTruthy(already) { return nil }; return xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(hbody, hlex, nil), nil), nil) }()
							hsyms := func() any { if alTruthy(already) { return nil }; return xaRevPrepend(xaXaoTaggedExtraSyms(hf, hmap), hsyms0) }()
							return xaXaoReachAllExt(
								xaRevPrepend(hsyms, rem),
								hmap,
								tmap,
								mmap,
								vseen1,
								tseen,
								mseen,
								facc1,
								ext,
								rmap,
							)
						}
					}
				}
			}
		}
	}
}

// Transitive reachability closure across all XAO units collecting every helper and type needed by exported macros.
func xaXaoReachAll(todo any, hmap any, tmap any, mmap any, vseen any, tseen any, mseen any, facc any) any {
	return alHead(xaXaoReachAllExt(todo, hmap, tmap, mmap, vseen, tseen, mseen, facc, nil, nil))
}

// Identify macro-generating macros (macros whose bodies mention `defmacro`) requiring pre-harvesting across units.
func xaXaoMacgenSet(tmacs any, acc any) any {
	if (tmacs == nil) {
		return acc
	} else {
		mf := alTail(alHead(tmacs))
		mnm := stringDowncase(alStr(nth(1, mf)))
		allS := xaUmacAllSymsLoop([]any{alTail(alTail(alTail(mf)))}, nil)
		if alTruthy(xaXaoSymInListP("defmacro", allS)) {
			return xaXaoMacgenSet(alTail(tmacs), xaAvlPut(mnm, true, acc))
		} else {
			return xaXaoMacgenSet(alTail(tmacs), acc)
		}
	}
}

// Find top-level calls to macro-generating macros in a unit so their generated `defmacro`s can be harvested.
func xaXaoPickTopCalls(forms any, mgset any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(xaAvlGet(stringDowncase(alStr(alHead(f))), mgset) == nil))) {
			return xaXaoPickTopCalls(alTail(forms), mgset, alCons(f, acc))
		} else {
			return xaXaoPickTopCalls(alTail(forms), mgset, acc)
		}
	}
}

// Strip leading unit-id tags from `(uid . form)` pairs.
func xaXaoStripTags(tforms any, acc any) any {
	if (tforms == nil) {
		return reverse(acc)
	} else {
		return xaXaoStripTags(alTail(tforms), alCons(alTail(alHead(tforms)), acc))
	}
}

// Validate and collect exported `defmacro` forms produced by expanding macro-generating calls in a unit.
func xaXaoPickGenMacs(forms any, uid any, modExps any, rmap any, mset any, acc any) any {
	if (forms == nil) {
		return alCons(mset, acc)
	} else {
		f := alHead(forms)
		if alTruthy(xaUmacFormIsDefmacroP(f)) {
			if ((xaProperListP(f) == nil) || (xaListLen(f) < 4) || (symbolp(nth(1, f)) == nil)) {
				panic("Malformed defmacro: expected (defmacro name (params...) body...)")
			} else {
				mnm := stringDowncase(alStr(nth(1, f)))
				body := alTail(alTail(alTail(f)))
				if alTruthy(xaUmacReservedP(mnm)) {
					panic(alCat("Cannot define defmacro with reserved name: ", mnm))
				} else if (!(xaAvlGet(mnm, mset) == nil)) {
					panic(alCat("Duplicate defmacro: ", mnm))
				} else if (pairp(alTail(body)) && alTruthy(xaUmacCapSpecP(alHead(body)))) {
					panic(alCat("defmacro must be pure; capability annotations are not allowed on ", mnm))
				} else {
					_pchk := xaUmacParseParamsLoop(nth(2, f), nil, nil, mnm)
					if alTruthy(xaXaoMacExportedP(f, modExps)) {
						nf := xaXaoArwMacForm(f, rmap)
						return xaXaoPickGenMacs(
							alTail(forms),
							uid,
							modExps,
							rmap,
							xaAvlPut(mnm, true, mset),
							alCons(alCons(uid, nf), acc),
						)
					} else {
						return xaXaoPickGenMacs(alTail(forms), uid, modExps, rmap, mset, acc)
					}
				}
			}
		} else {
			return xaXaoPickGenMacs(alTail(forms), uid, modExps, rmap, mset, acc)
		}
	}
}

// Expand top-level macro-generating calls across all XAO units to harvest dynamically generated cross-unit `defmacro`s.
// !caps: !jit
func xaXaoHarvestMacgenUnits(uinfos any, mgset any, baseForms any, baseMset any, rmaps any, mset any, acc any) any {
	if (uinfos == nil) {
		return acc
	} else {
		ui := alHead(uinfos)
		uid := nth(0, ui)
		modExps := nth(1, ui)
		uforms := nth(2, ui)
		calls := xaXaoPickTopCalls(uforms, mgset, nil)
		if (calls == nil) {
			return xaXaoHarvestMacgenUnits(alTail(uinfos), mgset, baseForms, baseMset, rmaps, mset, acc)
		} else {
			startId := (xaUmacMaxMgLoop([]any{baseForms, calls}, 0) + 1)
			combined := xaAppendFast(baseForms, alCons([]any{alSym("__xa_xao_unit_sep__")}, calls))
			res := xaXaoRunBaseWaves(combined, baseMset, startId, 0, true, xaUmacTotalFuel())
			if (alHead(res) == nil) {
				panic(alCat("Macro expansion error: ", alTail(res)))
			} else {
				out := xaXaoAfterSep(alTail(res))
				rhit := xaAvlGet(alStr(uid), rmaps)
				urmap := func() any { if (rhit == nil) { return nil }; return alTail(rhit) }()
				pk := xaXaoPickGenMacs(out, uid, modExps, urmap, mset, acc)
				return xaXaoHarvestMacgenUnits(
					alTail(uinfos),
					mgset,
					baseForms,
					baseMset,
					rmaps,
					alHead(pk),
					alTail(pk),
				)
			}
		}
	}
}

// Strip type/refinement wrappers from a parameter list to build forwarding alias definitions.
func xaXaoParamNamesOnly(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaXaoParamNamesOnly(
			alTail(ps),
			alCons(func() any { if pairp(p) { return alHead(p) }; return p }(), acc),
		)
	}
}

// Argument list a forwarding alias passes on: the bound parameter names only. The `&rest` marker names no
// value, so it is dropped here while the alias keeps it in its own parameter list, and the rest parameter
// (`&rest (xs (list T))` -> `xs`) forwards as the one positional slot that holds its list.
func xaXaoParamArgsOnly(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else if alTruthy(xaXifRestMarkerP(alHead(ps))) {
		return xaXaoParamArgsOnly(alTail(ps), acc)
	} else {
		p := alHead(ps)
		return xaXaoParamArgsOnly(
			alTail(ps),
			alCons(func() any { if pairp(p) { return alHead(p) }; return p }(), acc),
		)
	}
}

// Body a forwarding alias calls its target with. A variadic alias forwards through `apply` so the rest
// list it received is spread back into the target's rest slot; a plain call would hand that list on as
// one more extra argument and the variadic lowering would pack it a second time.
func xaXaoAliasCall(msym any, ps any, pargs any) any {
	if (xaRestMarkerIdx(ps, 0) < 0) {
		return alCons(msym, pargs)
	} else {
		return alCons(alSym("apply"), alCons(msym, pargs))
	}
}

// Generate `xao-pre-alias` forwarding stubs for public helpers referenced by macro-generating macros.
func xaXaoCollectMgPubSyms(syms any, pubRaw any, seen any, extraTodo any, aliases any) any {
	if (syms == nil) {
		return []any{seen, extraTodo, aliases}
	} else {
		nm := alHead(syms)
		if (!(xaAvlGet(nm, seen) == nil)) {
			return xaXaoCollectMgPubSyms(alTail(syms), pubRaw, seen, extraTodo, aliases)
		} else {
			hit := xaAvlGet(nm, pubRaw)
			if (hit == nil) {
				return xaXaoCollectMgPubSyms(alTail(syms), pubRaw, seen, extraTodo, aliases)
			} else {
				info := alTail(hit)
				huid := nth(0, info)
				onm := nth(1, info)
				ps := xaXaoParamNamesOnly(nth(2, info), nil)
				pargs := xaXaoParamArgsOnly(nth(2, info), nil)
				msym := nth(3, info)
				fdef := []any{alSym("def"), alSym(onm), ps, xaXaoAliasCall(msym, ps, pargs)}
				aitem := []any{alSym("xao-pre-alias"), huid, onm, fdef}
				return xaXaoCollectMgPubSyms(
					alTail(syms),
					pubRaw,
					xaAvlPut(nm, true, seen),
					alCons(alCons(nil, stringDowncase(alStr(msym))), extraTodo),
					alCons(aitem, aliases),
				)
			}
		}
	}
}

// Collect public helper forwarding aliases across all macro-generating macros.
func xaXaoCollectMgPub(tmacs any, mgset any, pubRaw any, seen any, extraTodo any, aliases any) any {
	if (tmacs == nil) {
		return []any{seen, extraTodo, aliases}
	} else {
		tm := alHead(tmacs)
		mf := alTail(tm)
		mnm := stringDowncase(alStr(nth(1, mf)))
		if (xaAvlGet(mnm, mgset) == nil) {
			return xaXaoCollectMgPub(alTail(tmacs), mgset, pubRaw, seen, extraTodo, aliases)
		} else {
			allS := xaUmacAllSymsLoop([]any{alTail(alTail(alTail(mf)))}, nil)
			r := xaXaoCollectMgPubSyms(allS, pubRaw, seen, extraTodo, aliases)
			return xaXaoCollectMgPub(alTail(tmacs), mgset, pubRaw, nth(0, r), nth(1, r), nth(2, r))
		}
	}
}

// Generate `xao-pre-alias` forwarding stubs for unambiguous unit-private helpers referenced by macro-generating macros.
func xaXaoCollectMgPrivSyms(syms any, muid any, privRaw any, pubRaw any, seen any, privOwners any, extraTodo any, aliases any) any {
	if (syms == nil) {
		return []any{seen, privOwners, extraTodo, aliases}
	} else {
		nm := alHead(syms)
		phit := xaAvlGet(alCat(alStr(muid), alCat(":", nm)), privRaw)
		if ((phit == nil) || (!(xaAvlGet(nm, pubRaw) == nil))) {
			return xaXaoCollectMgPrivSyms(
				alTail(syms),
				muid,
				privRaw,
				pubRaw,
				seen,
				privOwners,
				extraTodo,
				aliases,
			)
		} else {
			info := alTail(phit)
			huid := nth(0, info)
			ohit := xaAvlGet(nm, privOwners)
			if ((!(ohit == nil)) && (!(alEqual(alTail(ohit), huid)))) {
				panic(alCat("Ambiguous cross-unit private macro-generator helper: ", nm))
			} else if (!(xaAvlGet(nm, seen) == nil)) {
				return xaXaoCollectMgPrivSyms(
					alTail(syms),
					muid,
					privRaw,
					pubRaw,
					seen,
					privOwners,
					extraTodo,
					aliases,
				)
			} else {
				onm := nth(1, info)
				ps := xaXaoParamNamesOnly(nth(2, info), nil)
				pargs := xaXaoParamArgsOnly(nth(2, info), nil)
				msym := nth(3, info)
				fdef := []any{alSym("def"), alSym(onm), ps, xaXaoAliasCall(msym, ps, pargs)}
				aitem := []any{alSym("xao-pre-alias"), huid, onm, fdef}
				return xaXaoCollectMgPrivSyms(
					alTail(syms),
					muid,
					privRaw,
					pubRaw,
					xaAvlPut(nm, true, seen),
					xaAvlPut(nm, huid, privOwners),
					alCons(alCons(nil, stringDowncase(alStr(msym))), extraTodo),
					alCons(aitem, aliases),
				)
			}
		}
	}
}

// Collect private helper forwarding aliases across all macro-generating macros.
func xaXaoCollectMgPriv(tmacs any, mgset any, privRaw any, pubRaw any, seen any, privOwners any, extraTodo any, aliases any) any {
	if (tmacs == nil) {
		return alCons(extraTodo, reverse(aliases))
	} else {
		tm := alHead(tmacs)
		muid := alHead(tm)
		mf := alTail(tm)
		mnm := stringDowncase(alStr(nth(1, mf)))
		if (xaAvlGet(mnm, mgset) == nil) {
			return xaXaoCollectMgPriv(alTail(tmacs), mgset, privRaw, pubRaw, seen, privOwners, extraTodo, aliases)
		} else {
			allS := xaUmacAllSymsLoop([]any{alTail(alTail(alTail(mf)))}, nil)
			r := xaXaoCollectMgPrivSyms(allS, muid, privRaw, pubRaw, seen, privOwners, extraTodo, aliases)
			return xaXaoCollectMgPriv(
				alTail(tmacs),
				mgset,
				privRaw,
				pubRaw,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
			)
		}
	}
}

// Collect both public and private forwarding aliases needed by macro-generating macros.
func xaXaoCollectMgAliases(tmacs any, mgset any, privRaw any, pubRaw any) any {
	pr := xaXaoCollectMgPub(tmacs, mgset, pubRaw, nil, nil, nil)
	return xaXaoCollectMgPriv(tmacs, mgset, privRaw, pubRaw, nth(0, pr), nil, nth(1, pr), nth(2, pr))
}

// Wrap unit-tagged prelude forms as `(xao-pre-item uid form)` records for per-unit filtering.
func xaXaoWrapPreItems(tforms any, acc any) any {
	if (tforms == nil) {
		return reverse(acc)
	} else {
		it := alHead(tforms)
		return xaXaoWrapPreItems(
			alTail(tforms),
			alCons([]any{alSym("xao-pre-item"), alHead(it), alTail(it)}, acc),
		)
	}
}

// Build an AVL set of lowercase macro names from unit-tagged macro records.
func xaXaoMacNamesSet(tmacs any, acc any) any {
	if (tmacs == nil) {
		return acc
	} else {
		mnm := stringDowncase(alStr(nth(1, alTail(alHead(tmacs)))))
		return xaXaoMacNamesSet(alTail(tmacs), xaAvlPut(mnm, true, acc))
	}
}

// Recover the original unmangled function name from a `__xam_p<uid>_<name>` prelude helper symbol.
func xaXaoMangledOrigName(s any) any {
	low := stringDowncase(s)
	n := alLen(low)
	if alTruthy(xaUmacXamPreP(low)) {
		us := stringFind(low, "_", 7)
		if ((us > 7) && ((us + 1) < n)) {
			return alSub(low, (us + 1), n)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Build `xao-pre-alias` stubs so unmangled public helper names remain callable in macro-expanded code across units.
func xaXaoCollectPubAliases(helpers any, pubRaw any, seen any, acc any) any {
	if (helpers == nil) {
		return alCons(seen, reverse(acc))
	} else {
		it := alHead(helpers)
		hf := alTail(it)
		if alTruthy(xaXaoIsMangledHelperP(hf)) {
			onm := xaXaoMangledOrigName(alStr(xaDefHdrName(nth(1, hf))))
			if ((onm == nil) || (!(xaAvlGet(onm, seen) == nil))) {
				return xaXaoCollectPubAliases(alTail(helpers), pubRaw, seen, acc)
			} else {
				hit := xaAvlGet(onm, pubRaw)
				if ((hit == nil) || (!(alEqual(nth(0, alTail(hit)), alHead(it))))) {
					return xaXaoCollectPubAliases(alTail(helpers), pubRaw, seen, acc)
				} else {
					info := alTail(hit)
					huid := nth(0, info)
					ps := xaXaoParamNamesOnly(nth(2, info), nil)
					pargs := xaXaoParamArgsOnly(nth(2, info), nil)
					msym := nth(3, info)
					fdef := []any{alSym("def"), alSym(onm), ps, xaXaoAliasCall(msym, ps, pargs)}
					aitem := []any{alSym("xao-pre-alias"), huid, onm, fdef}
					return xaXaoCollectPubAliases(alTail(helpers), pubRaw, xaAvlPut(onm, true, seen), alCons(aitem, acc))
				}
			}
		} else {
			return xaXaoCollectPubAliases(alTail(helpers), pubRaw, seen, acc)
		}
	}
}

// Encode the outer namespace as plain reader data: module flattening needs names/arities, not an AVL object.
func xaXaoPreTypeEntries(keys any, types any, acc any) any {
	if (keys == nil) {
		return reverse(acc)
	} else {
		key := alHead(keys)
		return xaXaoPreTypeEntries(alTail(keys), types, alCons([]any{key, alTail(xaAvlGet(key, types))}, acc))
	}
}

// Include the outer type and module headers in the prelude so consumers use the same struct field syntax and cross-unit imports as prelude extraction.
// !caps: !jit
func xaXaoMacroPrelude(units any) any {
	outerTypes := xaXaoPrescanTypes(units, nil)
	outerMods := xaXaoPrescanMods(units, nil, nil)
	items0 := xaXaoMacroPreludeWithTypes(units, outerTypes, outerMods)
	items1 := func() any { if (alTruthy(items0) && alTruthy(outerMods)) { return alCons([]any{alSym("xao-pre-mods"), xaXaoModMetasToEntries(outerMods, nil)}, items0) }; return items0 }()
	if (alTruthy(items1) && alTruthy(outerTypes)) {
		return alCons([]any{
			alSym("xao-pre-types"),
			xaXaoPreTypeEntries(xaAvlKeysStk([]any{outerTypes}, nil), outerTypes, nil),
		}, items1)
	} else {
		return items1
	}
}

// Build the shared cross-unit macro prelude (`xao-pre-item`/`xao-pre-alias` records) for incremental multi-file XAO builds,
// including cross-unit pure helpers called by module-private `defmacro`s.
// !caps: !jit
func xaXaoMacroPreludeWithTypes(units any, outerTypes any, outerMods any) any {
	p1 := xaXaoPass1Units(units, 0, nil, nil, outerTypes, outerMods)
	pubRmap := alHead(p1)
	uinfos := alTail(p1)
	p2 := xaXaoPass2Units(uinfos, pubRmap, nil, nil, nil, nil, alCons(nil, nil), nil)
	tmacs0 := nth(0, p2)
	hmap := nth(1, p2)
	tmap := nth(2, p2)
	rawPair := nth(3, p2)
	privRaw := alHead(rawPair)
	pubRaw := alTail(rawPair)
	rmaps := nth(4, p2)
	mmap0 := xaXaoIndexMacMap(tmacs0, nil)
	privExtH := xaXaoCollectPrivExtHelpers(uinfos, rmaps, hmap, tmap, mmap0, nil, nil)
	if ((tmacs0 == nil) && (privExtH == nil)) {
		return nil
	} else {
		todo0 := xaXaoSeedMacSyms(tmacs0, hmap, tmap, nil)
		helpers0a := alHead(xaXaoReachAllExt(
			todo0,
			hmap,
			tmap,
			mmap0,
			alCons(nil, nil),
			alCons(nil, nil),
			nil,
			nil,
			nil,
			pubRmap,
		))
		helpers0 := func() any { if (privExtH == nil) { return helpers0a }; return alTail(xaXaoDedupTaggedHelpers(xaAppendFast(helpers0a, privExtH), nil, nil)) }()
		mgset := xaXaoMacgenSet(tmacs0, nil)
		if (mgset == nil) {
			pal := xaXaoCollectPubAliases(helpers0, pubRaw, nil, nil)
			items := xaXaoWrapPreItems(xaAppendFast(helpers0, tmacs0), nil)
			return xaAppendFast(items, alTail(pal))
		} else {
			alr := xaXaoCollectMgAliases(tmacs0, mgset, privRaw, pubRaw)
			alTodo := alHead(alr)
			mgAliases := alTail(alr)
			baseForms := xaAppendFast(xaXaoStripTags(helpers0, nil), xaXaoStripTags(tmacs0, nil))
			mset0 := xaXaoMacNamesSet(tmacs0, nil)
			extraTmacs := xaXaoHarvestMacgenUnits(uinfos, mgset, baseForms, mset0, rmaps, mset0, nil)
			tmacs1 := func() any { if (extraTmacs == nil) { return tmacs0 }; return xaAppendFast(tmacs0, reverse(extraTmacs)) }()
			mmap1 := xaXaoIndexMacMap(tmacs1, nil)
			todo1 := xaRevPrepend(alTodo, xaXaoSeedMacSyms(tmacs1, hmap, tmap, nil))
			helpers1a := alHead(xaXaoReachAllExt(
				todo1,
				hmap,
				tmap,
				mmap1,
				alCons(nil, nil),
				alCons(nil, nil),
				nil,
				nil,
				nil,
				pubRmap,
			))
			helpers1 := func() any { if (privExtH == nil) { return helpers1a }; return alTail(xaXaoDedupTaggedHelpers(xaAppendFast(helpers1a, privExtH), nil, nil)) }()
			mgSeen := xaXaoAliasNamesSet(mgAliases, nil)
			pal := xaXaoCollectPubAliases(helpers1, pubRaw, mgSeen, nil)
			items := xaXaoWrapPreItems(xaAppendFast(helpers1, tmacs1), nil)
			return xaAppendFast(items, xaAppendFast(mgAliases, alTail(pal)))
		}
	}
}

// Validate that every entry in `srcs` is a string and count the list length before parallel parsing.
func xaXaoCheckUnitSrcs(srcs any, n any) any {
	if (srcs == nil) {
		return n
	} else if (pairp(srcs) == nil) {
		panic("Malformed XAO unit source entry")
	} else if (stringp(alHead(srcs)) == nil) {
		panic("Malformed XAO unit source entry")
	} else {
		return xaXaoCheckUnitSrcs(alTail(srcs), alWrap((n + 1)))
	}
}

// Worker parsing one XAO unit source string, returning sentinel `'__xa_deep_unit` when AST nesting exceeds safe IPC depth 200.
func xaXaoParseUnitWorker(s any) any {
	parsed := xaStdParseLisp(s)
	if alTruthy(xaAstExceedsDepthP(parsed, 200)) {
		return alSym("__xa_deep_unit")
	} else {
		return parsed
	}
}

// Reconstruct parsed unit list from worker results, sequentially re-parsing any unit flagged `'__xa_deep_unit` on the main thread.
func xaXaoVecToListRev(v any, srcv any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		it := alAt(v, i)
		val := func() any { if alEq(it, alSym("__xa_deep_unit")) { return xaStdParseLisp(alAt(srcv, i)) }; return it }()
		return xaXaoVecToListRev(v, srcv, alWrap((i - 1)), alCons(val, acc))
	}
}

// Parse a list of unit source strings into S-expression lists for `xa-xao-macro-prelude-srcs`, using `pmap-vec` for >=4 units.
func xaXaoParseUnitSrcs(srcs any, acc any) any {
	if ((acc == nil) && pairp(srcs)) {
		n := xaXaoCheckUnitSrcs(srcs, 0)
		if (n >= 4) {
			srcv := xaAirListToVec(srcs)
			pv := pmapVec(xaXaoParseUnitWorker, srcv)
			return xaXaoVecToListRev(pv, srcv, alWrap((alLen(pv) - 1)), nil)
		} else {
			return xaXaoParseUnitSrcsSeq(srcs, nil)
		}
	} else {
		return xaXaoParseUnitSrcsSeq(srcs, acc)
	}
}

// Sequential fallback parsing unit source strings into S-expression lists.
func xaXaoParseUnitSrcsSeq(srcs any, acc any) any {
	if (srcs == nil) {
		return reverse(acc)
	} else if (pairp(srcs) == nil) {
		panic("Malformed XAO unit source entry")
	} else {
		s := alHead(srcs)
		if (stringp(s) == nil) {
			panic("Malformed XAO unit source entry")
		} else {
			return xaXaoParseUnitSrcsSeq(alTail(srcs), alCons(xaStdParseLisp(s), acc))
		}
	}
}

// Convenience entrypoint building the cross-unit XAO macro prelude directly from raw source strings.
// !caps: !jit
func xaXaoMacroPreludeSrcs(unitSrcs any) any {
	return xaXaoMacroPrelude(xaXaoParseUnitSrcs(unitSrcs, nil))
}

// Build an AVL set of original function names covered by a list of `xao-pre-alias` items.
func xaXaoAliasNamesSet(aliases any, acc any) any {
	if (aliases == nil) {
		return acc
	} else {
		return xaXaoAliasNamesSet(alTail(aliases), xaAvlPut(nth(2, alHead(aliases)), true, acc))
	}
}

// Slice a combined prelude+unit form list to return only the expanded forms following `__xa_xao_unit_sep__`.
func xaXaoAfterSep(forms any) any {
	if (forms == nil) {
		panic("Internal error: XAO macro unit separator missing")
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "__xa_xao_unit_sep__")) {
			return alTail(forms)
		} else {
			return xaXaoAfterSep(alTail(forms))
		}
	}
}

// Collect all function, struct-op, and data-op names locally defined in a unit to avoid colliding with prelude aliases.
func xaXaoUnitFnNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xaProperListP(f)) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				(!(xaDefHdrName(nth(1, f)) == nil))) {
				return xaXaoUnitFnNames(
					alTail(forms),
					xaAvlPut(stringDowncase(alStr(xaDefHdrName(nth(1, f)))), true, acc),
				)
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sn := nth(0, hinfo)
				tpset := xaStrListToAvl(nth(2, hinfo), nil)
				fields := xaMacStructFieldsInWith(f, nil, tpset)
				__th_1 := xaAvlPut(alCat("make-", sn), true, xaAvlPut(alCat(sn, "-p"), true, acc))
				__th_2 := xaUmacAddStructOps(sn, fields, true, __th_1)
				return xaXaoUnitFnNames(alTail(forms), __th_2)
			} else if (alEqual(hn, "data") &&
				(xaListLen(f) >= 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tn := nth(0, hinfo)
				__th_1 := acc
				__th_2 := xaAvlPut(alCat(tn, "-p"), true, __th_1)
				__th_3 := xaUmacAddDataOps(alTail(alTail(f)), true, __th_2)
				return xaXaoUnitFnNames(alTail(forms), __th_3)
			} else {
				return xaXaoUnitFnNames(alTail(forms), acc)
			}
		} else {
			return xaXaoUnitFnNames(alTail(forms), acc)
		}
	}
}

// Check whether a form is a mangled `(def __xam_p<uid>_<name> ...)` prelude helper definition.
func xaXaoIsMangledHelperP(f any) any {
	fn := func() any {
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "def")) {
			return xaDefHdrName(nth(1, f))
		} else {
			return nil
		}
	}()
	return alAnd((!(fn == nil)), func() any { return xaUmacXamPreP(alStr(fn)) })
}

// Filter cross-unit prelude items for a specific unit, dropping its own non-mangled items and any shadowed aliases.
func xaXaoExtractOtherPrelude(pitems any, uidStr any, ufnNames any, acc any) any {
	if (pitems == nil) {
		return reverse(acc)
	} else {
		it := alHead(pitems)
		if (pairp(it) && alTruthy(xaProperListP(it)) && symbolp(alHead(it))) {
			tag := stringDowncase(alStr(alHead(it)))
			if (alEqual(tag, "xao-pre-item") && alEqual(xaListLen(it), 3)) {
				form := nth(2, it)
				if (alEqual(alStr(nth(1, it)), uidStr) && (xaXaoIsMangledHelperP(form) == nil)) {
					return xaXaoExtractOtherPrelude(alTail(pitems), uidStr, ufnNames, acc)
				} else {
					return xaXaoExtractOtherPrelude(alTail(pitems), uidStr, ufnNames, alCons(form, acc))
				}
			} else if (alEqual(tag, "xao-pre-alias") && alEqual(xaListLen(it), 4)) {
				if (alEqual(alStr(nth(1, it)), uidStr) ||
					(!(xaAvlGet(stringDowncase(alStr(nth(2, it))), ufnNames) == nil))) {
					return xaXaoExtractOtherPrelude(alTail(pitems), uidStr, ufnNames, acc)
				} else {
					return xaXaoExtractOtherPrelude(alTail(pitems), uidStr, ufnNames, alCons(nth(3, it), acc))
				}
			} else {
				panic("Malformed XAO macro prelude item")
			}
		} else {
			panic("Malformed XAO macro prelude item")
		}
	}
}

// Decode only well-formed (name arity) headers before the macro pass uses them for field disambiguation.
func xaXaoReadPreTypes(entries any, acc any) any {
	if (entries == nil) {
		return acc
	} else if (!pairp(entries)) {
		panic("Malformed XAO macro prelude type headers")
	} else {
		e := alHead(entries)
		if (pairp(e) &&
			stringp(alHead(e)) &&
			pairp(alTail(e)) &&
			(alTail(alTail(e)) == nil) &&
			numberp(nth(1, e)) &&
			alTruthy(xaFixnumFits(nth(1, e))) &&
			(nth(1, e) >= 0)) {
			return xaXaoReadPreTypes(alTail(entries), xaAvlPut(stringDowncase(alHead(e)), nth(1, e), acc))
		} else {
			panic("Malformed XAO macro prelude type header")
		}
	}
}

// Decode validated `(mname exps typs nullaries macs)` entries from `xao-pre-mods` back into `__xa_mod_meta` records.
func xaXaoReadPreMods(entries any, acc any) any {
	if (entries == nil) {
		return reverse(acc)
	} else if (!pairp(entries)) {
		panic("Malformed XAO macro prelude module headers")
	} else {
		m := alCons(alSym("__xa_mod_meta"), alHead(entries))
		if alTruthy(xaModValidMetaP(m)) {
			return xaXaoReadPreMods(alTail(entries), alCons(m, acc))
		} else {
			panic("Malformed XAO macro prelude module header")
		}
	}
}

// Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude, checking per-wave and
// post-wave trait collisions against all active macros and unqualified imports; returns `(forms mac-names imp-names)`.
// !caps: !jit
func xaXaoExpandUnitCore(unitForms any, preludeItems any, unitIdxStr any) any {
	uforms := xaNormVecLits(unitForms)
	prelude := xaNormVecLits(preludeItems)
	_chk1 := xaCheckNoInternalSymsOnly(uforms)
	_chk2 := xaCheckNoInternalSymsOnly(prelude)
	hasTypes := (pairp(prelude) &&
		pairp(alHead(prelude)) &&
		alEqual(alHead(alHead(prelude)), alSym("xao-pre-types")))
	_thdr := func() any {
		if (alTruthy(hasTypes) &&
			(!(pairp(alTail(alHead(prelude))) && (alTail(alTail(alHead(prelude))) == nil)))) {
			panic("Malformed XAO macro prelude type headers")
		} else {
			return true
		}
	}()
	outerTypes := func() any { if alTruthy(hasTypes) { return xaXaoReadPreTypes(nth(1, alHead(prelude)), nil) }; return nil }()
	pitems0 := func() any { if alTruthy(hasTypes) { return alTail(prelude) }; return prelude }()
	hasMods := (pairp(pitems0) &&
		pairp(alHead(pitems0)) &&
		alEqual(alHead(alHead(pitems0)), alSym("xao-pre-mods")))
	_mhdr := func() any {
		if (alTruthy(hasMods) &&
			(!(pairp(alTail(alHead(pitems0))) && (alTail(alTail(alHead(pitems0))) == nil)))) {
			panic("Malformed XAO macro prelude module headers")
		} else {
			return true
		}
	}()
	outerMods := func() any { if alTruthy(hasMods) { return xaXaoReadPreMods(nth(1, alHead(pitems0)), nil) }; return nil }()
	pitems := func() any { if alTruthy(hasMods) { return alTail(pitems0) }; return pitems0 }()
	_chk3 := xaUmacChkNoXamPreOnly(uforms)
	_chk3b := xaUmacChkNoXamDefs(uforms)
	_chk3p := xaUmacChkNoXamIn(pitems, true)
	_nchk := xaModChkNestedModimp(uforms)
	hasm := xaModHasFormsP(uforms)
	otherMods := func() any { if (alTruthy(hasm) && (!(outerMods == nil))) { return xaXaoOtherModMetas(uforms, outerMods, nil) }; return nil }()
	seedMods := func() any { if (otherMods == nil) { return nil }; return xaModIfmMods(otherMods, nil) }()
	mres := func() any { if alTruthy(hasm) { return xaExpandModulesWithModsExt(uforms, outerTypes, seedMods, nil, nil) }; return alCons(uforms, nil) }()
	umforms := alHead(mres)
	topUnqual := alTail(mres)
	impNames := func() any { if (topUnqual == nil) { return nil }; return xaAvlKeysStk([]any{topUnqual}, nil) }()
	umchk := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(umforms) }; return umforms }()
	ufnNames := xaXaoUnitFnNames(umchk, nil)
	otherP := xaXaoExtractOtherPrelude(pitems, unitIdxStr, ufnNames, nil)
	pcol := xaUmacCollectMacros(otherP, nil, nil)
	pmset := alHead(pcol)
	if ((xaUmacHasDefmacroP(uforms) == nil) &&
		(hasm == nil) &&
		(xaUmacMentionsAny(uforms, pmset) == nil)) {
		return []any{uforms, nil, nil, nil, nil}
	} else {
		_clash0 := xaUmacChkFnMacroClash(umforms, xaUmacTopMacroNames(umforms, nil))
		startId := (xaUmacMaxMgLoop([]any{otherP, umforms}, 0) + 1)
		combined := xaAppendFast(otherP, alCons([]any{alSym("__xa_xao_unit_sep__")}, umforms))
		res := xaUmacRunPassCore(combined, startId, 0, true, nil, xaUmacTotalFuel(), nil, nil, topUnqual)
		if (alHead(res) == nil) {
			panic(alCat("Macro expansion error: ", alTail(res)))
		} else {
			uout0 := xaXaoAfterSep(nth(0, alTail(res)))
			hset := nth(1, alTail(res))
			seenUnit := nth(2, alTail(res))
			macNames := func() any { if (seenUnit == nil) { return nil }; return xaAvlKeysStk([]any{seenUnit}, nil) }()
			uout1 := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(xaMhStrip(uout0)) }; return uout0 }()
			_chk4 := xaCheckNoInternalOps(uout1)
			return []any{
				xaUmacPruneDeadHelpers(uout1, hset),
				macNames,
				impNames,
				xaUmacOutPrivmap(hasm, uout0),
				func() any { if alTruthy(hasm) { return alHead(xaModUnitIface(uforms, otherMods)) }; return nil }(),
			}
		}
	}
}

// Add `"@t:<sym>"` tags for every symbol in `syms` that is not a unit-local helper or type, constructors named like a
// special form, builtin type or local macro included, so slicing takes the full prelude whenever a sibling defines it.
// A unit-local `type` alias declares no constructor, so its name still records `"@c:<sym>"` for a sibling constructor.
func xaXaoPutTypeExtSyms(syms any, hmap any, tmap any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		nm := alHead(syms)
		thit := xaAvlGet(nm, tmap)
		tag := func() any {
			if (!(xaAvlGet(nm, hmap) == nil)) {
				return nil
			} else if (thit == nil) {
				return alCat("@t:", nm)
			} else if alTruthy(xaXaoAliasHitP(thit)) {
				return alCat("@c:", nm)
			} else {
				return nil
			}
		}()
		return xaXaoPutTypeExtSyms(
			alTail(syms),
			hmap,
			tmap,
			func() any { if (tag == nil) { return acc }; return xaAvlPut(tag, true, acc) }(),
		)
	}
}

// True when a unit-local `tmap` hit is a `type` alias (no generated constructor or predicate that could clash at link).
func xaXaoAliasHitP(hit any) any {
	return (pairp(hit) &&
		pairp(alTail(hit)) &&
		pairp(alTail(alTail(hit))) &&
		symbolp(alHead(alTail(alTail(hit)))) &&
		alEqual(stringDowncase(alStr(alHead(alTail(alTail(hit))))), "type"))
}

// Collect `"@t:<sym>"` tags over every symbol in exported macro bodies for cross-unit ADT/type fallback matching.
func xaXaoCollectMacTypeExtRefs(tmacs any, hmap any, tmap any, acc any) any {
	if (tmacs == nil) {
		return acc
	} else {
		allS := xaUmacAllSymsLoop([]any{alTail(alTail(alTail(alTail(alHead(tmacs)))))}, nil)
		return xaXaoCollectMacTypeExtRefs(
			alTail(tmacs),
			hmap,
			tmap,
			xaXaoPutTypeExtSyms(allS, hmap, tmap, acc),
		)
	}
}

// Add `"@t:<ctor>"` and constructor-only `"@c:<ctor>"` tags for every ADT variant of a top-level `data` form.
func xaXaoAddDataTypeTags(vars any, acc any) any {
	if (vars == nil) {
		return acc
	} else {
		v := alHead(vars)
		vn := stringDowncase(alStr(func() any { if pairp(v) { return alHead(v) }; return v }()))
		return xaXaoAddDataTypeTags(
			alTail(vars),
			xaAvlPut(alCat("@c:", vn), true, xaAvlPut(alCat("@t:", vn), true, acc)),
		)
	}
}

// Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude and prune dead helpers.
// !caps: !jit
func xaXaoExpandUnit(unitForms any, preludeItems any, unitIdxStr any) any {
	return nth(0, xaXaoExpandUnitCore(unitForms, preludeItems, unitIdxStr))
}

// Concatenate a list or single AIR verification/lowering error into a semicolon-separated diagnostic string.
func xaAirDrvJoinErrs(errs any, acc any) any {
	if (errs == nil) {
		return acc
	} else if pairp(errs) {
		hd := alHead(errs)
		s := func() any { if stringp(hd) { return hd }; return alStr(hd) }()
		nxt := func() any { if alEqual(acc, "") { return s }; return xaCat3(acc, "; ", s) }()
		return xaAirDrvJoinErrs(alTail(errs), nxt)
	} else {
		s := func() any { if stringp(errs) { return errs }; return alStr(errs) }()
		if alEqual(acc, "") {
			return s
		} else {
			return xaCat3(acc, "; ", s)
		}
	}
}

// Pick a collision-free synthetic top-level init function name (`__air_top_init[_N]`) not present in `funs`.
func xaAirPickTopFn(funs any, idx any) any {
	cand := func() any { if (idx == 0) { return "__air_top_init" }; return alCat("__air_top_init_", alStr(idx)) }()
	if (xaSbGet(cand, funs) == nil) {
		return cand
	} else {
		return xaAirPickTopFn(funs, alWrap((idx + 1)))
	}
}

// Pick a collision-free XAO top-level init name (`pfx`, then `pfx_N`) absent from both the module's own `funs`
// and the external-label map, so a user def or import named like the synthetic `xa_top_<obj>` never aliases it.
func xaAirPickTopFnPfx(funs any, extMap any, pfx any, idx any) any {
	cand := func() any { if (idx == 0) { return pfx }; return alCat(pfx, alCat("_", alStr(idx))) }()
	if ((xaSbGet(cand, funs) == nil) && ((extMap == nil) || (xaSbGet(cand, extMap) == nil))) {
		return cand
	} else {
		return xaAirPickTopFnPfx(funs, extMap, pfx, alWrap((idx + 1)))
	}
}

// Build a map from function name to `(fn-label clo-label arity)` for AIR code generation.
func xaAirBuildFnLblMapLoop(names any, cmod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		fhit := xaSbGet(fname, xaCmodXcmfuns(cmod))
		if (fhit == nil) {
			return xaAirBuildFnLblMapLoop(alTail(names), cmod, acc)
		} else {
			frec := alTail(fhit)
			fid := alHead(frec)
			arity := nth(1, frec)
			flbl := xaFnLblOf(fid, fname, cmod)
			clbl := xaCloLblOf(fid, fname, cmod)
			return xaAirBuildFnLblMapLoop(alTail(names), cmod, xaSbPut(fname, []any{flbl, clbl, arity, fid}, acc))
		}
	}
}

// Build the complete AIR function-label map, adding the synthetic top-level init function when top-level forms exist.
func xaAirBuildFnLblMap(cmod any, topFn any) any {
	m0 := xaAirBuildFnLblMapLoop(xaCmodXcmfunord(cmod), cmod, map[any]any{})
	if (xaCmodXcmtops(cmod) == nil) {
		return m0
	} else {
		return xaSbPut(topFn, []any{alCat("xfn_", topFn), alCat("xclo_", topFn), 0, nil}, m0)
	}
}

// Gives every scanned definition missing from a function-label map (the Wave-T15 record guard predicates
// `__xa_recg_*` the scan synthesizes, the dual-entry workers) a global label, so a parallel fused chunk never
// mistakes one for a chunk-local lifted lambda that callers in other chunks cannot reach. An error scan is ignored.
func xaAirAddScanDefLbls(sr any, lblMap any) any {
	if alTruthy(xaAirErrP(sr)) {
		return lblMap
	} else {
		return xaAirAddDefLblsLoop(nth(1, alTail(sr)), nth(0, alTail(sr)), lblMap)
	}
}

// Worker of `xa-air-add-scan-def-lbls` over scanned `(name params ...)` definitions (signatures `sigs`): `xfn_<name>` /
// `xclo_<name>`, but a dual-entry worker of an owner with function id `f` gets the lambda pair `xfn_lam_<f>` /
// `xclo_lam_f<f>_<f>`, whose closure record (xa-air-emit-lam-clos-loop) gives backtraces and `-g` symbols the owner's
// name wherever the chunks place it.
func xaAirAddDefLblsLoop(defs any, sigs any, m any) any {
	if (defs == nil) {
		return m
	} else if alTruthy(xaSbHasP(nth(0, alHead(defs)), m)) {
		return xaAirAddDefLblsLoop(alTail(defs), sigs, m)
	} else {
		n := nth(0, alHead(defs))
		o := func() any { if stringp(n) { return xaAirLamOwner(n) }; return nil }()
		oe := func() any { if (stringp(o) && alEqual(xaAirLDualTarget(xaSbGetVal(o, sigs)), n)) { return xaSbGetVal(o, m) }; return nil }()
		f := func() any { if pairp(oe) { return xaAirLNthOrNil(oe, 3) }; return nil }()
		k := func() any { if numberp(f) { return alStr(f) }; return nil }()
		return xaAirAddDefLblsLoop(
			alTail(defs),
			sigs,
			xaSbPut(
				n,
				[]any{
					func() any { if (k == nil) { return alCat("xfn_", n) }; return alCat("xfn_lam_", k) }(),
					func() any { if (k == nil) { return alCat("xclo_", n) }; return xaCat4("xclo_lam_f", k, "_", k) }(),
					xaListLen(nth(1, alHead(defs))),
					nil,
				},
				m,
			),
		)
	}
}

// Index AIR module data items by label into `(kind payload)` entries for backend data lowering.
func xaAirBuildDataMapLoop(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		lbl := nth(0, it)
		kind := nth(1, it)
		payload := nth(2, it)
		return xaAirBuildDataMapLoop(alTail(items), xaSbPut(lbl, []any{kind, payload}, acc))
	}
}

// Identify the six additional public stdlib result/lookup helpers retained when referenced in AIR builds.
func xaAirExtraPubStdP(nm any) any {
	return (alEqual(nm, "map-get-or") ||
		alEqual(nm, "get-or") ||
		alEqual(nm, "vec-get-or") ||
		alEqual(nm, "pvec-get-or") ||
		alEqual(nm, "list-head-or") ||
		alEqual(nm, "try-parse-lisp"))
}

// Identify embedded stdlib (`xa-std-*`, private `xa-pvec-*` locals or library entry points, or public stdlib)
// functions vs user-defined roots.
func xaAirEmbeddedStdFnP(nm any, locals any) any {
	n := alLen(nm)
	return alOr(
		((n >= 7) && alEqual(alSub(nm, 0, 7), "xa-std-")),
		func() any {
			return alOr(
				alAnd(
					(n >= 8),
					func() any {
						return alAnd(alEqual(alSub(nm, 0, 8), "xa-pvec-"), func() any { return xaSbGetVal(nm, locals) })
					},
				),
				func() any {
					return alOr(
						xaStdTwinNameP(nm),
						func() any {
							return alOr(xaPubStdNameP(nm), func() any { return xaAirExtraPubStdP(nm) })
						},
					)
				},
			)
		},
	)
}

// Collect non-stdlib user function names as reachability roots for AIR dead-function shaking.
func xaAirCollectUserRoots(names any, locals any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		return xaAirCollectUserRoots(
			alTail(names),
			locals,
			func() any { if alTruthy(xaAirEmbeddedStdFnP(nm, locals)) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Set bit flags indicating which runtime-to-stdlib hooks (`parse-lisp`, `format-program`, `map-keys`, `eval`/`xa-jit-*`, `pvec`) a
// symbol needs; 64 marks a direct reference to an embedded stdlib function (`xa-std-*`), which needs the stdlib embedded.
func xaAirHookMaskSym(sn0 any, mask any) any {
	sn := xaBiName(sn0)
	if alEqual(sn, "parse-lisp") {
		return (mask | 1)
	} else if alEqual(sn, "format-program") {
		return (mask | 2)
	} else if alEqual(sn, "map-keys") {
		return (mask | 4)
	} else if (alEqual(sn, "eval") || ((alLen(sn) >= 7) && alEqual(alSub(sn, 0, 7), "xa-jit-"))) {
		return (mask | 16)
	} else if (alEqual(sn, "try-parse-lisp") || alEqual(sn, "xa-std-parse-lisp-try")) {
		return (mask | 33)
	} else if alTruthy(xaStdTwinNameP(sn)) {
		return (mask | 32)
	} else if (alTruthy(xaPubStdNameP(sn)) ||
		alTruthy(xaAirExtraPubStdP(sn)) ||
		alEqual(sn, "unquote-splicing")) {
		return (mask | 32)
	} else if ((alLen(sn) >= 7) && alEqual(alSub(sn, 0, 7), "xa-std-")) {
		return (mask | 64)
	} else {
		return mask
	}
}

// Walk expanded forms (including raw `#(...)` vector literals) until all requested hooks are found, caching each symbol's name-only bits in `memo`.
func xaAirHookMaskWalk(x any, stk any, mask any, want any, memo any) any {
	if ((mask & want) == want) {
		return mask
	} else if pairp(x) {
		return xaAirHookMaskWalk(alHead(x), alCons(alTail(x), stk), mask, want, memo)
	} else if vecp(x) {
		return xaAirHookMaskWalk(xaQqVecToList(x, (alLen(x) - 1), nil), stk, mask, want, memo)
	} else {
		hit := func() any { if (symbolp(x) && (!(x == nil))) { return alGet(memo, x) }; return 0 }()
		bits := func() any { if (hit == nil) { return xaAirHookMaskSym(alStr(x), 0) }; return hit }()
		if (stk == nil) {
			return (mask | bits)
		} else {
			return xaAirHookMaskWalk(
				alHead(stk),
				alTail(stk),
				(mask | bits),
				want,
				func() any { if (hit == nil) { return alPut(memo, x, bits) }; return memo }(),
			)
		}
	}
}

// Scan just the hooks this backend can use; explicit stdlib definitions make the scan unnecessary.
func xaAirNeededHookMask(forms any, noStdHooksP any, hasUserStd any) any {
	if alTruthy(hasUserStd) {
		return 0
	} else {
		return xaAirHookMaskWalk(
			forms,
			nil,
			0,
			func() any { if alTruthy(noStdHooksP) { return 96 }; return 117 }(),
			map[any]any{},
		)
	}
}

// Walks forms (including raw `#(...)` vectors before normalization) for a reference to `apply`, the only head
// whose variadic lowering can emit a runtime proper-list guard; quasiquoted vector templates evaluate unquoted
// elements, so raw vectors are searched too.
func xaAirHasApplyLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if alEq(e, alSym("apply")) {
			return true
		} else if pairp(e) {
			return xaAirHasApplyLoop(alCons(alHead(e), alCons(alTail(e), rem)))
		} else if vecp(e) {
			return xaAirHasApplyLoop(alCons(xaQqVecToList(e, (alLen(e) - 1), nil), rem))
		} else {
			return xaAirHasApplyLoop(rem)
		}
	}
}

// True when a program can make the variadic lowering emit its runtime proper-list guard, which calls the
// embedded `xa-std-proper-list-p`: that happens only for an `apply` whose callee is a `&rest` function or
// lambda, so a program carrying both a `&rest` marker and an `apply` has to keep the prelude alive.
func xaAirRestApplyPlpP(forms any) any {
	return alAnd(xaRstlHasRestLoop([]any{forms}), func() any { return xaAirHasApplyLoop([]any{forms}) })
}

// Derive the minimal list of embedded stdlib root functions to keep alive during AIR tree-shaking.
func xaAirStdRoots(noStdHooksP any, mask any, tfn any) any {
	r0 := func() any { if ((!(tfn == nil)) && (alLen(tfn) > 0)) { return []any{"xa-std-json-str"} }; return nil }()
	r1 := func() any { if ((noStdHooksP == nil) && ((!((mask & 4) == 0)) || (!((mask & 16) == 0)))) { return alCons("xa-std-sort-keys", r0) }; return r0 }()
	r2 := func() any { if (noStdHooksP == nil) { return alCons("xa-std-format-program", r1) }; return r1 }()
	r3 := func() any { if ((noStdHooksP == nil) && ((!((mask & 1) == 0)) || (!((mask & 16) == 0)))) { return alCons("xa-std-parse-lisp", r2) }; return r2 }()
	r4 := func() any { if (noStdHooksP == nil) { return alCons("xa-std-f64-parse", alCons("xa-std-format-sexp", r3)) }; return r3 }()
	if (!((mask & 32) == 0)) {
		return alCons("pvec-empty", alCons("pvecp", alCons("pvec-len", alCons("pvec-ref", alCons("pvec-set", alCons("pvec-push", alCons("map-get-or", alCons("get-or", alCons("vec-get-or", alCons("pvec-get-or", alCons("list-head-or", alCons("try-parse-lisp", r4))))))))))))
	} else {
		return r4
	}
}

// Seed and visit public roots, stopping when every definition is already proven reachable.
func xaAirShakeAllLoop(work any, funs any, vis any, remaining any) any {
	if (alLen(vis) == remaining) {
		return nil
	} else if (work == nil) {
		return vis
	} else {
		frec := xaSbGetVal(alHead(work), funs)
		res := xaRefScanLoop(nth(3, frec), funs, vis, alTail(work))
		return xaAirShakeAllLoop(alTail(res), funs, alHead(res), remaining)
	}
}

// Use a saturated reachable set to retain the original function order without walking every public body.
// Delegates reachability scanning to the symbol-cached `!map` BFS helper `xa-air-shake-seed2-u`.
func xaAirShakeAllStd(mod any) any {
	funs := xaCmodXcmfuns(mod)
	if (funs == nil) {
		return mod
	} else {
		names := xaCmodXcmfunord(mod)
		pubs := xaAppendFast(xaShakeCollectPub(names, xaCmodXcmlocals(mod), nil), xaTrmImplRoots(names, nil))
		stds := []any{
			"xa-std-parse-lisp",
			"xa-std-format-sexp",
			"xa-std-format-program",
			"xa-std-sort-keys",
			"xa-std-f64-parse",
		}
		tfn := xaCmodTraceFn(mod)
		roots := func() any { if ((!(tfn == nil)) && (alLen(tfn) > 0)) { return alCons("xa-std-json-str", stds) }; return stds }()
		vis := xaAirShakeSeed2U(roots, pubs, xaCmodXcmtops(mod), funs, map[any]any{}, nil, alLen(funs))
		if (vis == nil) {
			return mod
		} else {
			kept := xaShakeFilterOrd(names, vis, nil)
			v := alTail(alTail(alTail(mod)))
			return xaCmodWithV(mod, alPut(v, 1, kept))
		}
	}
}

// Root user exports and implicit trait dispatch, but not compiler-injected stdlib helpers merely because
// their definitions are public. A user override of a public stdlib name remains a normal export.
func xaAirShakePubRoots(names any, locals any, st any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		localP := xaSbGetVal(nm, locals)
		keep := alOr(
			xaTrmImplFnP(nm),
			func() any {
				return alAnd(
					(localP == nil),
					func() any {
						return alOr(
							(!(alTruthy(xaAirEmbeddedStdFnP(nm, locals)))),
							func() any {
								return alAnd(xaPubStdNameP(nm), func() any { return xaSbGetVal(alCat(" ?user_std:", nm), st) })
							},
						)
					},
				)
			},
		)
		return xaAirShakePubRoots(
			alTail(names),
			locals,
			st,
			func() any { if alTruthy(keep) { return alCons(nm, acc) }; return acc }(),
		)
	}
}

// Tree-shake a scanned module for AIR compilation, retaining user roots (or explicit exports) plus required
// stdlib hook roots, and every lowered Wave-T9C impl method the unit defines.
func xaAirShakeMod(mod any, force any, stdRoots any, keepAllStdP any) any {
	mod1 := xaTrmKeepImpls(mod)
	if alTruthy(keepAllStdP) {
		if (alTruthy(force) && (xaCmodXcmexports(mod1) == nil) && (!(xaCmodXcmfuns(mod1) == nil))) {
			return xaAirShakeAllStd(mod1)
		} else {
			return xaShakeModOpts(mod1, force, true)
		}
	} else {
		exps := xaCmodXcmexports(mod1)
		if ((exps == nil) && (force == nil)) {
			return xaAirShakeFinishU(
				mod1,
				xaAirCollectUserRoots(xaCmodXcmfunord(mod1), xaCmodXcmlocals(mod1), nil),
				stdRoots,
			)
		} else if (exps == nil) {
			tt := xaCmodTyptbl(mod1)
			st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
			pubs := xaAirShakePubRoots(xaCmodXcmfunord(mod1), xaCmodXcmlocals(mod1), st, nil)
			return xaAirShakeFinishU(mod1, pubs, stdRoots)
		} else {
			return xaAirShakeFinishU(mod1, exps, stdRoots)
		}
	}
}

// Collect, in source order, user functions missing from the retained subsequence. A user override of a
// prelude name is still user code and must go through the same dead-definition checking.
func xaAirDroppedUserFns(names any, kept any, locals any, st any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if (pairp(kept) && alEqual(alHead(names), alHead(kept))) {
		return xaAirDroppedUserFns(alTail(names), alTail(kept), locals, st, acc)
	} else if (alTruthy(xaAirEmbeddedStdFnP(alHead(names), locals)) &&
		(!(alTruthy(xaSbGetVal(alCat(" ?user_std:", alHead(names)), st))))) {
		return xaAirDroppedUserFns(alTail(names), kept, locals, st, acc)
	} else {
		return xaAirDroppedUserFns(alTail(names), kept, locals, st, alCons(alHead(names), acc))
	}
}

// Check user defs the reachability shake dropped (`-O1` name/arity checks, static types, `--strict-types`) like
// `--no-shake` and `--jit-aln`; an explicit `(export ...)` list drops unexported defs in every mode, so it is skipped.
// The type pass also covers every function the dropped defs reach (in source order), so their callees' inferred
// results and body-proven bottom slots (`" ?bot:<fn>"`) match the whole-module pass: without them `(Ok "x")` left
// its error slot `any`, which no effect-annotated function type admits.
// !caps: !try
func xaAirCheckDroppedUserFns(mod1u any, mod1s any) any {
	names := xaCmodXcmfunord(mod1u)
	kept := xaCmodXcmfunord(mod1s)
	if (alEq(names, kept) || (!(xaCmodXcmexports(mod1u) == nil))) {
		return true
	} else {
		tt := xaCmodTyptbl(mod1u)
		st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		dead := xaAirDroppedUserFns(names, kept, xaCmodXcmlocals(mod1u), st, nil)
		if (dead == nil) {
			return true
		} else {
			funs := xaCmodXcmfuns(mod1u)
			_pre := xaO2PreCheckDefunsWith(dead, funs, xaCmodXcmglobs(mod1u), nil, map[any]any{})
			seed := xaShakeSeedNames(dead, funs, nil, nil)
			reach := xaShakeFilterOrd(names, xaShakeBfsLoop(alTail(seed), funs, alHead(seed)), nil)
			v := alTail(alTail(alTail(mod1u)))
			rmod := xaCmodWithV(mod1u, alPut(alPut(v, 1, reach), 4, nil))
			r := xaTry(
				func() any {
					return xaInferTypesModChkSubset(rmod, dead)
				},
			)
			if (alEqual(alAt(r, 0), alSym("ok")) && (!(alAt(r, 1) == nil))) {
				return true
			} else {
				_ty := xaInferTypesModOpts(rmod, true, nil)
				return true
			}
		}
	}
}

// Typecheck mode from process argv: `nil`, `t` (`--no-typecheck`) or `'strict` (`--strict-types`), rejecting both.
// !caps: (!io !try)
func xaAirCliTcMode() any {
	noTc := xaCliNoTypecheckP()
	strictTc := xaCliStrictTypesP()
	if (alTruthy(noTc) && alTruthy(strictTc)) {
		panic("CLI error: --strict-types cannot be combined with --no-typecheck")
	} else if alTruthy(noTc) {
		return true
	} else if alTruthy(strictTc) {
		return alSym("strict")
	} else {
		return nil
	}
}

// Run the shared frontend (macro expand, conditional stdlib embed, scan, uniqueness/caps, shake, `-O2` precheck/transforms, types) for AIR.
// !caps: (!jit !io !try)
func xaAirPrepCmodOpts(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, noStdHooksP any) any {
	return xaXaoCmodFpContract(
		xaAirPrepCmodTc(
			forms,
			capsStr,
			shk,
			prof,
			pure,
			o2,
			contracts,
			traceFn,
			noStdHooksP,
			xaAirCliTcMode(),
			nil,
		),
	)
}

// `xa-air-prep-cmod-opts` with an explicit typecheck mode (`nil`, `t` for `--no-typecheck`, or `'strict` for `--strict-types`)
// instead of reading process argv (so it needs no `!io`), and a non-nil `pre-p` for pre-macro-expanded forms: `t`, or
// the module privacy map their expansion enforced (`xa-expand-user-macros-try`).
// !caps: (!jit !try)
func xaAirPrepCmodTc(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, noStdHooksP any, tcMode any, preP any) any {
	return xaAirPrepCmodCore(
		forms,
		capsStr,
		shk,
		prof,
		pure,
		o2,
		contracts,
		traceFn,
		noStdHooksP,
		tcMode,
		preP,
		nil,
		nil,
	)
}

// AIR frontend preparation shared by every x86-64 / AArch64 build; `allow-stash` admits the host actor stash ops
// (`__xa_recv_stash_take` / `__xa_recv_stash_put`) for the trusted `tools/xa_eval_ext.aln` evaluator build only;
// `mt-opts` (xa-mt-opts-mk, or nil for a stock static ELF64) selects a multi-target object build.
// !caps: (!jit !try)
func xaAirPrepCmodCore(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, noStdHooksP any, tcMode any, preP any, allowStash any, mtOpts any) any {
	hd := xaAirPrepCmodHead(
		forms,
		capsStr,
		shk,
		prof,
		pure,
		o2,
		contracts,
		traceFn,
		noStdHooksP,
		tcMode,
		preP,
		allowStash,
		mtOpts,
	)
	return xaAirPrepCmodCanonTail(alAt(hd, 0), alAt(hd, 1), o2)
}

// Canonical frontend after `xa-air-prep-cmod-head`: the `-O2` declared-type precheck, then `-O2` precheck/transforms and
// the final type pass with every check inline, in sequential order. Besides `xa-air-prep-cmod-core`, it is the fallback
// that gives `xa-compile-air-m4b-elf-full-prof` its canonical errors.
// !caps: (!jit !try)
func xaAirPrepCmodCanonTail(mod1c any, mres0 any, o2 any) any {
	prety := func() any { if alTruthy(o2) { return xaO2PrecheckTypesWith(mod1c, mres0) }; return nil }()
	return alHead(xaAirPrepCmodTail(mod1c, mres0, o2, (!(prety == nil)), nil))
}

// Frontend through the caps check (plus the `-O2` `mres` table), returning `#(mod1c mres0)` for `xa-air-prep-cmod-tail`;
// the declared-type `-O2` precheck sits between the two halves so a caller may run it later. A non-nil `mt-opts` records
// the object target (FFI validation, target capability denials) and roots export-c / ffi-callback functions like
// `xa-air-prep-cmod-mt`.
// !caps: (!jit !try)
func xaAirPrepCmodHead(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, noStdHooksP any, tcMode any, preP any, allowStash any, mtOpts any) any {
	cspec := xaParseCapsSpec(capsStr)
	tfn := func() any { if (stringp(traceFn) && (alLen(traceFn) > 0)) { return traceFn }; return nil }()
	cflags0 := func() any { if (alTruthy(contracts) || (!(cspec == nil)) || (!(tfn == nil))) { return []any{contracts, cspec, nil, tfn} }; return nil }()
	strictTc := alEq(tcMode, alSym("strict"))
	noTc := ((!alTruthy(strictTc)) && (!(tcMode == nil)))
	cflags := xaCflagsWithMt(xaCflagsWithTc(cflags0, noTc, strictTc), mtOpts)
	upm := func() any { if alTruthy(preP) { return alCons(xaNtDesugarForms(forms), func() any { if alEq(preP, true) { return nil }; return preP }()) }; return xaExpandUserMacrosPm(forms, allowStash, nil) }()
	uforms := alHead(upm)
	hasUserStd := (!(xaPrepUserStdDefs(uforms, nil) == nil))
	hmask := xaAirNeededHookMask(uforms, noStdHooksP, hasUserStd)
	needsPlp := xaAirRestApplyPlpP(uforms)
	needEmbed := alOr(
		(noStdHooksP == nil),
		func() any {
			return alOr(
				hasUserStd,
				func() any {
					return alOr(needsPlp, func() any { return ((!(tfn == nil)) || (!((hmask & 96) == 0))) })
				},
			)
		},
	)
	pforms := xaModLocalizeGenPrivs(xaPrepFormsOpts(uforms, needEmbed, allowStash), alTail(upm))
	stdRoots0 := xaAirStdRoots(
		noStdHooksP,
		func() any { if (alTruthy(shk) && alTruthy(noStdHooksP)) { return 0 }; return hmask }(),
		tfn,
	)
	stdRoots := func() any { if alTruthy(needsPlp) { return alCons("xa-std-proper-list-p", stdRoots0) }; return stdRoots0 }()
	mod0a := xaCmodNew()
	xcmo2 := func() any { if (alTruthy(o2) || (!(cflags == nil))) { return []any{o2, nil, nil, cflags} }; return nil }()
	mod0 := xaCmodUpd(
		mod0a,
		_prof,
		prof,
		_pure,
		func() any { if alTruthy(pure) { return true }; return true }(),
		_o2,
		xcmo2,
	)
	mod1r := xaScanTopLoopPre(pforms, mod0)
	mod1 := xaRstlLowerCmod(mod1r)
	mod1u := xaCheckUniqueMod(xaCheckFnCapsMod(mod1, (shk == nil)))
	mod1s := xaAirShakeMod(mod1u, shk, xaAirMtStdRoots(mtOpts, mod1, stdRoots), hasUserStd)
	_dead := xaAirCheckDroppedUserFns(mod1u, mod1s)
	mod1c := xaCheckCapsMod(func() any { if ((shk == nil) || (xaCmodCaps(mod1s) == nil)) { return mod1s }; return xaCheckFnCapsMod(mod1s, true) }())
	mres0 := func() any { if alTruthy(o2) { return xaO2MresBuild(xaCmodXcmfunord(mod1c), xaCmodXcmfuns(mod1c), nil) }; return nil }()
	return []any{mod1c, mres0}
}

// Shake roots for a multi-target object frontend: export-c and ffi-callback functions (plus the CLI entry points for
// non-library objects), as in `xa-air-prep-cmod-mt`; a stock build (nil mt-opts) keeps std-roots.
func xaAirMtStdRoots(mtOpts any, mod any, stdRoots any) any {
	if (mtOpts == nil) {
		return stdRoots
	} else {
		ffi := xaCmodFfi(mod)
		exps := func() any { if pairp(ffi) { return alTail(ffi) }; return nil }()
		expRoots := xaObjExportFnNames(exps, nil)
		cbRoots := xaObjCbFnNames(xaFfiCollectCallbacks(mod), nil)
		entRoots := func() any { if (nth(2, mtOpts) == nil) { return []any{"xa-cli-main", "main"} }; return nil }()
		return xaAppendFast(entRoots, xaAppendFast(cbRoots, xaAppendFast(expRoots, stdRoots)))
	}
}

// Frontend after the `-O2` declared-type precheck (`pre-done` tells whether it ran or is deferred): `-O2` precheck and
// transforms, then the final type pass; returns `(module . deferred-check)`, where `defer-gtyp` hands back the
// final pass's generic checker (see `xa-infer-types-mod-core`). A deferred check has not run yet when the annotation
// strip and later steps here raise, so only a caller that falls back to the canonical order may defer.
// !caps: (!jit !try)
func xaAirPrepCmodTail(mod1c any, mres0 any, o2 any, preDone any, deferGtyp any) any {
	tr := xaNteStage(mod1c, mres0, o2, preDone, deferGtyp)
	return alCons(xaTraceCacheRetcounts(alHead(tr)), alTail(tr))
}

// Standard AIR frontend preparation wrapper with stdlib hooks enabled.
// !caps: (!jit !io !try)
func xaAirPrepCmod(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any) any {
	return xaAirPrepCmodOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, nil)
}

// Fused per-function AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over a module's functions.
func xaAirOptHlFnsLoop(fns any, dataKinds any, kdCtx any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHlFnsLoop(
			alTail(fns),
			dataKinds,
			kdCtx,
			alCons(xaAirOptLFnPre(xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(alHead(fns), dataKinds), dataKinds), kdCtx)), acc),
		)
	}
}

// Worker inner loop running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L pre-opt on one LPT bucket.
// local
func xaAirOptHlParLoop(items any, dk any, kdCtx any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(items)
		nfn := xaAirOptLFnPre(xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(alTail(it), dk), dk), kdCtx))
		return xaAirOptHlParLoop(alTail(items), dk, kdCtx, alCons(alCons(alHead(it), nfn), acc))
	}
}

// Parallel worker running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over one LPT bucket.
func xaAirOptHlParChunk(task any) any {
	sh := alTail(task)
	return xaAirOptHlParLoop(alHead(task), alHead(sh), alTail(sh), nil)
}

// Build contiguous order-preserving chunks of functions paired with shared payload `shared` for `pmap-vec`.
func xaAirOptHlSplitLoop(fns any, k any, nworkers any, q any, r any, shared any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		ck := alWrap((q + func() any { if (k < r) { return 1 }; return 0 }()))
		pr := xaTakeDrop(fns, ck, nil)
		return xaAirOptHlSplitLoop(
			alTail(pr),
			alWrap((k + 1)),
			nworkers,
			q,
			r,
			shared,
			alCons(alCons(alHead(pr), shared), acc),
		)
	}
}

// Flatten ordered chunk result lists back into module function order.
func xaAirOptHlMergeLoop(resVec any, idx any, n any, accRev any) any {
	if (idx >= n) {
		return reverse(accRev)
	} else {
		return xaAirOptHlMergeLoop(resVec, alWrap((idx + 1)), n, xaRevPrepend(alAt(resVec, idx), accRev))
	}
}

// True when function `fn` carries an attribute or worker name incompatible with Proven-Writable Fast Twin wrapping
// (`raw-f64-v2`/`raw-mv` non-legacy ABIs, W13-C `wproof-body` twins, `no-tc`/`isr`/`noguard`/`abi-entry`, or profiling).
func xaAirPtwForbidAttrP(fn any) any {
	attrs := xaAirFnAttrs(fn)
	fname := xaAirFnName(fn)
	return alOr(
		xaAirVHasAttrP(attrs, "raw-f64-v2"),
		func() any {
			return alOr(
				xaAirVHasAttrP(attrs, "raw-mv"),
				func() any {
					return alOr(
						xaAirVHasAttrP(attrs, "wproof-body"),
						func() any {
							return alOr(
								xaAirVHasAttrP(attrs, "no-tc"),
								func() any {
									return alOr(
										xaAirVHasAttrP(attrs, "isr"),
										func() any {
											return alOr(
												xaAirVHasAttrP(attrs, "noguard"),
												func() any {
													return alOr(
														xaAirVHasAttrP(attrs, "abi-entry"),
														func() any {
															return alOr(
																xaAirVHasAttrP(attrs, "prof"),
																func() any {
																	return alOr(
																		xaAirVHasAttrP(attrs, "prof-id"),
																		func() any {
																			return alOr(
																				xaAirVHasAttrP(attrs, "prof-fid"),
																				func() any {
																					return alOr(xaAirVHasAttrP(attrs, "trace"), func() any { return xaAirWproofWorkerSymP(fname) })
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

// Mask PTW-incompatible functions with a temporary `ffi-export` attribute before `xa-air-ptw-mod-pass`, returning
// `(masked-fns . orig-map)` so name collision tables and callee pruning stay exact.
// local
func xaAirPtwMaskFns(fns any, acc any, origs any) any {
	if (fns == nil) {
		return alCons(reverse(acc), origs)
	} else {
		fn := alHead(fns)
		attrs := xaAirFnAttrs(fn)
		if (alTruthy(xaAirPtwForbidAttrP(fn)) && (!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export"))))) {
			mfn := xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirFnBlocks(fn),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				alCons("ffi-export", attrs),
			)
			return xaAirPtwMaskFns(alTail(fns), alCons(mfn, acc), alPut(origs, xaAirFnName(fn), fn))
		} else {
			return xaAirPtwMaskFns(alTail(fns), alCons(fn, acc), origs)
		}
	}
}

// Restore the original untouched function records for every function masked by `xa-air-ptw-mask-fns`.
// local
func xaAirPtwUnmaskFns(fns any, origs any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		orig := alGet(origs, xaAirFnName(fn))
		return xaAirPtwUnmaskFns(
			alTail(fns),
			origs,
			alCons(func() any { if (orig == nil) { return fn }; return orig }(), acc),
		)
	}
}

// Guarded entry to `xa-air-ptw-mod-pass` that keeps non-legacy ABI (`raw-f64-v2`/`raw-mv`), W13-C `wproof-body`
// twins, and TC-free/instrumented functions untouched so synthesized `ptw_go` tailcalls never violate ABI or wproof rules.
func xaAirPtwModPassSafe(fns any, modData any) any {
	mr := xaAirPtwMaskFns(fns, nil, map[any]any{})
	origs := alTail(mr)
	if (alLen(origs) == 0) {
		return xaAirPtwModPass(fns, modData)
	} else {
		return xaAirPtwUnmaskFns(xaAirPtwModPass(alHead(mr), modData), origs, nil)
	}
}

// Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions with configurable LPT parallel thresholds.
func xaAirOptHlFnsOpts(fns0 any, dataKinds0 any, modData any, minN int64, minW int64) any {
	wcr := xaAirWproofCertifyFnsOpt(fns0, dataKinds0)
	fns := alHead(wcr)
	dataKinds := alTail(wcr)
	kdCtx := xaAirOptKdCollectSeeds(fns, modData)
	tg := xaAirOptParTagAll(fns, 0, nil, 0)
	n := nth(1, tg)
	tw := nth(2, tg)
	pre := func() any {
		if ((n < minN) || (tw < minW)) {
			return xaAirOptHlFnsLoop(fns, dataKinds, kdCtx, nil)
		} else {
			buckets := xaAirOptParLptBuckets(nth(0, tg), xaAirChooseNchunks(n, nil))
			tasks := xaAirOptParMkTasks(buckets, alCons(dataKinds, kdCtx), nil)
			m := xaAirOptParMergeRes(pmapVec(xaAirOptHlParChunk, tasks))
			return xaAirOptParStripIdx(alTail(m), nil)
		}
	}()
	return xaAirPtwPostFnsData(xaAirPtwModPassSafe(pre, modData), modData)
}

// Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions, using LPT `pmap-vec` for >= 24 functions and >= 200 inst weight;
// the module-wide W13-C certifier and closed-world `mod-local` seed scan run first, before any split.
func xaAirOptHlFns(fns0 any, dataKinds0 any, modData any) any {
	return xaAirOptHlFnsOpts(fns0, dataKinds0, modData, 24, 200)
}

// Run AIR-H optimization, H-to-L lowering, and AIR-L optimization (skipping opt passes when `fast-p` is set).
// The optimizing path fuses the per-function passes and runs the interprocedural effect fixpoint once on the
// final AIR-L functions: the intermediate H/H2L fixpoints only rewrite function effect masks, which no pass
// before the final fixpoint reads and which the fixpoint recomputes from instructions alone.
func xaAirOptCompileHmodOpts(fastP any, hmod any, noInlineP any) any {
	if alTruthy(fastP) {
		hlr := xaAirH2lMod(hmod)
		if alTruthy(xaAirErrP(hlr)) {
			panic(alTail(hlr))
		} else {
			return alTail(hlr)
		}
	} else if (!(pairp(hmod) && alEq(alHead(hmod), alSym("air-mod")))) {
		panic("xa-air-opt-h-mod: expected air-mod record")
	} else {
		hmod1 := func() any { if alTruthy(noInlineP) { return hmod }; return xaAirOptHInlineMod(hmod) }()
		dataKinds := xaAirH2lBuildDataKinds(xaAirModData(hmod1), map[any]any{})
		privP := xaAirVHasAttrP(xaAirModAttrs(hmod1), "privileged")
		lfns := xaAirLFixEffectsOpts(xaAirOptHlFns(xaAirModFuncs(hmod1), dataKinds, xaAirModData(hmod1)), privP)
		return xaAirMkMod(xaAirModName(hmod1), xaAirModData(hmod1), lfns, xaAirModAttrs(hmod1))
	}
}

// Optimize and lower an AIR-H module to AIR-L with inlining enabled.
func xaAirOptCompileHmod(fastP any, hmod any) any {
	return xaAirOptCompileHmodOpts(fastP, hmod, nil)
}

// Optimize, verify AIR-H, lower H-to-L, optimize AIR-L, and verify AIR-L (enforcing verifier checks for sandbox/caps builds).
func xaAirOptVerifyHmodOpts(sb any, hmod any, noInlineP any) any {
	hor := func() any { if alTruthy(sb) { return xaAirOk(hmod) }; return xaAirOptHModOpts(hmod, noInlineP) }()
	if alTruthy(xaAirErrP(hor)) {
		panic(alTail(hor))
	} else {
		hmod1 := alTail(hor)
		vr1 := xaAirVerifyMod(hmod1)
		if (alHead(vr1) == nil) {
			panic(xaAirDrvJoinErrs(nth(1, vr1), ""))
		} else {
			hlr := xaAirH2lMod(hmod1)
			if alTruthy(xaAirErrP(hlr)) {
				panic(alTail(hlr))
			} else {
				lor := func() any { if alTruthy(sb) { return hlr }; return xaAirOptLMod(alTail(hlr)) }()
				if alTruthy(xaAirErrP(lor)) {
					panic(alTail(lor))
				} else {
					lmod := alTail(lor)
					vr2 := xaAirVerifyMod(lmod)
					if (alHead(vr2) == nil) {
						panic(xaAirDrvJoinErrs(nth(1, vr2), ""))
					} else {
						return lmod
					}
				}
			}
		}
	}
}

// Optimize, lower, and verify an AIR-H module with inlining enabled.
func xaAirOptVerifyHmod(sb any, hmod any) any {
	return xaAirOptVerifyHmodOpts(sb, hmod, nil)
}

// Find the last index `<= i` in `s` whose byte equals `ch`, returning `-1` if absent.
func xaStrLastByte(s any, ch any, i any) any {
	if (i < 0) {
		return -1
	} else if alEqual(alAt(s, i), ch) {
		return i
	} else {
		return xaStrLastByte(s, ch, (i - 1))
	}
}

// True when every byte of `s` from `i` to `n - 1` is an ASCII decimal digit (`0`..`9`).
func xaStrDigitsFromP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c >= 48) && (c <= 57))
	}()) {
		return xaStrDigitsFromP(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Strip any trailing `__sroa_env<digits>` suffix(es) from `fname`, returning the base name.
func xaAirStripSroaEnv(fname any) any {
	n := alLen(fname)
	us := xaStrLastByte(fname, 95, alWrap((n - 1)))
	p := alWrap((us - 6))
	if ((p > 0) &&
		(alWrap((us + 4)) < n) &&
		alTruthy(stringEqAt(fname, p, "__sroa_env")) &&
		alTruthy(xaStrDigitsFromP(fname, alWrap((us + 4)), n))) {
		return xaAirStripSroaEnv(alSub(fname, 0, p))
	} else {
		return fname
	}
}

// Extract the enclosing owner function name from a lifted-lambda symbol `__air_lam_<owner>_<id>`, or `nil`.
func xaAirLamOwner(fname any) any {
	base := xaAirStripSroaEnv(fname)
	n := alLen(base)
	if ((n > 10) && alEqual(alSub(base, 0, 10), "__air_lam_")) {
		us := xaStrLastByte(base, 95, alWrap((n - 1)))
		if (us > 10) {
			return alSub(base, 10, us)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return the integer function id for `name` in `fn-lbl-map` when it is a user function, else `nil`.
func xaAirLblUserFid(name any, fnLblMap any) any {
	hit := func() any { if ((name == nil) || (fnLblMap == nil)) { return nil }; return xaSbGet(name, fnLblMap) }()
	if ((!(hit == nil)) && pairp(alTail(alTail(alTail(alTail(hit)))))) {
		return nth(3, alTail(hit))
	} else {
		return nil
	}
}

// Extract the originating source function name from an AIR function's `(ipa-owner ...)` attribute or lifted-lambda
// name, skipping `xa-air-lam-owner` stripping whenever the name is a user function in `funs`.
func xaAirFnBtOwner(afn any, funs any) any {
	fname := xaAirFnName(afn)
	a := xaAirVGetAttr(xaAirFnAttrs(afn), "ipa-owner")
	io := func() any { if (pairp(a) && stringp(alTail(a))) { return alTail(a) }; return nil }()
	if stringp(io) {
		if ((!(funs == nil)) && (!(xaSbGet(io, funs) == nil))) {
			return io
		} else {
			lo := xaAirLamOwner(io)
			if stringp(lo) {
				return lo
			} else {
				return io
			}
		}
	} else if ((!(funs == nil)) && (!(xaSbGet(fname, funs) == nil))) {
		return nil
	} else {
		return xaAirLamOwner(fname)
	}
}

// Assign `(xfn_lam_*, xclo_lam_*, arity)` entries in `fn-lbl-map` for lambda functions lifted by AIR lowering.
func xaAirRegLiftedLamsPfxLoop(funcs any, fnLblMap any, objpfx any, idx any) any {
	if (funcs == nil) {
		return fnLblMap
	} else {
		afn := alHead(funcs)
		fname := xaAirFnName(afn)
		if (xaSbGet(fname, fnLblMap) == nil) {
			a := xaAirVGetAttr(xaAirFnAttrs(afn), "ipa-owner")
			io := func() any { if (pairp(a) && stringp(alTail(a))) { return alTail(a) }; return nil }()
			ofid0 := func() any { if stringp(io) { return xaAirLblUserFid(io, fnLblMap) }; return nil }()
			owner := func() any {
				if (!(ofid0 == nil)) {
					return io
				} else if stringp(io) {
					return xaAirLamOwner(io)
				} else {
					return xaAirLamOwner(fname)
				}
			}()
			ofid := func() any { if (!(ofid0 == nil)) { return ofid0 }; return xaAirLblUserFid(owner, fnLblMap) }()
			flbl := xaCat3(objpfx, "xfn_lam_", alStr(idx))
			clbl := func() any { if (ofid == nil) { return xaCat3(objpfx, "xclo_lam_t_", alStr(idx)) }; return xaCat4(objpfx, "xclo_lam_f", alStr(ofid), alCat("_", alStr(idx))) }()
			arity := xaListLen(xaAirFnParams(afn))
			return xaAirRegLiftedLamsPfxLoop(
				alTail(funcs),
				xaSbPut(fname, []any{flbl, clbl, arity}, fnLblMap),
				objpfx,
				(idx + 1),
			)
		} else {
			return xaAirRegLiftedLamsPfxLoop(alTail(funcs), fnLblMap, objpfx, idx)
		}
	}
}

// Register lifted AIR lambda labels with an empty object prefix.
func xaAirRegLiftedLamsLoop(funcs any, fnLblMap any, idx any) any {
	return xaAirRegLiftedLamsPfxLoop(funcs, fnLblMap, "", idx)
}

// Emit static closure records (`xclo_lam_*`) in `.data` for lifted AIR lambda functions, and for the functions of
// `funs` given a global lambda pair (the dual-entry workers of xa-air-add-def-lbls-loop).
func xaAirEmitLamClosLoop(funcs any, fnLblMap any, topFn any, funs any, dacc any) any {
	if (funcs == nil) {
		return dacc
	} else {
		afn := alHead(funcs)
		fname := xaAirFnName(afn)
		if (((xaSbGet(fname, funs) == nil) || alTruthy(xaAirLamPairP(xaSbGetVal(fname, fnLblMap)))) &&
			(!(alEqual(fname, topFn)))) {
			hit := xaSbGet(fname, fnLblMap)
			if (hit == nil) {
				return xaAirEmitLamClosLoop(alTail(funcs), fnLblMap, topFn, funs, dacc)
			} else {
				spec := alTail(hit)
				flbl := nth(0, spec)
				clbl := nth(1, spec)
				arity := nth(2, spec)
				return xaAirEmitLamClosLoop(
					alTail(funcs),
					fnLblMap,
					topFn,
					funs,
					xaRtDataBclo(clbl, flbl, arity, dacc),
				)
			}
		} else {
			return xaAirEmitLamClosLoop(alTail(funcs), fnLblMap, topFn, funs, dacc)
		}
	}
}

// True when label entry `e` (`(fn-label clo-label arity ...)`) carries an unprefixed lambda closure label.
func xaAirLamPairP(e any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				pairp(alTail(e)),
				func() any {
					return alAnd(
						stringp(nth(1, e)),
						func() any {
							return alAnd((alLen(nth(1, e)) > 10), func() any { return stringEqAt(nth(1, e), 0, "xclo_lam_f") })
						},
					)
				},
			)
		},
	)
}

// Append static closure records for all lifted AIR lambdas onto `cmod`'s data section.
func xaAirEmitLamClos(funcs any, fnLblMap any, topFn any, cmod any) any {
	dacc := xaAirEmitLamClosLoop(funcs, fnLblMap, topFn, xaCmodXcmfuns(cmod), xaCmodXcmdata(cmod))
	return xaCmodUpd(cmod, _data, dacc)
}

// Attach a `("prof-fid" fid)` attribute to an AIR function so the x86-64 AIR backend emits `--profile` counters.
func xaAirAttachProfFidOne(afn any, funs any, topFn any) any {
	fname := xaAirFnName(afn)
	fhit := func() any { if alEqual(fname, topFn) { return nil }; return xaSbGet(fname, funs) }()
	if (fhit == nil) {
		return afn
	} else {
		return xaAirMkFn(
			xaAirFnName(afn),
			xaAirFnParams(afn),
			xaAirFnRets(afn),
			xaAirFnEffects(afn),
			xaAirFnCaps(afn),
			xaAirFnBlocks(afn),
			xaAirFnValtbl(afn),
			xaAirFnValord(afn),
			xaAirFnBlkidx(afn),
			alCons([]any{"prof-fid", alHead(alTail(fhit))}, xaAirFnAttrs(afn)),
		)
	}
}

// Attach profiling function IDs across a list of AIR functions.
func xaAirAttachProfFidsLoop(funcs any, funs any, topFn any, acc any) any {
	if (funcs == nil) {
		return reverse(acc)
	} else {
		return xaAirAttachProfFidsLoop(
			alTail(funcs),
			funs,
			topFn,
			alCons(xaAirAttachProfFidOne(alHead(funcs), funs, topFn), acc),
		)
	}
}

// Pre-intern AIR module strings, symbols, bignums and quoted vectors (one quote per `vec` label) before workers fork.
func xaAirPreinternDataLoop(items any, mod any) any {
	if (items == nil) {
		return mod
	} else {
		it := alHead(items)
		kind := nth(1, it)
		payload := nth(2, it)
		if (alEqual(kind, "string") || (alEqual(kind, "bytes") && stringp(payload))) {
			if (alLen(payload) > 0) {
				return xaAirPreinternDataLoop(alTail(items), alTail(xaCmodInternStr(payload, mod)))
			} else {
				return xaAirPreinternDataLoop(alTail(items), mod)
			}
		} else if alEqual(kind, "symbol") {
			low := stringDowncase(alStr(payload))
			if alEqual(low, "t") {
				return xaAirPreinternDataLoop(alTail(items), mod)
			} else {
				return xaAirPreinternDataLoop(alTail(items), alTail(xaCmodInternSym(low, mod)))
			}
		} else if alEqual(kind, "bigint") {
			dec := func() any { if stringp(payload) { return payload }; return alStr(payload) }()
			return xaAirPreinternDataLoop(alTail(items), alTail(xaCmodInternBig(dec, mod)))
		} else {
			return xaAirPreinternDataLoop(alTail(items), xaCmodPreregQuoteItem(it, mod))
		}
	}
}

// Compile forms through the AIR frontend, verify AIR-H, and print the textual AIR-H module (`--emit-air`).
// !caps: (!jit !io !try)
func xaEmitAirText(forms any, capsStr any, shk any, o2 any) any {
	cmod := xaAirPrepCmodOpts(forms, capsStr, shk, nil, true, o2, nil, nil, true)
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod), 0)
	lr := xaAirLLowerModCmodOpts(cmod, topFn, []any{"module", true, nil})
	if alTruthy(xaAirErrP(lr)) {
		panic(alTail(lr))
	} else {
		hmod := alTail(lr)
		vr := xaAirVerifyMod(hmod)
		if (alHead(vr) == nil) {
			panic(xaAirDrvJoinErrs(nth(1, vr), ""))
		} else {
			return xaAirPrintMod(hmod)
		}
	}
}

// Compile forms through AIR-H, H-to-L lowering, optimization, and verification, printing textual AIR-L (`--emit-air-l`).
// !caps: (!jit !io !try)
func xaEmitAirLText(forms any, capsStr any, shk any, o2 any) any {
	cmod := xaAirPrepCmodOpts(forms, capsStr, shk, nil, true, o2, nil, nil, true)
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod), 0)
	lr := xaAirLLowerModCmodOpts(cmod, topFn, []any{"module", true, nil})
	if alTruthy(xaAirErrP(lr)) {
		panic(alTail(lr))
	} else {
		lmod := xaAirOptVerifyHmod(xaCmodSandboxP(cmod), alTail(lr))
		return xaAirPrintMod(lmod)
	}
}

// Parse textual AIR-H, verify it, lower to AIR-L, verify AIR-L, and print the resulting AIR-L text.
func xaAirH2lText(src any) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		hmod := alTail(pr)
		vr1 := xaAirVerifyMod(hmod)
		if (alHead(vr1) == nil) {
			panic(xaAirDrvJoinErrs(nth(1, vr1), ""))
		} else {
			lr := xaAirH2lMod(hmod)
			if alTruthy(xaAirErrP(lr)) {
				panic(alTail(lr))
			} else {
				lmod := alTail(lr)
				vr2 := xaAirVerifyMod(lmod)
				if (alHead(vr2) == nil) {
					panic(xaAirDrvJoinErrs(nth(1, vr2), ""))
				} else {
					return xaAirPrintMod(lmod)
				}
			}
		}
	}
}

// Convenience wrapper lowering raw Alien source text directly to textual AIR-H.
func xaAirLowerSrcHText(src any) any {
	r := xaAirLowerToText("src_mod", src)
	if alTruthy(xaAirErrP(r)) {
		panic(alTail(r))
	} else {
		return alTail(r)
	}
}

// Convenience wrapper lowering raw Alien source text directly to textual AIR-L.
func xaAirLowerSrcLText(src any) any {
	r := xaAirLowerToLText("src_mod", src)
	if alTruthy(xaAirErrP(r)) {
		panic(alTail(r))
	} else {
		return alTail(r)
	}
}

// Walk newly prepended cmod .data entries (from cur down to stop-tail) and extract each emitted `xjtbl_*`
// jump table as `(jtbl-lbl slot0 slot1 ...)` preserving every slot in `.data` emission order (including duplicates)
// so `alien-ir-verify` derives exact table span from the slot manifest length.
func xaDumpAirMirExtractJtbls(cur any, stopTail any, tgts any, tseen any, acc any) any {
	if ((cur == nil) || alEq(cur, stopTail)) {
		return acc
	} else {
		it := alHead(cur)
		op := func() any { if (pairp(it) && numberp(alHead(it))) { return alHead(it) }; return -1 }()
		if ((op == 47) && pairp(alTail(it)) && stringp(nth(1, it))) {
			tgt := nth(1, it)
			return xaDumpAirMirExtractJtbls(alTail(cur), stopTail, alCons(tgt, tgts), tseen, acc)
		} else if ((op == 0) &&
			pairp(alTail(it)) &&
			stringp(nth(1, it)) &&
			alTruthy(func() any {
				s := nth(1, it)
				return ((alLen(s) >= 6) && alEqual(alSub(s, 0, 6), "xjtbl_"))
			}())) {
			return xaDumpAirMirExtractJtbls(
				alTail(cur),
				stopTail,
				nil,
				map[any]any{},
				alCons(alCons(nth(1, it), tgts), acc),
			)
		} else {
			return xaDumpAirMirExtractJtbls(alTail(cur), stopTail, nil, map[any]any{}, acc)
		}
	}
}

// Serialize a list of escaped string labels as space-separated S-expression elements, closing with `)`.
func xaDumpAirMirJtblStrs(xs any, acc any) any {
	if (xs == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		return xaDumpAirMirJtblStrs(alTail(xs), alCons(xaIrSexpEsc(alHead(xs)), alCons(" ", acc)))
	}
}

// Serialize extracted jump-table entries `((jtbl-lbl tgt ...) ...)` for one MIR function entry.
func xaDumpAirMirJtblsSexpLoop(jtbls any, acc any) any {
	if (jtbls == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		jt := alHead(jtbls)
		item := xaCat3("(", xaIrSexpEsc(alHead(jt)), xaDumpAirMirJtblStrs(alTail(jt), nil))
		return xaDumpAirMirJtblsSexpLoop(
			alTail(jtbls),
			alCons(item, func() any { if (alTail(acc) == nil) { return acc }; return alCons(" ", acc) }()),
		)
	}
}

// Serialize a function's emitted jump-table target lists (`nil` when none) for `(xa-air-mir-dump ...)`.
func xaDumpAirMirJtblsSexp(jtbls any) any {
	if (jtbls == nil) {
		return "nil"
	} else {
		return xaDumpAirMirJtblsSexpLoop(jtbls, []any{"("})
	}
}

// Dump AIR-H, AIR-L, and AIR-lowered x86-64 MIR for external machine verification (alien-ir-verify --file).
// Format:
//   (xa-air-mir-dump <mode-str> <air-h-mod> <air-l-mod> ((<fn-lbl> <n-gc-slots> <tot-bytes> <noguard-p> <insts> <jtbls>) ...))
func xaDumpAirMirFnsLoop(funcs any, fnLblMap any, dataMap any, cmod any, facts any, ipra any, acc any) any {
	if (funcs == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		afn := alHead(funcs)
		oldData := xaCmodXcmdata(cmod)
		res := func() any {
			if (facts == nil) {
				return xaBeX64CompileFnOpts(afn, fnLblMap, dataMap, cmod, nil, true)
			} else {
				return xaBeX64CompileFnWithFactsIpra(
					afn,
					fnLblMap,
					dataMap,
					cmod,
					nil,
					true,
					nth(0, facts),
					nth(1, facts),
					nth(2, facts),
					nth(3, facts),
					func() any { if (ipra == nil) { return nil }; return alAt(ipra, 1) }(),
				)
			}
		}()
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newCmod := nth(1, payload)
			meta := nth(2, payload)
			nGcSlots := nth(1, meta)
			totBytes := nth(2, meta)
			noguardP := xaAirVHasAttrP(xaAirFnAttrs(afn), "noguard")
			opt := xaPeepholeForMod(xaBeX64IpraAlign(ipra, afn, irList), newCmod)
			ninsts := xaNormInsts(opt)
			flbl := xaBeX64FnLbl(xaAirFnName(afn), fnLblMap)
			jtbls := xaDumpAirMirExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}, nil)
			entry := xaCat5(
				xaCat5("(", xaIrSexpEsc(flbl), " ", alStr(nGcSlots), " "),
				alStr(totBytes),
				func() any { if alTruthy(noguardP) { return " t\n" }; return " nil\n" }(),
				xaIrSexpList(ninsts),
				xaCat4(
					" ",
					xaDumpAirMirJtblsSexp(jtbls),
					xaBeX64Tier2DumpEvData(afn, ninsts, xaCmodXcmdata(newCmod)),
					")\n",
				),
			)
			return xaDumpAirMirFnsLoop(
				alTail(funcs),
				fnLblMap,
				dataMap,
				newCmod,
				facts,
				xaBeX64IpraRecord(ipra, afn, irList),
				alCons(entry, acc),
			)
		}
	}
}

// Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, returning chunk strings for streaming output.
// !caps: (!jit !io !try)
func xaDumpAirMirSexpChunks(forms any, m4bP any, o2 any) any {
	cmod0 := func() any { if alTruthy(m4bP) { return xaAirPrepCmodOpts(forms, "all", true, nil, true, o2, nil, nil, true) }; return xaAirPrepCmod(forms, "all", nil, nil, true, o2, nil, nil) }()
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	modData := xaAirModData(hmod)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	lmod0 := xaAirOptCompileHmod(nil, hmod)
	lfuncs0 := xaAirModFuncs(lmod0)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs0, fnLblMap0, 0)
	cmod0b := xaAirEmitLamClos(lfuncs0, fnLblMap, topFn, cmod0)
	lmod := func() any {
		if (alTruthy(m4bP) &&
			(xaCmodSandboxP(cmod0b) == nil) &&
			(!(alTruthy(xaAirM4bModUsesJitP(lmod0, xaAirRtCollectBcloRefs(lmod0, cmod0b)))))) {
			return xaAirOptNoSb2Mod(lmod0)
		} else {
			return lmod0
		}
	}()
	lfuncs := xaAirModFuncs(lmod)
	sh := xaAirPrintMod(hmod)
	sl := xaAirPrintMod(lmod)
	productionP := alAnd(m4bP, func() any { return o2 })
	target := xaAirRaTargetX64()
	nhr := func() any { if alTruthy(productionP) { return xaBeX64MkNhrCtx(lfuncs, target) }; return nil }()
	facts := func() any { if alTruthy(productionP) { return []any{target, xaBeX64ComputeSvLbls(lfuncs, fnLblMap), xaBeX64ComputeNogcFns(lfuncs), nhr} }; return nil }()
	smir := xaDumpAirMirFnsLoop(
		lfuncs,
		fnLblMap,
		dataMap,
		cmod0b,
		facts,
		func() any { if alTruthy(productionP) { return xaBeX64IpraInit(lfuncs, nhr) }; return nil }(),
		alCons("(\n", nil),
	)
	modeStr := func() any {
		if alTruthy(m4bP) {
			if alTruthy(o2) {
				return "\"air-m4b-o2\""
			} else {
				return "\"air-m4b\""
			}
		} else if alTruthy(o2) {
			return "\"air-o2\""
		} else {
			return "\"air\""
		}
	}()
	return []any{
		xaCat5("(", xaBeX64MirDumpRoot(), " ", modeStr, "\n"),
		sh,
		"\n",
		sl,
		"\n",
		smir,
		xaBeX64MirDumpRtAir(lmod),
		")\n",
	}
}

// Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, serializing into one S-expression string.
// !caps: (!jit !io !try)
func xaDumpAirMirSexpCore(forms any, m4bP any, o2 any) any {
	cs := xaDumpAirMirSexpChunks(forms, m4bP, o2)
	return xaCat5(
		xaCat3(nth(0, cs), nth(1, cs), nth(2, cs)),
		nth(3, cs),
		nth(4, cs),
		nth(5, cs),
		alCat(nth(6, cs), nth(7, cs)),
	)
}

// Dump default `-O1` AIR-H/AIR-L/MIR verification S-expressions to `out-path` (used by `alien-ir-verify`).
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirMirTo(forms any, outPath any) any {
	return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, nil, nil))
}

// Dump `-O2` AIR-H/AIR-L/MIR verification S-expressions to `out-path` for independent `-O2` auditing.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirMirO2To(forms any, outPath any) any {
	return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, nil, true))
}

// Dump M4b-enabled AIR-H/AIR-L/MIR verification S-expressions to `out-path` for M4b backend checks.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirM4bMirTo(forms any, outPath any) any {
	return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, true, nil))
}

// Dump the shaken M4b -O2 path for independent production AIR/MIR checks.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirM4bMirO2To(forms any, outPath any) any {
	return xaDumpAirA64Write(outPath, xaDumpAirMirSexpChunks(forms, true, true))
}

// Format one symbolic AArch64 MIR instruction tuple as a single-line S-expression.
func xaDumpAirA64Inst(ins any) any {
	op := alHead(ins)
	args := alTail(ins)
	if (args == nil) {
		return xaCat3("(", alStr(op), ")\n")
	} else {
		return xaIrSexpArgsLoop(args, alCons(alStr(op), alCons("(", nil)))
	}
}

// Serialize a list of symbolic AArch64 MIR instructions into an S-expression list body.
func xaDumpAirA64InstsLoop(insts any, acc any) any {
	if (insts == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		return xaDumpAirA64InstsLoop(alTail(insts), alCons(xaDumpAirA64Inst(alHead(insts)), acc))
	}
}

// Serialize a symbolic AArch64 MIR instruction sequence as a parenthesized S-expression list.
func xaDumpAirA64Insts(insts any) any {
	if (insts == nil) {
		return "()"
	} else {
		return xaDumpAirA64InstsLoop(insts, alCons("(\n", nil))
	}
}

// Compile each AIR-L function to symbolic AArch64 MIR (with module no-heap-regs facts `nhr`, nil to disable) and
// serialize `(fn-lbl n-gc tot-bytes noguard insts jtbls)`.
func xaDumpAirA64FnsLoop(funcs any, fnLblMap any, dataMap any, cmod any, target any, svM any, nhr any, acc any) any {
	if (funcs == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		afn := alHead(funcs)
		oldData := xaCmodXcmdata(cmod)
		res := xaBeA64CompileFnWithTgtSvNhr(afn, fnLblMap, dataMap, cmod, nil, true, target, svM, nhr)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newCmod := nth(1, payload)
			meta := nth(2, payload)
			nGcSlots := nth(1, meta)
			totBytes := nth(2, meta)
			noguardP := xaAirVHasAttrP(xaAirFnAttrs(afn), "noguard")
			flbl := xaBeA64FnLbl(xaAirFnName(afn), fnLblMap)
			jtbls := xaDumpAirMirExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}, nil)
			entry := xaCat5(
				xaCat5("(", xaIrSexpEsc(flbl), " ", alStr(nGcSlots), " "),
				alStr(totBytes),
				func() any { if alTruthy(noguardP) { return " t\n" }; return " nil\n" }(),
				xaDumpAirA64Insts(irList),
				xaCat4(
					" ",
					xaDumpAirMirJtblsSexp(jtbls),
					xaBeA64MirDumpEvData(afn, irList, xaCmodXcmdata(newCmod)),
					")\n",
				),
			)
			return xaDumpAirA64FnsLoop(
				alTail(funcs),
				fnLblMap,
				dataMap,
				newCmod,
				target,
				svM,
				nhr,
				alCons(entry, acc),
			)
		}
	}
}

// Evidence-bound variant of xa-dump-air-a64-fns-loop for a `-v2` dump with AIR-L: each function is compiled with
// xa-be-a64-compile-fn-ev, so its entry carries the `csp-v1` binding to the compiled AIR-L function; returns
// `(entry-texts-reversed . compiled-fns)`, the compiled functions in order for the dump's AIR-L section.
func xaDumpAirA64FnsEvLoop(funcs any, fnLblMap any, dataMap any, cmod any, target any, svM any, nhr any, acc any, fns any) any {
	if (funcs == nil) {
		return alCons(acc, reverse(fns))
	} else {
		afn := alHead(funcs)
		oldData := xaCmodXcmdata(cmod)
		res := xaBeA64CompileFnEv(afn, fnLblMap, dataMap, cmod, target, svM, nhr)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newCmod := nth(1, payload)
			flbl := xaBeA64FnLbl(xaAirFnName(afn), fnLblMap)
			jtbls := xaDumpAirMirExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}, nil)
			entry := xaCat5(
				xaCat5("(", xaIrSexpEsc(flbl), " ", alStr(nth(1, nth(2, payload))), " "),
				alStr(nth(2, nth(2, payload))),
				func() any { if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(afn), "noguard")) { return " t\n" }; return " nil\n" }(),
				xaDumpAirA64Insts(irList),
				xaCat4(" ", xaDumpAirMirJtblsSexp(jtbls), nth(3, payload), ")\n"),
			)
			return xaDumpAirA64FnsEvLoop(
				alTail(funcs),
				fnLblMap,
				dataMap,
				newCmod,
				target,
				svM,
				nhr,
				alCons(entry, acc),
				alCons(nth(4, payload), fns),
			)
		}
	}
}

// Lower and optimize a module through AIR-H, AIR-L, and AArch64 MIR, serializing all three stages into one
// `(xa-air-a64-mir-dump-v2 <mode> <air-h> <air-l> <mir-fns>)` S-expression for `alien-ir-verify`, returned as its text
// chunks in order (a large module's dump exceeds the single-string limit; xa-dump-air-a64-write writes the chunks).
// !caps: (!jit !io !try)
func xaDumpAirA64MirSexpCore(forms any, o2 any) any {
	cmod0 := xaAirPrepCmodOpts(forms, "all", true, nil, true, o2, nil, nil, true)
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	modData := xaAirModData(hmod)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	lmod := xaAirOptCompileHmod(nil, hmod)
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
	cmod0b := xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0)
	svM := xaBeA64ComputeSvLbls(lfuncs, fnLblMap)
	sh := xaAirPrintMod(hmod)
	er := xaDumpAirA64FnsEvLoop(
		lfuncs,
		fnLblMap,
		dataMap,
		cmod0b,
		xaAirRaTargetA64(),
		svM,
		xaBeA64UserNhrFns(lfuncs, cmod0b),
		nil,
		nil,
	)
	sl := xaAirPrintMod(xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), alTail(er), xaAirModAttrs(lmod)))
	modeStr := func() any { if alTruthy(o2) { return "\"a64-o2\"" }; return "\"a64\"" }()
	return alCons(xaCat5("(", xaBeA64MirDumpRoot(), " ", modeStr, "\n"), alCons(sh, alCons("\n", alCons(sl, alCons("\n(\n", reverse(alCons("))\n", alHead(er))))))))
}

// Write the dump text chunks `chunks` to `out-path` in order.
// !caps: (!fs-rw !io !try)
func xaDumpAirA64Write(outPath any, chunks any) any {
	_w := writeFile(outPath, "")
	return xaDumpAirA64Append(outPath, chunks)
}

// Append each chunk of `chunks` to `out-path`, returning "OK".
// !caps: (!fs-rw !io !try)
func xaDumpAirA64Append(outPath any, chunks any) any {
	if (chunks == nil) {
		return "OK"
	} else {
		_a := appendFile(outPath, alHead(chunks))
		return xaDumpAirA64Append(outPath, alTail(chunks))
	}
}

// Dump default `-O1` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` (used by `alien-ir-verify --arch aarch64`).
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirA64MirTo(forms any, outPath any) any {
	return xaDumpAirA64Write(outPath, xaDumpAirA64MirSexpCore(forms, nil))
}

// Dump `-O2` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` for independent AArch64 `-O2` auditing.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirA64MirO2To(forms any, outPath any) any {
	return xaDumpAirA64Write(outPath, xaDumpAirA64MirSexpCore(forms, true))
}

// Build a direct `(name -> (name nil arity))` label map for a Typed Alien-S routine list.
func xaDumpAirA64SLbls(routines any, m any) any {
	if (routines == nil) {
		return m
	} else {
		hdr := xaAirRtParseRoutineHdr(alHead(routines))
		nm := nth(0, hdr)
		arity := xaListLen(nth(1, hdr))
		return xaDumpAirA64SLbls(alTail(routines), xaSbPut(nm, []any{nm, nil, arity}, m))
	}
}

// Expand, lower, optimize, AIR-verify (Layer-0 privileged leaves), and dump a Typed Alien-S module's AArch64 MIR.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirA64SMirTo(sForms any, outPath any) any {
	routines := xaAirRtSExpandMod(sForms)
	m0 := xaAirRtLowerMod("alien_s_a64", routines, "aarch64")
	opt := xaAirOptLMod(m0)
	lmod := func() any { if alTruthy(xaAirErrP(opt)) { return func() any { panic(alTail(opt)) }() }; return alTail(opt) }()
	vr := xaAirVerifyModOpts(lmod, true)
	_chk := func() any { if (alHead(vr) == nil) { return func() any { panic(xaAirDrvJoinErrs(nth(1, vr), "")) }() }; return true }()
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaDumpAirA64SLbls(routines, map[any]any{})
	smir := xaDumpAirA64FnsLoop(
		lfuncs,
		fnLblMap,
		map[any]any{},
		xaCmodNew(),
		xaAirRaTargetA64(),
		nil,
		nil,
		alCons("(\n", nil),
	)
	src := xaCat3(xaBeA64MirDumpHead("a64-alien-s", nil, lmod), smir, ")\n")
	_ = writeFile(outPath, src)
	return "OK"
}

// AIR-L fixture typing each reserved W13-D op once, plus a reserved trailing clause, attr key or function attribute
// selected by `variant` (0: clean, 3: mistyped `v.sdot`, others: see `xa-w13-st-fn-attrs` / `xa-w13-st-ret-line`).
func xaW13StSrc(variant any) any {
	return alCat("(air-module w13st (attrs privileged)\n", "  (func w13_ops ((p ptr) (h i64) (x f32)) -> (i64)\n", "    (attrs (effects read write) noguard", xaW13StFnAttrs(variant), ")\n", "    (block b0 ((p ptr) (h i64) (x f32))\n", "      (= (acc (vec i32 4)) (v.load (type (vec i32 4)) p (i 0)))\n", "      (= (a (vec i16 8)) (v.load (type (vec i16 8)) p (i 16)))\n", "      (= (b (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n", func() any { if (variant == 3) { return "      (= (d (vec i32 4)) (v.sdot acc a b))\n" }; return "      (= (d (vec i32 4)) (v.sdot acc a a))\n" }(), "      (= (w (vec f32 4)) (v.f16.widen a (i 1)))\n", "      (= (n (vec i16 8)) (v.f16.narrow w w))\n", "      (v.store (type (vec i32 4)) p (i 48) d)\n", "      (v.store (type (vec i16 8)) p (i 64) n)\n", "      (= (s f32) (l.f16.widen h))\n", "      (= (r i64) (l.f16.narrow s)", xaW13StRetLine(variant), ")\n", "      (ret r))))\n")
}

// Reserved function attribute appended to the fixture's `(attrs ...)` (2: `h-final`, 6: `(h-final)`, 7: `fpre`,
// 8: `wproof-body`), else none.
func xaW13StFnAttrs(variant any) any {
	if (variant == 2) {
		return " h-final"
	} else if (variant == 6) {
		return " (h-final)"
	} else if (variant == 7) {
		return " fpre"
	} else if (variant == 8) {
		return " wproof-body"
	} else {
		return ""
	}
}

// Reserved trailing clause on the `l.f16.narrow` line (1: `(abi ...)`, 4: `(attr wproof (1))`, 5: `(attr fma3 t)`).
func xaW13StRetLine(variant any) any {
	if (variant == 1) {
		return " (abi (raw-mv))"
	} else if (variant == 4) {
		return " (attr wproof (1))"
	} else if (variant == 5) {
		return " (attr fma3 t)"
	} else {
		return ""
	}
}

// Failing labels of the reserved-input fixtures `cases` (`(variant needle label)`) that parse or miss `needle`.
func xaW13StRejectChecks(cases any, bad any) any {
	if (cases == nil) {
		return bad
	} else {
		c := alHead(cases)
		p := xaAirParseStr(xaW13StSrc(nth(0, c)))
		return xaW13StRejectChecks(
			alTail(cases),
			func() any { if (alTruthy(xaAirErrP(p)) && alTruthy(xaW13StHasP(alStr(alTail(p)), nth(1, c)))) { return bad }; return alCons(nth(2, c), bad) }(),
		)
	}
}

// Failing check labels of the W13-0 op table, fact schema, reserved parser clauses and verifier typing, onto `bad`.
func xaW13StAirChecks(bad any) any {
	ops := []any{
		alCons("v.sdot", 3),
		alCons("v.f16.widen", 2),
		alCons("v.f16.narrow", 2),
		alCons("l.f16.widen", 1),
		alCons("l.f16.narrow", 1),
	}
	b0 := func() any { if alTruthy(xaW13StOpsOkP(ops)) { return bad }; return alCons(alSym("op-table"), bad) }()
	good := []any{
		[]any{"len-lin", 3},
		[]any{"len-lin", -4, []any{2, "n"}, []any{1, "m"}},
		[]any{"shape", "pt"},
	}
	badf := []any{
		[]any{"len-lin", -1},
		[]any{"len-lin", 1099511627776},
		[]any{"len-lin", 0, []any{0, "n"}},
		[]any{"len-lin", 0, []any{1, "a"}, []any{1, "b"}, []any{1, "c"}, []any{1, "d"}, []any{1, "e"}},
		[]any{"shape", ""},
	}
	b1 := func() any { if (alTruthy(xaW13StAllP(good, true)) && alTruthy(xaW13StAllP(badf, nil))) { return b0 }; return alCons(alSym("fact-schema"), b0) }()
	b2 := func() any {
		if (alTruthy(xaAirFactDynP([]any{"shape", "pt"})) &&
			(!(alTruthy(xaAirFactDynP([]any{"len-lin", 3})))) &&
			alTruthy(xaAirFactPeerP([]any{"len-lin", 0, []any{1, "n"}})) &&
			(!(alTruthy(xaAirFactPeerP([]any{"len-lin", 3}))))) {
			return b1
		} else {
			return alCons(alSym("fact-dyn-peer"), b1)
		}
	}()
	p0 := xaAirParseStr(xaW13StSrc(0))
	b3 := func() any { if (alTruthy(alHead(p0)) && alTruthy(alHead(xaAirVerifyModOpts(alTail(p0), true)))) { return b2 }; return alCons(alSym("clean-fixture"), b2) }()
	b5 := xaW13StRejectChecks(
		[]any{
			[]any{1, "reserved (abi ...) clause", alSym("abi-clause")},
			[]any{2, "reserved (h-final ...) clause", alSym("h-final")},
			[]any{4, "reserved attr key wproof", alSym("attr-wproof")},
			[]any{5, "reserved attr key fma3", alSym("attr-fma3")},
			[]any{6, "reserved (h-final ...) clause", alSym("h-final-list")},
			[]any{7, "reserved (fpre ...) clause", alSym("fpre-atom")},
			[]any{8, "reserved (wproof-body ...) clause", alSym("wproof-body-atom")},
		},
		b3,
	)
	p3 := xaAirParseStr(xaW13StSrc(3))
	if (alTruthy(alHead(p3)) && (!(alTruthy(alHead(xaAirVerifyModOpts(alTail(p3), true)))))) {
		return b5
	} else {
		return alCons(alSym("sdot-typing"), b5)
	}
}

// True when every reserved op of `ops` has its op-table arity.
func xaW13StOpsOkP(ops any) any {
	if (ops == nil) {
		return true
	} else if alTruthy(func() any {
		oi := xaAirOpInfo(alHead(alHead(ops)))
		return (pairp(oi) && alEqual(nth(2, oi), alTail(alHead(ops))))
	}()) {
		return xaW13StOpsOkP(alTail(ops))
	} else {
		return nil
	}
}

// True when every fact of `fs` has validity `want`.
func xaW13StAllP(fs any, want any) any {
	if (fs == nil) {
		return true
	} else if alEq((!(xaAirFactValidP(alHead(fs)) == nil)), want) {
		return xaW13StAllP(alTail(fs), want)
	} else {
		return nil
	}
}

// True when `s` contains `needle`.
func xaW13StHasP(s string, needle string) bool {
	return (stringFind(s, needle, 0) >= 0)
}

// True when thunk `f` raises an error whose text contains `needle` (the fail-closed backend and encoder stubs).
// !caps: (!try)
func xaW13StRaisesP(f any, needle string) any {
	r := xaTry(f)
	return alAnd(
		(!(alEq(alAt(r, 0), alSym("ok")))),
		func() any {
			return xaW13StHasP(alStr(alAt(r, 1)), needle)
		},
	)
}

// Checks that the W13-D instruction shapes reach the size table, encoder and GAS printer.
func xaW13StMirFormsP(forms any) any {
	if (forms == nil) {
		return true
	} else {
		ins := alHead(forms)
		return alAnd(
			(xaBeX64ChkOneInst(ins, 0, nil) == nil),
			func() any {
				return alAnd(
					(xaInstSize(ins, 0) > 0),
					func() any {
						return alAnd(
							pairp(xaEncInstRaw(ins, 0, map[any]any{}, nil)),
							func() any {
								return alAnd((alLen(xaGasInst(ins)) > 0), func() any { return xaW13StMirFormsP(alTail(forms)) })
							},
						)
					},
				)
			},
		)
	}
}

// Check MIR integration and ABI layouts; lowered FP16 and signed dot are covered by the end-to-end fixture.
// !caps: (!io !try)
func xaW13StBeChecks(bad any) any {
	b2 := func() any {
		if (alEqual(xaOpId("vfnmadd231sd-xxx"), 215) &&
			alEqual(xaOpId("pmaddwd-xx"), 217) &&
			alEqual(xaOpId("shufps-xxi"), 221) &&
			alEqual(xaOpId("cmpps-xxi"), 223) &&
			alEqual(xaOpId("vcvtps2ph-xxi"), 226)) {
			return bad
		} else {
			return alCons(alSym("mir-names"), bad)
		}
	}()
	forms := []any{
		[]any{215, 15, 8, 2},
		[]any{216, 2, 9, 12},
		[]any{217, 10, 1},
		[]any{218, 11, 3},
		[]any{219, 2, 12},
		[]any{220, 13, 8},
		[]any{221, 0, 15, 221},
		[]any{222, 15, 14},
		[]any{223, 8, 9, 3},
		[]any{224, 9, 15},
		[]any{225, 10, 2},
		[]any{226, 15, 8, 0},
	}
	b3 := func() any {
		if (alTruthy(xaW13StMirFormsP(forms)) &&
			pairp(xaBeX64ChkOneInst([]any{215, 0, 1}, 0, nil)) &&
			pairp(xaBeX64ChkOneInst([]any{217, 0, 16}, 0, nil)) &&
			pairp(xaBeX64ChkOneInst([]any{220, 0, 256}, 0, nil)) &&
			pairp(xaBeX64ChkOneInst([]any{221, 0, 1, -1}, 0, nil)) &&
			pairp(xaBeX64ChkOneInst([]any{223, 0, 1, 3, 4}, 0, nil)) &&
			pairp(xaBeX64ChkOneInst(alCons(225, alCons(0, 1)), 0, nil)) &&
			pairp(xaBeX64ChkOneInst([]any{226, 0, 1, 1}, 0, nil)) &&
			pairp(xaBeX64ChkOneInst([]any{999, 0, 1}, 0, nil))) {
			return b2
		} else {
			return alCons(alSym("mir-shapes"), b2)
		}
	}()
	b4 := func() any {
		if (alTruthy(xaW13StRaisesP(
				func() any {
					return xaInstSize([]any{999, 0, 1}, 0)
				},
				"Unknown x86-64 MIR opcode: 999",
			)) &&
			alTruthy(xaW13StRaisesP(
				func() any {
					return xaEncInstRaw([]any{999, 0, 1, 0}, 0, map[any]any{}, nil)
				},
				"Unknown x86-64 MIR opcode",
			)) &&
			alTruthy(xaW13StRaisesP(
				func() any {
					return xaEncInstRaw([]any{146, 0, 1}, 0, map[any]any{}, nil)
				},
				"Unknown x86-64 MIR opcode",
			)) &&
			alTruthy(xaW13StRaisesP(
				func() any {
					return xaEncInstRaw([]any{-1, 0}, 0, map[any]any{}, nil)
				},
				"Unknown x86-64 MIR opcode",
			)) &&
			alTruthy(xaW13StRaisesP(
				func() any {
					return xaGasInst([]any{999, 0, 1, 2})
				},
				"Unknown x86-64 MIR opcode",
			)) &&
			(xaInstSize([]any{66, 1}, 0) == 3) &&
			(xaEncChunksLen(xaEncInstRaw([]any{66, 1}, 0, map[any]any{}, nil), 0) == 3) &&
			alEqual(xaGasInst([]any{37, 1, 2}), "  imul rcx, rdx\n")) {
			return b3
		} else {
			return alCons(alSym("mir-unknown"), b3)
		}
	}()
	return xaW13StHookChecks(xaW13StLayoutChecks(b4))
}

// Failing check labels of the legacy argument and result layouts (GPR, FP and SIMD overflow, mixed order) onto `bad`.
func xaW13StLayoutChecks(bad any) any {
	a64 := xaAirRaTargetA64()
	x64 := xaAirRaTargetX64()
	reps := []any{
		"val",
		"f64",
		"i64",
		"simd",
		"f64",
		"f64",
		"f64",
		"f64",
		"f64",
		"f64",
		"simd",
		"f64",
		"val",
		"val",
		"val",
		"val",
		"val",
		"val",
		"val",
	}
	la := xaAirIntArgLayout(a64, alSym("legacy"), reps, []any{"val", "f64", "i64"})
	lx := xaAirIntArgLayout(
		x64,
		alSym("raw-f64-v2"),
		reps,
		[]any{"val", "val", "val", "val", "val", "f64"},
	)
	ok := alAnd(
		alEqual(xaAirIntArgSlot(la, 0), []any{alSym("gpr"), 0}),
		func() any {
			return alAnd(
				alEqual(xaAirIntArgSlot(la, 1), []any{alSym("fp"), "d0"}),
				func() any {
					return alAnd(
						alEqual(xaAirIntArgSlot(la, 3), []any{alSym("fp"), "d1"}),
						func() any {
							return alAnd(
								alEqual(xaAirIntArgSlot(la, 9), []any{alSym("fp"), "d7"}),
								func() any {
									return alAnd(
										alEqual(xaAirIntArgSlot(la, 10), []any{alSym("extra"), 0, alSym("simd")}),
										func() any {
											return alAnd(
												alEqual(xaAirIntArgSlot(la, 11), []any{alSym("extra"), 2, alSym("fp")}),
												func() any {
													return alAnd(
														alEqual(xaAirIntArgSlot(la, 17), []any{alSym("gpr"), 7}),
														func() any {
															return alAnd(
																alEqual(xaAirIntArgSlot(la, 18), []any{alSym("extra"), 3, alSym("gpr")}),
																func() any {
																	return alAnd(
																		alEqual(xaAirIntArgSlot(lx, 16), []any{alSym("extra"), 3, alSym("gpr")}),
																		func() any {
																			return alAnd(
																				alEqual(xaAirIntArgSlot(lx, 18), []any{alSym("extra"), 5, alSym("gpr")}),
																				func() any {
																					return alAnd(
																						alEqual(xaAirIntRetSlot(la, 1), []any{alSym("fp"), "d0"}),
																						func() any {
																							return alAnd(
																								alEqual(xaAirIntRetSlot(la, 2), []any{alSym("gpr"), "x1"}),
																								func() any {
																									return alAnd(
																										alEqual(xaAirIntRetSlot(lx, 4), []any{alSym("mv-root"), 0}),
																										func() any {
																											return alAnd(
																												alEqual(xaAirIntRetSlot(lx, 5), []any{alSym("fp"), "xmm0"}),
																												func() any {
																													return alAnd(
																														xaAirIntFpArgRegP(nil, 7),
																														func() any {
																															return alAnd(
																																(!(alTruthy(xaAirIntFpArgRegP(nil, 8)))),
																																func() any {
																																	return alAnd(
																																		xaAirIntFpArgRegP(la, 7),
																																		func() any {
																																			return ((!(alTruthy(xaAirIntFpRetRegP(la, 8)))) && (xaAirIntCallLayout(nil, a64) == nil))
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
	if alTruthy(ok) {
		return bad
	} else {
		return alCons(alSym("legacy-layout"), bad)
	}
}

// Failing check labels of the R1 hook plumbing (function and terminator layouts, the Win64 FP bound, frame Tier-2
// slots, the `--fp-contract` cmod record and the XAO descriptor / stale-record hooks) onto `bad`.
// !caps: (!io !try)
func xaW13StHookChecks(bad any) any {
	a64 := xaAirRaTargetA64()
	fn := alHead(xaAirModFuncs(alTail(xaAirParseStr(xaW13StSrc(0)))))
	fl := xaAirIntFnLayout(fn, a64)
	w7 := xaAirIntArgLayout(
		xaAirRaTargetWin64(),
		alSym("legacy"),
		[]any{"f64", "f64", "f64", "f64", "f64", "f64", "f64"},
		nil,
	)
	fr26 := xaAirListToVec(alCons(alSym("x64-frame"), xaW13StNils(25, nil)))
	frs := xaBeX64FrWithScratch(fr26, xaAirRaTargetX64())
	ok := (alEqual(xaAirIntArgSlot(fl, 0), []any{alSym("gpr"), 0}) &&
		alEqual(xaAirIntArgSlot(fl, 2), []any{alSym("fp"), "d0"}) &&
		alEqual(xaAirIntRetSlot(fl, 0), []any{alSym("gpr"), "x0"}) &&
		(xaAirIntFnLayout(fn, nil) == nil) &&
		alEq(xaAirIntTermLayout(nil, "ret", fl, a64), fl) &&
		(xaAirIntTermLayout(nil, "tailcall.rt", fl, a64) == nil) &&
		alEqual(xaAirIntArgSlot(w7, 5), []any{alSym("fp"), "xmm5"}) &&
		alEqual(xaAirIntArgSlot(w7, 6), []any{alSym("extra"), 0, alSym("fp")}) &&
		(xaBeX64FrTier2OutBytes(fr26) == 0) &&
		(alLen(frs) == 29) &&
		(alVecRef(frs, 27) == 0) &&
		(xaBeA64FrTier2OutBytes(fr26) == 0) &&
		alEqual(xaCmodFpContractKey(xaXaoCmodFpContract(xaCmodNew())), "") &&
		alEqual(xaNthSafe(11, xaXaoCflagsPut11([]any{1, 2}, 0, "fp-contract=fast", nil)), "fp-contract=fast") &&
		alEqual(xaXaoAbiDescEmit(nil, nil, true, "obj"), "obj") &&
		alEqual(xaXaoAbiEntryStaleRebuild([]any{1, 2}), []any{1, 2}))
	return xaW13StCflagsChecks(func() any { if alTruthy(ok) { return bad }; return alCons(alSym("hook-plumbing"), bad) }())
}

// Failing check label when a `cflags` rebuilder (declared return counts, pending contracts, type-check, multi-target,
// strict-drop or ACR preemption slots) drops slot 10 (`acr-preempt`) or slot 11 (`fp-contract=fast`), or grows a default flag list, onto `bad`.
func xaW13StCflagsChecks(bad any) any {
	fk := "fp-contract=fast"
	cf := xaXaoCflagsPut11(nil, 0, fk, nil)
	mf := xaCmodSetCflags(xaCmodNew(), cf)
	ma := xaCmodWithAcrPreempt(xaCmodNew())
	ok := alAnd(
		alEqual(xaCmodFpContractKey(xaScanRecordDeclaredRetcnt("f", true, alSym("f64"), mf)), fk),
		func() any {
			return alAnd(
				alEqual(xaCmodFpContractKey(xaScanRecordPendingContract("f", []any{nil, nil}, mf)), fk),
				func() any {
					return alAnd(
						xaCmodAcrPreemptP(xaScanRecordDeclaredRetcnt("f", true, alSym("f64"), ma)),
						func() any {
							return alAnd(
								xaCmodAcrPreemptP(xaScanRecordPendingContract("f", []any{nil, nil}, ma)),
								func() any {
									return (alEqual(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsWithTc(cf, true, nil))), fk) &&
										alEqual(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsWithTc(cf, nil, true))), fk) &&
										alEqual(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsWithMt(cf, []any{nil}))), fk) &&
										alEqual(xaCmodFpContractKey(xaCmodSetCflags(mf, xaCflagsDropStrict(cf))), fk) &&
										alEqual(xaCmodFpContractKey(xaCmodWithAcrPreempt(mf)), fk) &&
										(xaListLen(xaCflagsWithTc(nil, true, nil)) == 7) &&
										(xaListLen(xaCflagsDropStrict([]any{1, 2})) == 8))
								},
							)
						},
					)
				},
			)
		},
	)
	if alTruthy(ok) {
		return bad
	} else {
		return alCons(alSym("cflags-slot11"), bad)
	}
}

// `acc` with `n` nil elements prepended.
func xaW13StNils(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaW13StNils(alWrap((n - 1)), alCons(nil, acc))
	}
}

// W13 scaffolding selftest: check AIR typing, fail-closed parsing, x86-64 MIR
// opcode integration, unknown-opcode rejection, and legacy ABI layout conventions.
// Returns t or raises with the failing labels.
// !caps: (!io !try)
func xaW13ScaffoldSelftest() any {
	bad := xaW13StBeChecks(xaW13StAirChecks(nil))
	if (bad == nil) {
		return true
	} else {
		panic(alCat("W13-0 scaffold selftest failed: ", formatSexp(reverse(bad))))
	}
}

// Push every element of `xs` onto `stk` without reversing (order-independent reachability walk).
// local
func xaAirShakePushAll(xs any, stk any) any {
	if pairp(xs) {
		return xaAirShakePushAll(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return stk
	}
}

// Push `case` clause bodies onto `stk`, skipping datum keys.
// local
func xaAirShakePushCase(cls any, stk any) any {
	if pairp(cls) {
		cl := alHead(cls)
		return xaAirShakePushCase(
			alTail(cls),
			func() any { if pairp(cl) { return xaAirShakePushAll(alTail(cl), stk) }; return stk }(),
		)
	} else {
		return stk
	}
}

// Push `cond` clause forms onto `stk`.
// local
func xaAirShakePushCond(cls any, stk any) any {
	if pairp(cls) {
		cl := alHead(cls)
		return xaAirShakePushCond(
			alTail(cls),
			func() any { if pairp(cl) { return xaAirShakePushAll(cl, stk) }; return stk }(),
		)
	} else {
		return stk
	}
}

// Push `let`/`let*` binding RHSs onto `stk` matching `xa-push-mc-rhss`.
// local
func xaAirShakePushLetRhss(bnds any, stk any) any {
	if pairp(bnds) {
		b := alHead(bnds)
		return xaAirShakePushLetRhss(
			alTail(bnds),
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(nth(1, b), stk) }; return stk }(),
		)
	} else {
		return stk
	}
}

// Fast `!map`-backed reachability scanner caching every checked symbol pointer in `seen` so each distinct symbol
// undergoes `symbol-to-string` and `funs` lookup at most once across the entire module; tail-calls `xa-air-shake-bfs-u`.
// local
// !unique: vis: !map, seen: !map
func xaAirShakeScanU(stk any, work any, funs any, vis map[any]any, seen map[any]any, stopAt int64) any {
	if (stk == nil) {
		return xaAirShakeBfsU(work, funs, vis, seen, stopAt)
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			if ((expr == nil) || alHas(seen, expr)) {
				return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt)
			} else {
				nm := alStr(expr)
				var ns map[any]any = alPut(seen, expr, true) // !unique
				if (alTruthy(xaSbHasP(nm, funs)) && (!(alHas(vis, nm)))) {
					return xaAirShakeScanU(rem, alCons(nm, work), funs, alPut(vis, nm, true), ns, stopAt)
				} else {
					return xaAirShakeScanU(rem, work, funs, vis, ns, stopAt)
				}
			}
		} else if (!pairp(expr)) {
			return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (!symbolp(hd)) {
				return xaAirShakeScanU(xaAirShakePushAll(expr, rem), work, funs, vis, seen, stopAt)
			} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
				return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt)
			} else if (alEq(hd, alSym("__xa_ffi_cb")) && pairp(args) && stringp(alHead(args))) {
				nm := alHead(args)
				if (alTruthy(xaSbHasP(nm, funs)) && (!(alHas(vis, nm)))) {
					return xaAirShakeScanU(rem, alCons(nm, work), funs, alPut(vis, nm, true), seen, stopAt)
				} else {
					return xaAirShakeScanU(rem, work, funs, vis, seen, stopAt)
				}
			} else if alEq(hd, alSym("__xa_uniq")) {
				return xaAirShakeScanU(
					func() any { if pairp(alTail(args)) { return alCons(nth(1, args), rem) }; return rem }(),
					work,
					funs,
					vis,
					seen,
					stopAt,
				)
			} else if alEq(hd, alSym("case")) {
				return xaAirShakeScanU(
					alCons(alHead(args), xaAirShakePushCase(alTail(args), rem)),
					work,
					funs,
					vis,
					seen,
					stopAt,
				)
			} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("let*"))) {
				return xaAirShakeScanU(
					xaAirShakePushAll(alTail(args), xaAirShakePushLetRhss(alHead(args), rem)),
					work,
					funs,
					vis,
					seen,
					stopAt,
				)
			} else if alEq(hd, alSym("mv-let")) {
				return xaAirShakeScanU(xaAirShakePushAll(alTail(args), rem), work, funs, vis, seen, stopAt)
			} else if alEq(hd, alSym("lambda")) {
				return xaAirShakeScanU(
					xaAirShakePushAll(nth(4, xaParseLambdaHdr(args)), rem),
					work,
					funs,
					vis,
					seen,
					stopAt,
				)
			} else if alEq(hd, alSym("cond")) {
				return xaAirShakeScanU(xaAirShakePushCond(args, rem), work, funs, vis, seen, stopAt)
			} else {
				s1 := xaAirShakePushAll(args, rem)
				if ((hd == nil) || alHas(seen, hd)) {
					return xaAirShakeScanU(s1, work, funs, vis, seen, stopAt)
				} else {
					nm := alStr(hd)
					var ns map[any]any = alPut(seen, hd, true) // !unique
					if (alTruthy(xaSbHasP(nm, funs)) && (!(alHas(vis, nm)))) {
						return xaAirShakeScanU(s1, alCons(nm, work), funs, alPut(vis, nm, true), ns, stopAt)
					} else {
						return xaAirShakeScanU(s1, work, funs, vis, ns, stopAt)
					}
				}
			}
		}
	}
}

// Seed `names1` then `names2` present in `funs` into `(vis !map)` and `work`, then start scanning `tops`.
// local
// !unique: vis: !map
func xaAirShakeSeed2U(names1 any, names2 any, tops any, funs any, vis map[any]any, work any, stopAt int64) any {
	if pairp(names1) {
		nm := alHead(names1)
		if (alTruthy(xaSbHasP(nm, funs)) && (!(alHas(vis, nm)))) {
			return xaAirShakeSeed2U(
				alTail(names1),
				names2,
				tops,
				funs,
				alPut(vis, nm, true),
				alCons(nm, work),
				stopAt,
			)
		} else {
			return xaAirShakeSeed2U(alTail(names1), names2, tops, funs, vis, work, stopAt)
		}
	} else if pairp(names2) {
		nm := alHead(names2)
		if (alTruthy(xaSbHasP(nm, funs)) && (!(alHas(vis, nm)))) {
			return xaAirShakeSeed2U(
				nil,
				alTail(names2),
				tops,
				funs,
				alPut(vis, nm, true),
				alCons(nm, work),
				stopAt,
			)
		} else {
			return xaAirShakeSeed2U(nil, alTail(names2), tops, funs, vis, work, stopAt)
		}
	} else {
		return xaAirShakeScanU(tops, work, funs, vis, map[any]any{}, stopAt)
	}
}

// BFS reachability closure over `funs` with early stop when all `stop-at` functions are visited (`stop-at > 0`).
// local
// !unique: vis: !map, seen: !map
func xaAirShakeBfsU(work any, funs any, vis map[any]any, seen map[any]any, stopAt int64) any {
	if ((stopAt > 0) && (alLen(vis) == stopAt)) {
		return nil
	} else if (work == nil) {
		return vis
	} else {
		frec := xaSbGetVal(alHead(work), funs)
		if (frec == nil) {
			return xaAirShakeBfsU(alTail(work), funs, vis, seen, stopAt)
		} else {
			return xaAirShakeScanU(nth(3, frec), alTail(work), funs, vis, seen, stopAt)
		}
	}
}

// Finish AIR tree-shaking from root lists `roots` and `std-roots` using the symbol-cached `!map` BFS scanner.
// local
func xaAirShakeFinishU(mod any, roots any, stdRoots any) any {
	funs := xaCmodXcmfuns(mod)
	if (funs == nil) {
		return mod
	} else {
		names := xaCmodXcmfunord(mod)
		vis := xaAirShakeSeed2U(stdRoots, roots, xaCmodXcmtops(mod), funs, map[any]any{}, nil, alLen(funs))
		if (vis == nil) {
			return mod
		} else {
			kept := xaShakeFilterOrd(names, vis, nil)
			v := alTail(alTail(alTail(mod)))
			return xaCmodWithV(mod, alPut(v, 1, kept))
		}
	}
}

