// [Alien pure view (go) | 94 fns, 0 structs | 0 effectful]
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

// Tests whether a quasiquote-lowered expression is a compile-time constant eligible for `quote` folding.
func xaQqConstP(e any) any {
	return ((e == nil) ||
		alEq(e, true) ||
		numberp(e) ||
		stringp(e) ||
		(pairp(e) && alEq(alHead(e), alSym("quote")) && pairp(alTail(e)) && (alTail(alTail(e)) == nil)))
}

// Extracts the runtime datum from a `quote` form or self-evaluating literal during quasiquote folding.
func xaQqConstVal(e any) any {
	if (pairp(e) && alEq(alHead(e), alSym("quote"))) {
		return nth(1, e)
	} else {
		return e
	}
}

// Smart quasiquote list constructor folding constant pairs into `quote` and coalescing into shadow-proof
// `__xa_b_list` (<=64 args) or `__xa_b_append`.
func xaQqMkCons(a any, b any) any {
	if (alTruthy(xaQqConstP(a)) && alTruthy(xaQqConstP(b))) {
		return []any{alSym("quote"), alCons(xaQqConstVal(a), xaQqConstVal(b))}
	} else if (b == nil) {
		return []any{alSym("__xa_b_list"), a}
	} else if (pairp(b) && alEq(alHead(b), alSym("__xa_b_list")) && (xaListLen(alTail(b)) < 64)) {
		return alCons(alSym("__xa_b_list"), alCons(a, alTail(b)))
	} else if (pairp(b) && alEq(alHead(b), alSym("__xa_b_list"))) {
		return []any{alSym("__xa_b_append"), []any{alSym("__xa_b_list"), a}, b}
	} else if (pairp(b) &&
		alEq(alHead(b), alSym("__xa_b_append")) &&
		pairp(alTail(b)) &&
		pairp(alTail(alTail(b))) &&
		(alTail(alTail(alTail(b))) == nil) &&
		pairp(nth(1, b)) &&
		alEq(alHead(nth(1, b)), alSym("__xa_b_list"))) {
		if (xaListLen(alTail(nth(1, b))) < 64) {
			return []any{
				alSym("__xa_b_append"),
				alCons(alSym("__xa_b_list"), alCons(a, alTail(nth(1, b)))),
				nth(2, b),
			}
		} else {
			return []any{alSym("__xa_b_append"), []any{alSym("__xa_b_list"), a}, b}
		}
	} else if (pairp(b) && alEq(alHead(b), alSym("__xa_b_append"))) {
		return []any{alSym("__xa_b_append"), []any{alSym("__xa_b_list"), a}, b}
	} else if (pairp(b) &&
		alEq(alHead(b), alSym("quote")) &&
		pairp(alTail(b)) &&
		(alTail(alTail(b)) == nil) &&
		alTruthy(xaAsmProperListP(nth(1, b)))) {
		return []any{alSym("__xa_b_append"), []any{alSym("__xa_b_list"), a}, b}
	} else {
		return []any{alSym("__xa_b_cons"), a, b}
	}
}

// Checks that `quasiquote`, `unquote`, or `unquote-splicing` carries exactly one operand.
func xaQqOneArgP(tl any) any {
	return (pairp(tl) && (alTail(tl) == nil))
}

// Converts a raw vector into a list of its elements for quasiquote lowering.
func xaQqVecToList(v any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaQqVecToList(v, (i - 1), alCons(alVecRef(v, i), acc))
	}
}

// Explicit-stack quasiquote element walker for `__xa_vec_lit` templates; handles depth-0 `,@` splicing
// element-by-element without misinterpreting tail sublists as dotted unquote/quasiquote forms.
func xaQqVecEval(elems any, depth any, kstk any) any {
	if (elems == nil) {
		return xaQqCont(nil, kstk)
	} else {
		el := alHead(elems)
		rest := alTail(elems)
		if (alEqual(depth, 0) &&
			pairp(el) &&
			symbolp(alHead(el)) &&
			alEqual(stringDowncase(alStr(alHead(el))), "unquote-splicing")) {
			if (xaQqOneArgP(alTail(el)) == nil) {
				panic("Malformed unquote-splicing: expects 1 argument")
			} else {
				return xaQqVecEval(rest, 0, alCons([]any{2, nth(1, el)}, kstk))
			}
		} else {
			return xaQqEval(el, depth, alCons([]any{5, rest, depth}, kstk))
		}
	}
}

// Explicit-stack quasiquote compiler tracking nesting depth and lowering `,`, `,@`, and `__xa_vec_lit` templates.
func xaQqEval(form any, depth any, kstk any) any {
	if vecp(form) {
		return xaQqVecEval(xaQqVecToList(form, (alLen(form) - 1), nil), depth, alCons([]any{4, nil}, kstk))
	} else if (pairp(form) == nil) {
		lit := func() any { if ((form == nil) || alEq(form, true) || numberp(form) || stringp(form)) { return form }; return []any{alSym("quote"), form} }()
		return xaQqCont(lit, kstk)
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
			if (xaAsmProperListP(tl) == nil) {
				panic("Malformed vector literal")
			} else {
				return xaQqVecEval(tl, depth, alCons([]any{4, nil}, kstk))
			}
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "unquote")) {
			if (xaQqOneArgP(tl) == nil) {
				panic("Malformed unquote: expects 1 argument")
			} else if alEqual(depth, 0) {
				return xaQqCont(alHead(tl), kstk)
			} else {
				return xaQqEval(alHead(tl), (depth - 1), alCons([]any{3, alSym("unquote")}, kstk))
			}
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) {
			if (xaQqOneArgP(tl) == nil) {
				panic("Malformed unquote-splicing: expects 1 argument")
			} else if alEqual(depth, 0) {
				panic("unquote-splicing (,@) only valid inside list quasiquote")
			} else {
				return xaQqEval(alHead(tl), (depth - 1), alCons([]any{3, alSym("unquote-splicing")}, kstk))
			}
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "quasiquote")) {
			if (xaQqOneArgP(tl) == nil) {
				panic("Malformed quasiquote: expects 1 argument")
			} else {
				return xaQqEval(alHead(tl), (depth + 1), alCons([]any{3, alSym("quasiquote")}, kstk))
			}
		} else if (alEqual(depth, 0) &&
			pairp(hd) &&
			symbolp(alHead(hd)) &&
			alEqual(stringDowncase(alStr(alHead(hd))), "unquote-splicing")) {
			if (xaQqOneArgP(alTail(hd)) == nil) {
				panic("Malformed unquote-splicing: expects 1 argument")
			} else {
				return xaQqEval(tl, 0, alCons([]any{2, nth(1, hd)}, kstk))
			}
		} else {
			return xaQqEval(hd, depth, alCons([]any{0, tl, depth}, kstk))
		}
	}
}

// Continuation handler for `xa-qq-eval` assembling folded cons/list/append trees, splice checks, and vector builds.
func xaQqCont(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			return xaQqEval(nth(1, fr), nth(2, fr), alCons([]any{1, val}, rem))
		} else if alEqual(kind, 1) {
			return xaQqCont(xaQqMkCons(nth(1, fr), val), rem)
		} else if alEqual(kind, 2) {
			spl := xaQqSpliceChk(nth(1, fr))
			return xaQqCont(
				func() any { if (val == nil) { return spl }; return []any{alSym("__xa_b_append"), spl, val} }(),
				rem,
			)
		} else if alEqual(kind, 4) {
			vres := func() any { if alTruthy(xaQqConstP(val)) { return alCons(alSym("__xa_vec_lit"), xaQqConstVal(val)) }; return []any{alSym("__xa_b_apply"), alSym("__xa_b_vec"), val} }()
			return xaQqCont(vres, rem)
		} else if alEqual(kind, 5) {
			return xaQqVecEval(nth(1, fr), nth(2, fr), alCons([]any{1, val}, rem))
		} else {
			return xaQqCont(xaQqMkCons([]any{alSym("quote"), nth(1, fr)}, xaQqMkCons(val, nil)), rem)
		}
	}
}

// run-time check of a ,@ operand: one non-allocating pass over the list (xa-std-proper-list-p), same error text as alien-eval
func xaQqSpliceChk(x any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("__xa_qs"), x}},
		[]any{
			alSym("if"),
			[]any{alSym("xa-std-proper-list-p"), alSym("__xa_qs")},
			alSym("__xa_qs"),
			[]any{
				alSym("__xa_b_error"),
				[]any{
					alSym("__xa_b_cat"),
					"unquote-splicing: expected proper list, got ",
					[]any{alSym("__xa_b_format-sexp"), alSym("__xa_qs")},
				},
			},
		},
	}
}

// Entry point validating 1-arg `quasiquote` and lowering its template via `xa-qq-eval`.
func xaQqExpandArgs(args any) any {
	if (xaQqOneArgP(args) == nil) {
		panic("Malformed quasiquote: expects 1 argument")
	} else {
		return xaQqEval(alHead(args), 0, nil)
	}
}

// Expands a `quasiquote` form, checks sandbox size limits, and recursively macro-expands the lowered AST.
func xaMacRwQq(args any, kstk any, stbl any, gid any) any {
	form := xaQqExpandArgs(args)
	_sbx := xaMacSbxChk(form, stbl)
	return xaMacRwEval(form, kstk, stbl, gid)
}

// True when `x` is the symbol `map` (case-insensitive).
func xaMacSymIsMapP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), "map"))
}

// True when a parameter list (`x`, `(x T ...)`, or dotted rest) binds the name `map`.
func xaMacParamsBindMapP(ps any) any {
	if (ps == nil) {
		return nil
	} else if symbolp(ps) {
		return xaMacSymIsMapP(ps)
	} else if (pairp(ps) == nil) {
		return nil
	} else if alTruthy(func() any {
		p := alHead(ps)
		return alOr(
			xaMacSymIsMapP(p),
			func() any {
				return alAnd(pairp(p), func() any { return xaMacSymIsMapP(alHead(p)) })
			},
		)
	}()) {
		return true
	} else {
		return xaMacParamsBindMapP(alTail(ps))
	}
}

// True when any binding in a `let`/`let*`/`par-let` binding list binds `map`.
func xaMacBndsBindMapP(bs any) any {
	if (pairp(bs) == nil) {
		return nil
	} else if alTruthy(func() any {
		b := alHead(bs)
		return alAnd(pairp(b), func() any { return xaMacSymIsMapP(xaMacBndVar(b)) })
	}()) {
		return true
	} else {
		return xaMacBndsBindMapP(alTail(bs))
	}
}

// True when a `match`/`recv-match` pattern may bind `map` (plain binder or `:map` pun).
func xaMacPatBindsMapP(pat any) any {
	return (!(xaSbHasP("map", xaMacPatSymsAvl([]any{pat}, nil)) == nil))
}

// True when any top-level definition in `forms` defines a bare function or global named `map`.
func xaMacFormsDefMapP(forms any) any {
	if (pairp(forms) == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			alTruthy(xaStrIn(stringDowncase(alStr(alHead(f))), "def", "def-", "defun", "defun-local", "defvar")) &&
			alTruthy(xaMacSymIsMapP(xaDefHdrName(nth(1, f))))) {
			return true
		} else {
			return xaMacFormsDefMapP(alTail(forms))
		}
	}
}

// Returns `(stbl' . kstk')`: when `cond-p` holds and `map` is not already shadowed in `stbl`, marks
// `" ?map_shad"` and pushes a restore frame (`kind 13`) onto `kstk`.
func xaMacWithMapShad(condP any, stbl any, kstk any) any {
	if (alTruthy(condP) && (xaSbGetVal(" ?map_shad", stbl) == nil)) {
		return alCons(xaAvlPut(" ?map_shad", true, stbl), alCons([]any{13, stbl}, kstk))
	} else {
		return alCons(stbl, kstk)
	}
}

// Main explicit-stack macro-expansion evaluator dispatching special forms, `match`, `recv-match`,
// `par-let`, `->>`, and `map`.
func xaMacRwEval(expr any, kstk any, stbl any, gid any) any {
	if (pairp(expr) == nil) {
		return xaMacRwCont(expr, kstk, stbl, gid)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaMacRwList(expr, kstk, stbl, gid)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaMacRwCont(expr, kstk, stbl, gid)
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				return xaMacRwLet(hd, args, kstk, stbl, gid)
			} else if alEqual(hn, "par-let") {
				return xaMacRwParLet(args, kstk, stbl, gid)
			} else if alEqual(hn, "future") {
				return xaMacRwFuture(args, kstk, stbl, gid)
			} else if alEqual(hn, "->>") {
				return xaMacRwThread(args, kstk, stbl, gid)
			} else if alEqual(hn, "quasiquote") {
				return xaMacRwQq(args, kstk, stbl, gid)
			} else if alEqual(hn, "unquote") {
				panic("Syntax error: unquote outside quasiquote")
			} else if alEqual(hn, "unquote-splicing") {
				panic("Syntax error: unquote-splicing outside quasiquote")
			} else if alEqual(hn, "cond") {
				return xaMacRwCond(hd, args, kstk, stbl, gid)
			} else if alEqual(hn, "lambda") {
				lh := xaParseLambdaHdr(args)
				pfx := func() any { if alTruthy(nth(2, lh)) { return []any{hd, nth(0, lh), alSym("->"), nth(3, lh)} }; return []any{hd, nth(0, lh)} }()
				sc := xaMacWithMapShad(xaMacParamsBindMapP(nth(0, lh)), stbl, alCons([]any{1, pfx}, kstk))
				return xaMacRwList(nth(4, lh), alTail(sc), alHead(sc), gid)
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				nhd := func() any { if alEqual(hn, "bind") { return alSym("mv-let") }; return hd }()
				if (pairp(args) && pairp(alTail(args)) && alTruthy(xaMacParamsBindMapP(alHead(args)))) {
					return xaMacRwEval(
						nth(1, args),
						alCons([]any{14, nhd, alHead(args), alTail(alTail(args))}, kstk),
						stbl,
						gid,
					)
				} else {
					return xaMacRwList(alTail(args), alCons([]any{1, []any{nhd, alHead(args)}}, kstk), stbl, gid)
				}
			} else if alEqual(hn, "__xa_setq") {
				return xaMacRwList(alTail(args), alCons([]any{1, []any{hd, alHead(args)}}, kstk), stbl, gid)
			} else if alEqual(hn, "case") {
				return xaMacRwEval(alHead(args), alCons([]any{5, hd, alTail(args)}, kstk), stbl, gid)
			} else if alEqual(hn, "match") {
				return xaMacRwEval(alHead(args), alCons([]any{6, alTail(args)}, kstk), stbl, gid)
			} else if alTruthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match")) {
				bf := xaMpatBindingForm(hn, args, gid)
				return xaMacRwEval(alHead(bf), kstk, stbl, alTail(bf))
			} else if alEqual(hn, "recv-match") {
				parsed := xaMacParseRecvRaw(args, nil, nil, nil)
				return xaMacRwClausesMode(xaMacRecvToClauses(parsed), true, alCons([]any{9}, kstk), stbl, gid)
			} else if (alEqual(hn, "map") && alTruthy(xaMacEvenLenP(args)) && (xaSbGetVal(" ?map_shad", stbl) == nil)) {
				if (args == nil) {
					return xaMacRwCont([]any{alSym("__xa_b_make-map")}, kstk, stbl, gid)
				} else {
					return xaMacRwList(args, alCons([]any{8}, kstk), stbl, gid)
				}
			} else {
				return xaMacRwList(args, alCons([]any{1, []any{hd}}, kstk), stbl, gid)
			}
		}
	}
}

// Continuation machine for `xa-mac-rw-eval` rebuilding rewritten forms, `__xa_uniq` tags, match trees, and
// parallel thunks.
func xaMacRwCont(val any, kstk any, stbl any, gid any) any {
	if (kstk == nil) {
		return alCons(val, gid)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaMacRwCont(reverse(ndone), rem, stbl, gid)
			} else {
				return xaMacRwEval(alHead(todo), alCons([]any{0, ndone, alTail(todo)}, rem), stbl, gid)
			}
		} else if alEqual(kind, 1) {
			return xaMacRwCont(xaAppendFast(nth(1, fr), val), rem, stbl, gid)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			tinfo := nth(6, fr)
			bval := func() any { if (tinfo == nil) { return val }; return []any{alSym("__xa_uniq"), alHead(tinfo), val, []any{alSym("quote"), alTail(tinfo)}} }()
			ndone := alCons([]any{nth(5, fr), bval}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			isStar := alEqual(stringDowncase(alStr(hd)), "let*")
			if (btodo == nil) {
				sc := xaMacWithMapShad(
					func() any { if alTruthy(isStar) { return xaMacSymIsMapP(nth(5, fr)) }; return xaMacBndsBindMapP(ndone) }(),
					stbl,
					alCons([]any{1, []any{hd, reverse(ndone)}}, rem),
				)
				return xaMacRwList(body, alTail(sc), alHead(sc), gid)
			} else {
				bn := alHead(btodo)
				sc := xaMacWithMapShad(alAnd(isStar, func() any { return xaMacSymIsMapP(nth(5, fr)) }), stbl, rem)
				return xaMacRwEval(
					nth(1, bn),
					alCons([]any{2, hd, ndone, alTail(btodo), body, xaMacBndVar(bn), xaMacRwBndTypeIn(bn, alHead(sc))}, alTail(sc)),
					alHead(sc),
					gid,
				)
			}
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaMacRwCont(reverse(ndone), rem, stbl, gid)
			} else {
				return xaMacRwList(alHead(todo), alCons([]any{3, ndone, alTail(todo)}, rem), stbl, gid)
			}
		} else if alEqual(kind, 4) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			patP := xaNthSafe(4, fr)
			if (todo == nil) {
				return xaMacRwCont(reverse(ndone), rem, stbl, gid)
			} else {
				nxt := alHead(todo)
				k1 := alCons([]any{4, ndone, alTail(todo), alHead(nxt), patP}, rem)
				sc := xaMacWithMapShad(alAnd(patP, func() any { return xaMacPatBindsMapP(alHead(nxt)) }), stbl, k1)
				return xaMacRwList(alTail(nxt), alTail(sc), alHead(sc), gid)
			}
		} else if alEqual(kind, 5) {
			return xaMacRwClauses(nth(2, fr), alCons([]any{1, []any{nth(1, fr), val}}, rem), stbl, gid)
		} else if alEqual(kind, 6) {
			return xaMacRwClausesMode(nth(1, fr), true, alCons([]any{7, val}, rem), stbl, gid)
		} else if alEqual(kind, 7) {
			mr := xaMacExpandMatch(nth(1, fr), val, stbl, gid)
			return xaMacRwCont(alHead(mr), rem, stbl, alTail(mr))
		} else if alEqual(kind, 8) {
			return xaMacRwCont(xaMacBuildMapPut(val, []any{alSym("__xa_b_make-map")}), rem, stbl, gid)
		} else if alEqual(kind, 9) {
			mr := xaMacExpandRecvMatch(val, stbl, gid)
			return xaMacRwCont(alHead(mr), rem, stbl, alTail(mr))
		} else if alEqual(kind, 10) {
			form := []any{alSym("__xa_future"), []any{alSym("lambda"), nil, val}}
			_chk := xaMacSbxChk(form, stbl)
			return xaMacRwCont(form, rem, stbl, gid)
		} else if alEqual(kind, 11) {
			ndone := alCons(val, nth(1, fr))
			btodo := nth(2, fr)
			lhss := nth(3, fr)
			body := nth(4, fr)
			if (btodo == nil) {
				sc := xaMacWithMapShad(
					xaMacParamsBindMapP(lhss),
					stbl,
					alCons([]any{12, reverse(lhss), reverse(ndone)}, rem),
				)
				return xaMacRwList(body, alTail(sc), alHead(sc), gid)
			} else {
				bn := alHead(btodo)
				return xaMacRwEval(
					nth(1, bn),
					alCons([]any{11, ndone, alTail(btodo), alCons(alHead(bn), lhss), body}, rem),
					stbl,
					gid,
				)
			}
		} else if alEqual(kind, 13) {
			return xaMacRwCont(val, rem, nth(1, fr), gid)
		} else if alEqual(kind, 14) {
			sc := xaMacWithMapShad(true, stbl, alCons([]any{1, []any{nth(1, fr), nth(2, fr), val}}, rem))
			return xaMacRwList(nth(3, fr), alTail(sc), alHead(sc), gid)
		} else {
			lhss := nth(1, fr)
			vals := nth(2, fr)
			if (lhss == nil) {
				form := alCons(alSym("let"), alCons(nil, val))
				_chk := xaMacSbxChk(form, stbl)
				return xaMacRwCont(form, rem, stbl, gid)
			} else {
				gs := xaMacGensymPfx("__pl_", gid)
				gsym := alHead(gs)
				gid1 := alTail(gs)
				thunks := xaMacParBuildThunks(lhss, vals, stbl, nil)
				extbnds := xaMacParBuildExtracts(lhss, gsym, 0, stbl, nil)
				inner := alCons(alSym("let"), alCons(extbnds, val))
				form := []any{
					alSym("let"),
					[]any{[]any{gsym, []any{alSym("__xa_par_run"), alCons(alSym("__xa_par_vec"), thunks)}}},
					inner,
				}
				_chk := xaMacSbxChk(form, stbl)
				return xaMacRwCont(form, rem, stbl, gid1)
			}
		}
	}
}

// Macro-expands any refinement predicate expressions attached to typed `defun` parameters.
func xaMacRwParamPreds(ps any, stbl any, gid any, acc any) any {
	if (ps == nil) {
		return alCons(reverse(acc), gid)
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
			pred := nth(2, p)
			if alTruthy(xaMacHasMatchLoop([]any{pred})) {
				rw := xaMacRwEval(pred, nil, stbl, gid)
				return xaMacRwParamPreds(
					alTail(ps),
					stbl,
					alTail(rw),
					alCons([]any{nth(0, p), nth(1, p), alHead(rw)}, acc),
				)
			} else {
				return xaMacRwParamPreds(alTail(ps), stbl, gid, alCons(p, acc))
			}
		} else {
			return xaMacRwParamPreds(alTail(ps), stbl, gid, alCons(p, acc))
		}
	}
}

// Macro-expands the parameter and return refinement predicates of the helpers a `struct` / `data` expansion just
// emitted, the forms of `nacc` ahead of `prev`, as the definition arm does for a written `def`. A field invariant
// holding a typed `let`, `bind`, `match` or other sugar reached the generated constructor, accessor and updater
// contracts raw, and `-O2` rejected them ("Malformed let form"). Returns `(forms . gid)`.
func xaMacRwGenPreds(nacc any, prev any, stbl any, gid any, racc any) any {
	if (alEq(nacc, prev) || (pairp(nacc) == nil)) {
		return alCons(xaRevPrepend(racc, nacc), gid)
	} else {
		r := xaMacRwGenDefun(alHead(nacc), stbl, gid)
		return xaMacRwGenPreds(alTail(nacc), prev, stbl, alTail(r), alCons(alHead(r), racc))
	}
}

// One generated helper `(defun hdr params -> ret body)` with its parameter and return predicates macro-expanded under
// the helper's own type parameters, or the form itself when none needs it. Returns `(form . gid)`.
func xaMacRwGenDefun(f any, stbl any, gid any) any {
	if ((pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(alStr(alHead(f)), "defun") &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f)))) == nil) {
		return alCons(f, gid)
	} else {
		sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
		hasret := nth(0, sig)
		if ((xaMacParamsNeedP(nth(2, f)) == nil) && (xaMacRetNeedsP(hasret, nth(1, sig)) == nil)) {
			return alCons(f, gid)
		} else {
			hdr := nth(1, f)
			tps := func() any { if pairp(hdr) { return nth(2, xaParseFnHdr(hdr, "Function error")) }; return nil }()
			fnstbl := func() any { if pairp(hdr) { return xaAvlPut("__fn_tparams", xaStrListToAvl(tps, nil), stbl) }; return stbl }()
			rwp := xaMacRwParamPreds(nth(2, f), fnstbl, gid, nil)
			rwr := xaMacRwRetPred(hasret, nth(1, sig), fnstbl, alTail(rwp))
			withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), nth(4, sig)) }; return nth(4, sig) }()
			nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(alHead(rwr), withcap)) }; return withcap }()
			return alCons(alCons(alHead(f), alCons(hdr, alCons(alHead(rwp), nrest))), alTail(rwr))
		}
	}
}

// Macro-expands an optional return-type refinement predicate while leaving plain/generic return types untouched.
func xaMacRwRetPred(hasret any, rawret any, stbl any, gid any) any {
	if (hasret == nil) {
		return alCons(rawret, gid)
	} else {
		fntp := func() any {
			if (stbl == nil) {
				return nil
			} else {
				h := xaAvlGet("__fn_tparams", stbl)
				if (h == nil) {
					return nil
				} else {
					return alTail(h)
				}
			}
		}()
		sp := xaSplitRetRefinementTp(rawret, stbl, nil, fntp)
		if (alTail(sp) == nil) {
			return alCons(rawret, gid)
		} else if alTruthy(xaMacHasMatchLoop([]any{alTail(sp)})) {
			rw := xaMacRwEval(alTail(sp), nil, stbl, gid)
			return alCons([]any{alHead(sp), alHead(rw)}, alTail(rw))
		} else {
			return alCons(rawret, gid)
		}
	}
}

// Adds the names bound by a parameter list (bare symbols and `(name T ...)` entries) to an AVL set.
func xaMacParamNamesAvl(ps any, acc any) any {
	if (pairp(ps) == nil) {
		if (symbolp(ps) && (!(ps == nil))) {
			return xaAvlPut(stringDowncase(alStr(ps)), true, acc)
		} else {
			return acc
		}
	} else {
		p := alHead(ps)
		return xaMacParamNamesAvl(
			alTail(ps),
			func() any {
				if (symbolp(p) && (!(p == nil))) {
					return xaAvlPut(stringDowncase(alStr(p)), true, acc)
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return xaAvlPut(stringDowncase(alStr(alHead(p))), true, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Adds the binder names of a `let`/`let*`/`par-let` binding list (plain or typed binders) to an AVL set.
func xaMacBndNamesAvl(bnds any, acc any) any {
	if (pairp(bnds) == nil) {
		return acc
	} else {
		b := alHead(bnds)
		v := func() any {
			if symbolp(b) {
				return b
			} else if pairp(b) {
				return xaMacBndVar(b)
			} else {
				return nil
			}
		}()
		return xaMacBndNamesAvl(
			alTail(bnds),
			func() any { if (symbolp(v) && (!(v == nil))) { return xaAvlPut(stringDowncase(alStr(v)), true, acc) }; return acc }(),
		)
	}
}

// Adds every symbol of a pattern (any of them may be a pattern variable, including `:kw` puns) to an AVL set.
func xaMacPatSymsAvl(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		p := alHead(stk)
		if pairp(p) {
			return xaMacPatSymsAvl(alCons(alHead(p), alCons(alTail(p), alTail(stk))), acc)
		} else if (symbolp(p) && (!(p == nil))) {
			s := stringDowncase(alStr(p))
			acc1 := xaAvlPut(s, true, acc)
			acc2 := func() any { if ((alLen(s) >= 2) && alEqual(alAt(s, 0), 58)) { return xaAvlPut(alSub(s, 1, alLen(s)), true, acc1) }; return acc1 }()
			return xaMacPatSymsAvl(alTail(stk), acc2)
		} else {
			return xaMacPatSymsAvl(alTail(stk), acc)
		}
	}
}

// Adds the pattern symbols of every `match`/`recv-match` clause to an AVL set.
func xaMacClsPatSymsAvl(cls any, acc any) any {
	if (pairp(cls) == nil) {
		return acc
	} else if pairp(alHead(cls)) {
		return xaMacClsPatSymsAvl(alTail(cls), xaMacPatSymsAvl([]any{alHead(alHead(cls))}, acc))
	} else {
		return xaMacClsPatSymsAvl(alTail(cls), acc)
	}
}

// Explicit-stack scan collecting every name a definition body may rebind or assign: let/lambda/bind binders,
// nested definition names and parameters, match/recv-match pattern symbols, and setq/defvar targets.
func xaMacBodyBinders(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaMacBodyBinders(rem, acc)
		} else {
			hd := alHead(e)
			args := alTail(e)
			hn := func() any { if (symbolp(hd) && (!(hd == nil))) { return stringDowncase(alStr(hd)) }; return "" }()
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaMacBodyBinders(rem, acc)
			} else {
				nacc := func() any {
					if (pairp(args) == nil) {
						return acc
					} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
						return xaMacBndNamesAvl(alHead(args), acc)
					} else if (alEqual(hn, "lambda") || alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
						return xaMacParamNamesAvl(alHead(args), acc)
					} else if (alEqual(hn, "def") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun-local") ||
						alEqual(hn, "defmacro")) {
						return xaMacParamNamesAvl(
							func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }(),
							xaMacParamNamesAvl([]any{alHead(args)}, acc),
						)
					} else if (alEqual(hn, "setq") || alEqual(hn, "__xa_setq") || alEqual(hn, "defvar")) {
						return xaMacParamNamesAvl([]any{alHead(args)}, acc)
					} else if (alEqual(hn, "if-some") ||
						alEqual(hn, "when-some") ||
						alEqual(hn, "if-match") ||
						alEqual(hn, "when-match") ||
						alEqual(hn, "for") ||
						alEqual(hn, "dotimes") ||
						alEqual(hn, "dolist")) {
						return xaMacPatSymsAvl([]any{alHead(args)}, acc)
					} else if alEqual(hn, "match") {
						return xaMacClsPatSymsAvl(alTail(args), acc)
					} else if alEqual(hn, "recv-match") {
						return xaMacClsPatSymsAvl(args, acc)
					} else {
						return acc
					}
				}()
				return xaMacBodyBinders(xaFfiPushAny(e, rem), nacc)
			}
		}
	}
}

// Collects `name -> raw type` for the typed parameters `(name T ...)` that the body never rebinds.
func xaMacTypedParams(params any, rebound any, acc any) any {
	if (pairp(params) == nil) {
		return acc
	} else {
		p := alHead(params)
		nacc := func() any {
			if (pairp(p) &&
				symbolp(alHead(p)) &&
				(!(alHead(p) == nil)) &&
				pairp(alTail(p)) &&
				(xaSbHasP(stringDowncase(alStr(alHead(p))), rebound) == nil)) {
				return xaAvlPut(stringDowncase(alStr(alHead(p))), nth(1, p), acc)
			} else {
				return acc
			}
		}()
		return xaMacTypedParams(alTail(params), rebound, nacc)
	}
}

// Scopes a definition body's macro table with typed parameters that are never rebound. Untyped definitions
// cannot contribute an ADT type argument, so they do not need a whole-body binder scan.
func xaMacDefScopeStbl(params any, body any, stbl any) any {
	typed := xaMacTypedParams(params, nil, nil)
	scoped := func() any {
		if (typed == nil) {
			return nil
		} else {
			rebound := xaMacBodyBinders(body, nil)
			if (rebound == nil) {
				return typed
			} else {
				return xaMacTypedParams(params, rebound, nil)
			}
		}
	}()
	return xaAvlPut(" ?mtparams", scoped, stbl)
}

// Count only the new output spine cells and their forms. Its unchanged suffix is already counted.
func xaMacTopCountNew(acc any, prev any, cnt any, lim any) any {
	if (cnt > lim) {
		panic("Sandbox error: expanded expression too large")
	} else if alEq(acc, prev) {
		return cnt
	} else {
		return xaMacTopCountNew(alTail(acc), prev, xaMacCountNodesSpine(alHead(acc), nil, (cnt + 1), lim), lim)
	}
}

// Scopes `stbl` with `__fn_tparams` when a `__xa_mod_top` form wraps a generic `def`/`defun`, so `let` binder
// validation inside module-scoped generics sees the function's type parameters.
func xaMacModTopStbl(inner any, stbl any) any {
	if (pairp(inner) &&
		symbolp(alHead(inner)) &&
		pairp(alTail(inner)) &&
		pairp(nth(1, inner)) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(inner))), "def", "def-", "defun", "defun-local"))) {
		hi := xaParseFnHdr(nth(1, inner), "Function error")
		return xaAvlPut("__fn_tparams", xaStrListToAvl(nth(2, hi), nil), stbl)
	} else {
		return stbl
	}
}

// Check the size of newly emitted forms before expanding the next top-level form.
func xaMacTopNext(forms any, stbl any, gid any, acc any, prev any, lim any, cnt any) any {
	n := func() any { if (lim == nil) { return cnt }; return xaMacTopCountNew(acc, prev, cnt, lim) }()
	return xaMacExpandTopCounted(forms, stbl, gid, acc, lim, n)
}

// Iterate the top-level expansion, retaining the sandbox node count across steps.
func xaMacExpandTopCounted(forms any, stbl any, gid any, acc any, lim any, cnt any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := alStr(alHead(f))
			if alTruthy(xaNtCarrierP(f)) {
				r := xaMacRwGenPreds(xaNtExpandDecl(f, stbl, acc), acc, stbl, gid, nil)
				return xaMacTopNext(rem, stbl, alTail(r), alHead(r), acc, lim, cnt)
			} else if (alEqual(hn, "defstruct") || alEqual(hn, "struct")) {
				r := xaMacRwGenPreds(xaMacExpandDefstruct(f, stbl, acc), acc, stbl, gid, nil)
				return xaMacTopNext(rem, stbl, alTail(r), alHead(r), acc, lim, cnt)
			} else if alEqual(hn, "data") {
				r := xaMacRwGenPreds(xaMacExpandData(f, stbl, acc), acc, stbl, gid, nil)
				return xaMacTopNext(rem, stbl, alTail(r), alHead(r), acc, lim, cnt)
			} else if (alEqual(hn, "export") ||
				alEqual(hn, "extern-c") ||
				alEqual(hn, "export-c") ||
				alEqual(hn, "__xa_mod_priv_meta") ||
				alEqual(hn, "__xa_struct_meta") ||
				alEqual(hn, "__xa_data_meta") ||
				alEqual(hn, "__xa_type_meta") ||
				alEqual(hn, "__xa_newtype_meta")) {
				return xaMacTopNext(rem, stbl, gid, alCons(f, acc), acc, lim, cnt)
			} else if alEqual(hn, "__xa_mod_top") {
				inner := nth(2, f)
				if (xaMacHasMatchLoop([]any{inner}) == nil) {
					return xaMacTopNext(rem, stbl, gid, alCons(f, acc), acc, lim, cnt)
				} else {
					rw := xaMacRwEval(inner, nil, xaMacModTopStbl(inner, stbl), gid)
					return xaMacTopNext(
						rem,
						stbl,
						alTail(rw),
						alCons([]any{alSym("__xa_mod_top"), nth(1, f), alHead(rw)}, acc),
						acc,
						lim,
						cnt,
					)
				}
			} else if (alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-")) {
				normhd := func() any { if (alEqual(hn, "def") || alEqual(hn, "defun")) { return alSym("defun") }; return alSym("defun-local") }()
				hdr := nth(1, f)
				fnstbl := func() any {
					if pairp(hdr) {
						hi := xaParseFnHdr(hdr, "Function error")
						return xaAvlPut("__fn_tparams", xaStrListToAvl(nth(2, hi), nil), stbl)
					} else {
						return stbl
					}
				}()
				sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
				hasret := nth(0, sig)
				rawret := nth(1, sig)
				hascap := nth(2, sig)
				rawcap := nth(3, sig)
				body := nth(4, sig)
				bodyNeeds := xaMacHasMatchLoop(body)
				if ((bodyNeeds == nil) &&
					(xaMacParamsNeedP(nth(2, f)) == nil) &&
					(xaMacRetNeedsP(hasret, rawret) == nil)) {
					nf := func() any { if (alEqual(hn, "def") || alEqual(hn, "def-")) { return alCons(normhd, alTail(f)) }; return f }()
					return xaMacTopNext(rem, stbl, gid, alCons(nf, acc), acc, lim, cnt)
				} else {
					rwp := xaMacRwParamPreds(nth(2, f), fnstbl, gid, nil)
					rwr := xaMacRwRetPred(hasret, rawret, fnstbl, alTail(rwp))
					bodyStbl := func() any {
						s0 := xaMacDefScopeStbl(nth(2, f), body, fnstbl)
						if (alTruthy(xaMacParamsBindMapP(nth(2, f))) && (xaSbGetVal(" ?map_shad", s0) == nil)) {
							return xaAvlPut(" ?map_shad", true, s0)
						} else {
							return s0
						}
					}()
					rw := func() any { if alTruthy(bodyNeeds) { return xaMacRwList(body, nil, bodyStbl, alTail(rwr)) }; return alCons(body, alTail(rwr)) }()
					withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, alHead(rw)) }; return alHead(rw) }()
					nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(alHead(rwr), withcap)) }; return withcap }()
					nf := alCons(normhd, alCons(hdr, alCons(alHead(rwp), nrest)))
					return xaMacTopNext(rem, stbl, alTail(rw), alCons(nf, acc), acc, lim, cnt)
				}
			} else if (xaMacHasMatchLoop([]any{f}) == nil) {
				return xaMacTopNext(rem, stbl, gid, alCons(f, acc), acc, lim, cnt)
			} else {
				rw := xaMacRwEval(f, nil, stbl, gid)
				return xaMacTopNext(rem, stbl, alTail(rw), alCons(alHead(rw), acc), acc, lim, cnt)
			}
		} else if (xaMacHasMatchLoop([]any{f}) == nil) {
			return xaMacTopNext(rem, stbl, gid, alCons(f, acc), acc, lim, cnt)
		} else {
			rw := xaMacRwEval(f, nil, stbl, gid)
			return xaMacTopNext(rem, stbl, alTail(rw), alCons(alHead(rw), acc), acc, lim, cnt)
		}
	}
}

// Lower top-level sugar and enforce the same size bound after each step, without rescanning prior output.
func xaMacExpandTopLoop(forms any, stbl any, gid any, acc any) any {
	stbl1 := func() any { if (alTruthy(xaMacFormsDefMapP(forms)) && (xaSbGetVal(" ?map_shad", stbl) == nil)) { return xaAvlPut(" ?map_shad", true, stbl) }; return stbl }()
	hit := xaAvlGet("__sbx_nodelim", stbl1)
	lim := alTail(hit)
	cnt := func() any { if (hit == nil) { return 0 }; return xaMacCountNodesSpine(acc, nil, 0, lim) }()
	if (alTruthy(hit) && (cnt > lim)) {
		panic("Sandbox error: expanded expression too large")
	} else {
		return xaMacExpandTopCounted(forms, stbl1, gid, acc, lim, cnt)
	}
}

// Whitelist of compiler-synthesized `__xa_*` internal ops forbidden in raw user source code.
func xaInternalOpNameP(hn any) any {
	return xaStrIn(
		hn,
		"__xa_raw_f64_struct",
		"__xa_raw_f64_ref",
		"__xa_raw_i64_struct",
		"__xa_raw_i64_ref",
		"__xa_raw_f64_struct_p",
		"__xa_raw_i64_struct_p",
		"__xa_plain_vec_p",
		"__xa_lam_ret",
		"__xa_recv_stash_take",
		"__xa_recv_stash_put",
		"__xa_recv_deadline",
		"__xa_recv_mbox_raw",
		"__xa_uniq",
		"__xa_while",
		"__xa_setq",
		"__xa_str_range_to_sym",
		"__xa_map_get_str_range",
		"__xa_mod_priv_meta",
		"__xa_mod_meta",
		"__xa_mod_top",
		"__xa_contract_fail",
		"__xa_contract_nonnegative",
		"__xa_contract_assert",
		"__xa_contract_check",
		"__xa_str_range_eq",
		"__xa_str_range_to_str",
		"__xa_slice_chk",
		"__xa_struct_meta",
		"__xa_data_meta",
		"__xa_type_meta",
		"__xa_par_run",
		"__xa_future",
		"__xa_par_vec",
		"__xa_par_ref",
		"__xa_ffi_cb",
		"__xa_ntbase",
		"__xa_ntu",
		"__xa_ntb",
		"__xa_ntwrap",
		"__xa_ntunwrap",
		"__xa_newtype_meta",
	)
}

// Tests whether an identifier uses the `__xa_licm_` prefix exempted for compiler-hoisted LICM bindings.
func xaChkLicmPfxP(s any) any {
	return ((alLen(s) >= 10) &&
		(alAt(s, 0) == 95) &&
		(alAt(s, 1) == 95) &&
		alEqual(alSub(stringDowncase(s), 0, 10), "__xa_licm_"))
}

// Tests whether an identifier starts with the reserved `xa-std-` embedded-stdlib prefix (case-insensitive).
func xaChkStdBindP(s any) any {
	return alAnd(
		(alLen(s) >= 7),
		func() any {
			return alAnd(
				func() any {
					c0 := alAt(s, 0)
					return ((c0 == 120) || (c0 == 88))
				}(),
				func() any {
					return alEqual(alSub(stringDowncase(s), 0, 7), "xa-std-")
				},
			)
		},
	)
}

// Rejects local binders naming reserved `__xa_*` compiler internals, `quote`, or `xa-std-*` stdlib hooks.
func xaChkBadLocalBindP(s any, allowLicm any) any {
	return alOr(xaChkBadBindP(s, allowLicm), func() any { return xaChkStdBindP(s) })
}

// Rejects binding `quote`, `__xa_vec_lit`, internal compiler ops, or reserved `__xa_` names (optionally
// allowing `__xa_licm_` while also rejecting `xa-std-*` local binders when `allow-licm` is true).
func xaChkBadBindP(s any, allowLicm any) any {
	n := alLen(s)
	if (n < 5) {
		return nil
	} else {
		c0 := alAt(s, 0)
		if (c0 == 95) {
			if (alAt(s, 1) == 95) {
				low := stringDowncase(s)
				if alEqual(low, "__xa_vec_lit") {
					return true
				} else if alTruthy(xaInternalOpNameP(low)) {
					return true
				} else if alEqual(alSub(low, 0, 5), "__xa_") {
					if alTruthy(allowLicm) {
						return (xaChkLicmPfxP(low) == nil)
					} else {
						return true
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alTruthy(allowLicm) && ((c0 == 120) || (c0 == 88)) && (n >= 7)) {
			return alEqual(alSub(stringDowncase(s), 0, 7), "xa-std-")
		} else if ((n == 5) && ((c0 == 113) || (c0 == 81))) {
			return alEqual(stringDowncase(s), "quote")
		} else {
			return nil
		}
	}
}

// Rejects value-position references to internal compiler ops or reserved `__xa_` symbols outside LICM temps.
func xaChkBadValSymP(s any) any {
	if ((alLen(s) >= 5) && (alAt(s, 0) == 95) && (alAt(s, 1) == 95)) {
		low := stringDowncase(s)
		if (alEqual(low, "__xa_vec_lit") || alTruthy(xaInternalOpNameP(low))) {
			return true
		} else {
			return (alEqual(alSub(low, 0, 5), "__xa_") && (xaChkLicmPfxP(low) == nil))
		}
	} else {
		return nil
	}
}

// Recognizes unshadowable control/effectful builtins that module macro templates shield via `__xa_b_*`
// aliases (`error` plus every non-internal capability-bearing builtin in `xa-op-required-cap`).
func xaMtpShieldedBiP(nm any) any {
	return (alEqual(nm, "error") ||
		((!((alLen(nm) >= 5) && alEqual(alSub(nm, 0, 5), "__xa_"))) && (!(xaOpRequiredCap(nm) == nil))))
}

// Rejects call-head uses of internal compiler ops or reserved `__xa_` symbols (allowing reader-generated
// `__xa_vec_lit`, shielded hygienic macro builtin aliases, and stash hooks only in trusted evaluator builds).
func xaChkBadOpHeadOpts(s any, allowStash any) any {
	if ((alLen(s) >= 5) && (alAt(s, 0) == 95) && (alAt(s, 1) == 95)) {
		low := stringDowncase(s)
		if (alTruthy(allowStash) &&
			(alEqual(low, "__xa_recv_stash_take") || alEqual(low, "__xa_recv_stash_put"))) {
			return nil
		} else if alTruthy(xaInternalOpNameP(low)) {
			return true
		} else if alEqual(low, "__xa_vec_lit") {
			return nil
		} else if ((alLen(low) > 7) &&
			alEqual(alSub(low, 0, 7), "__xa_b_") &&
			alTruthy(xaMtpShieldedBiP(alSub(low, 7, alLen(low))))) {
			return nil
		} else {
			return alEqual(alSub(low, 0, 5), "__xa_")
		}
	} else {
		return nil
	}
}

// Pushes expressions tagged with top-level flag onto the internal-op preflight validation stack.
func xaChkPushExprs(xs any, istop any, acc any) any {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xaChkPushExprs(alTail(xs), istop, alCons(alCons(alHead(xs), istop), acc))
	} else {
		return alCons(alCons(xs, istop), acc)
	}
}

// Pushes all elements of a proper expression list onto the validation worklist, rejecting dotted tails.
func xaChkPushProperList(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xaChkPushProperList(alTail(xs), alCons(alHead(xs), acc))
	} else {
		panic("Malformed expression: improper argument list")
	}
}

// Pushes expressions of a proper list tagged with top-level flag onto the validation stack, rejecting dotted tails.
func xaChkPushProperExprs(xs any, istop any, acc any) any {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xaChkPushProperExprs(alTail(xs), istop, alCons(alCons(alHead(xs), istop), acc))
	} else {
		panic("Malformed expression: improper argument list")
	}
}

// Explicit-stack check ensuring struct/data/type declarations contain no forbidden internal compiler symbols. A
// `#(...)` vector literal in a refinement predicate (the `__xa_vec_lit` form, or a vector object from the daemon's
// reader) has only its elements checked: data, and the holes of a quasiquoted template.
func xaChkDeclLoop(dstk any) any {
	if (dstk == nil) {
		return true
	} else {
		d := alHead(dstk)
		rem := alTail(dstk)
		if symbolp(d) {
			dn := alStr(d)
			if alTruthy(xaChkBadBindP(dn, nil)) {
				panic(alCat("Forbidden internal compiler op in user code: ", dn))
			} else {
				return xaChkDeclLoop(rem)
			}
		} else if alTruthy(xaSymTypeQuoteP(d)) {
			return xaChkDeclLoop(rem)
		} else if (pairp(d) && symbolp(alHead(d)) && alEqual(alStr(alHead(d)), "__xa_vec_lit")) {
			return xaChkDeclLoop(xaFfiPushAny(alTail(d), rem))
		} else if vecp(d) {
			return xaChkDeclLoop(xaAppendFast(xaQqVecToList(d, (alLen(d) - 1), nil), rem))
		} else if pairp(d) {
			return xaChkDeclLoop(xaFfiPushAny(d, rem))
		} else {
			return xaChkDeclLoop(rem)
		}
	}
}

// Validates `let`/`let*`/`par-let` binding names and type specs against reserved internal ops while
// queueing RHS expressions.
func xaChkLetBnds(bnds any, acc any) any {
	if (bnds == nil) {
		return acc
	} else if (pairp(bnds) == nil) {
		return alCons(alCons(bnds, nil), acc)
	} else {
		b := alHead(bnds)
		if pairp(b) {
			v := alHead(b)
			_ok := func() any {
				if symbolp(v) {
					if alTruthy(xaChkBadLocalBindP(alStr(v), true)) {
						panic(alCat("Forbidden internal compiler op in user code: ", alStr(v)))
					} else {
						return true
					}
				} else if pairp(v) {
					vn := alHead(v)
					if symbolp(vn) {
						_vok := func() any { if alTruthy(xaChkBadLocalBindP(alStr(vn), true)) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(vn))) }() }; return true }()
						return xaChkDeclLoop(xaFfiPushAny(alTail(v), nil))
					} else {
						return xaChkDeclLoop([]any{v})
					}
				} else {
					return true
				}
			}()
			return xaChkLetBnds(alTail(bnds), xaChkPushExprs(alTail(b), nil, acc))
		} else {
			_ok := func() any { if (symbolp(b) && alTruthy(xaChkBadLocalBindP(alStr(b), true))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(b))) }() }; return true }()
			return xaChkLetBnds(alTail(bnds), acc)
		}
	}
}

// Queues all test and body subexpressions of `cond` clauses for internal-op and shape validation.
func xaChkCondCls(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else if (pairp(cls) == nil) {
		return alCons(alCons(cls, nil), acc)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaChkCondCls(alTail(cls), xaChkPushExprs(cl, nil, acc))
		} else {
			return xaChkCondCls(alTail(cls), alCons(alCons(cl, nil), acc))
		}
	}
}

// Queues `case` clause bodies for validation while skipping literal datum key lists.
func xaChkCaseCls(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else if (pairp(cls) == nil) {
		return alCons(alCons(cls, nil), acc)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaChkCaseCls(alTail(cls), xaChkPushExprs(alTail(cl), nil, acc))
		} else {
			return xaChkCaseCls(alTail(cls), alCons(alCons(cl, nil), acc))
		}
	}
}

// Explicit-stack validator rejecting forbidden `__xa_*` binders or op heads inside `match`/`recv-match` patterns.
func xaChkPatLoop(pstk any) any {
	if (pstk == nil) {
		return true
	} else {
		p := alHead(pstk)
		rem := alTail(pstk)
		if symbolp(p) {
			pn := alStr(p)
			if alTruthy(xaChkBadLocalBindP(pn, nil)) {
				panic(alCat("Forbidden internal compiler op in user code: ", pn))
			} else {
				return xaChkPatLoop(rem)
			}
		} else if (pairp(p) == nil) {
			return xaChkPatLoop(rem)
		} else {
			hd := alHead(p)
			if symbolp(hd) {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaChkPatLoop(rem)
				} else if alTruthy(xaChkBadBindP(hn, nil)) {
					panic(alCat("Forbidden internal compiler op in user code: ", alStr(hd)))
				} else {
					return xaChkPatLoop(xaFfiPushAny(alTail(p), rem))
				}
			} else {
				return xaChkPatLoop(xaFfiPushAny(p, rem))
			}
		}
	}
}

// Validates patterns and queues guard/body expressions for every clause of a `match` form.
func xaChkMatchCls(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else if (pairp(cls) == nil) {
		return alCons(alCons(cls, nil), acc)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			_pok := xaChkPatLoop([]any{alHead(cl)})
			return xaChkMatchCls(alTail(cls), xaChkPushExprs(alTail(cl), nil, acc))
		} else {
			return xaChkMatchCls(alTail(cls), alCons(alCons(cl, nil), acc))
		}
	}
}

// Validates `recv-match` patterns, `:when` guards, bodies, and `:after` timeout clauses against internal compiler ops.
func xaChkRecvCls(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else if (pairp(cls) == nil) {
		return alCons(alCons(cls, nil), acc)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaChkRecvCls(alTail(cls), alCons(alCons(cl, nil), acc))
		} else {
			pat := alHead(cl)
			if (pairp(pat) && symbolp(alHead(pat)) && alEqual(stringDowncase(alStr(alHead(pat))), ":after")) {
				return xaChkRecvCls(
					alTail(cls),
					xaChkPushExprs(alTail(cl), nil, xaChkPushExprs(alTail(pat), nil, acc)),
				)
			} else {
				_pok := xaChkPatLoop([]any{pat})
				rest := alTail(cl)
				exprs := func() any { if (pairp(rest) && symbolp(alHead(rest)) && alEqual(stringDowncase(alStr(alHead(rest))), ":when")) { return alTail(rest) }; return rest }()
				return xaChkRecvCls(alTail(cls), xaChkPushExprs(exprs, nil, acc))
			}
		}
	}
}

// Validates symbol elements as non-internal binders and queues any compound elements for expression checking.
func xaChkSymsOrExprs(xs any, allowLicm any, rem any) any {
	if (xs == nil) {
		return rem
	} else if (pairp(xs) == nil) {
		if symbolp(xs) {
			if alTruthy(xaChkBadLocalBindP(alStr(xs), allowLicm)) {
				panic(alCat("Forbidden internal compiler op in user code: ", alStr(xs)))
			} else {
				return rem
			}
		} else {
			return alCons(alCons(xs, nil), rem)
		}
	} else {
		x := alHead(xs)
		if symbolp(x) {
			if alTruthy(xaChkBadLocalBindP(alStr(x), allowLicm)) {
				panic(alCat("Forbidden internal compiler op in user code: ", alStr(x)))
			} else {
				return xaChkSymsOrExprs(alTail(xs), allowLicm, rem)
			}
		} else {
			return xaChkSymsOrExprs(alTail(xs), allowLicm, alCons(alCons(x, nil), rem))
		}
	}
}

// Checks whether a `defun` parameter list consists exclusively of symbols or `(name type ...)` specs
// (an inline refinement spec `(x i64 (> x 0))` included), so parameter and `&rest` validation still runs
// on a signature whose earlier parameters carry refinements.
func xaChkParamListP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else {
		p := alHead(ps)
		if symbolp(p) {
			return xaChkParamListP(alTail(ps))
		} else if (pairp(p) && symbolp(alHead(p)) && alTruthy(xaAsmProperListP(p)) && pairp(alTail(p))) {
			return xaChkParamListP(alTail(ps))
		} else {
			return nil
		}
	}
}

// Recognizes the `&rest` variadic marker in a `defun`/`lambda` parameter list. Every reader and
// `string-to-symbol` fold ASCII case on interning, so `&REST` and `|&Rest|` are this very symbol and one
// identity test replaces the per-symbol string copies the whole-program `&rest` scans used to pay.
func xaRestMarkerP(p any) any {
	return alEq(p, alSym("&rest"))
}

// Returns the 0-based position of the `&rest` marker in a parameter list (names or specs), or `-1`.
func xaRestMarkerIdx(ps any, i any) any {
	if (pairp(ps) == nil) {
		return -1
	} else if alTruthy(xaRestMarkerP(alHead(ps))) {
		return i
	} else {
		return xaRestMarkerIdx(alTail(ps), (i + 1))
	}
}

// Tests whether a raw `&rest` annotation denotes a list type (`list` or `(list T)`); a missing annotation
// stays gradual and is accepted.
func xaRestListTypeP(rawt any) any {
	if (rawt == nil) {
		return true
	} else if symbolp(rawt) {
		return alEqual(stringDowncase(alStr(rawt)), "list")
	} else if (pairp(rawt) && symbolp(alHead(rawt))) {
		return alEqual(stringDowncase(alStr(alHead(rawt))), "list")
	} else {
		return nil
	}
}

// Validates a `&rest` annotation that has already been through type-alias expansion: a list type is
// required and `!unique` is rejected.
func xaChkRestType(rawt any) any {
	if alTruthy(xaTypeIsUniqueP(rawt)) {
		panic("Type error: &rest parameter cannot be unique")
	} else if alTruthy(xaBorTypeP(rawt)) {
		panic(xaBorPosMsg())
	} else if alTruthy(xaRestListTypeP(rawt)) {
		return true
	} else {
		panic("Type error: &rest parameter annotation must be a list type")
	}
}

// Validates the raw annotation of the rest parameter following a `&rest` marker, if any.
func xaChkRestTailType(rest any) any {
	if (pairp(rest) && pairp(alHead(rest)) && pairp(alTail(alHead(rest)))) {
		return xaChkRestType(nth(1, alHead(rest)))
	} else {
		return true
	}
}

// Validates the shape of a parameter list after `&rest`: exactly one rest parameter, bare or `(name T)`,
// and never `!unique` (the list-type requirement is enforced after type-alias expansion).
func xaChkRestTail(rest any) any {
	if (pairp(rest) == nil) {
		panic("Type error: &rest must be followed by a rest parameter")
	} else if (!(alTail(rest) == nil)) {
		panic("Type error: no parameters may follow &rest")
	} else if symbolp(alHead(rest)) {
		if alTruthy(xaChkBadLocalBindP(alStr(alHead(rest)), nil)) {
			panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(rest))))
		} else {
			return true
		}
	} else if (pairp(alHead(rest)) &&
		alTruthy(xaAsmProperListP(alHead(rest))) &&
		symbolp(alHead(alHead(rest))) &&
		pairp(alTail(alHead(rest))) &&
		(alTail(alTail(alHead(rest))) == nil)) {
		if alTruthy(xaChkBadLocalBindP(alStr(alHead(alHead(rest))), nil)) {
			panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(alHead(rest)))))
		} else if alTruthy(xaTypeIsUniqueP(nth(1, alHead(rest)))) {
			panic("Type error: &rest parameter cannot be unique")
		} else {
			return xaChkDeclLoop([]any{alHead(rest)})
		}
	} else {
		panic("Type error: invalid &rest parameter specification")
	}
}

// Validates typed `defun`/`lambda` parameter specs, rejecting internal compiler ops and malformed `&rest` tails.
func xaChkTypedParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		if (symbolp(ps) && alTruthy(xaChkBadLocalBindP(alStr(ps), nil))) {
			panic(alCat("Forbidden internal compiler op in user code: ", alStr(ps)))
		} else {
			return true
		}
	} else {
		p := alHead(ps)
		if alTruthy(xaRestMarkerP(p)) {
			return xaChkRestTail(alTail(ps))
		} else if symbolp(p) {
			if alTruthy(xaChkBadLocalBindP(alStr(p), nil)) {
				panic(alCat("Forbidden internal compiler op in user code: ", alStr(p)))
			} else {
				return xaChkTypedParams(alTail(ps))
			}
		} else if pairp(p) {
			_sp := func() any { if (symbolp(alHead(p)) && alTruthy(xaChkStdBindP(alStr(alHead(p))))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(p)))) }() }; return true }()
			_ok := xaChkDeclLoop([]any{p})
			return xaChkTypedParams(alTail(ps))
		} else {
			return xaChkTypedParams(alTail(ps))
		}
	}
}

// Duplicate binder / case-key checks (run on the raw user forms before expansion).
// Extracts the bound symbol from a bare binder or typed `(name ...)` binder spec for duplicate checking.
func xaChkBinderName(b any) any {
	if symbolp(b) {
		return b
	} else if (pairp(b) && symbolp(alHead(b))) {
		return alHead(b)
	} else {
		return nil
	}
}

// Rejects case-insensitive duplicate parameter or variable names in `defun`, `lambda`, `bind`, and `mv-let`.
func xaChkDupBinders(xs any, seen any, what any, ctx any) any {
	if (pairp(xs) == nil) {
		return true
	} else {
		nm := xaChkBinderName(alHead(xs))
		if (nm == nil) {
			return xaChkDupBinders(alTail(xs), seen, what, ctx)
		} else {
			key := stringDowncase(alStr(nm))
			if ((xaSbHasP(key, seen) == nil) == nil) {
				panic(alCat("Duplicate ", alCat(what, alCat(" ", alCat(alStr(nm), alCat(" in ", ctx))))))
			} else {
				return xaChkDupBinders(alTail(xs), xaAvlPut(key, true, seen), what, ctx)
			}
		}
	}
}

// Rejects duplicate variable bindings within parallel `let` and `par-let` binding lists.
func xaChkDupLetBnds(bnds any, seen any, hn any) any {
	if (pairp(bnds) == nil) {
		return true
	} else {
		b := alHead(bnds)
		nm := func() any { if pairp(b) { return xaChkBinderName(alHead(b)) }; return xaChkBinderName(b) }()
		if (nm == nil) {
			return xaChkDupLetBnds(alTail(bnds), seen, hn)
		} else {
			key := stringDowncase(alStr(nm))
			if ((xaSbHasP(key, seen) == nil) == nil) {
				panic(alCat("Duplicate binding ", alCat(alStr(nm), alCat(" in ", hn))))
			} else {
				return xaChkDupLetBnds(alTail(bnds), xaAvlPut(key, true, seen), hn)
			}
		}
	}
}

// Encodes a `case` key datum with a type prefix (`y:`, `n:`, `s:`, `o:`) so distinct types never falsely collide.
func xaChkCaseKeyTag(k any) any {
	if (k == nil) {
		return "o:nil"
	} else if symbolp(k) {
		return alCat("y:", stringDowncase(alStr(k)))
	} else if numberp(k) {
		return alCat("n:", alStr(k))
	} else if stringp(k) {
		return alCat("s:", k)
	} else {
		return alCat("o:", alStr(k))
	}
}

// Inserts `case` clause keys into an AVL set and raises on any duplicate key across arms.
func xaChkCaseKeys(ks any, seen any) any {
	if (pairp(ks) == nil) {
		return seen
	} else {
		tag := xaChkCaseKeyTag(alHead(ks))
		if ((xaSbHasP(tag, seen) == nil) == nil) {
			panic(alCat("Duplicate case key ", func() any { if (alHead(ks) == nil) { return "nil" }; return alStr(alHead(ks)) }()))
		} else {
			return xaChkCaseKeys(alTail(ks), xaAvlPut(tag, true, seen))
		}
	}
}

// Walks all non-default `case` arms to enforce uniqueness of every match key before lowering.
func xaChkCaseDups(cls any, seen any) any {
	if (pairp(cls) == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (pairp(cl) && (xaCaseIsDefHeadP(alHead(cl)) == nil)) {
			hd := alHead(cl)
			return xaChkCaseDups(
				alTail(cls),
				xaChkCaseKeys(
					func() any {
						if pairp(hd) {
							return hd
						} else if (hd == nil) {
							return nil
						} else {
							return []any{hd}
						}
					}(),
					seen,
				),
			)
		} else {
			return xaChkCaseDups(alTail(cls), seen)
		}
	}
}

// Dispatches pre-expansion duplicate-binder and duplicate-case-key checks by special-form head.
func xaChkDupForm(hn any, args any) any {
	if (alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local")) {
		fn0 := func() any { if pairp(args) { return xaDefHdrName(alHead(args)) }; return nil }()
		if ((!(fn0 == nil)) && pairp(alTail(args))) {
			return xaChkDupBinders(nth(1, args), nil, "parameter", alStr(fn0))
		} else {
			return true
		}
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			return xaChkDupBinders(alHead(args), nil, "parameter", "lambda")
		} else {
			return true
		}
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		if pairp(args) {
			return xaChkDupBinders(alHead(args), nil, "variable", hn)
		} else {
			return true
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let")) {
		if pairp(args) {
			return xaChkDupLetBnds(alHead(args), nil, hn)
		} else {
			return true
		}
	} else if (alEqual(hn, "case") && pairp(args)) {
		return xaChkCaseDups(alTail(args), nil)
	} else {
		return true
	}
}

// Special-form shape checks (run on the raw user forms, so every pipeline -- AOT, JIT, sandbox, --eval-fast -- rejects
// malformed special forms with a clear message instead of silently compiling them to nil / the first argument).
// The messages mirror the reference evaluator's.
// Computes the length of a proper list or returns `-1` if the list is improper (dotted).
func xaChkPlen(xs any, n any) any {
	if pairp(xs) {
		return xaChkPlen(alTail(xs), (n + 1))
	} else if (xs == nil) {
		return n
	} else {
		return -1
	}
}

// Identifies special forms whose argument list shape and arity are strictly checked before expansion.
func xaChkShapeSpecialP(hn any) any {
	return xaStrIn(
		hn,
		"if",
		"let",
		"par-let",
		"let*",
		"quote",
		"setq",
		"while",
		"lambda",
		"bind",
		"mv-let",
		"case",
		"cond",
		"defvar",
		"match",
		"recv-match",
		"def",
		"defun",
		"def-",
		"defun-local",
		"return-val",
		"progn",
		"and",
		"or",
		"with-arena",
		"catch-return",
		"values",
		"future",
		"->>",
		"quasiquote",
		"unquote",
		"unquote-splicing",
	)
}

// Validates that a `let`/`let*`/`par-let` binding list is a proper list of 2-element `(binder init)` pairs.
func xaChkShapeLetBnds(bnds any, hn any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) == nil) {
		panic(alCat("Malformed ", alCat(hn, " bindings list")))
	} else {
		b := alHead(bnds)
		n := func() any { if pairp(b) { return xaChkPlen(b, 0) }; return -1 }()
		if (alEqual(n, 2) &&
			((alHead(b) == nil) == nil) &&
			(symbolp(alHead(b)) || (pairp(alHead(b)) && symbolp(alHead(alHead(b)))))) {
			return xaChkShapeLetBnds(alTail(bnds), hn)
		} else {
			panic(alCat("Invalid ", alCat(hn, alCat(" binding: ", formatSexp(b)))))
		}
	}
}

// Validates that a parameter list is a proper list of non-nil symbols or `(symbol ...)` typed specs.
func xaChkShapeParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		panic("Malformed argument list")
	} else {
		p := alHead(ps)
		if ((symbolp(p) && ((p == nil) == nil)) || (pairp(p) && symbolp(alHead(p)))) {
			return xaChkShapeParams(alTail(ps))
		} else {
			panic("Malformed argument list")
		}
	}
}

// Validates that a `lambda`/`bind`/`mv-let` parameter list contains only non-nil symbols or 2-element `(sym Type)` pairs without `!` unique types.
func xaChkShapeLamBindParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		panic("Malformed argument list")
	} else {
		p := alHead(ps)
		if (symbolp(p) && ((p == nil) == nil)) {
			return xaChkShapeLamBindParams(alTail(ps))
		} else if (pairp(p) && alEqual(xaChkPlen(p, 0), 2) && symbolp(alHead(p)) && ((alHead(p) == nil) == nil)) {
			if alTruthy(xaTypeIsUniqueP(nth(1, p))) {
				panic("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)")
			} else {
				_b := xaBorChkLambdaParam(nth(1, p))
				return xaChkShapeLamBindParams(alTail(ps))
			}
		} else {
			panic("Malformed argument list")
		}
	}
}

// Validates `case` clause syntax, rejecting improper datum lists and duplicate `else`/`t` default arms.
func xaChkShapeCaseCls(cls any, seen any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			panic("Malformed case clauses")
		} else if (xaChkPlen(cl, 0) < 1) {
			panic("Malformed case clauses")
		} else if (pairp(alHead(cl)) && (xaChkPlen(alHead(cl), 0) < 0)) {
			panic("Malformed case datum list")
		} else if alTruthy(xaCaseIsDefHeadP(alHead(cl))) {
			if alTruthy(seen) {
				panic("Duplicate else clause in case")
			} else {
				return xaChkShapeCaseCls(alTail(cls), true)
			}
		} else {
			return xaChkShapeCaseCls(alTail(cls), seen)
		}
	}
}

// Validates that every `cond` clause is a non-empty proper list.
func xaChkShapeCondCls(cls any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (cl == nil) {
			panic("Empty cond clause")
		} else if (xaChkPlen(cl, 0) < 1) {
			panic("Malformed cond clauses")
		} else {
			return xaChkShapeCondCls(alTail(cls))
		}
	}
}

// Validates that every `match` clause is a non-empty proper list.
func xaChkShapeMatchCls(cls any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (xaChkPlen(cl, 0) < 1) {
			panic("Malformed match clauses")
		} else {
			return xaChkShapeMatchCls(alTail(cls))
		}
	}
}

// Second half of special-form shape validation covering `case`, `cond`, `defvar`, `match`, `def*`,
// `return-val`, `future`, and `->>`.
func xaChkShapeFormB(hn any, args any, n any) any {
	if alEqual(hn, "case") {
		if (n < 1) {
			panic("case requires a key expression")
		} else {
			return xaChkShapeCaseCls(alTail(args), nil)
		}
	} else if alEqual(hn, "cond") {
		return xaChkShapeCondCls(args)
	} else if alEqual(hn, "defvar") {
		if (alEqual(n, 2) && symbolp(alHead(args)) && ((alHead(args) == nil) == nil)) {
			return true
		} else {
			panic("defvar requires name and value")
		}
	} else if alEqual(hn, "match") {
		if (n < 1) {
			panic("match requires a scrutinee expression")
		} else {
			return xaChkShapeMatchCls(alTail(args))
		}
	} else if alEqual(hn, "recv-match") {
		if (n < 1) {
			panic("recv-match: expected at least one clause")
		} else {
			return xaChkShapeMatchCls(args)
		}
	} else if (alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local")) {
		if ((n >= 3) && symbolp(alHead(args)) && ((alHead(args) == nil) == nil)) {
			return xaChkShapeParams(nth(1, args))
		} else if ((n >= 3) &&
			pairp(alHead(args)) &&
			alTruthy(xaAsmProperListP(alHead(args))) &&
			symbolp(alHead(alHead(args))) &&
			((alHead(alHead(args)) == nil) == nil)) {
			hi := xaParseFnHdr(alHead(args), "Function error")
			_rl := xaVecnChkSigRoles(hi, args)
			return xaChkShapeParams(nth(1, args))
		} else {
			panic("defun requires name, params, and body")
		}
	} else if alEqual(hn, "return-val") {
		if (n > 1) {
			panic("return-val expects at most 1 arg")
		} else {
			return true
		}
	} else if alEqual(hn, "future") {
		if alEqual(n, 1) {
			return true
		} else {
			panic("future expects 1 arg")
		}
	} else if alEqual(hn, "->>") {
		if (n < 1) {
			panic("Syntax error: ->> requires at least 1 argument")
		} else {
			return xaChkShapeThreadSteps(alTail(args))
		}
	} else {
		return true
	}
}

// Reports whether a lambda return type (or any slot of `(values ...)`) contains an unsupported `!` uniqueness annotation;
// a dotted `(values i64 . str)` tail is no slot, so it is left to type validation's clean error.
func xaLamRetHasUniqListP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaTypeIsUniqueP(alHead(xs))) {
		return true
	} else {
		return xaLamRetHasUniqListP(alTail(xs))
	}
}

// Reports whether a lambda `-> RetType` annotation uses `!` uniqueness (including inside `(values ...)`).
func xaLamRetHasUniqP(rt any) any {
	if alTruthy(xaTypeIsUniqueP(rt)) {
		return true
	} else if (pairp(rt) &&
		symbolp(alHead(rt)) &&
		alEqual(stringDowncase(alStr(alHead(rt))), "values") &&
		pairp(alTail(rt))) {
		return xaLamRetHasUniqListP(alTail(rt))
	} else {
		return nil
	}
}

// First half of special-form shape validation covering `if`, `let*`, quote/quasiquote forms, `setq`,
// `while`, `lambda`, and `mv-let`.
func xaChkShapeFormA(hn any, args any, n any) any {
	if alEqual(hn, "if") {
		if ((n < 2) || (n > 3)) {
			panic("Malformed if")
		} else {
			return true
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
		if (n < 2) {
			panic(alCat("Malformed ", hn))
		} else {
			return xaChkShapeLetBnds(alHead(args), hn)
		}
	} else if alEqual(hn, "quote") {
		if alEqual(n, 1) {
			return true
		} else {
			panic("quote expects 1 arg")
		}
	} else if alEqual(hn, "quasiquote") {
		if alEqual(n, 1) {
			return true
		} else {
			panic("quasiquote expects 1 arg")
		}
	} else if alEqual(hn, "unquote") {
		if alEqual(n, 1) {
			return true
		} else {
			panic("unquote expects 1 arg")
		}
	} else if alEqual(hn, "unquote-splicing") {
		if alEqual(n, 1) {
			return true
		} else {
			panic("unquote-splicing expects 1 arg")
		}
	} else if alEqual(hn, "setq") {
		if (alEqual(n, 2) == nil) {
			panic("Malformed setq")
		} else if (symbolp(alHead(args)) && ((alHead(args) == nil) == nil)) {
			return true
		} else {
			panic(alCat("setq target must be symbol: ", formatSexp(alHead(args))))
		}
	} else if alEqual(hn, "while") {
		if (n < 1) {
			panic("Malformed while")
		} else {
			return true
		}
	} else if alEqual(hn, "lambda") {
		if (n < 2) {
			panic("lambda requires params and body")
		} else if (pairp(alTail(args)) && symbolp(nth(1, args)) && alEqual(alStr(nth(1, args)), "->") && (n < 4)) {
			panic("Malformed lambda: -> return type requires a body")
		} else if (pairp(alTail(args)) &&
			symbolp(nth(1, args)) &&
			alEqual(alStr(nth(1, args)), "->") &&
			alTruthy(xaLamRetHasUniqP(nth(2, args)))) {
			panic("Type error: uniqueness annotation ! is not supported in lambda return type")
		} else {
			return xaChkShapeLamBindParams(xaRefLamStripPreds(alHead(args)))
		}
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		if (n < 3) {
			panic("mv-let requires vars, producer, and body")
		} else {
			return xaChkShapeLamBindParams(alHead(args))
		}
	} else {
		return xaChkShapeFormB(hn, args, n)
	}
}

// Enforces proper argument list and arity/shape invariants for all recognized special forms before expansion.
func xaChkShapeForm(hn any, args any) any {
	if alTruthy(xaChkShapeSpecialP(hn)) {
		n := xaChkPlen(args, 0)
		if (n < 0) {
			panic(alCat("Malformed ", alCat(hn, ": improper argument list")))
		} else {
			return xaChkShapeFormA(hn, args, n)
		}
	} else {
		return true
	}
}

// Runs shape, duplicate-binder, and internal-op checks on a compound user form before macro expansion.
func xaChkInternalForm(hd any, hn any, args any, istop any, rem any, allowStash any) any {
	_shape := xaChkShapeForm(hn, args)
	if alEqual(hn, "quote") {
		return xaCheckInternalLoop(rem, allowStash)
	} else if alEqual(hn, "__xa_vec_lit") {
		if (xaChkPlen(args, 0) < 0) {
			panic("Malformed vector literal: improper argument list")
		} else {
			return xaCheckInternalLoop(rem, allowStash)
		}
	} else {
		_dup := xaChkDupForm(hn, args)
		return xaChkInternalFormB(hd, hn, args, istop, rem, allowStash)
	}
}

// Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto the top-level-tagged
// check stack.
func xaChkPushQqUnq(stk any, out any) any {
	if (stk == nil) {
		return out
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		d := alTail(it)
		if (pairp(e) == nil) {
			return xaChkPushQqUnq(rem, out)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return xaChkPushQqUnq(xaFfiPushEnvExprs(tl, d, rem), out)
			} else if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "unquote") ||
					alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if alEqual(d, 0) {
					return xaChkPushQqUnq(rem, alCons(alCons(alHead(tl), nil), out))
				} else {
					return xaChkPushQqUnq(alCons(alCons(alHead(tl), (d - 1)), rem), out)
				}
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return xaChkPushQqUnq(alCons(alCons(alHead(tl), (d + 1)), rem), out)
			} else {
				return xaChkPushQqUnq(alCons(alCons(hd, d), alCons(alCons(tl, d), rem)), out)
			}
		}
	}
}

// Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto a flat symbol-check stack.
func xaChkPushQqUnqRaw(stk any, out any) any {
	if (stk == nil) {
		return out
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		d := alTail(it)
		if (pairp(e) == nil) {
			return xaChkPushQqUnqRaw(rem, out)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return xaChkPushQqUnqRaw(xaFfiPushEnvExprs(tl, d, rem), out)
			} else if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "unquote") ||
					alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if alEqual(d, 0) {
					return xaChkPushQqUnqRaw(rem, alCons(alHead(tl), out))
				} else {
					return xaChkPushQqUnqRaw(alCons(alCons(alHead(tl), (d - 1)), rem), out)
				}
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return xaChkPushQqUnqRaw(alCons(alCons(alHead(tl), (d + 1)), rem), out)
			} else {
				return xaChkPushQqUnqRaw(alCons(alCons(hd, d), alCons(alCons(tl, d), rem)), out)
			}
		}
	}
}

// Validates `defmacro` parameter lists (including dotted rest params) against forbidden internal compiler names.
func xaChkDefmacroParamsBad(ps any) any {
	if (ps == nil) {
		return true
	} else if symbolp(ps) {
		if alTruthy(xaChkBadLocalBindP(alStr(ps), nil)) {
			panic(alCat("Forbidden internal compiler op in user code: ", alStr(ps)))
		} else {
			return true
		}
	} else if pairp(ps) {
		p := alHead(ps)
		_ok := func() any { if (symbolp(p) && alTruthy(xaChkBadLocalBindP(alStr(p), nil))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(p))) }() }; return true }()
		return xaChkDefmacroParamsBad(alTail(ps))
	} else {
		return true
	}
}

// Dispatches per-special-form traversal rules for the pre-expansion internal-op security and hygiene check; a top-level
// `module` body is walked as top-level forms (as in the frontend scan), so its definitions get definition rules.
func xaChkInternalFormB(hd any, hn any, args any, istop any, rem any, allowStash any) any {
	if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		return xaCheckInternalLoop(rem, allowStash)
	} else if alEqual(hn, "quasiquote") {
		if (pairp(args) && (alTail(args) == nil)) {
			return xaCheckInternalLoop(xaChkPushQqUnq([]any{alCons(alHead(args), 0)}, rem), allowStash)
		} else {
			return xaCheckInternalLoop(rem, allowStash)
		}
	} else if (alTruthy(istop) && alEqual(hn, "defmacro")) {
		if (pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
			_mok := func() any { if (symbolp(alHead(args)) && alTruthy(xaChkBadBindP(alStr(alHead(args)), nil))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(args)))) }() }; return true }()
			_pok := xaChkDefmacroParamsBad(nth(1, args))
			return xaCheckInternalLoop(xaChkPushExprs(alTail(alTail(args)), nil, rem), allowStash)
		} else {
			return xaCheckInternalLoop(rem, allowStash)
		}
	} else if alTruthy(xaChkBadOpHeadOpts(hn, allowStash)) {
		panic(alCat("Forbidden internal compiler op in user code: ", alStr(hd)))
	} else if (alTruthy(istop) && alEqual(hn, "trait")) {
		return xaCheckInternalLoop(xaChkTraitArgs(args, rem), allowStash)
	} else if (alTruthy(istop) && alEqual(hn, "impl")) {
		if pairp(args) {
			_dok := xaChkDeclLoop([]any{alHead(args)})
			return xaCheckInternalLoop(xaChkPushExprs(alTail(args), true, rem), allowStash)
		} else {
			return xaCheckInternalLoop(rem, allowStash)
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
		if pairp(args) {
			return xaCheckInternalLoop(
				xaChkPushExprs(alTail(args), nil, xaChkLetBnds(alHead(args), rem)),
				allowStash,
			)
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if alEqual(hn, "cond") {
		return xaCheckInternalLoop(xaChkCondCls(args, rem), allowStash)
	} else if alEqual(hn, "case") {
		if pairp(args) {
			return xaCheckInternalLoop(
				alCons(alCons(alHead(args), nil), xaChkCaseCls(alTail(args), rem)),
				allowStash,
			)
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if alEqual(hn, "match") {
		if pairp(args) {
			return xaCheckInternalLoop(
				alCons(alCons(alHead(args), nil), xaChkMatchCls(alTail(args), rem)),
				allowStash,
			)
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if alEqual(hn, "recv-match") {
		return xaCheckInternalLoop(xaChkRecvCls(args, rem), allowStash)
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			_pok := xaChkTypedParams(alHead(args))
			lh := xaParseLambdaHdr(args)
			_rok := func() any { if alTruthy(nth(2, lh)) { return xaChkDeclLoop([]any{nth(3, lh)}) }; return true }()
			return xaCheckInternalLoop(xaChkPushExprs(nth(4, lh), nil, rem), allowStash)
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
		if pairp(args) {
			_pok := xaChkTypedParams(alHead(args))
			return xaCheckInternalLoop(xaChkPushExprs(alTail(args), nil, rem), allowStash)
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if (alEqual(hn, "setq") || alEqual(hn, "defvar")) {
		if pairp(args) {
			vn := alHead(args)
			if symbolp(vn) {
				if alTruthy(xaChkBadLocalBindP(alStr(vn), alEqual(hn, "setq"))) {
					panic(alCat("Forbidden internal compiler op in user code: ", alStr(vn)))
				} else {
					return xaCheckInternalLoop(xaChkPushExprs(alTail(args), nil, rem), allowStash)
				}
			} else {
				return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
			}
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if (alTruthy(istop) &&
		(alEqual(hn, "defun") ||
			alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local"))) {
		fn := func() any { if pairp(args) { return xaDefHdrName(alHead(args)) }; return nil }()
		if ((!(fn == nil)) && pairp(alTail(args)) && alTruthy(xaChkParamListP(nth(1, args)))) {
			_fnok := func() any { if alTruthy(xaChkBadBindP(alStr(fn), nil)) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(fn))) }() }; return true }()
			_hdok := func() any { if pairp(alHead(args)) { return xaChkDeclLoop([]any{alHead(args)}) }; return true }()
			_pok := xaChkTypedParams(nth(1, args))
			rest := alTail(alTail(args))
			if alTruthy(xaDefunHasRetP(rest)) {
				_rok := xaChkDeclLoop([]any{nth(1, rest)})
				return xaCheckInternalLoop(xaChkPushExprs(alTail(alTail(rest)), nil, rem), allowStash)
			} else {
				return xaCheckInternalLoop(xaChkPushExprs(rest, nil, rem), allowStash)
			}
		} else {
			return xaCheckInternalLoop(xaChkPushExprs(args, nil, rem), allowStash)
		}
	} else if (alTruthy(istop) &&
		(alEqual(hn, "defstruct") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type"))) {
		_dok := xaChkDeclLoop(xaFfiPushAny(xaNtDeclArgs(hn, args), nil))
		return xaCheckInternalLoop(rem, allowStash)
	} else if (alTruthy(istop) && alEqual(hn, "export")) {
		return xaCheckInternalLoop(xaChkSymsOrExprs(args, nil, rem), allowStash)
	} else if (alTruthy(istop) && (alEqual(hn, "extern-c") || alEqual(hn, "export-c"))) {
		_dok := xaChkDeclLoop(xaFfiPushAny(args, nil))
		return xaCheckInternalLoop(rem, allowStash)
	} else if (alTruthy(istop) && alEqual(hn, "module") && pairp(args) && alTruthy(xaAsmProperListP(args))) {
		return xaCheckInternalLoop(
			alCons(alCons(alHead(args), nil), xaChkPushExprs(alTail(args), true, rem)),
			allowStash,
		)
	} else {
		return xaCheckInternalLoop(xaChkPushProperExprs(args, nil, rem), allowStash)
	}
}

// Explicit-stack driver checking all user forms for malformed special forms, duplicate binders, and
// forbidden `__xa_*` ops.
func xaCheckInternalLoop(stk any, allowStash any) any {
	if (stk == nil) {
		return true
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		istop := alTail(top)
		if symbolp(expr) {
			sn := alStr(expr)
			if alTruthy(xaChkBadValSymP(sn)) {
				panic(alCat("Forbidden internal compiler op in user code: ", sn))
			} else {
				return xaCheckInternalLoop(rem, allowStash)
			}
		} else if (pairp(expr) == nil) {
			return xaCheckInternalLoop(rem, allowStash)
		} else {
			hd := alHead(expr)
			if symbolp(hd) {
				return xaChkInternalForm(hd, stringDowncase(alStr(hd)), alTail(expr), istop, rem, allowStash)
			} else {
				return xaCheckInternalLoop(xaChkPushProperExprs(expr, nil, rem), allowStash)
			}
		}
	}
}

// Preflight gate ensuring forms contain no malformed special forms, duplicate binders, or internal ops
// (optionally allowing host stash ops in trusted evaluator builds).
func xaCheckNoInternalOpsOpts(forms any, allowStash any) any {
	return xaCheckInternalLoop(xaChkPushExprs(forms, true, nil), allowStash)
}

// Preflight gate ensuring raw user code contains no malformed special forms, duplicate binders, or internal
// `__xa_*` ops.
func xaCheckNoInternalOps(forms any) any {
	return xaCheckNoInternalOpsOpts(forms, nil)
}

// Zero-alloc spine walker for `xa-chk-int-syms-loop`, walking list tails in place and filtering heads by identity
// and first byte before calling `string-downcase`.
// local
func xaChkIntSymsSpine(xs any, rem any, allowStash any) any {
	if pairp(xs) {
		e := alHead(xs)
		tl := alTail(xs)
		if pairp(e) {
			return xaChkIntSymsLoop(
				alCons(e, func() any { if (tl == nil) { return rem }; return alCons(alCons(0, tl), rem) }()),
				allowStash,
			)
		} else if symbolp(e) {
			sn := alStr(e)
			if alTruthy(xaChkBadValSymP(sn)) {
				panic(alCat("Forbidden internal compiler op in user code: ", sn))
			} else {
				return xaChkIntSymsSpine(tl, rem, allowStash)
			}
		} else {
			return xaChkIntSymsSpine(tl, rem, allowStash)
		}
	} else if symbolp(xs) {
		sn := alStr(xs)
		if alTruthy(xaChkBadValSymP(sn)) {
			panic(alCat("Forbidden internal compiler op in user code: ", sn))
		} else {
			return xaChkIntSymsLoop(rem, allowStash)
		}
	} else {
		return xaChkIntSymsLoop(rem, allowStash)
	}
}

// Lightweight explicit-stack scan rejecting forbidden `__xa_*` symbols without re-running full special-form
// shape checks.
func xaChkIntSymsLoop(stk any, allowStash any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			sn := alStr(e)
			if alTruthy(xaChkBadValSymP(sn)) {
				panic(alCat("Forbidden internal compiler op in user code: ", sn))
			} else {
				return xaChkIntSymsLoop(rem, allowStash)
			}
		} else if (pairp(e) == nil) {
			return xaChkIntSymsLoop(rem, allowStash)
		} else if alEq(alHead(e), 0) {
			return xaChkIntSymsSpine(alTail(e), rem, allowStash)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
				return xaChkIntSymsLoop(rem, allowStash)
			} else if alEq(hd, alSym("quasiquote")) {
				if (pairp(tl) && (alTail(tl) == nil)) {
					return xaChkIntSymsLoop(xaChkPushQqUnqRaw([]any{alCons(alHead(tl), 0)}, rem), allowStash)
				} else {
					return xaChkIntSymsLoop(rem, allowStash)
				}
			} else if symbolp(hd) {
				raw := alStr(hd)
				n := alLen(raw)
				c0 := func() any { if (n > 0) { return alAt(raw, 0) }; return 0 }()
				if (((n >= 5) && (c0 == 95) && (alAt(raw, 1) == 95)) ||
					(((n == 5) || (n == 10)) && ((c0 == 113) || (c0 == 81))) ||
					((n == 6) && ((c0 == 115) || (c0 == 83))) ||
					((n == 9) && ((c0 == 100) || (c0 == 68)))) {
					hn := stringDowncase(raw)
					if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
						return xaChkIntSymsLoop(rem, allowStash)
					} else if alEqual(hn, "quasiquote") {
						if (pairp(tl) && (alTail(tl) == nil)) {
							return xaChkIntSymsLoop(xaChkPushQqUnqRaw([]any{alCons(alHead(tl), 0)}, rem), allowStash)
						} else {
							return xaChkIntSymsLoop(rem, allowStash)
						}
					} else if alTruthy(xaChkBadOpHeadOpts(hn, allowStash)) {
						panic(alCat("Forbidden internal compiler op in user code: ", alStr(hd)))
					} else {
						return xaChkIntSymsSpine(xaNtDeclArgs(hn, tl), rem, allowStash)
					}
				} else {
					return xaChkIntSymsSpine(tl, rem, allowStash)
				}
			} else {
				return xaChkIntSymsSpine(e, rem, allowStash)
			}
		}
	}
}

// Post-module/macro guard ensuring expanded code introduces no forbidden `__xa_*` references
// (optionally allowing host stash ops in trusted evaluator builds).
func xaCheckNoInternalSymsOnlyOpts(forms any, allowStash any) any {
	return xaChkIntSymsLoop(xaFfiPushAny(forms, nil), allowStash)
}

// Post-module/macro guard ensuring expanded code introduces no forbidden user-facing `__xa_*` symbol references.
func xaCheckNoInternalSymsOnly(forms any) any {
	return xaCheckNoInternalSymsOnlyOpts(forms, nil)
}

