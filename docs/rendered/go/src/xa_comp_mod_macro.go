// [Alien pure view (go) | 223 fns, 0 structs | 20 effectful]
// effects: xa-jit-call=2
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alApply(fn any, args any) any { _ = args; return fn }

// Check whether an S-expression form is a `(defmacro ...)` definition.
func xaUmacFormIsDefmacroP(f any) any {
	return (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "defmacro"))
}

// Iteratively scan top-level forms and nested `(module ...)` blocks to detect any `defmacro` definition.
func xaUmacHasDefmacroLoop(stk any) any {
	if (pairp(stk) == nil) {
		return nil
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaUmacFormIsDefmacroP(f)) {
			return true
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			return xaUmacHasDefmacroLoop(xaModPushAny(alTail(alTail(f)), rem))
		} else {
			return xaUmacHasDefmacroLoop(rem)
		}
	}
}

// Zero-alloc single-pass macro-free pre-scan combining `defmacro` detection, `(progn ...)` declaration rejection, and
// forbidden `__xam_*` definition checks while preserving exact error precedence (returns `t` if any `defmacro` exists).
// local
func xaUmacScanMfLoop(stk any, pgErr any, xamErr any) any {
	if (pairp(stk) == nil) {
		if (!(pgErr == nil)) {
			panic(pgErr)
		} else if (!(xamErr == nil)) {
			panic(xamErr)
		} else {
			return nil
		}
	} else {
		it := alHead(stk)
		inPg := alHead(it)
		f := alTail(it)
		rem := alTail(stk)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "defmacro") {
				if alTruthy(inPg) {
					if pairp(alTail(f)) {
						pe := func() any { if (pgErr == nil) { return alCat("defmacro must be a top-level form, not inside (progn ...): ", formatSexp(nth(1, f))) }; return pgErr }()
						return xaUmacScanMfLoop(rem, pe, xamErr)
					} else {
						return xaUmacScanMfLoop(rem, pgErr, xamErr)
					}
				} else {
					return true
				}
			} else if (alTruthy(inPg) && pairp(alTail(f)) && (alEqual(hn, "trait") || alEqual(hn, "impl"))) {
				pe := func() any { if (pgErr == nil) { return alCat("Trait error: ", alCat(hn, " must be a top-level form, not inside (progn ...)")) }; return pgErr }()
				return xaUmacScanMfLoop(rem, pe, xamErr)
			} else if (pairp(alTail(f)) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local"))) {
				fn := xaDefHdrName(nth(1, f))
				xe := func() any { if ((xamErr == nil) && (!(fn == nil)) && alTruthy(xaUmacXamPfxP(alStr(fn)))) { return alCat("Forbidden internal macro symbol in user code: ", alStr(fn)) }; return xamErr }()
				return xaUmacScanMfLoop(rem, pgErr, xe)
			} else if (alEqual(hn, "module") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				return xaUmacScanMfLoop(xaUmacTagForms(alTail(alTail(f)), inPg, rem), pgErr, xamErr)
			} else if (alEqual(hn, "progn") && pairp(alTail(f))) {
				return xaUmacScanMfLoop(xaUmacTagForms(alTail(f), true, rem), pgErr, xamErr)
			} else {
				return xaUmacScanMfLoop(rem, pgErr, xamErr)
			}
		} else {
			return xaUmacScanMfLoop(rem, pgErr, xamErr)
		}
	}
}

// Top-level zero-alloc spine walk avoiding `(nil . f)` tag consing on plain macro-free programs.
// local
func xaUmacScanMfTop(forms any, pgErr any, xamErr any) any {
	if (pairp(forms) == nil) {
		if (!(pgErr == nil)) {
			panic(pgErr)
		} else if (!(xamErr == nil)) {
			panic(xamErr)
		} else {
			return nil
		}
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "defmacro") {
				return true
			} else if (pairp(alTail(f)) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local"))) {
				fn := xaDefHdrName(nth(1, f))
				xe := func() any { if ((xamErr == nil) && (!(fn == nil)) && alTruthy(xaUmacXamPfxP(alStr(fn)))) { return alCat("Forbidden internal macro symbol in user code: ", alStr(fn)) }; return xamErr }()
				return xaUmacScanMfTop(rem, pgErr, xe)
			} else if (alEqual(hn, "module") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				return xaUmacScanMfLoop(
					xaUmacTagForms(alTail(alTail(f)), nil, xaUmacTagForms(rem, nil, nil)),
					pgErr,
					xamErr,
				)
			} else if (alEqual(hn, "progn") && pairp(alTail(f))) {
				return xaUmacScanMfLoop(xaUmacTagForms(alTail(f), true, xaUmacTagForms(rem, nil, nil)), pgErr, xamErr)
			} else {
				return xaUmacScanMfTop(rem, pgErr, xamErr)
			}
		} else {
			return xaUmacScanMfTop(rem, pgErr, xamErr)
		}
	}
}

// Fast check determining whether a program contains any user `defmacro` requiring native sandbox expansion.
func xaUmacHasDefmacroP(forms any) any {
	return xaUmacHasDefmacroLoop(forms)
}

// Push all elements of a vector literal onto a symbol-scanning worklist.
func xaUmacPushVec(v any, i any, n any, stk any) any {
	if (i >= n) {
		return stk
	} else {
		return xaUmacPushVec(v, (i + 1), n, alCons(alAt(v, i), stk))
	}
}

// Check whether a symbol name begins with the expander's reserved `__xam_` prefix.
func xaUmacXamPfxP(s any) any {
	return ((alLen(s) >= 6) &&
		(alAt(s, 0) == 95) &&
		(alAt(s, 1) == 95) &&
		alEqual(alSub(stringDowncase(s), 0, 6), "__xam_"))
}

// Verify the digit-and-underscore suffix of a compiler-generated `__xam_p<digits>_<name>` hygienic macro parameter.
func xaUmacXamPreDigitsP(low any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(low, i)
		if alEqual(c, 95) {
			return ((i > 7) && ((i + 1) < n))
		} else if ((c >= 48) && (c <= 57)) {
			return xaUmacXamPreDigitsP(low, (i + 1), n)
		} else {
			return nil
		}
	}
}

// Recognize a valid compiler-synthesized `__xam_p<N>_<name>` pre-pass hygienic symbol.
func xaUmacXamPreP(s any) any {
	low := stringDowncase(s)
	n := alLen(low)
	return alAnd(
		(n >= 10),
		func() any {
			return alAnd(
				alEqual(alSub(low, 0, 7), "__xam_p"),
				func() any {
					return xaUmacXamPreDigitsP(low, 7, n)
				},
			)
		},
	)
}

// Check whether a symbol violates the reserved `__xam_` namespace (optionally allowing `__xam_p*` placeholders).
func xaUmacXamBadP(s any, allowPre any) any {
	return alAnd(xaUmacXamPfxP(s), func() any { return ((allowPre == nil) || (xaUmacXamPreP(s) == nil)) })
}

// Walk user code (lists and vectors) rejecting any forbidden `__xam_*` symbol.
func xaUmacChkNoXamIn(stk any, allowPre any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			if alTruthy(xaUmacXamBadP(alStr(e), allowPre)) {
				panic(alCat("Forbidden internal macro symbol in user code: ", alStr(e)))
			} else {
				return xaUmacChkNoXamIn(rem, allowPre)
			}
		} else if pairp(e) {
			return xaUmacChkNoXamIn(alCons(alHead(e), alCons(alTail(e), rem)), allowPre)
		} else if vecp(e) {
			return xaUmacChkNoXamIn(xaUmacPushVec(e, 0, alLen(e), rem), allowPre)
		} else {
			return xaUmacChkNoXamIn(rem, allowPre)
		}
	}
}

// Walk user code rejecting any `__xam_p*` placeholder symbol before hygienic rewriting.
func xaUmacChkNoXamPreOnly(stk any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			if alTruthy(xaUmacXamPreP(alStr(e))) {
				panic(alCat("Forbidden internal macro symbol in user code: ", alStr(e)))
			} else {
				return xaUmacChkNoXamPreOnly(rem)
			}
		} else if pairp(e) {
			return xaUmacChkNoXamPreOnly(alCons(alHead(e), alCons(alTail(e), rem)))
		} else if vecp(e) {
			return xaUmacChkNoXamPreOnly(xaUmacPushVec(e, 0, alLen(e), rem))
		} else {
			return xaUmacChkNoXamPreOnly(rem)
		}
	}
}

// Recognize a capability annotation symbol starting with `!` (such as `!fs` or `!net`).
func xaUmacCapAtomP(x any) any {
	return (symbolp(x) && (alLen(alStr(x)) > 1) && alEqual(alAt(alStr(x), 0), 33))
}

// Recognize a single `!cap` symbol or parenthesized `(!cap ...)` capability list on a function header.
func xaUmacCapSpecP(x any) any {
	return alOr(
		xaUmacCapAtomP(x),
		func() any {
			return alAnd(pairp(x), func() any { return xaUmacCapAtomP(alHead(x)) })
		},
	)
}

// Predicate identifying core special forms, keywords, and internal prefixes that a user `defmacro` is forbidden to redefine.
func xaUmacReservedP(hn any) any {
	return (alEqual(hn, "nil") ||
		alEqual(hn, "t") ||
		alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "dyn") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "type") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "law") ||
		alEqual(hn, "bidi-law") ||
		alEqual(hn, "verify-theorem") ||
		alEqual(hn, "requires") ||
		alEqual(hn, "ensures") ||
		alEqual(hn, "decreases") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
		alEqual(hn, "newtype") ||
		((alLen(hn) >= 5) && alEqual(alSub(hn, 0, 5), "__xa_")) ||
		((alLen(hn) >= 6) && alEqual(alSub(hn, 0, 6), "__xam_")) ||
		((alLen(hn) >= 7) && alEqual(alSub(hn, 0, 7), "xa-std-")) ||
		((alLen(hn) >= 8) && alEqual(alSub(hn, 0, 8), "xa-pvec-")))
}

// Parse and validate a `defmacro` parameter list (fixed params plus optional dotted or `&rest` tail), rejecting duplicates/reserved names.
func xaUmacParseParamsLoop(ps any, seen any, fixed any, mname any) any {
	if (ps == nil) {
		return alCons(reverse(fixed), nil)
	} else if symbolp(ps) {
		pn := stringDowncase(alStr(ps))
		if (alEqual(pn, "nil") ||
			alEqual(pn, "t") ||
			alEqual(pn, "&rest") ||
			alTruthy(xaUmacXamPfxP(pn)) ||
			alTruthy(xaChkBadBindP(pn, nil))) {
			panic(alCat("Invalid defmacro rest parameter in ", mname))
		} else if (!(xaAvlGet(pn, seen) == nil)) {
			panic(alCat("Duplicate defmacro parameter ", alCat(pn, alCat(" in ", mname))))
		} else {
			return alCons(reverse(fixed), ps)
		}
	} else if pairp(ps) {
		p := alHead(ps)
		tl := alTail(ps)
		if ((symbolp(p) == nil) || (p == nil) || alEq(p, true)) {
			panic(alCat("Invalid defmacro parameter in ", mname))
		} else {
			pn := stringDowncase(alStr(p))
			if alEqual(pn, "&rest") {
				if ((pairp(tl) == nil) ||
					(!(alTail(tl) == nil)) ||
					(symbolp(alHead(tl)) == nil) ||
					(alHead(tl) == nil) ||
					alEq(alHead(tl), true)) {
					panic(alCat("Malformed &rest parameter in defmacro ", mname))
				} else {
					rn := stringDowncase(alStr(alHead(tl)))
					if (alEqual(rn, "&rest") || alTruthy(xaUmacXamPfxP(rn)) || alTruthy(xaChkBadBindP(rn, nil))) {
						panic(alCat("Invalid &rest parameter name in defmacro ", mname))
					} else if (!(xaAvlGet(rn, seen) == nil)) {
						panic(alCat("Duplicate defmacro parameter ", alCat(rn, alCat(" in ", mname))))
					} else {
						return alCons(reverse(fixed), alHead(tl))
					}
				}
			} else if (alTruthy(xaUmacXamPfxP(pn)) || alTruthy(xaChkBadBindP(pn, nil))) {
				panic(alCat("Invalid defmacro parameter ", alCat(pn, alCat(" in ", mname))))
			} else if (!(xaAvlGet(pn, seen) == nil)) {
				panic(alCat("Duplicate defmacro parameter ", alCat(pn, alCat(" in ", mname))))
			} else {
				return xaUmacParseParamsLoop(tl, xaAvlPut(pn, true, seen), alCons(p, fixed), mname)
			}
		}
	} else {
		panic(alCat("Malformed parameter list in defmacro ", mname))
	}
}

// Detect an auto-gensym symbol ending with `#` (e.g., `tmp#`) inside a macro quasiquote and return its stem.
func xaUmacGsPrefix(s any) any {
	if (symbolp(s) == nil) {
		return nil
	} else {
		st := alStr(s)
		n := alLen(st)
		if ((n >= 2) && alEqual(alAt(st, (n - 1)), 35)) {
			return alSub(st, 0, (n - 1))
		} else {
			return nil
		}
	}
}

// Element-by-element auto-gensym/unquote rewriter for `__xa_vec_lit` inside quasiquote templates.
func xaUmacRwGsVec(xs any, depth any, kstk any) any {
	if (pairp(xs) == nil) {
		return xaUmacRwGsCont(xs, kstk)
	} else {
		return xaUmacRwGsEval(alHead(xs), true, depth, alCons([]any{4, alTail(xs), depth}, kstk))
	}
}

// CPS-style rewriter lowering `foo#` auto-gensyms in quasiquotes to `,(__xam_mg __xam_mid 'foo')` and wrapping splices in `__xam_spl`.
func xaUmacRwGsEval(expr any, qqmode any, depth any, kstk any) any {
	if (pairp(expr) == nil) {
		if (alTruthy(qqmode) && alEqual(depth, 0)) {
			pfx := xaUmacGsPrefix(expr)
			if (pfx == nil) {
				return xaUmacRwGsCont(expr, kstk)
			} else {
				return xaUmacRwGsCont([]any{alSym("unquote"), []any{alSym("__xam_mg"), alSym("__xam_mid"), pfx}}, kstk)
			}
		} else {
			return xaUmacRwGsCont(expr, kstk)
		}
	} else if alTruthy(qqmode) {
		hd := alHead(expr)
		tl := alTail(expr)
		if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
			return xaUmacRwGsVec(tl, depth, alCons([]any{1, hd}, kstk))
		} else if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "unquote") ||
				alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if alEqual(depth, 0) {
				return xaUmacRwGsEval(
					alHead(tl),
					nil,
					0,
					alCons([]any{
						func() any { if alEqual(stringDowncase(alStr(hd)), "unquote-splicing") { return 3 }; return 2 }(),
						hd,
					}, kstk),
				)
			} else {
				return xaUmacRwGsEval(alHead(tl), true, (depth - 1), alCons([]any{2, hd}, kstk))
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaUmacRwGsEval(alHead(tl), true, (depth + 1), alCons([]any{2, hd}, kstk))
		} else {
			return xaUmacRwGsEval(hd, true, depth, alCons([]any{0, tl, true, depth}, kstk))
		}
	} else {
		hd := alHead(expr)
		tl := alTail(expr)
		if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "quote") ||
				alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit"))) {
			return xaUmacRwGsCont(expr, kstk)
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaUmacRwGsEval(alHead(tl), true, 0, alCons([]any{2, hd}, kstk))
		} else {
			return xaUmacRwGsEval(hd, nil, 0, alCons([]any{0, tl, nil, 0}, kstk))
		}
	}
}

// Continuation dispatcher for the CPS auto-gensym/unquote-splicing macro body rewriter.
func xaUmacRwGsCont(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			return xaUmacRwGsEval(nth(1, fr), nth(2, fr), nth(3, fr), alCons([]any{1, val}, rem))
		} else if alEqual(kind, 1) {
			return xaUmacRwGsCont(alCons(nth(1, fr), val), rem)
		} else if alEqual(kind, 3) {
			return xaUmacRwGsCont([]any{nth(1, fr), []any{alSym("__xam_spl"), val}}, rem)
		} else if alEqual(kind, 4) {
			return xaUmacRwGsVec(nth(1, fr), nth(2, fr), alCons([]any{1, val}, rem))
		} else {
			return xaUmacRwGsCont([]any{nth(1, fr), val}, rem)
		}
	}
}

// Parse the numeric expansion id out of a `__mg_<id>_<pfx>` gensym symbol name (returning `-1` on mismatch).
func xaUmacParseMgIdLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if alEqual(c, 95) {
			if (i > 5) {
				return acc
			} else {
				return -1
			}
		} else if ((c >= 48) && (c <= 57)) {
			return xaUmacParseMgIdLoop(s, (i + 1), n, ((acc * 10) + (c - 48)))
		} else {
			return -1
		}
	}
}

// Check one symbol atom for a `__mg_<id>_*` id, updating `best` (generic `>` handles bignum ids safely).
// local
func xaUmacMaxMgSym(x any, best any) any {
	raw := alStr(x)
	n := alLen(raw)
	if ((n > 6) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95)) {
		s := stringDowncase(raw)
		if alTruthy(stringEqAt(s, 0, "__mg_")) {
			v := xaUmacParseMgIdLoop(s, 5, n, 0)
			if (v > best) {
				return v
			} else {
				return best
			}
		} else {
			return best
		}
	} else {
		return best
	}
}

// Zero-alloc cdr-spine walker finding the highest `__mg_<id>_*` gensym id without consing two stack frames per pair.
// local
func xaUmacMaxMgSpine(x any, rem any, best any) any {
	if pairp(x) {
		a := alHead(x)
		if pairp(a) {
			return xaUmacMaxMgSpine(a, alCons(alTail(x), rem), best)
		} else if symbolp(a) {
			return xaUmacMaxMgSpine(alTail(x), rem, xaUmacMaxMgSym(a, best))
		} else if vecp(a) {
			return xaUmacMaxMgSpine(alTail(x), xaUmacPushVec(a, 0, alLen(a), rem), best)
		} else {
			return xaUmacMaxMgSpine(alTail(x), rem, best)
		}
	} else if symbolp(x) {
		return xaUmacMaxMgLoop(rem, xaUmacMaxMgSym(x, best))
	} else if vecp(x) {
		return xaUmacMaxMgLoop(xaUmacPushVec(x, 0, alLen(x), rem), best)
	} else {
		return xaUmacMaxMgLoop(rem, best)
	}
}

// Find the highest numeric `__mg_<id>_*` gensym id already present in user source so fresh gensyms never collide.
func xaUmacMaxMgLoop(stk any, best any) any {
	if (stk == nil) {
		return best
	} else {
		return xaUmacMaxMgSpine(alHead(stk), alTail(stk), best)
	}
}

// Collect unique `__mg_<id>_*` symbol names across an AST so cross-wave/batch hygiene checks detect derived collisions.
func xaUmacMgUniqLoop(stk any, seen any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			raw := alStr(x)
			n := alLen(raw)
			if ((n > 6) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95)) {
				s := stringDowncase(raw)
				v := func() any { if alEqual(alSub(s, 0, 5), "__mg_") { return xaUmacParseMgIdLoop(s, 5, n, 0) }; return -1 }()
				if ((v >= 0) && (xaSbHasP(s, seen) == nil)) {
					return xaUmacMgUniqLoop(rem, xaAvlPut(s, true, seen), alCons(s, acc))
				} else {
					return xaUmacMgUniqLoop(rem, seen, acc)
				}
			} else {
				return xaUmacMgUniqLoop(rem, seen, acc)
			}
		} else if pairp(x) {
			return xaUmacMgUniqLoop(alCons(alHead(x), alCons(alTail(x), rem)), seen, acc)
		} else if vecp(x) {
			return xaUmacMgUniqLoop(xaUmacPushVec(x, 0, alLen(x), rem), seen, acc)
		} else {
			return xaUmacMgUniqLoop(rem, seen, acc)
		}
	}
}

// Insert a list of string keys into an AVL set for deduplicating gensym seed lists across batches.
func xaUmacListToAvl(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaUmacListToAvl(alTail(xs), xaAvlPut(alHead(xs), true, acc))
	}
}

// Collect all literal `__mg_<id>_*` symbol names embedded inside a `defmacro` body so hygiene checks allow them.
func xaUmacMgIdsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			raw := alStr(x)
			n := alLen(raw)
			if ((n > 6) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95)) {
				s := stringDowncase(raw)
				v := func() any { if alEqual(alSub(s, 0, 5), "__mg_") { return xaUmacParseMgIdLoop(s, 5, n, 0) }; return -1 }()
				return xaUmacMgIdsLoop(rem, func() any { if (v >= 0) { return alCons(s, acc) }; return acc }())
			} else {
				return xaUmacMgIdsLoop(rem, acc)
			}
		} else if pairp(x) {
			return xaUmacMgIdsLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else if vecp(x) {
			return xaUmacMgIdsLoop(xaUmacPushVec(x, 0, alLen(x), rem), acc)
		} else {
			return xaUmacMgIdsLoop(rem, acc)
		}
	}
}

// Index generated `<struct>-<field>` and `<struct>-with-<field>` helper names back to their defining `struct` form (a
// dotted field list stops the walk; `xa-mac-validate-fields` reports it after expansion).
func xaUmacAddStructOps(sname any, fields any, f any, hmap any) any {
	if (!pairp(fields)) {
		return hmap
	} else {
		fl := alHead(fields)
		fn := stringDowncase(alStr(func() any { if pairp(fl) { return alHead(fl) }; return fl }()))
		__th_1 := hmap
		__th_2 := xaAvlPut(alCat(sname, alCat("-", fn)), f, __th_1)
		__th_3 := xaAvlPut(alCat(sname, alCat("-with-", fn)), f, __th_2)
		return xaUmacAddStructOps(sname, alTail(fields), f, __th_3)
	}
}

// Index generated ADT constructor variant names back to their defining `data` form.
func xaUmacAddDataOps(vars any, f any, hmap any) any {
	if (vars == nil) {
		return hmap
	} else {
		v := alHead(vars)
		vn := stringDowncase(alStr(func() any { if pairp(v) { return alHead(v) }; return v }()))
		h1 := xaAvlPut(vn, f, hmap)
		return xaUmacAddDataOps(alTail(vars), f, h1)
	}
}

// Record a struct/data generated op name in `harity` as `-1` (idempotent on existing `-1`, nil on helper collision).
// local
func xaUmacFevPutOp(harity any, nm any) any {
	if (harity == nil) {
		return nil
	} else if alHas(harity, nm) {
		if alEqual(alGet(harity, nm), -1) {
			return harity
		} else {
			return nil
		}
	} else {
		return alPut(harity, nm, -1)
	}
}

// Collect lowercase symbol names of proper list `xs`, returning `(t . names)` or `nil` on non-symbol or dotted input.
// local
func xaUmacFevSymList(xs any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else if (pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaUmacFevSymList(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	} else {
		return nil
	}
}

// Record generated `<pfx>-<field>` (and `<pfx>-with-<field>` when `with-p`) op names from field list `fs` as `-1`.
// local
func xaUmacFevAddFops(pfx any, fs any, withP any, harity any) any {
	if ((harity == nil) || (fs == nil)) {
		return harity
	} else if (!pairp(fs)) {
		return nil
	} else {
		fl := alHead(fs)
		fsym := func() any { if pairp(fl) { return alHead(fl) }; return fl }()
		if ((!symbolp(fsym)) || (fsym == nil)) {
			return nil
		} else {
			fn := stringDowncase(alStr(fsym))
			h1 := xaUmacFevPutOp(harity, alCat(pfx, alCat("-", fn)))
			return xaUmacFevAddFops(
				pfx,
				alTail(fs),
				withP,
				func() any { if alTruthy(withP) { return xaUmacFevPutOp(h1, alCat(pfx, alCat("-with-", fn))) }; return h1 }(),
			)
		}
	}
}

// Record generated `<variant>`, `<variant>-p`, and `<variant>-<field>` op names for ADT variants `vs` as `-1`.
// local
func xaUmacFevAddDvars(vs any, harity any) any {
	if ((harity == nil) || (vs == nil)) {
		return harity
	} else if (!pairp(vs)) {
		return nil
	} else {
		v := alHead(vs)
		vsym := func() any { if pairp(v) { return alHead(v) }; return v }()
		if ((!symbolp(vsym)) || (vsym == nil)) {
			return nil
		} else {
			vn := stringDowncase(alStr(vsym))
			h1 := xaUmacFevPutOp(xaUmacFevPutOp(harity, vn), alCat(vn, "-p"))
			return xaUmacFevAddDvars(
				alTail(vs),
				func() any { if pairp(v) { return xaUmacFevAddFops(vn, alTail(v), nil, h1) }; return h1 }(),
			)
		}
	}
}

// Record generated op names of a `struct`/`defstruct`/`data`/`type` helper declaration into `harity` as `-1`,
// ensuring direct host macro evaluation fails closed to the sandbox whenever a macro calls or shadows them.
func xaUmacFevAddTdecl(hhd any, hf any, harity any) any {
	if alEqual(hhd, "type") {
		return harity
	} else if (!(pairp(alTail(hf)) && alTruthy(xaProperListP(hf)))) {
		return nil
	} else {
		hdr := nth(1, hf)
		tsym := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
		if ((!symbolp(tsym)) || (tsym == nil)) {
			return nil
		} else {
			tn := stringDowncase(alStr(tsym))
			if alEqual(hhd, "data") {
				if pairp(alTail(alTail(hf))) {
					return xaUmacFevAddDvars(alTail(alTail(hf)), xaUmacFevPutOp(harity, alCat(tn, "-p")))
				} else {
					return nil
				}
			} else {
				tps := func() any { if pairp(hdr) { return xaUmacFevSymList(alTail(hdr), nil) }; return alCons(true, nil) }()
				if (tps == nil) {
					return nil
				} else {
					fs := xaMacStructFieldsInWith(hf, nil, xaStrListToAvl(alTail(tps), nil))
					mp := xaSplitModPrefix(tn)
					mknm := alCat(alHead(mp), alCat("make-", alTail(mp)))
					h1 := xaUmacFevPutOp(xaUmacFevPutOp(harity, mknm), alCat(tn, "-p"))
					return xaUmacFevAddFops(tn, fs, true, h1)
				}
			}
		}
	}
}

// Index pure top-level `def`/`struct`/`data` definitions into value and type maps so macro waves pull only needed helpers.
func xaUmacIndexHelpersIn(forms any, vmap any, tmap any, allowPre any) any {
	if (forms == nil) {
		return alCons(vmap, tmap)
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
				nm := stringDowncase(alStr(xaDefHdrName(nth(1, f))))
				if (alTruthy(nth(2, sig)) || alTruthy(xaUmacXamBadP(nm, allowPre))) {
					return xaUmacIndexHelpersIn(alTail(forms), vmap, tmap, allowPre)
				} else {
					return xaUmacIndexHelpersIn(alTail(forms), xaAvlPut(nm, f, vmap), tmap, allowPre)
				}
			} else if (alEqual(hn, "type") &&
				alEqual(xaListLen(f), 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Type error")
				tn := nth(0, hinfo)
				if alTruthy(xaUmacXamBadP(tn, allowPre)) {
					return xaUmacIndexHelpersIn(alTail(forms), vmap, tmap, allowPre)
				} else {
					return xaUmacIndexHelpersIn(alTail(forms), vmap, xaAvlPut(tn, f, tmap), allowPre)
				}
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sn := nth(0, hinfo)
				if alTruthy(xaUmacXamBadP(sn, allowPre)) {
					return xaUmacIndexHelpersIn(alTail(forms), vmap, tmap, allowPre)
				} else {
					tpset := xaStrListToAvl(nth(2, hinfo), nil)
					fields := xaMacStructFieldsInWith(f, nil, tpset)
					mp := xaSplitModPrefix(sn)
					mknm := alCat(alHead(mp), alCat("make-", alTail(mp)))
					v1 := xaAvlPut(mknm, f, xaAvlPut(alCat(sn, "-p"), f, vmap))
					v2 := xaUmacAddStructOps(sn, fields, f, v1)
					t1 := xaAvlPut(sn, f, tmap)
					return xaUmacIndexHelpersIn(alTail(forms), v2, t1, allowPre)
				}
			} else if (alEqual(hn, "data") &&
				(xaListLen(f) >= 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tn := nth(0, hinfo)
				if alTruthy(xaUmacXamBadP(tn, allowPre)) {
					return xaUmacIndexHelpersIn(alTail(forms), vmap, tmap, allowPre)
				} else {
					v1 := xaAvlPut(alCat(tn, "-p"), f, vmap)
					v2 := xaUmacAddDataOps(alTail(alTail(f)), f, v1)
					t1 := xaAvlPut(tn, f, tmap)
					return xaUmacIndexHelpersIn(alTail(forms), v2, t1, allowPre)
				}
			} else {
				return xaUmacIndexHelpersIn(alTail(forms), vmap, tmap, allowPre)
			}
		} else {
			return xaUmacIndexHelpersIn(alTail(forms), vmap, tmap, allowPre)
		}
	}
}

// Add one parameter or binding symbol (ignoring `&rest`) into a lexical-shadowing AVL set for macro dependency analysis.
func xaUmacBindOneAvl(p any, lex any) any {
	s := func() any { if pairp(p) { return alHead(p) }; return p }()
	if (symbolp(s) && (!(s == nil))) {
		sn := stringDowncase(alStr(s))
		if alEqual(sn, "&rest") {
			return lex
		} else {
			return xaAvlPut(sn, true, lex)
		}
	} else {
		return lex
	}
}

// Add all parameters from a proper or dotted parameter list into a lexical-shadowing AVL set.
func xaUmacBindPsAvl(ps any, lex any) any {
	if (ps == nil) {
		return lex
	} else if pairp(ps) {
		return xaUmacBindPsAvl(alTail(ps), xaUmacBindOneAvl(alHead(ps), lex))
	} else {
		return xaUmacBindOneAvl(ps, lex)
	}
}

// Extract pattern-bound variable names (excluding `_`/`nil`/`t`, handling `record` puns/defaults and `(: p T)`)
// from `match`/`recv-match`/`if-match`/`when-match` patterns into a shadowing AVL set.
func xaUmacPatLexAvl(stk any, lex any) any {
	return xaModPatBindLoop(stk, lex)
}

// Shadowing set of one clause pattern: a bare top-level `else` catch-all binds nothing (matching
// `xa-mac-norm-top-else`); any other pattern contributes every variable it binds, nested `else` included.
func xaUmacClausePatLexAvl(pat any, lex any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return lex
	} else {
		return xaUmacPatLexAvl([]any{pat}, lex)
	}
}

// Push a proper or dotted list of expressions paired with a lexical-shadowing set onto the symbol-scanner worklist.
func xaUmacPushLexList(xs any, lex any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaUmacPushLexList(alTail(xs), lex, alCons(alCons(alHead(xs), lex), stk))
	} else {
		return alCons(alCons(xs, lex), stk)
	}
}

// Walk a `quasiquote` template tracking nesting depth and queue only evaluated `unquote`/`unquote-splicing` expressions.
func xaUmacPushQqUnq(stk any, lex any, out any) any {
	if (stk == nil) {
		return out
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		d := alTail(it)
		if (pairp(e) == nil) {
			return xaUmacPushQqUnq(rem, lex, out)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return xaUmacPushQqUnq(xaChkPushQqList(tl, d, rem), lex, out)
			} else if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "unquote") ||
					alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if alEqual(d, 0) {
					return xaUmacPushQqUnq(rem, lex, alCons(alCons(alHead(tl), lex), out))
				} else {
					return xaUmacPushQqUnq(alCons(alCons(alHead(tl), (d - 1)), rem), lex, out)
				}
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return xaUmacPushQqUnq(alCons(alCons(alHead(tl), (d + 1)), rem), lex, out)
			} else {
				return xaUmacPushQqUnq(alCons(alCons(hd, d), alCons(alCons(tl, d), rem)), lex, out)
			}
		}
	}
}

// Queue `let`/`let*`/`par-let` binding RHSs with appropriate shadowing and return the extended body lexical set.
func xaUmacScanLetBnds(bnds any, lex any, blex any, isSt any, stk any) any {
	if (pairp(bnds) == nil) {
		return alCons(stk, blex)
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			s1 := alCons(alCons(nth(1, b), func() any { if alTruthy(isSt) { return blex }; return lex }()), stk)
			nb := xaUmacBindOneAvl(alHead(b), blex)
			return xaUmacScanLetBnds(alTail(bnds), lex, nb, isSt, s1)
		} else {
			nb := func() any { if pairp(b) { return xaUmacBindOneAvl(alHead(b), blex) }; return xaUmacBindOneAvl(b, blex) }()
			return xaUmacScanLetBnds(alTail(bnds), lex, nb, isSt, stk)
		}
	}
}

// Queue all `case` clause bodies (skipping datum heads) for macro-helper reachability scanning.
func xaUmacScanCaseCls(cls any, lex any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaUmacScanCaseCls(alTail(cls), lex, xaUmacPushLexList(alTail(cl), lex, stk))
		} else {
			return xaUmacScanCaseCls(alTail(cls), lex, stk)
		}
	}
}

// Queue non-builtin constructor heads appearing inside `match` patterns so their defining `data`/`struct` forms are pulled in.
func xaUmacPushPatCtors(pstk any, lex any, stk any) any {
	if (pstk == nil) {
		return stk
	} else {
		p := alHead(pstk)
		rem := alTail(pstk)
		if (pairp(p) == nil) {
			return xaUmacPushPatCtors(rem, lex, stk)
		} else {
			hd := alHead(p)
			if (symbolp(hd) == nil) {
				return xaUmacPushPatCtors(rem, lex, stk)
			} else {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaUmacPushPatCtors(rem, lex, stk)
				} else if (alEqual(hn, "or") ||
					alEqual(hn, "cons") ||
					alEqual(hn, "list") ||
					alEqual(hn, "vec") ||
					alEqual(hn, "and") ||
					alEqual(hn, "as")) {
					return xaUmacPushPatCtors(xaModPushAny(alTail(p), rem), lex, stk)
				} else {
					return xaUmacPushPatCtors(xaModPushAny(alTail(p), rem), lex, alCons(alCons(hd, lex), stk))
				}
			}
		}
	}
}

// Queue `match`/`recv-match` clause patterns, `:after` timeouts, and bodies with pattern-bound variables shadowed.
func xaUmacScanMatchCls(cls any, isrecv any, lex any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaUmacScanMatchCls(alTail(cls), isrecv, lex, stk)
		} else {
			pat := alHead(cl)
			crem := alTail(cl)
			if (alTruthy(isrecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
				pairp(alTail(pat))) {
				return xaUmacScanMatchCls(
					alTail(cls),
					isrecv,
					lex,
					alCons(alCons(nth(1, pat), lex), xaUmacPushLexList(crem, lex, stk)),
				)
			} else {
				nlex := xaUmacClausePatLexAvl(pat, lex)
				__th_1 := xaUmacPushLexList(xaMpatDfltExprs(pat), lex, xaUmacPushLexList(crem, nlex, stk))
				__th_2 := xaUmacPushPatCtors([]any{pat}, lex, __th_1)
				return xaUmacScanMatchCls(alTail(cls), isrecv, lex, __th_2)
			}
		}
	}
}

// Queue `if-some`/`when-some` sequential initializers, then/body forms under new binders, and optional else under `lex`.
// local
func xaUmacScanSome(hn any, args any, lex any, rem any) any {
	spec := alHead(args)
	bs := func() any { if (pairp(spec) && symbolp(alHead(spec))) { return []any{spec} }; return spec }()
	pr := xaUmacScanLetBnds(bs, lex, lex, true, rem)
	rest := alTail(args)
	if alEqual(hn, "if-some") {
		s1 := func() any { if (pairp(rest) && pairp(alTail(rest))) { return alCons(alCons(nth(1, rest), lex), alHead(pr)) }; return alHead(pr) }()
		if pairp(rest) {
			return alCons(alCons(alHead(rest), alTail(pr)), s1)
		} else {
			return s1
		}
	} else {
		return xaUmacPushLexList(rest, alTail(pr), alHead(pr))
	}
}

// Queue `if-match`/`when-match` scrutinee, record defaults, pattern ctors, then/body under pattern binders, and optional else.
// local
func xaUmacScanIfmatch(hn any, args any, lex any, rem any) any {
	pat := alHead(args)
	scr := nth(1, args)
	rest := alTail(alTail(args))
	nlex := xaModPatBindLoop([]any{pat}, lex)
	s0 := func() any {
		if alEqual(hn, "if-match") {
			s1 := func() any { if (pairp(rest) && pairp(alTail(rest))) { return alCons(alCons(nth(1, rest), lex), rem) }; return rem }()
			if pairp(rest) {
				return alCons(alCons(alHead(rest), nlex), s1)
			} else {
				return s1
			}
		} else {
			return xaUmacPushLexList(rest, nlex, rem)
		}
	}()
	return alCons(alCons(scr, lex), xaUmacPushPatCtors([]any{pat}, lex, xaUmacPushLexList(xaMpatDfltExprs(pat), lex, s0)))
}

// Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`) for helper reachability.
func xaUmacScanEvalSyms(stk any, out any) any {
	if (stk == nil) {
		return out
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		lex := alTail(it)
		if symbolp(e) {
			sn := stringDowncase(alStr(e))
			if (!(xaAvlGet(sn, lex) == nil)) {
				return xaUmacScanEvalSyms(rem, out)
			} else {
				return xaUmacScanEvalSyms(rem, alCons(sn, out))
			}
		} else if (pairp(e) == nil) {
			return xaUmacScanEvalSyms(rem, out)
		} else if (symbolp(alHead(e)) == nil) {
			return xaUmacScanEvalSyms(xaUmacPushLexList(e, lex, rem), out)
		} else {
			hd := alHead(e)
			args := alTail(e)
			hn := stringDowncase(alStr(alHead(e)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaUmacScanEvalSyms(rem, out)
			} else if (alEqual(hn, "quasiquote") && pairp(args) && (alTail(args) == nil)) {
				return xaUmacScanEvalSyms(xaUmacPushQqUnq([]any{alCons(alHead(args), 0)}, lex, rem), out)
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(args)) {
				pr := xaUmacScanLetBnds(alHead(args), lex, lex, alEqual(hn, "let*"), rem)
				return xaUmacScanEvalSyms(xaUmacPushLexList(alTail(args), alTail(pr), alHead(pr)), out)
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) && pairp(args) && pairp(alTail(args))) {
				nlex := xaUmacBindPsAvl(alHead(args), lex)
				return xaUmacScanEvalSyms(
					alCons(alCons(nth(1, args), lex), xaUmacPushLexList(alTail(alTail(args)), nlex, rem)),
					out,
				)
			} else if (alEqual(hn, "lambda") && pairp(args)) {
				nlex := xaUmacBindPsAvl(alHead(args), lex)
				return xaUmacScanEvalSyms(xaUmacPushLexList(alTail(args), nlex, rem), out)
			} else if (alEqual(hn, "case") && pairp(args)) {
				return xaUmacScanEvalSyms(
					alCons(alCons(alHead(args), lex), xaUmacScanCaseCls(alTail(args), lex, rem)),
					out,
				)
			} else if (alEqual(hn, "match") && pairp(args)) {
				return xaUmacScanEvalSyms(
					alCons(alCons(alHead(args), lex), xaUmacScanMatchCls(alTail(args), nil, lex, rem)),
					out,
				)
			} else if alEqual(hn, "recv-match") {
				return xaUmacScanEvalSyms(xaUmacScanMatchCls(args, true, lex, rem), out)
			} else if (alTruthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args)) {
				return xaUmacScanEvalSyms(xaUmacScanSome(hn, args, lex, rem), out)
			} else if (alTruthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args) && pairp(alTail(args))) {
				return xaUmacScanEvalSyms(xaUmacScanIfmatch(hn, args, lex, rem), out)
			} else {
				return xaUmacScanEvalSyms(alCons(alCons(hd, lex), xaUmacPushLexList(args, lex, rem)), out)
			}
		}
	}
}

// Collect all symbols appearing anywhere (including inside quotes/types/vectors) in an AST subtree.
func xaUmacAllSymsLoop(stk any, out any) any {
	if (stk == nil) {
		return out
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			return xaUmacAllSymsLoop(rem, alCons(stringDowncase(alStr(e)), out))
		} else if pairp(e) {
			return xaUmacAllSymsLoop(alCons(alHead(e), alCons(alTail(e), rem)), out)
		} else if vecp(e) {
			return xaUmacAllSymsLoop(xaUmacPushVec(e, 0, alLen(e), rem), out)
		} else {
			return xaUmacAllSymsLoop(rem, out)
		}
	}
}

// Tag symbol names with `t` (type-namespace lookup) for the macro helper reachability worklist.
func xaUmacTagTypeSyms(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		return xaUmacTagTypeSyms(alTail(syms), alCons(alCons(true, alHead(syms)), acc))
	}
}

// Tag symbol names with `nil` (value-namespace lookup) for the macro helper reachability worklist.
func xaUmacTagValSyms(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		return xaUmacTagValSyms(alTail(syms), alCons(alCons(nil, alHead(syms)), acc))
	}
}

// Collect type-namespace symbols referenced in a `struct` definition's field annotations.
func xaUmacStructFieldTypeSyms(fields any, acc any) any {
	if (pairp(fields) == nil) {
		return acc
	} else {
		fl := alHead(fields)
		if (pairp(fl) && pairp(alTail(fl))) {
			return xaUmacStructFieldTypeSyms(
				alTail(fields),
				xaUmacTagTypeSyms(xaUmacAllSymsLoop([]any{nth(1, fl)}, nil), acc),
			)
		} else {
			return xaUmacStructFieldTypeSyms(alTail(fields), acc)
		}
	}
}

// Collect type-namespace symbols referenced in a `data` ADT's variant field annotations.
func xaUmacDataVarTypeSyms(vars any, acc any) any {
	if (pairp(vars) == nil) {
		return acc
	} else {
		v := alHead(vars)
		if (pairp(v) && pairp(alTail(v))) {
			return xaUmacDataVarTypeSyms(alTail(vars), xaUmacStructFieldTypeSyms(alTail(v), acc))
		} else {
			return xaUmacDataVarTypeSyms(alTail(vars), acc)
		}
	}
}

// Collect type-namespace symbols referenced in a function's parameter type annotations.
func xaUmacParamTypeSyms(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p))) {
			return xaUmacParamTypeSyms(
				alTail(ps),
				xaUmacTagTypeSyms(xaUmacAllSymsLoop([]any{nth(1, p)}, nil), acc),
			)
		} else {
			return xaUmacParamTypeSyms(alTail(ps), acc)
		}
	}
}

// Queue parameter refinement-predicate expressions so helpers they invoke are pulled into the macro sandbox.
func xaUmacParamRefEvals(ps any, lex any, stk any) any {
	if (pairp(ps) == nil) {
		return stk
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
			return xaUmacParamRefEvals(alTail(ps), lex, alCons(alCons(nth(2, p), lex), stk))
		} else {
			return xaUmacParamRefEvals(alTail(ps), lex, stk)
		}
	}
}

// Check whether a return type annotation carries a refinement predicate.
func xaUmacRetRefP(rt any) any {
	return (!(alTail(xaSplitRetRefinementIn(rt, nil, nil)) == nil))
}

// Collect type-namespace symbols referenced inside a return-type annotation.
func xaUmacRetTypeSyms(rt any, acc any) any {
	return xaUmacTagTypeSyms(xaUmacAllSymsLoop([]any{rt}, nil), acc)
}

// Queue a return-type refinement predicate (with `result` shadowed) for macro helper reachability.
func xaUmacRetRefEvals(rt any, lex any, stk any) any {
	if alTruthy(xaUmacRetRefP(rt)) {
		return alCons(alCons(nth(1, rt), xaAvlPut("result", true, lex)), stk)
	} else {
		return stk
	}
}

// Filter symbols down to ADT constructors so `data` definitions referenced in macro/helper bodies are pulled in.
func xaUmacFilterDataSyms(syms any, vmap any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		nm := alHead(syms)
		hit := xaAvlGet(nm, vmap)
		if ((!(hit == nil)) &&
			pairp(alTail(hit)) &&
			symbolp(alHead(alTail(hit))) &&
			alEqual(stringDowncase(alStr(alHead(alTail(hit)))), "data")) {
			return xaUmacFilterDataSyms(alTail(syms), vmap, alCons(alCons(nil, nm), acc))
		} else {
			return xaUmacFilterDataSyms(alTail(syms), vmap, acc)
		}
	}
}

// Gather type-annotation, refinement-predicate, and ADT-constructor dependencies of a reachable macro helper form.
func xaUmacHelperExtraSyms(hf any, vmap any) any {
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
		return xaUmacFilterDataSyms(xaUmacAllSymsLoop([]any{hbody}, nil), vmap, rsyms)
	} else {
		return nil
	}
}

// Transitive reachability closure finding all pure `def`/`struct`/`data` helpers needed by a macro (failing if it depends on an unexpanded macro).
func xaUmacReachLoop(todo any, vmap any, tmap any, allMset any, vseen any, tseen any, formsAcc any) any {
	if (todo == nil) {
		return alCons(true, formsAcc)
	} else {
		it := alHead(todo)
		isTreq := alHead(it)
		nm := alTail(it)
		rem := alTail(todo)
		if alTruthy(isTreq) {
			if (!(xaAvlGet(nm, tseen) == nil)) {
				return xaUmacReachLoop(rem, vmap, tmap, allMset, vseen, tseen, formsAcc)
			} else {
				hit := xaAvlGet(nm, tmap)
				if (hit == nil) {
					return xaUmacReachLoop(rem, vmap, tmap, allMset, vseen, xaAvlPut(nm, true, tseen), formsAcc)
				} else {
					hf := alTail(hit)
					hnm0 := stringDowncase(alStr(func() any { if pairp(nth(1, hf)) { return alHead(nth(1, hf)) }; return nth(1, hf) }()))
					already := (!(xaAvlGet(hnm0, tseen) == nil))
					tseen1 := xaAvlPut(nm, true, xaAvlPut(hnm0, true, tseen))
					facc1 := func() any { if alTruthy(already) { return formsAcc }; return alCons(hf, formsAcc) }()
					hsyms := func() any { if alTruthy(already) { return nil }; return xaUmacHelperExtraSyms(hf, vmap) }()
					return xaUmacReachLoop(xaRevPrepend(hsyms, rem), vmap, tmap, allMset, vseen, tseen1, facc1)
				}
			}
		} else if (!(xaAvlGet(nm, allMset) == nil)) {
			return alCons(nil, nil)
		} else if (!(xaAvlGet(nm, vseen) == nil)) {
			return xaUmacReachLoop(rem, vmap, tmap, allMset, vseen, tseen, formsAcc)
		} else {
			hit := xaAvlGet(nm, vmap)
			if (hit == nil) {
				return xaUmacReachLoop(rem, vmap, tmap, allMset, xaAvlPut(nm, true, vseen), tseen, formsAcc)
			} else {
				hf := alTail(hit)
				hhd := stringDowncase(alStr(alHead(hf)))
				isType := (alEqual(hhd, "struct") ||
					alEqual(hhd, "defstruct") ||
					alEqual(hhd, "data") ||
					alEqual(hhd, "type"))
				hnm0 := stringDowncase(alStr(func() any { if pairp(nth(1, hf)) { return alHead(nth(1, hf)) }; return nth(1, hf) }()))
				vseen1 := func() any { if alTruthy(isType) { return xaAvlPut(nm, true, vseen) }; return xaAvlPut(nm, true, xaAvlPut(hnm0, true, vseen)) }()
				tseen1 := func() any { if alTruthy(isType) { return xaAvlPut(hnm0, true, tseen) }; return tseen }()
				already := func() any { if alTruthy(isType) { return (!(xaAvlGet(hnm0, tseen) == nil)) }; return (!(xaAvlGet(hnm0, vseen) == nil)) }()
				facc1 := func() any { if alTruthy(already) { return formsAcc }; return alCons(hf, formsAcc) }()
				isDef := (alEqual(hhd, "def") ||
					alEqual(hhd, "defun") ||
					alEqual(hhd, "def-") ||
					alEqual(hhd, "defun-local"))
				hbody := func() any { if (alTruthy(isDef) && (already == nil)) { return nth(4, xaSplitDefunSig(alTail(alTail(alTail(hf))))) }; return nil }()
				hlex := func() any { if (alTruthy(isDef) && (already == nil)) { return xaUmacBindPsAvl(nth(2, hf), nil) }; return nil }()
				hsyms0 := func() any { if alTruthy(already) { return nil }; return xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(hbody, hlex, nil), nil), nil) }()
				hsyms1 := func() any { if (alTruthy(isDef) && (already == nil)) { return xaUmacFilterTypeSyms(xaUmacAllSymsLoop([]any{hbody}, nil), tmap, hsyms0) }; return hsyms0 }()
				hsyms := func() any { if alTruthy(already) { return nil }; return xaRevPrepend(xaUmacHelperExtraSyms(hf, vmap), hsyms1) }()
				return xaUmacReachLoop(xaRevPrepend(hsyms, rem), vmap, tmap, allMset, vseen1, tseen1, facc1)
			}
		}
	}
}

// Deduplicate reachable helper forms across multiple ready macros in the same expansion wave.
func xaUmacMergeHelpers(hfs any, hseen any, acc any) any {
	if (hfs == nil) {
		return alCons(hseen, acc)
	} else {
		hf := alHead(hfs)
		hhd := stringDowncase(alStr(alHead(hf)))
		isType := (alEqual(hhd, "struct") ||
			alEqual(hhd, "defstruct") ||
			alEqual(hhd, "data") ||
			alEqual(hhd, "type"))
		hnm0 := stringDowncase(alStr(func() any { if pairp(nth(1, hf)) { return alHead(nth(1, hf)) }; return nth(1, hf) }()))
		vs := alHead(hseen)
		ts := alTail(hseen)
		if alTruthy(isType) {
			if (!(xaAvlGet(hnm0, ts) == nil)) {
				return xaUmacMergeHelpers(alTail(hfs), hseen, acc)
			} else {
				return xaUmacMergeHelpers(alTail(hfs), alCons(vs, xaAvlPut(hnm0, true, ts)), alCons(hf, acc))
			}
		} else if (!(xaAvlGet(hnm0, vs) == nil)) {
			return xaUmacMergeHelpers(alTail(hfs), hseen, acc)
		} else {
			return xaUmacMergeHelpers(alTail(hfs), alCons(xaAvlPut(hnm0, true, vs), ts), alCons(hf, acc))
		}
	}
}

// Validate and collect all top-level `defmacro` definitions, rejecting reserved names, duplicates, capability annotations, and bad params.
func xaUmacCollectMacros(forms any, mset any, macs any) any {
	if (forms == nil) {
		return alCons(mset, reverse(macs))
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
					return xaUmacCollectMacros(alTail(forms), xaAvlPut(mnm, true, mset), alCons(f, macs))
				}
			}
		} else {
			return xaUmacCollectMacros(alTail(forms), mset, macs)
		}
	}
}

// Filter symbol names against `tmap` so type aliases and structs referenced in `defmacro`/helper `let` bindings are pulled into the sandbox.
func xaUmacFilterTypeSyms(syms any, tmap any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		nm := alHead(syms)
		if (!(xaAvlGet(nm, tmap) == nil)) {
			return xaUmacFilterTypeSyms(alTail(syms), tmap, alCons(alCons(true, nm), acc))
		} else {
			return xaUmacFilterTypeSyms(alTail(syms), tmap, acc)
		}
	}
}

// Partition active macros into those ready to compile now (no dependencies on unexpanded macros) and those deferred to later waves.
func xaUmacSplitReady(macs any, allMset any, vmap any, tmap any, ready any, defer_ any, hseen any, hacc any) any {
	if (macs == nil) {
		return []any{reverse(ready), reverse(defer_), reverse(hacc)}
	} else {
		mf := alHead(macs)
		body := alTail(alTail(alTail(mf)))
		mlex := xaUmacBindPsAvl(nth(2, mf), nil)
		allS := xaUmacAllSymsLoop([]any{body}, nil)
		bsyms0 := xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(body, mlex, nil), nil), nil)
		bsyms1 := xaUmacFilterDataSyms(allS, vmap, bsyms0)
		bsyms := xaUmacFilterTypeSyms(allS, tmap, bsyms1)
		rr := xaUmacReachLoop(bsyms, vmap, tmap, allMset, nil, nil, nil)
		if (alHead(rr) == nil) {
			return xaUmacSplitReady(alTail(macs), allMset, vmap, tmap, ready, alCons(mf, defer_), hseen, hacc)
		} else {
			mg := xaUmacMergeHelpers(alTail(rr), hseen, hacc)
			return xaUmacSplitReady(
				alTail(macs),
				allMset,
				vmap,
				tmap,
				alCons(mf, ready),
				defer_,
				alHead(mg),
				alTail(mg),
			)
		}
	}
}

// Generate `let` bindings extracting fixed and `&rest` macro arguments from `__xam_args` inside a compiled macro function.
func xaUmacBuildBnds(fixed any, restSym any, idx any, acc any) any {
	if (fixed == nil) {
		return reverse(func() any { if (restSym == nil) { return acc }; return alCons([]any{restSym, []any{alSym("__xam_drop"), idx, alSym("__xam_args")}}, acc) }())
	} else {
		return xaUmacBuildBnds(
			alTail(fixed),
			restSym,
			(idx + 1),
			alCons([]any{alHead(fixed), []any{alSym("nth"), idx, alSym("__xam_args")}}, acc),
		)
	}
}

// Lower one `defmacro` form into a sandbox-runnable `(def __xam_m<idx> (__xam_args __xam_mid) ...)` with arity check and gensym rewrite.
func xaUmacCompileOne(idx any, mf any) any {
	mname := stringDowncase(alStr(nth(1, mf)))
	ps := xaUmacParseParamsLoop(nth(2, mf), nil, nil, mname)
	fixed := alHead(ps)
	restSym := alTail(ps)
	nfix := xaListLen(fixed)
	rawBody := alTail(alTail(alTail(mf)))
	body0 := func() any { if (alTail(rawBody) == nil) { return alHead(rawBody) }; return alCons(alSym("progn"), rawBody) }()
	body1 := xaUmacRwGsEval(body0, nil, 0, nil)
	bnds := xaUmacBuildBnds(fixed, restSym, 0, nil)
	inner := func() any { if (bnds == nil) { return body1 }; return []any{alSym("let"), bnds, body1} }()
	chk := func() any {
		if (restSym == nil) {
			return []any{
				alSym("if"),
				[]any{
					alSym("not"),
					[]any{alSym("fx="), []any{alSym("__xam_len"), alSym("__xam_args"), 0}, nfix},
				},
				[]any{
					alSym("error"),
					alCat("Macro ", alCat(mname, alCat(" expects ", alCat(alStr(nfix), " arg(s)")))),
				},
				inner,
			}
		} else {
			return []any{
				alSym("if"),
				[]any{alSym("fx<"), []any{alSym("__xam_len"), alSym("__xam_args"), 0}, nfix},
				[]any{
					alSym("error"),
					alCat("Macro ", alCat(mname, alCat(" expects at least ", alCat(alStr(nfix), " arg(s)")))),
				},
				inner,
			}
		}
	}()
	fnSym := alSym(alCat("__xam_m", alStr(idx)))
	return []any{alSym("def"), fnSym, []any{alSym("__xam_args"), alSym("__xam_mid")}, chk}
}

// The `(<sym> . <mod>)` pairs of every private module symbol of `privmap`, in key order.
func xaUmacPrivPairs(ks any, privmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		vh := xaAvlGet(alHead(ks), privmap)
		return xaUmacPrivPairs(
			alTail(ks),
			privmap,
			func() any { if ((!(vh == nil)) && stringp(alTail(vh))) { return alCons(alCons(alHead(ks), alTail(vh)), acc) }; return acc }(),
		)
	}
}

// True when a table key or value fits one `"\n<key>\t<value>"` line (it holds neither a newline nor a tab).
func xaUmacLineOkP(s any) any {
	return ((stringFind(s, "\n", 0) < 0) && (stringFind(s, "\t", 0) < 0))
}

// Pack lookup pairs into `(lines . fallback)`: one `"\n<key>\t<value>\n..."` string (O(1) sandbox AST size) of the pairs a
// line can hold and, in order, the exact quoted pairs of the rest (a `|...|` name with a newline or tab), so the maps
// `__xam_tables` builds are exact for every name and a name can never forge another entry.
func xaUmacPackTab(pairs any, lines any, fb any) any {
	if (pairs == nil) {
		return alCons(func() any { if (lines == nil) { return "" }; return xaJoinRev(alCons("\n", lines)) }(), reverse(fb))
	} else if (alTruthy(xaUmacLineOkP(alHead(alHead(pairs)))) &&
		alTruthy(xaUmacLineOkP(alTail(alHead(pairs))))) {
		return xaUmacPackTab(
			alTail(pairs),
			alCons(alTail(alHead(pairs)), alCons("\t", alCons(alHead(alHead(pairs)), alCons("\n", lines)))),
			fb,
		)
	} else {
		return xaUmacPackTab(alTail(pairs), lines, alCons(alHead(pairs), fb))
	}
}

// Collect lowercase names of `defmacro` forms appearing before `__xa_xao_unit_sep__` in an XAO prelude-prefixed wave.
func xaXaoBeforeSepMacs(forms any, acc any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(alHead(f), alSym("__xa_xao_unit_sep__"))) {
			return acc
		} else if (alTruthy(xaUmacFormIsDefmacroP(f)) && pairp(alTail(f)) && symbolp(nth(1, f))) {
			return xaXaoBeforeSepMacs(alTail(forms), xaAvlPut(stringDowncase(alStr(nth(1, f))), true, acc))
		} else {
			return xaXaoBeforeSepMacs(alTail(forms), acc)
		}
	}
}

// Replace the `authcounts` slot of the first `__xa_mod_priv_meta` record in `forms` after ready macros consume their slots.
func xaModUpdatePrivmeta(forms any, authcounts any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "__xa_mod_priv_meta") &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			return xaAppendFast(
				reverse(alCons([]any{alSym("__xa_mod_priv_meta"), nth(1, f), authcounts}, acc)),
				alTail(forms),
			)
		} else {
			return xaModUpdatePrivmeta(alTail(forms), authcounts, alCons(f, acc))
		}
	}
}

// The walker's lookup dispatchers over the packed tables `ptab` (private symbol -> module) and `mtab` (module macro ->
// module) of xa-umac-pack-tab and the resolution entries `ral` (xa-umac-mres-table): the table data, `__xam_tables`
// (three maps each batch builds once into slot 0 of its gensym-owner map via `__xam_gm0`; the third maps each module
// to its name -> symbol map, which `__xam_mm` pairs with the module) and the O(1) exact, allocation-free
// `__xam_priv_mod`, `__xam_mac_mod` and `__xam_mres_sym` (first occurrence of a key wins).
func xaUmacTblFns(ptab any, mtab any, ral any) any {
	return []any{
		[]any{
			alSym("def"),
			alSym("__xam_gm0"),
			[]any{alSym("gm")},
			[]any{alSym("map-put"), alSym("gm"), 0, []any{alSym("__xam_tables")}},
		},
		[]any{
			alSym("def"),
			alSym("__xam_mm"),
			[]any{alSym("m"), alSym("gm")},
			[]any{
				alSym("cons"),
				alSym("m"),
				[]any{
					alSym("__xam_map_lk"),
					[]any{alSym("nth"), 2, []any{alSym("map-get"), alSym("gm"), 0}},
					alSym("m"),
				},
			},
		},
		[]any{alSym("def"), alSym("__xam_ptbl"), nil, alHead(ptab)},
		[]any{alSym("def"), alSym("__xam_pfb"), nil, []any{alSym("quote"), alTail(ptab)}},
		[]any{alSym("def"), alSym("__xam_mtbl"), nil, alHead(mtab)},
		[]any{alSym("def"), alSym("__xam_mfb"), nil, []any{alSym("quote"), alTail(mtab)}},
		[]any{alSym("def"), alSym("__xam_ral"), nil, []any{alSym("quote"), ral}},
		[]any{
			alSym("def"),
			alSym("__xam_tables"),
			nil,
			[]any{
				alSym("list"),
				[]any{
					alSym("__xam_al_map"),
					[]any{alSym("__xam_pfb")},
					[]any{alSym("__xam_tbl_map"), []any{alSym("__xam_ptbl")}, 0, []any{alSym("make-map")}},
				},
				[]any{
					alSym("__xam_al_map"),
					[]any{alSym("__xam_mfb")},
					[]any{alSym("__xam_tbl_map"), []any{alSym("__xam_mtbl")}, 0, []any{alSym("make-map")}},
				},
				[]any{alSym("__xam_rmap"), []any{alSym("__xam_ral")}, []any{alSym("make-map")}},
			},
		},
		[]any{
			alSym("def"),
			alSym("__xam_priv_mod"),
			[]any{alSym("s"), alSym("gm")},
			func() any {
				if (alEqual(alLen(alHead(ptab)), 0) && (alTail(ptab) == nil)) {
					return nil
				} else {
					return []any{
						alSym("__xam_map_lk"),
						[]any{alSym("nth"), 0, []any{alSym("map-get"), alSym("gm"), 0}},
						alSym("s"),
					}
				}
			}(),
		},
		[]any{
			alSym("def"),
			alSym("__xam_mac_mod"),
			[]any{alSym("h"), alSym("gm")},
			func() any {
				if (alEqual(alLen(alHead(mtab)), 0) && (alTail(mtab) == nil)) {
					return nil
				} else {
					return []any{
						alSym("__xam_map_lk"),
						[]any{alSym("nth"), 1, []any{alSym("map-get"), alSym("gm"), 0}},
						alSym("h"),
					}
				}
			}(),
		},
		[]any{
			alSym("def"),
			alSym("__xam_mres_sym"),
			[]any{alSym("mm"), alSym("s")},
			func() any {
				if (ral == nil) {
					return nil
				} else {
					return []any{
						alSym("if"),
						[]any{alSym("null"), []any{alSym("cdr"), alSym("mm")}},
						nil,
						[]any{alSym("__xam_map_lk"), []any{alSym("cdr"), alSym("mm")}, alSym("s")},
					}
				}
			}(),
		},
	}
}

// Compile a wave of ready macros plus the generated `__xam_is`, `__xam_call`, `__xam_defids`, `__xam_priv_mod`,
// `__xam_mac_mod` and `__xam_mres_sym` (over the resolution entries `ral`, see xa-umac-mres-table) dispatchers,
// consuming `mac:` authcounts and returning `(compiled-fns . updated-authcounts)`. `mmod-acc` collects the reversed
// `(<macro> . <module>)` pairs of module macros.
func xaUmacCompileReady(ready any, idx any, fnsAcc any, dispAcc any, isAcc any, idsAcc any, privmap any, hasauth any, authcounts any, preMset any, mmodAcc any, ral any) any {
	if (ready == nil) {
		isFn := []any{alSym("def"), alSym("__xam_is"), []any{alSym("h")}, alCons(alSym("or"), reverse(isAcc))}
		dispFn := []any{
			alSym("def"),
			alSym("__xam_call"),
			[]any{alSym("h"), alSym("a"), alSym("m")},
			alCons(alSym("cond"), reverse(alCons([]any{true, []any{alSym("error"), []any{alSym("cat"), "Unknown macro: ", alSym("h")}}}, dispAcc))),
		}
		idsFn := []any{
			alSym("def"),
			alSym("__xam_defids"),
			[]any{alSym("h")},
			alCons(alSym("cond"), reverse(alCons([]any{true, nil}, idsAcc))),
		}
		pks := func() any { if (privmap == nil) { return nil }; return xaAvlKeysStk([]any{privmap}, nil) }()
		ptab := xaUmacPackTab(
			func() any { if (pks == nil) { return nil }; return xaUmacPrivPairs(pks, privmap, nil) }(),
			nil,
			nil,
		)
		mtab := xaUmacPackTab(reverse(mmodAcc), nil, nil)
		tblFns := xaUmacTblFns(ptab, mtab, ral)
		return alCons(xaAppendFast(reverse(fnsAcc), alCons(isFn, alCons(dispFn, alCons(idsFn, tblFns)))), authcounts)
	} else {
		mf := alHead(ready)
		mname := stringDowncase(alStr(nth(1, mf)))
		fnSym := alSym(alCat("__xam_m", alStr(idx)))
		fdef := xaUmacCompileOne(idx, mf)
		dcl := []any{[]any{alSym("equal"), alSym("h"), mname}, []any{fnSym, alSym("a"), alSym("m")}}
		icl := []any{alSym("equal"), alSym("h"), mname}
		mids := xaUmacMgIdsLoop([]any{alTail(alTail(alTail(mf)))}, nil)
		idcl := []any{[]any{alSym("equal"), alSym("h"), mname}, []any{alSym("quote"), mids}}
		isPre := ((!(preMset == nil)) && (!(xaAvlGet(mname, preMset) == nil)))
		isXamp := xaModXamMangledP(mname)
		ownm0 := func() any { if (alTruthy(isPre) || alTruthy(isXamp)) { return nil }; return xaModPrivOfFn(mname) }()
		mkey := func() any { if ((!(ownm0 == nil)) && alTruthy(hasauth)) { return alCat("mac:", mname) }; return nil }()
		mhit := func() any { if (mkey == nil) { return nil }; return xaAvlGet(mkey, authcounts) }()
		_redef := func() any { if ((!(mhit == nil)) && (alTail(mhit) <= 0)) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alStr(nth(1, mf)))) }() }; return true }()
		ownm := func() any { if ((!(mhit == nil)) && (alTail(mhit) > 0)) { return ownm0 }; return nil }()
		ac2 := func() any { if (ownm == nil) { return authcounts }; return xaAvlPut(mkey, (alTail(mhit) - 1), authcounts) }()
		nmmod := func() any { if (ownm == nil) { return mmodAcc }; return alCons(alCons(mname, ownm), mmodAcc) }()
		return xaUmacCompileReady(
			alTail(ready),
			(idx + 1),
			alCons(fdef, fnsAcc),
			alCons(dcl, dispAcc),
			alCons(icl, isAcc),
			alCons(idcl, idsAcc),
			privmap,
			hasauth,
			ac2,
			preMset,
			nmmod,
			ral,
		)
	}
}

// `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
// part or an XAO prelude mangling (`__xam_p<n>_...`).
func xaMresSplit(nm any) any {
	sl := xaModLastSlash(nm, 0, -1)
	if ((sl < 1) || alEqual((sl + 1), alLen(nm)) || alTruthy(xaModXamMangledP(nm))) {
		return nil
	} else {
		return alCons(alSub(nm, 0, sl), alSub(nm, (sl + 1), alLen(nm)))
	}
}

// Member part of a lowercase, possibly `<mod>/`-qualified, name.
func xaMresMember(nm any) any {
	sl := xaModLastSlash(nm, 0, -1)
	if (sl < 0) {
		return nm
	} else {
		return alSub(nm, (sl + 1), alLen(nm))
	}
}

// The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
func xaMresFieldNames(s any, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fs := xaMacFieldName(alHead(fields))
		return xaMresFieldNames(
			s,
			alTail(fields),
			func() any {
				if (symbolp(fs) && (!(fs == nil))) {
					fnm := stringDowncase(alStr(fs))
					return alCons(alCat(s, alCat("-", fnm)), alCons(alCat(s, alCat("-with-", fnm)), acc))
				} else {
					return acc
				}
			}(),
		)
	}
}

// The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
func xaMresVfieldNames(v any, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fs := xaMacFieldName(alHead(fields))
		return xaMresVfieldNames(
			v,
			alTail(fields),
			func() any { if (symbolp(fs) && (!(fs == nil))) { return alCons(alCat(v, alCat("-", stringDowncase(alStr(fs)))), acc) }; return acc }(),
		)
	}
}

// The constructor, predicate and accessor names of data variants, onto `acc`.
func xaMresVariantNames(vars any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return xaMresMember(stringDowncase(alStr(vs))) }; return nil }()
		return xaMresVariantNames(
			alTail(vars),
			func() any {
				if (vn == nil) {
					return acc
				} else if pairp(v) {
					return xaMresVfieldNames(vn, alTail(v), alCons(vn, alCons(alCat(vn, "-p"), acc)))
				} else {
					return alCons(vn, alCons(alCat(vn, "-p"), acc))
				}
			}(),
		)
	}
}

// The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition, or
// the helpers a struct/defstruct or data declaration generates.
func xaMresFormNames(hn any, f any, nm any) any {
	if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
		return xaMresFieldNames(nm, alTail(alTail(f)), []any{alCat("make-", nm), alCat(nm, "-p")})
	} else if alEqual(hn, "data") {
		return xaMresVariantNames(alTail(alTail(f)), []any{alCat(nm, "-p")})
	} else {
		return []any{nm}
	}
}

// Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
func xaMresPutAll(names any, acc any) any {
	if (names == nil) {
		return acc
	} else if ((alLen(alHead(names)) >= 8) && alEqual(alSub(alHead(names), 0, 8), "__xa_mh_")) {
		return xaMresPutAll(alTail(names), acc)
	} else {
		return xaMresPutAll(alTail(names), xaAvlPut(alHead(names), true, acc))
	}
}

// Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
// definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
// belongs to no module, so one module's generated definitions never shadow another module's functions.
func xaMresIndex(stk any, mods any) any {
	if (stk == nil) {
		return mods
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		hn := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		decl := (alEqual(hn, "def") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data"))
		hd := func() any { if alTruthy(decl) { return xaDefHdrName(nth(1, f)) }; return nil }()
		sp := func() any { if (symbolp(hd) && (!(hd == nil))) { return xaMresSplit(stringDowncase(alStr(hd))) }; return nil }()
		if (alEqual(hn, "progn") && alTruthy(xaProperListP(f))) {
			return xaMresIndex(xaModPushAny(alTail(f), rem), mods)
		} else if (sp == nil) {
			return xaMresIndex(rem, mods)
		} else {
			hit := xaAvlGet(alHead(sp), mods)
			return xaMresIndex(
				rem,
				xaAvlPut(
					alHead(sp),
					xaMresPutAll(
						xaMresFormNames(hn, f, alTail(sp)),
						func() any { if (hit == nil) { return nil }; return alTail(hit) }(),
					),
					mods,
				),
			)
		}
	}
}

// The set of modules owning a macro of `ready` (by its `<mod>/` name prefix; prelude and XAO-mangled macros have none).
func xaMresOwners(ready any, preMset any, acc any) any {
	if (ready == nil) {
		return acc
	} else {
		mname := stringDowncase(alStr(nth(1, alHead(ready))))
		own := func() any {
			if (((!(preMset == nil)) && (!(xaAvlGet(mname, preMset) == nil))) ||
				alTruthy(xaModXamMangledP(mname))) {
				return nil
			} else {
				return xaModPrivOfFn(mname)
			}
		}()
		return xaMresOwners(
			alTail(ready),
			preMset,
			func() any { if ((own == nil) || alEqual(alLen(own), 0) || alTruthy(xaSbHasP(own, acc))) { return acc }; return xaAvlPut(own, true, acc) }(),
		)
	}
}

// Prepend the `("<name>" . <mod>/<name>)` entry of each name of `ks` of module `m` onto the entry list `acc`.
func xaMresPackNames(m any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaMresPackNames(
			m,
			alTail(ks),
			alCons(alCons(alHead(ks), alSym(alCat(m, alCat("/", alHead(ks))))), acc),
		)
	}
}

// The `(<mod> . entries)` lists of the function names of each module of `ms` (xa-umac-mres-table).
func xaMresPack(ms any, mods any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		hit := xaAvlGet(alHead(ms), mods)
		return xaMresPack(
			alTail(ms),
			mods,
			func() any { if (hit == nil) { return acc }; return alCons(alCons(alHead(ms), xaMresPackNames(alHead(ms), xaAvlKeysStk([]any{alTail(hit)}, nil), nil)), acc) }(),
		)
	}
}

// The resolution entries `__xam_mres_sym` reads: for each module owning a ready macro, `(<mod> . entries)` with a
// `("<name>" . <mod>/<name>)` pair per function name (xa-mres-index; the qualified symbol is built here, so no symbol
// constructor runs in the sandbox), or nil when there is none.
func xaUmacMresTable(forms any, ready any, preMset any) any {
	owners := xaMresOwners(ready, preMset, nil)
	if (owners == nil) {
		return nil
	} else {
		return xaMresPack(xaAvlKeysStk([]any{owners}, nil), xaMresIndex(forms, nil), nil)
	}
}

// Return the embedded Stage-0 source string of the sandboxed CPS macro-expansion walker (`__xam_ev`, `__xam_co`, hygiene
// checks) and of the expansion-site resolver of module macro output (`__xam_mres_out`, the work-stack `__xam_mr`, which
// runs only when the allocation-free `__xam_mrq` scan finds a name of the module in the output). The symbol walks
// follow list spines in place and stack only nested lists, so they allocate one cell per nested list at most.
func xaUmacWalkerSrc() any {
	return xaJoinRev(
		func() any {
			__th_1 := nil
			__th_2 := alCons("(def __xam_mg (mid pfx) (sym (cat \"__mg_\" (str mid) \"_\" pfx)))\n", __th_1)
			__th_3 := alCons("(def __xam_len (xs acc) (if (null xs) acc (if (pairp xs) (__xam_len (cdr xs) (fx+ acc 1)) -1)))\n", __th_2)
			__th_4 := alCons("(def __xam_spl (x) (if (fx< (__xam_len x 0) 0) (error (cat \"unquote-splicing: expected proper list, got \" (format-sexp x))) x))\n", __th_3)
			__th_5 := alCons("(def __xam_drop (n xs) (if (or (fx<= n 0) (null xs)) xs (__xam_drop (fx- n 1) (cdr xs))))\n", __th_4)
			__th_6 := alCons("(def __xam_push_vec (v i n stk) (if (fx>= i n) stk (__xam_push_vec v (fx+ i 1) n (cons (at v i) stk))))\n", __th_5)
			__th_7 := alCons("(def __xam_mgid_l (s i n acc) (if (fx>= i n) -1 (let ((c (at s i))) (cond ((fx= c 95) (if (fx> i 5) acc -1)) ((and (fx>= c 48) (fx<= c 57)) (__xam_mgid_l s (fx+ i 1) n (+ (* acc 10) (fx- c 48)))) (t -1)))))\n", __th_6)
			__th_8 := alCons("(def __xam_mg_add (x am) (if (symbolp x) (let ((s (string-downcase (str x)))) (if (and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\") (>= (__xam_mgid_l s 5 (len s) 0) 0)) (map-put am s t) am)) am))\n", __th_7)
			__th_9 := alCons("(def __xam_mgc (x rem am) (cond ((pairp x) (let ((a (car x))) (if (or (pairp a) (vecp a)) (__xam_mgc a (cons (cdr x) rem) am) (__xam_mgc (cdr x) rem (__xam_mg_add a am))))) ((vecp x) (let ((r2 (__xam_push_vec x 0 (len x) rem))) (if (null r2) am (__xam_mgc (car r2) (cdr r2) am)))) ((null rem) (__xam_mg_add x am)) (t (__xam_mgc (car rem) (cdr rem) (__xam_mg_add x am)))))\n", __th_8)
			__th_10 := alCons("(def __xam_mg_collect (stk am) (if (null stk) am (__xam_mgc (car stk) (cdr stk) am)))\n", __th_9)
			__th_11 := alCons("(def __xam_ids_put (ids am) (if (null ids) am (__xam_ids_put (cdr ids) (map-put am (car ids) t))))\n", __th_10)
			__th_12 := alCons("(def __xam_derived (s am i n) (cond ((fx>= i n) nil) ((let ((c (at s i))) (not (or (and (fx>= c 48) (fx<= c 57)) (and (fx>= c 97) (fx<= c 122)) (and (fx>= c 65) (fx<= c 90))))) (if (map-has am (sub s 0 i)) t (__xam_derived s am (fx+ i 1) n))) (t (__xam_derived s am (fx+ i 1) n))))\n", __th_11)
			__th_13 := alCons("(def __xam_ok_bi (sh) (and (fx> (len sh) 7) (string-eq-at sh 0 \"__xa_b_\") (let ((bn (sub sh 7 (len sh)))) (and (fx< (string-find bn \"|\" 0) 0) (fx>= (string-find \"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|\" (cat \"|\" (cat bn \"|\")) 0) 0)))))\n", __th_12)
			__th_14 := alCons("(def __xam_tbl_map (tbl i mp) (let ((e (string-find tbl \"\\n\" (fx+ i 1)))) (if (fx< e 0) mp (let ((tb (string-find tbl \"\\t\" (fx+ i 1)))) (if (or (fx< tb 0) (fx> tb e)) (__xam_tbl_map tbl e mp) (let ((k (sub tbl (fx+ i 1) tb))) (__xam_tbl_map tbl e (if (map-has mp k) mp (map-put mp k (sub tbl (fx+ tb 1) e))))))))))\n", __th_13)
			__th_15 := alCons("(def __xam_al_map (al mp) (if (null al) mp (__xam_al_map (cdr al) (if (map-has mp (car (car al))) mp (map-put mp (car (car al)) (cdr (car al)))))))\n", __th_14)
			__th_16 := alCons("(def __xam_map_lk (mp k) (if (map-has mp k) (map-get mp k) nil))\n", __th_15)
			__th_17 := alCons("(def __xam_rmap (rl mp) (if (null rl) mp (__xam_rmap (cdr rl) (if (map-has mp (car (car rl))) mp (map-put mp (car (car rl)) (__xam_al_map (cdr (car rl)) (make-map)))))))\n", __th_16)
			__th_18 := alCons("(def __xam_sym_in_l (stk target) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) target) t (__xam_sym_in_l rem target))) ((pairp x) (__xam_sym_in_l (cons (car x) (cons (cdr x) rem)) target)) ((vecp x) (__xam_sym_in_l (__xam_push_vec x 0 (len x) rem) target)) (t (__xam_sym_in_l rem target))))))\n", __th_17)
			__th_19 := alCons("(def __xam_chk_out_l (stk args mid am hn gm) (if (null stk) gm (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (let ((s (string-downcase (str x)))) (cond ((and (fx>= (len s) 5) (or (string-eq-at s 0 \"__xa_\") (and (fx>= (len s) 6) (string-eq-at s 0 \"__xam_\")))) (error (cat \"Macro output cannot emit internal symbol \" (str x)))) ((let ((pm (__xam_priv_mod s gm))) (and (not (null pm)) (not (equal pm (__xam_mac_mod hn gm))) (null (__xam_sym_in_l (list args) s)))) (let ((pm (__xam_priv_mod s gm))) (error (cat \"Module error: symbol \" (cat (sub s (fx+ (len pm) 1) (len s)) (cat \" is not exported by module \" pm)))))) ((and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\")) (let ((id (__xam_mgid_l s 5 (len s) 0))) (cond ((< id 0) (__xam_chk_out_l rem args mid am hn gm)) ((= id mid) (__xam_chk_out_l rem args mid am hn (map-put gm s mid))) (t (let ((am2 (if (numberp am) (__xam_ids_put (__xam_defids hn) (__xam_mg_collect (list args) (make-map))) am))) (cond ((map-has am2 s) (__xam_chk_out_l rem args mid am2 hn gm)) ((and (__xam_derived s am2 7 (len s)) (let ((ow (map-get gm s))) (or (null ow) (equal ow mid)))) (__xam_chk_out_l rem args mid am2 hn (map-put gm s mid))) (t (error (cat \"Macro output cannot emit reserved gensym symbol \" (str x)))))))))) (t (__xam_chk_out_l rem args mid am hn gm))))) ((pairp x) (if (and (symbolp (car x)) (let ((sh (string-downcase (str (car x))))) (or (equal sh \"__xa_vec_lit\") (__xam_ok_bi sh)))) (__xam_chk_out_l (cons (cdr x) rem) args mid am hn gm) (__xam_chk_out_l (cons (car x) (cons (cdr x) rem)) args mid am hn gm))) ((vecp x) (__xam_chk_out_l (__xam_push_vec x 0 (len x) rem) args mid am hn gm)) ((or (null x) (numberp x) (f64p x) (stringp x)) (__xam_chk_out_l rem args mid am hn gm)) (t (error (cat \"Macro output cannot contain a value with no source syntax: \" (format-sexp x))))))))\n", __th_18)
			__th_20 := alCons("(def __xam_chk_out (ex args mid hn gm) (cons ex (__xam_chk_out_l (list ex) args mid 0 hn gm)))\n", __th_19)
			__th_21 := alCons("(def __xam_has_loop (x rem) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_has_loop a (cons (cdr x) rem))) ((and (symbolp a) (__xam_is (string-downcase (str a)))) t) (t (__xam_has_loop (cdr x) rem))))) ((and (symbolp x) (__xam_is (string-downcase (str x)))) t) ((null rem) nil) (t (__xam_has_loop (car rem) (cdr rem)))))\n", __th_20)
			__th_22 := alCons("(def __xam_has_mac (x) (__xam_has_loop x nil))\n", __th_21)
			__th_23 := alCons("(def __xam_bind_one (p lex) (let ((s (if (pairp p) (car p) p))) (if (and (symbolp s) (not (null s))) (let ((sn (string-downcase (str s)))) (if (equal sn \"&rest\") lex (map-put lex sn t))) lex)))\n", __th_22)
			__th_24 := alCons("(def __xam_bind_ps (ps lex) (if (null ps) lex (if (pairp ps) (__xam_bind_ps (cdr ps) (__xam_bind_one (car ps) lex)) (__xam_bind_one ps lex))))\n", __th_23)
			__th_25 := alCons("(def __xam_push_all (xs stk) (cond ((null xs) stk) ((pairp xs) (__xam_push_all (cdr xs) (cons (car xs) stk))) (t (cons xs stk))))\n", __th_24)
			__th_26 := alCons("(def __xam_pat_lex_l (stk lex) (if (null stk) lex (let ((p (car stk)) (rem (cdr stk))) (cond ((or (null p) (eq p t) (numberp p) (stringp p)) (__xam_pat_lex_l rem lex)) ((symbolp p) (let ((s (string-downcase (str p)))) (if (equal s \"_\") (__xam_pat_lex_l rem lex) (__xam_pat_lex_l rem (map-put lex s t))))) ((pairp p) (let ((hd (car p))) (cond ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_pat_lex_l rem lex)) ((and (symbolp hd) (equal (string-downcase (str hd)) \"record\")) (__xam_pat_lex_l (__xam_pat_rec (cdr p) rem) lex)) ((and (symbolp hd) (equal (str hd) \":\") (fx= (__xam_len p 0) 3)) (__xam_pat_lex_l (cons (nth 1 p) rem) lex)) (t (__xam_pat_lex_l (__xam_push_all (cdr p) rem) lex))))) (t (__xam_pat_lex_l rem lex))))))\n", __th_25)
			__th_27 := alCons("(def __xam_pat_rec (its rem) (if (null (pairp its)) rem (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((and (fx= n 1) (symbolp (car it))) (__xam_pat_rec (cdr its) (cons (string-to-symbol (string-downcase (let ((ks (str (car it)))) (if (and (> (len ks) 0) (fx= (at ks 0) 58)) (sub ks 1 (len ks)) ks)))) rem))) ((fx= n 2) (__xam_pat_rec (cdr its) (cons (nth 1 it) rem))) ((or (fx= n 3) (fx= n 4)) (__xam_pat_rec (cdr its) (cons (nth 2 it) rem))) (t (__xam_pat_rec (cdr its) rem))))))\n", __th_26)
			__th_28 := alCons("(def __xam_ev_bs (bs lex mid tot acc) (if (null (pairp bs)) (list (reverse acc) lex mid tot) (let ((b (car bs))) (if (and (pairp b) (pairp (cdr b))) (let* ((r (__xam_ev (nth 1 b) lex 0 mid tot nil)) (x (if (pairp (car b)) (car (car b)) (car b))) (nlex (if (and (symbolp x) (not (null x))) (map-put lex (string-downcase (str x)) t) lex))) (__xam_ev_bs (cdr bs) nlex (nth 1 r) (nth 2 r) (cons (list (car b) (car r)) acc))) (__xam_ev_bs (cdr bs) lex mid tot (cons b acc))))))\n", __th_27)
			__th_29 := alCons("(def __xam_ev_bf (hn hd args lex mid tot) (cond ((null (pairp (car args))) (list (cons hd args) mid tot)) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (let* ((spec (car args)) (single (symbolp (car spec))) (r (__xam_ev_bs (if single (list spec) spec) lex mid tot nil)) (nspec (if single (car (car r)) (car r))) (nlex (nth 1 r)) (rest (cdr args))) (if (equal hn \"if-some\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 2 r) (nth 3 r) nil) (list nil (nth 2 r) (nth 3 r)))) (er (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons nspec (if (pairp rest) (cons (car tr) (car er)) rest))) (nth 1 er) (nth 2 er))) (let ((br (__xam_ev_list rest nlex (nth 2 r) (nth 3 r) nil))) (list (cons hd (cons nspec (car br))) (nth 1 br) (nth 2 br)))))) ((null (pairp (cdr args))) (list (cons hd args) mid tot)) (t (let* ((pdr (__xam_pd (car args) lex mid tot)) (pat (car pdr)) (nlex (__xam_pat_lex pat lex)) (er (__xam_ev (nth 1 args) lex 0 (nth 1 pdr) (nth 2 pdr) nil)) (rest (cdr (cdr args)))) (if (equal hn \"if-match\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 1 er) (nth 2 er) nil) (list nil (nth 1 er) (nth 2 er)))) (el (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons pat (cons (car er) (if (pairp rest) (cons (car tr) (car el)) rest)))) (nth 1 el) (nth 2 el))) (let ((br (__xam_ev_list rest nlex (nth 1 er) (nth 2 er) nil))) (list (cons hd (cons pat (cons (car er) (car br)))) (nth 1 br) (nth 2 br))))))))\n", __th_28)
			__th_30 := alCons("(def __xam_pat_lex (pat lex) (if (and (symbolp pat) (equal (string-downcase (str pat)) \"else\")) lex (__xam_pat_lex_l (list pat) lex)))\n", __th_29)
			__th_31 := alCons("(def __xam_pd (p lex mid tot) (cond ((null (pairp p)) (list p mid tot)) ((null (symbolp (car p))) (__xam_pd_l p lex mid tot nil)) ((or (equal (string-downcase (str (car p))) \"quote\") (equal (str (car p)) \"__xa_vec_lit\")) (list p mid tot)) ((equal (string-downcase (str (car p))) \"record\") (__xam_pd_it (cdr p) lex mid tot (list (car p)))) ((and (equal (str (car p)) \":\") (fx= (__xam_len p 0) 3)) (let ((r (__xam_pd (nth 1 p) lex mid tot))) (list (list (car p) (car r) (nth 2 p)) (nth 1 r) (nth 2 r)))) (t (__xam_pd_l p lex mid tot nil))))\n", __th_30)
			__th_32 := alCons("(def __xam_pd_l (xs lex mid tot acc) (if (null (pairp xs)) (list (append (reverse acc) xs) mid tot) (let ((r (__xam_pd (car xs) lex mid tot))) (__xam_pd_l (cdr xs) lex (nth 1 r) (nth 2 r) (cons (car r) acc)))))\n", __th_31)
			__th_33 := alCons("(def __xam_pd_it (its lex mid tot acc) (if (null (pairp its)) (list (append (reverse acc) its) mid tot) (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((fx= n 4) (let ((r (__xam_ev (nth 3 it) lex 0 mid tot nil))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (nth 2 it) (car r)) acc)))) ((fx= n 3) (let ((r (__xam_pd (nth 2 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (car r)) acc)))) ((fx= n 2) (let ((r (__xam_pd (nth 1 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (car r)) acc)))) (t (__xam_pd_it (cdr its) lex mid tot (cons it acc)))))))\n", __th_32)
			__th_34 := alCons("(def __xam_cap_p (x) (or (and (symbolp x) (fx> (len (str x)) 1) (fx= (at (str x) 0) 33)) (and (pairp x) (symbolp (car x)) (fx> (len (str (car x))) 1) (fx= (at (str (car x)) 0) 33))))\n", __th_33)
			__th_35 := alCons("(def __xam_qq_vec (xs depth lex mid tot kstk) (if (null (pairp xs)) (__xam_co xs mid tot kstk) (__xam_qq_ev (car xs) depth lex mid tot (cons (list 17 (cdr xs) depth lex) kstk))))\n", __th_34)
			__th_36 := alCons("(def __xam_qq_ev (form depth lex mid tot kstk) (if (null (pairp form)) (__xam_co form mid tot kstk) (let ((hd (car form)) (tl (cdr form))) (cond ((and (symbolp hd) (equal (string-downcase (str hd)) \"__xa_vec_lit\")) (__xam_qq_vec tl depth lex mid tot (cons (list 14 hd) kstk))) ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"unquote\") (equal (string-downcase (str hd)) \"unquote-splicing\")) (pairp tl) (null (cdr tl))) (if (fx= depth 0) (__xam_ev (car tl) lex 0 mid tot (cons (list 15 hd) kstk)) (__xam_qq_ev (car tl) (fx- depth 1) lex mid tot (cons (list 15 hd) kstk)))) ((and (symbolp hd) (equal (string-downcase (str hd)) \"quasiquote\") (pairp tl) (null (cdr tl))) (__xam_qq_ev (car tl) (fx+ depth 1) lex mid tot (cons (list 15 hd) kstk))) (t (__xam_qq_ev hd depth lex mid tot (cons (list 13 tl depth lex) kstk)))))))\n", __th_35)
			__th_37 := alCons("(def __xam_ev_list (xs lex mid tot kstk) (if (null xs) (__xam_co nil mid tot kstk) (__xam_ev (car xs) lex 0 mid tot (cons (list 0 nil (cdr xs) lex) kstk))))\n", __th_36)
			__th_38 := alCons("(def __xam_ev_let_step (hd nd td body blex is-st olex mid tot kstk) (if (null td) (__xam_ev_list body blex mid tot (cons (list 1 (list hd (reverse nd))) kstk)) (let ((b0 (car td)) (nlex (if is-st blex olex))) (cond ((and (pairp b0) (fx= (__xam_len b0 0) 2)) (__xam_ev (nth 1 b0) nlex 0 mid tot (cons (list 2 hd nd (cdr td) body (car b0) (__xam_bind_one (car b0) blex) is-st olex) kstk))) ((and (pairp b0) (fx= (__xam_len b0 0) 1)) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one (car b0) blex) is-st olex mid tot kstk)) ((symbolp b0) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one b0 blex) is-st olex mid tot kstk)) (t (__xam_ev_list body blex mid tot (cons (list 1 (list hd (append (reverse nd) td))) kstk)))))))\n", __th_37)
			__th_39 := alCons("(def __xam_ev_let (hd bnds body lex is-star mid tot kstk) (if (or (null bnds) (null (pairp bnds))) (__xam_ev_list body lex mid tot (cons (list 1 (list hd bnds)) kstk)) (__xam_ev_let_step hd nil bnds body lex is-star lex mid tot kstk)))\n", __th_38)
			__th_40 := alCons("(def __xam_ev_cond (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl lex mid tot (cons (list 5 nil (cdr cls) lex) kstk)) (__xam_co cls mid tot kstk)))))\n", __th_39)
			__th_41 := alCons("(def __xam_ev_case (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) lex mid tot (cons (list 6 nil (cdr cls) (car cl) lex) kstk)) (__xam_co cls mid tot kstk)))))\n", __th_40)
			__th_42 := alCons("(def __xam_ev_match_cl (cl done rest isrecv lex mid tot kstk) (if (or (null (pairp cl)) (fx< (__xam_len cl 0) 2)) (__xam_co cl mid tot (cons (list 16 done rest isrecv lex) kstk)) (let ((pat (car cl)) (crem (cdr cl))) (cond ((and isrecv (pairp pat) (symbolp (car pat)) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))) (__xam_ev (nth 1 pat) lex 0 mid tot (cons (list 10 done rest (car pat) crem isrecv lex) kstk))) (t (let* ((pdr (__xam_pd pat lex mid tot)) (pat (car pdr)) (mid (nth 1 pdr)) (tot (nth 2 pdr)) (nlex (__xam_pat_lex pat lex))) (if (and (symbolp (car crem)) (equal (string-downcase (str (car crem))) \":when\") (pairp (cdr crem)) (pairp (cdr (cdr crem)))) (__xam_ev (nth 1 crem) nlex 0 mid tot (cons (list 8 done rest pat (car crem) (cdr (cdr crem)) isrecv lex nlex) kstk)) (__xam_ev_list crem nlex mid tot (cons (list 9 done rest pat nil isrecv lex) kstk)))))))))\n", __th_41)
			__th_43 := alCons("(def __xam_ev_match (cls isrecv lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (__xam_ev_match_cl (car cls) nil (cdr cls) isrecv lex mid tot kstk)))\n", __th_42)
			__th_44 := alCons("(def __xam_ev_tstep (st done rest lex mid tot kstk) (if (and (pairp st) (fx>= (__xam_len st 0) 1)) (if (symbolp (car st)) (__xam_ev_list (cdr st) lex mid tot (cons (list 12 done rest (car st) t lex) kstk)) (__xam_ev_list st lex mid tot (cons (list 12 done rest nil nil lex) kstk))) (__xam_co st mid tot (cons (list 12 done rest nil nil lex) kstk))))\n", __th_43)
			__th_45 := alCons("(def __xam_ev (expr lex step mid tot kstk) (cond ((null (pairp expr)) (__xam_co expr mid tot kstk)) ((and (fx= step 0) (null (__xam_has_mac expr))) (__xam_co expr mid tot kstk)) ((fx< (__xam_len expr 0) 0) (if (and (symbolp (car expr)) (__xam_is (string-downcase (str (car expr)))) (null (map-has lex (string-downcase (str (car expr)))))) (error (cat \"Malformed macro call: improper argument list in \" (str (car expr)))) (__xam_co expr mid tot kstk))) (t (let ((hd (car expr)) (args (cdr expr))) (if (null (symbolp hd)) (__xam_ev_list expr lex mid tot kstk) (let ((hn (string-downcase (str hd)))) (cond ((or (equal hn \"quote\") (equal hn \"__xa_vec_lit\")) (__xam_co expr mid tot kstk)) ((and (equal hn \"quasiquote\") (pairp args) (null (cdr args))) (__xam_qq_ev (car args) 0 lex mid tot (cons (list 15 hd) kstk))) ((and (__xam_is hn) (null (map-has lex hn))) (cond ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" hn))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let ((cr (__xam_chk_out (__xam_call hn args mid) args mid hn (cdr tot)))) (__xam_ev (__xam_mres_out (car cr) hn lex (cdr cr)) lex (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) kstk))))) ((or (equal hn \"let\") (equal hn \"par-let\")) (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex nil mid tot kstk) (__xam_co expr mid tot kstk))) ((equal hn \"let*\") (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex t mid tot kstk) (__xam_co expr mid tot kstk))) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (and (pairp args) (pairp (cdr args))) (__xam_ev (nth 1 args) lex 0 mid tot (cons (list 3 hd (car args) (cdr (cdr args)) (__xam_bind_ps (car args) lex)) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"lambda\") (if (pairp args) (let ((aft (cdr args)) (blex (__xam_bind_ps (car args) lex))) (if (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft))) (__xam_ev_list (cdr (cdr aft)) blex mid tot (cons (list 1 (list hd (car args) (car aft) (nth 1 aft))) kstk)) (__xam_ev_list aft blex mid tot (cons (list 1 (list hd (car args))) kstk)))) (__xam_co expr mid tot kstk))) ((equal hn \"cond\") (__xam_ev_cond args lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"case\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 4 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"match\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 7 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"recv-match\") (__xam_ev_match args t lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"->>\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 11 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((and (pairp args) (or (equal hn \"if-some\") (equal hn \"when-some\") (equal hn \"if-match\") (equal hn \"when-match\"))) (let ((r (__xam_ev_bf hn hd args lex mid tot))) (__xam_co (car r) (nth 1 r) (nth 2 r) kstk))) (t (__xam_ev_list args lex mid tot (cons (list 1 (list hd)) kstk))))))))))\n", __th_44)
			__th_46 := alCons("(def __xam_co (val mid tot kstk) (if (null kstk) (list val mid tot) (let* ((fr (car kstk)) (rem (cdr kstk)) (k (car fr))) (cond ((fx= k 0) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev (car td) (nth 3 fr) 0 mid tot (cons (list 0 nd (cdr td) (nth 3 fr)) rem))))) ((fx= k 1) (__xam_co (append (nth 1 fr) val) mid tot rem)) ((fx= k 2) (__xam_ev_let_step (nth 1 fr) (cons (list (nth 5 fr) val) (nth 2 fr)) (nth 3 fr) (nth 4 fr) (nth 6 fr) (nth 7 fr) (nth 8 fr) mid tot rem)) ((fx= k 3) (__xam_ev_list (nth 3 fr) (nth 4 fr) mid tot (cons (list 1 (list (nth 1 fr) (nth 2 fr) val)) rem))) ((fx= k 4) (__xam_ev_case (nth 2 fr) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 5) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl (nth 3 fr) mid tot (cons (list 5 nd (cdr td) (nth 3 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 6) (let ((nd (cons (cons (nth 3 fr) val) (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) (nth 4 fr) mid tot (cons (list 6 nd (cdr td) (car cl) (nth 4 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 7) (__xam_ev_match (nth 2 fr) nil (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 8) (__xam_ev_list (nth 5 fr) (nth 8 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (nth 3 fr) (list (nth 4 fr) val) (nth 6 fr) (nth 7 fr)) rem))) ((fx= k 9) (let* ((cl (cons (nth 3 fr) (append (nth 4 fr) val))) (nd (cons cl (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 5 fr) (nth 6 fr) mid tot rem)))) ((fx= k 10) (__xam_ev_list (nth 4 fr) (nth 6 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (list (nth 3 fr) val) nil (nth 5 fr) (nth 6 fr)) rem))) ((fx= k 11) (let ((td (nth 2 fr))) (if (null td) (__xam_co (list (nth 1 fr) val) mid tot rem) (__xam_ev_tstep (car td) nil (cdr td) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))))) ((fx= k 12) (let* ((st (if (nth 4 fr) (cons (nth 3 fr) val) val)) (nd (cons st (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_tstep (car td) nd (cdr td) (nth 5 fr) mid tot rem)))) ((fx= k 13) (__xam_qq_ev (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) ((fx= k 14) (__xam_co (cons (nth 1 fr) val) mid tot rem)) ((fx= k 15) (__xam_co (list (nth 1 fr) val) mid tot rem)) ((fx= k 17) (__xam_qq_vec (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) (t (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 3 fr) (nth 4 fr) mid tot rem))))))))\n", __th_45)
			__th_47 := alCons("(def __xam_exp_top_mac (f step mid tot lex) (if (and (pairp f) (symbolp (car f)) (__xam_is (string-downcase (str (car f))))) (cond ((fx< (__xam_len f 0) 0) (error (cat \"Malformed macro call: improper argument list in \" (str (car f))))) ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" (str (car f))))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let* ((hn (string-downcase (str (car f)))) (cr (__xam_chk_out (__xam_call hn (cdr f) mid) (cdr f) mid hn (cdr tot)))) (__xam_exp_top_mac (__xam_mres_out (car cr) hn lex (cdr cr)) (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) lex)))) (list f mid tot)))\n", __th_46)
			__th_48 := alCons("(def __xam_wrap_mtop_onto (own xs acc) (if (null xs) acc (__xam_wrap_mtop_onto own (cdr xs) (cons (list '__xa_mod_top own (car xs)) acc))))\n", __th_47)
			__th_49 := alCons("(def __xam_exp_ps (ps lex mid tot acc) (if (null ps) (list (reverse acc) mid tot) (let ((p (car ps))) (if (and (pairp p) (fx= (__xam_len p 0) 3)) (let ((r (__xam_ev (nth 2 p) lex 0 mid tot nil))) (__xam_exp_ps (cdr ps) lex (nth 1 r) (nth 2 r) (cons (list (car p) (nth 1 p) (car r)) acc))) (__xam_exp_ps (cdr ps) lex mid tot (cons p acc))))))\n", __th_48)
			__th_50 := alCons("(def __xam_has_res_l (stk) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) \"result\") t (__xam_has_res_l rem))) ((pairp x) (let ((hd (car x))) (if (and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_has_res_l rem) (__xam_has_res_l (cons (car x) (cons (cdr x) rem)))))) (t (__xam_has_res_l rem))))))\n", __th_49)
			__th_51 := alCons("(def __xam_pred_head_p (p0) (and (pairp p0) (symbolp (car p0)) (let ((s (string-downcase (str (car p0))))) (or (equal s \"=\") (equal s \"<\") (equal s \">\") (equal s \"<=\") (equal s \">=\") (equal s \"fx=\") (equal s \"fx<\") (equal s \"fx>\") (equal s \"fx<=\") (equal s \"fx>=\") (equal s \"f64=\") (equal s \"f64<\") (equal s \"f64>\") (equal s \"f64<=\") (equal s \"f64>=\") (equal s \"and\") (equal s \"or\") (equal s \"not\") (equal s \"eq\") (equal s \"equal\") (equal s \"null\") (equal s \"pairp\") (equal s \"vecp\") (equal s \"pvecp\") (equal s \"mapp\") (equal s \"numberp\") (equal s \"stringp\") (equal s \"symbolp\") (equal s \"futurep\")))))\n", __th_50)
			__th_52 := alCons("(def __xam_ret_ref_p (rt) (if (and (pairp rt) (fx= (__xam_len rt 0) 2) (pairp (nth 1 rt))) (let ((t0 (car rt)) (p0 (nth 1 rt))) (if (and (symbolp t0) (not (null t0))) (let ((ts (string-downcase (str t0)))) (cond ((or (equal ts \"values\") (equal ts \"fn\") (equal ts \"function\") (equal ts \"struct\") (equal ts \"?\") (equal ts \"tuple\") (equal ts \"record\") (equal ts \"!record\")) nil) ((or (equal ts \"list\") (equal ts \"vec\") (equal ts \"pvec\") (equal ts \"!vec\") (equal ts \"map\") (equal ts \"!map\") (equal ts \"pair\") (equal ts \"future\")) (or (__xam_has_res_l (list p0)) (__xam_pred_head_p p0))) (t t))) t)) nil))\n", __th_51)
			__th_53 := alCons("(def __xam_exp_rest (rest lex mid tot) (cond ((and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest)))) (let* ((rt (nth 1 rest)) (aft (cdr (cdr rest))) (rt2 (if (__xam_ret_ref_p rt) (let ((r0 (__xam_ev (nth 1 rt) (map-put lex \"result\" t) 0 mid tot nil))) (list (list (car rt) (car r0)) (nth 1 r0) (nth 2 r0))) (list rt mid tot))) (rtv (car rt2)) (m1 (nth 1 rt2)) (t1 (nth 2 rt2))) (if (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft))) (let ((r1 (__xam_ev_list (cdr aft) lex m1 t1 nil))) (list (cons (car rest) (cons rtv (cons (car aft) (car r1)))) (nth 1 r1) (nth 2 r1))) (let ((r1 (__xam_ev_list aft lex m1 t1 nil))) (list (cons (car rest) (cons rtv (car r1))) (nth 1 r1) (nth 2 r1)))))) ((and (pairp rest) (__xam_cap_p (car rest)) (pairp (cdr rest))) (let ((r1 (__xam_ev_list (cdr rest) lex mid tot nil))) (list (cons (car rest) (car r1)) (nth 1 r1) (nth 2 r1)))) (t (__xam_ev_list rest lex mid tot nil))))\n", __th_52)
			__th_54 := alCons("(def __xam_tl (todo mid tot acc own) (if (null todo) (list (reverse acc) mid tot) (let ((f (car todo)) (rem (cdr todo))) (if (and (pairp f) (symbolp (car f))) (let ((hn (string-downcase (str (car f))))) (cond ((equal hn \"module\") (error \"Macro expansion cannot emit (module ...) declarations\")) ((equal hn \"import\") (error \"Macro expansion cannot emit (import ...) declarations\")) ((equal hn \"defmacro\") (if (and (pairp (cdr f)) (symbolp (nth 1 f)) (__xam_is (string-downcase (str (nth 1 f))))) (__xam_tl rem mid tot acc own) (if (and (__xam_has_mac f) (fx>= (__xam_len f 0) 4)) (let* ((lex (__xam_bind_ps (nth 2 f) (make-map))) (r (__xam_ev_list (cdr (cdr (cdr f))) lex mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (cons (nth 2 f) (car r)))) acc) own)) (__xam_tl rem mid tot (cons f acc) own)))) ((__xam_is hn) (let* ((r (__xam_exp_top_mac f 0 mid tot (__xam_ctx own))) (ef (car r)) (m1 (nth 1 r)) (t1 (nth 2 r))) (if (and (pairp ef) (symbolp (car ef)) (equal (string-downcase (str (car ef))) \"progn\") (fx>= (__xam_len ef 0) 1)) (__xam_tl (append (cdr ef) rem) m1 t1 acc own) (__xam_tl (cons ef rem) m1 t1 acc own)))) ((and (equal hn \"progn\") (fx>= (__xam_len f 0) 1)) (__xam_tl (append (cdr f) rem) mid tot acc own)) ((or (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"export\") (equal hn \"extern-c\") (equal hn \"export-c\") (equal hn \"__xa_struct_meta\") (equal hn \"__xa_data_meta\") (equal hn \"__xa_mod_priv_meta\")) (__xam_tl rem mid tot (cons f acc) own)) ((null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own)) ((and (equal hn \"impl\") (fx>= (__xam_len f 0) 2)) (let* ((r (__xam_tl (cdr (cdr f)) mid tot nil own))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (car r))) acc) own))) ((and (or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (fx>= (__xam_len f 0) 4)) (let* ((ps (nth 2 f)) (lex (__xam_bind_ps ps (__xam_ctx (__xam_def_ctx own (nth 1 f))))) (pr (__xam_exp_ps ps lex mid tot nil)) (rr (__xam_exp_rest (cdr (cdr (cdr f))) lex (nth 1 pr) (nth 2 pr)))) (__xam_tl rem (nth 1 rr) (nth 2 rr) (cons (cons (car f) (cons (nth 1 f) (cons (car pr) (car rr)))) acc) own))) ((and (or (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\")) (fx= (__xam_len f 0) 5)) (let* ((lex (__xam_bind_ps (nth 2 f) (__xam_ctx own))) (r1 (__xam_ev (nth 3 f) lex 0 mid tot nil)) (r2 (__xam_ev (nth 4 f) lex 0 (nth 1 r1) (nth 2 r1) nil))) (__xam_tl rem (nth 1 r2) (nth 2 r2) (cons (list (car f) (nth 1 f) (nth 2 f) (car r1) (car r2)) acc) own))) ((and (equal hn \"__xa_mod_top\") (fx= (__xam_len f 0) 3)) (let* ((own2 (nth 1 f)) (inn (nth 2 f)) (r (__xam_tl (list inn) mid tot nil own2))) (__xam_tl rem (nth 1 r) (nth 2 r) (__xam_wrap_mtop_onto own2 (car r) acc) own))) (t (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own))))) (if (null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own) (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own)))))))\n", __th_53)
			__th_55 := alCons("(def __xam_top_loop (todo mid tot acc) (__xam_tl todo mid tot acc nil))\n", __th_54)
			__th_56 := alCons("(def __xam_lsl (s i acc) (let ((j (string-find s \"/\" i))) (if (fx< j 0) acc (__xam_lsl s (fx+ j 1) j))))\n", __th_55)
			__th_57 := alCons("(def __xam_def_ctx (own hdr) (if (not (null own)) own (let ((s (if (pairp hdr) (car hdr) hdr))) (if (or (null s) (null (symbolp s))) nil (let* ((nm (string-downcase (str s))) (i (__xam_lsl nm 0 -1))) (if (or (fx<= i 0) (fx= (string-find (cat nm \"/\") \"/\" (fx+ i 1)) (fx+ i 1)) (fx= (string-find nm \"__xam_\" 0) 0) (fx= (string-find nm \"__xa_mh_\" (fx+ i 1)) (fx+ i 1))) nil (sub nm 0 i)))))))\n", __th_56)
			__th_58 := alCons("(def __xam_ctx (m) (if (null m) (make-map) (map-put (make-map) 0 m)))\n", __th_57)
			__th_59 := alCons("(def __xam_mrq (x stk mm) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_mrq a (cons (cdr x) stk) mm)) ((and (symbolp a) (not (null a)) (not (null (__xam_mres_sym mm (string-downcase (str a)))))) t) (t (__xam_mrq (cdr x) stk mm))))) ((and (symbolp x) (not (null x)) (not (null (__xam_mres_sym mm (string-downcase (str x)))))) t) ((null stk) nil) (t (__xam_mrq (car stk) (cdr stk) mm))))\n", __th_58)
			__th_60 := alCons("(def __xam_mres_out (ex hn lex gm) (let ((m (if (map-has lex 0) (map-get lex 0) nil))) (if (and (not (null m)) (equal m (__xam_mac_mod hn gm))) (let ((mm (__xam_mm m gm))) (if (__xam_mrq ex nil mm) (__xam_mr ex lex mm) ex)) ex)))\n", __th_59)
			__th_61 := alCons("(def __xam_mr_sym (s sc m) (if (null s) s (let ((nm (string-downcase (str s)))) (if (map-has sc nm) s (let ((q (__xam_mres_sym m nm))) (if (null q) s q))))))\n", __th_60)
			__th_62 := alCons("(def __xam_mr_opq (hn) (or (equal hn \"quote\") (equal hn \"__xa_vec_lit\") (equal hn \"unquote\") (equal hn \"unquote-splicing\") (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"impl\") (equal hn \"defmacro\") (equal hn \"module\") (equal hn \"import\") (equal hn \"export\") (equal hn \"export-c\") (equal hn \"extern-c\") (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\") (and (fx= (string-find hn \"__xa_\" 0) 0) (fx>= (string-find hn \"meta\" 0) 0))))\n", __th_61)
			__th_63 := alCons("(def __xam_mr_spf (hn) (or (equal hn \"if\") (equal hn \"and\") (equal hn \"or\") (equal hn \"progn\") (equal hn \"values\") (equal hn \"with-arena\") (equal hn \"catch-return\") (equal hn \"return-val\") (equal hn \"future\") (equal hn \"->>\") (equal hn \"__xa_while\") (equal hn \"__xa_setq\")))\n", __th_62)
			__th_64 := alCons("(def __xam_mr_ctr (hn) (or (equal hn \"requires\") (equal hn \"ensures\") (equal hn \"decreases\")))\n", __th_63)
			__th_65 := alCons("(def __xam_mr_revon (racc tl) (if (null racc) tl (__xam_mr_revon (cdr racc) (cons (car racc) tl))))\n", __th_64)
			__th_66 := alCons("(def __xam_mr_xr (rxs sc wk) (if (null rxs) wk (__xam_mr_xr (cdr rxs) sc (cons (list 0 (car rxs) sc) wk))))\n", __th_65)
			__th_67 := alCons("(def __xam_mr_xs (xs sc wk) (__xam_mr_xr (reverse xs) sc wk))\n", __th_66)
			__th_68 := alCons("(def __xam_mr_pop (n vs acc) (if (fx<= n 0) (cons acc vs) (__xam_mr_pop (fx- n 1) (cdr vs) (cons (car vs) acc))))\n", __th_67)
			__th_69 := alCons("(def __xam_mr_pr (rps psc wk) (if (null rps) wk (let ((p (car rps))) (__xam_mr_pr (cdr rps) psc (if (and (pairp p) (pairp (cdr p)) (pairp (cdr (cdr p)))) (cons (list 1 (car p)) (cons (list 1 (nth 1 p)) (cons (list 0 (nth 2 p) psc) (cons (list 1 (cdr (cdr (cdr p)))) (cons (list 4) (cons (list 4) (cons (list 4) wk))))))) (cons (list 1 p) wk))))))\n", __th_68)
			__th_70 := alCons("(def __xam_mr_ps (ps psc wk) (if (fx< (__xam_len ps 0) 0) (cons (list 1 ps) wk) (__xam_mr_pr (reverse ps) psc (cons (list 2 (__xam_len ps 0) nil) wk))))\n", __th_69)
			__th_71 := alCons("(def __xam_mr_rt (rt psc wk) (if (__xam_ret_ref_p rt) (cons (list 1 (car rt)) (cons (list 0 (nth 1 rt) (map-put psc \"result\" t)) (cons (list 2 2 nil) wk))) (cons (list 1 rt) wk)))\n", __th_70)
			__th_72 := alCons("(def __xam_mr_cb (xs psc racc wk) (if (and (pairp xs) (pairp (cdr xs)) (pairp (car xs)) (symbolp (car (car xs))) (fx>= (__xam_len (car xs) 0) 1) (__xam_mr_ctr (string-downcase (str (car (car xs)))))) (__xam_mr_cb (cdr xs) psc (cons (list 6 (car xs) (if (equal (string-downcase (str (car (car xs)))) \"ensures\") (map-put psc \"result\" t) psc)) racc) wk) (__xam_mr_revon racc (__xam_mr_xs xs psc wk))))\n", __th_71)
			__th_73 := alCons("(def __xam_mr_def (x sc wk) (if (fx< (__xam_len x 0) 3) (cons (list 1 x) wk) (let* ((ps (nth 2 x)) (psc (__xam_bind_ps ps sc)) (rest (cdr (cdr (cdr x)))) (hasr (and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest))))) (aft (if hasr (cdr (cdr rest)) rest)) (hasc (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft)))) (tl (__xam_mr_cb (if hasc (cdr aft) aft) psc nil (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasc (cons (list 1 (car aft)) tl) tl)) (tl3 (if hasr (cons (list 1 (car rest)) (__xam_mr_rt (nth 1 rest) psc tl2)) tl2))) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (__xam_mr_ps ps psc tl3))))))\n", __th_72)
			__th_74 := alCons("(def __xam_mr_lam (x sc wk) (if (fx< (__xam_len x 0) 2) (cons (list 1 x) wk) (let* ((ps (nth 1 x)) (psc (__xam_bind_ps ps sc)) (aft (cdr (cdr x))) (hasr (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft)))) (tl (__xam_mr_xs (if hasr (cdr (cdr aft)) aft) psc (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasr (cons (list 1 (car aft)) (cons (list 1 (nth 1 aft)) tl)) tl))) (cons (list 1 (car x)) (__xam_mr_ps ps psc tl2)))))\n", __th_73)
			__th_75 := alCons("(def __xam_mr_bn (bs osc isstar nsc racc nb x wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (__xam_mr_xs (cdr (cdr x)) nsc (cons (list 2 (__xam_len x 0) nil) wk)))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) (if isstar nsc osc)) (cons (list 1 (car b)) racc))) (fx+ nb 1) x wk) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) x wk)))))\n", __th_74)
			__th_76 := alCons("(def __xam_mr_let (x isstar sc wk) (if (or (fx< (__xam_len x 0) 2) (fx< (__xam_len (nth 1 x) 0) 0)) (cons (list 1 x) wk) (__xam_mr_bn (nth 1 x) sc isstar sc (list (list 1 (car x))) 0 x wk)))\n", __th_75)
			__th_77 := alCons("(def __xam_mr_aft_p (pat) (and (pairp pat) (symbolp (car pat)) (not (null (car pat))) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))))\n", __th_76)
			__th_78 := alCons("(def __xam_mr_cl (cl sc mode wk) (cond ((fx< (__xam_len cl 0) 1) (cons (list 1 cl) wk)) ((fx= mode 0) (cons (list 5 cl sc) wk)) ((fx= mode 1) (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))) ((and (fx= mode 3) (__xam_mr_aft_p (car cl))) (cons (list 1 (car (car cl))) (cons (list 0 (nth 1 (car cl)) sc) (cons (list 1 (cdr (cdr (car cl)))) (cons (list 4) (cons (list 4) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))))))) (t (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) (__xam_pat_lex (car cl) sc) (cons (list 2 (__xam_len cl 0) nil) wk))))))\n", __th_77)
			__th_79 := alCons("(def __xam_mr_clr (rcls sc mode wk) (if (null rcls) wk (__xam_mr_clr (cdr rcls) sc mode (__xam_mr_cl (car rcls) sc mode wk))))\n", __th_78)
			__th_80 := alCons("(def __xam_mr_sbn (bs osc nsc racc nb rest isif lenx wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) nsc) (__xam_mr_xs (cdr rest) osc (cons (list 2 lenx nil) wk))) (__xam_mr_xs rest nsc (cons (list 2 lenx nil) wk))))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) nsc) (cons (list 1 (car b)) racc))) (fx+ nb 1) rest isif lenx wk) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) rest isif lenx wk)))))\n", __th_79)
			__th_81 := alCons("(def __xam_mr_some (x isif sc wk) (let ((lx (__xam_len x 0))) (if (or (fx< lx 3) (null (pairp (nth 1 x)))) (cons (list 1 x) wk) (let ((sp (nth 1 x)) (rest (cdr (cdr x)))) (cond ((and (symbolp (car sp)) (fx= (__xam_len sp 0) 2)) (let ((bsc (__xam_bind_one (car sp) sc))) (cons (list 1 (car x)) (cons (list 1 (car sp)) (cons (list 0 (nth 1 sp) sc) (cons (list 2 2 nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) bsc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest bsc (cons (list 2 lx nil) wk))))))))) ((fx>= (__xam_len sp 0) 0) (__xam_mr_sbn sp sc sc (list (list 1 (car x))) 0 rest isif lx wk)) (t (cons (list 1 x) wk)))))))\n", __th_80)
			__th_82 := alCons("(def __xam_mr_ifm (x isif sc wk) (let ((lx (__xam_len x 0))) (if (fx< lx 4) (cons (list 1 x) wk) (let* ((pat (nth 1 x)) (psc (__xam_pat_lex pat sc)) (rest (cdr (cdr (cdr x))))) (cons (list 1 (car x)) (cons (list 1 pat) (cons (list 0 (nth 2 x) sc) (if (and isif (pairp rest)) (cons (list 0 (car rest) psc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest psc (cons (list 2 lx nil) wk))))))))))\n", __th_81)
			__th_83 := alCons("(def __xam_mr_form (x hn sc wk) (cond ((__xam_mr_opq hn) (cons (list 1 x) wk)) ((equal hn \"quasiquote\") (if (fx= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 3 (nth 1 x) 0 sc) (cons (list 2 2 nil) wk))) (cons (list 1 x) wk))) ((or (equal hn \"let\") (equal hn \"let*\") (equal hn \"par-let\")) (__xam_mr_let x (equal hn \"let*\") sc wk)) ((equal hn \"lambda\") (__xam_mr_lam x sc wk)) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (fx>= (__xam_len x 0) 3) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (cons (list 0 (nth 2 x) sc) (__xam_mr_xs (cdr (cdr (cdr x))) (__xam_bind_ps (nth 1 x) sc) (cons (list 2 (__xam_len x 0) nil) wk))))) (cons (list 1 x) wk))) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (__xam_mr_some x (equal hn \"if-some\") sc wk)) ((or (equal hn \"if-match\") (equal hn \"when-match\")) (__xam_mr_ifm x (equal hn \"if-match\") sc wk)) ((or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (__xam_mr_def x sc wk)) ((equal hn \"cond\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 0 (cons (list 2 (__xam_len x 0) nil) wk)))) ((or (equal hn \"case\") (equal hn \"match\")) (if (fx>= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 0 (nth 1 x) sc) (__xam_mr_clr (reverse (cdr (cdr x))) sc (if (equal hn \"case\") 1 2) (cons (list 2 (__xam_len x 0) nil) wk)))) (cons (list 1 x) wk))) ((equal hn \"recv-match\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 3 (cons (list 2 (__xam_len x 0) nil) wk)))) ((__xam_mr_spf hn) (cons (list 6 x sc) wk)) (t (cons (list 5 x sc) wk))))\n", __th_82)
			__th_84 := alCons("(def __xam_mr_ex (x sc m wk) (cond ((symbolp x) (cons (list 1 (__xam_mr_sym x sc m)) wk)) ((or (null (pairp x)) (fx< (__xam_len x 0) 0)) (cons (list 1 x) wk)) ((or (null (car x)) (null (symbolp (car x)))) (cons (list 5 x sc) wk)) (t (__xam_mr_form x (string-downcase (str (car x))) sc wk))))\n", __th_83)
			__th_85 := alCons("(def __xam_mr_qq (q d sc wk) (if (null (pairp q)) (cons (list 1 q) wk) (let* ((hd (car q)) (hn (if (and (symbolp hd) (not (null hd))) (string-downcase (str hd)) \"\")) (one (and (pairp (cdr q)) (null (cdr (cdr q)))))) (cond ((and one (or (equal hn \"unquote\") (equal hn \"unquote-splicing\"))) (cons (list 1 hd) (cons (if (fx= d 0) (list 0 (nth 1 q) sc) (list 3 (nth 1 q) (fx- d 1) sc)) (cons (list 2 2 nil) wk)))) ((and one (equal hn \"quasiquote\")) (cons (list 1 hd) (cons (list 3 (nth 1 q) (fx+ d 1) sc) (cons (list 2 2 nil) wk)))) (t (cons (list 3 hd d sc) (cons (list 3 (cdr q) d sc) (cons (list 4) wk))))))))\n", __th_84)
			__th_86 := alCons("(def __xam_mr_run (wk vs m) (if (null wk) (car vs) (let* ((it (car wk)) (rem (cdr wk)) (k (car it))) (cond ((fx= k 0) (__xam_mr_run (__xam_mr_ex (nth 1 it) (nth 2 it) m rem) vs m)) ((fx= k 1) (__xam_mr_run rem (cons (nth 1 it) vs) m)) ((fx= k 2) (__xam_mr_run rem (__xam_mr_pop (nth 1 it) vs (nth 2 it)) m)) ((fx= k 3) (__xam_mr_run (__xam_mr_qq (nth 1 it) (nth 2 it) (nth 3 it) rem) vs m)) ((fx= k 4) (__xam_mr_run rem (cons (cons (car (cdr vs)) (car vs)) (cdr (cdr vs))) m)) ((fx= k 5) (__xam_mr_run (__xam_mr_xs (nth 1 it) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem)) vs m)) (t (__xam_mr_run (cons (list 1 (car (nth 1 it))) (__xam_mr_xs (cdr (nth 1 it)) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem))) vs m))))))\n", __th_85)
			__th_87 := alCons("(def __xam_mr (x sc m) (__xam_mr_run (list (list 0 x sc)) nil m))\n", __th_86)
			__th_88 := alCons("(def __xam_expand_batch_l (pairs mid tot acc) (if (null pairs) (list (reverse acc) mid (car tot)) (let* ((p (car pairs)) (r (__xam_top_loop (list (cdr p)) mid tot nil))) (__xam_expand_batch_l (cdr pairs) (nth 1 r) (nth 2 r) (cons (cons (car p) (car r)) acc)))))\n", __th_87)
			__th_89 := alCons("(def __xam_expand_batch (pairs start-id start-tot seed-mgs) (__xam_expand_batch_l pairs start-id (cons start-tot (__xam_gm0 (__xam_ids_put seed-mgs (__xam_mg_collect (list pairs) (make-map))))) nil))\n", __th_88)
			__th_90 := alCons("(def __xam_flat_l (stk out) (if (null stk) out (let ((x (car stk)) (rem (cdr stk))) (cond ((pairp x) (__xam_flat_l (cons (cdr x) (cons (car x) rem)) (cons 0 out))) ((vecp x) (__xam_flat_l (__xam_push_vec x 0 (len x) rem) (cons (fx+ (len x) 1) out))) (t (__xam_flat_l rem (cons (list x) out)))))))\n", __th_89)
			return alCons("(def __xam_expand_batch_flat (pairs start-id start-tot seed-mgs) (let ((r (__xam_expand_batch pairs start-id start-tot seed-mgs))) (list (__xam_flat_l (list (car r)) nil) (nth 1 r) (nth 2 r))))\n", __th_90)
		}(),
	)
}

// True when the bytes of `s` from `i` to `n` are all ASCII digits.
func xaUmacDigitsP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xaUmacDigitsP(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for `__xam_m<digits>`, the name of a compiled user macro (xa-umac-compile-one).
func xaUmacMacFnNameP(nm any) any {
	return alAnd(
		(alLen(nm) > 7),
		func() any {
			return alAnd(
				alEqual(alSub(nm, 0, 7), "__xam_m"),
				func() any {
					return xaUmacDigitsP(nm, 7, alLen(nm))
				},
			)
		},
	)
}

// True when `x` is a proper list headed by the symbol named `name` (lowercase).
func xaUmacShdHeadP(x any, name any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				symbolp(alHead(x)),
				func() any {
					return alAnd(
						(!(alHead(x) == nil)),
						func() any {
							return alAnd(xaProperListP(x), func() any { return alEqual(stringDowncase(alStr(alHead(x))), name) })
						},
					)
				},
			)
		},
	)
}

// True when `ps` is a proper list of symbols (a parameter list).
func xaUmacShdSymsP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) && symbolp(alHead(ps))) {
		return xaUmacShdSymsP(alTail(ps))
	} else {
		return nil
	}
}

// Add the lowercase names of the symbols of the list `ps` to the set `bnd`.
func xaUmacShdBind(ps any, bnd any) any {
	if (pairp(ps) == nil) {
		return bnd
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xaUmacShdBind(alTail(ps), xaAvlPut(stringDowncase(alStr(alHead(ps))), true, bnd))
	} else {
		return xaUmacShdBind(alTail(ps), bnd)
	}
}

// Add the lowercase binder names of the `(name init)` bindings `bs` to the set `bnd`.
func xaUmacShdBindBs(bs any, bnd any) any {
	if (bs == nil) {
		return bnd
	} else {
		return xaUmacShdBindBs(alTail(bs), xaUmacShdBind([]any{alHead(alHead(bs))}, bnd))
	}
}

// True when `bs` is a proper list of `(name init)` bindings.
func xaUmacShdBndsOkP(bs any) any {
	if (bs == nil) {
		return true
	} else if (pairp(bs) &&
		pairp(alHead(bs)) &&
		alTruthy(xaProperListP(alHead(bs))) &&
		(xaListLen(alHead(bs)) == 2) &&
		symbolp(alHead(alHead(bs))) &&
		(!(alHead(alHead(bs)) == nil))) {
		return xaUmacShdBndsOkP(alTail(bs))
	} else {
		return nil
	}
}

// True when every clause of `cls` is a proper list of at least one form.
func xaUmacShdClsOkP(cls any) any {
	if (cls == nil) {
		return true
	} else if (pairp(cls) && pairp(alHead(cls)) && alTruthy(xaProperListP(alHead(cls)))) {
		return xaUmacShdClsOkP(alTail(cls))
	} else {
		return nil
	}
}

// Reverse the list `racc` onto `tl`.
func xaUmacShdRevon(racc any, tl any) any {
	if (racc == nil) {
		return tl
	} else {
		return xaUmacShdRevon(alTail(racc), alCons(alHead(racc), tl))
	}
}

// The `(0 x bnd)` work items of the expressions `xs`, in order, before `tail` (see xa-umac-shd-run).
func xaUmacShdSeq(xs any, bnd any, tail any) any {
	if (xs == nil) {
		return tail
	} else {
		return xaUmacShdRevon(xaUmacShdSeqRev(xs, bnd, nil), tail)
	}
}

// The `(0 x bnd)` work items of `xs` in reverse order.
func xaUmacShdSeqRev(xs any, bnd any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaUmacShdSeqRev(alTail(xs), bnd, alCons([]any{0, alHead(xs), bnd}, acc))
	}
}

// Work items rebuilding the `(name init)` bindings `bs` before `tail`: each initializer sees `bnd` plus, when `star`
// (`let*`), the earlier binders.
func xaUmacShdBwk(bs any, star any, bnd any, racc any, tail any) any {
	if (bs == nil) {
		return xaUmacShdRevon(racc, tail)
	} else {
		b := alHead(bs)
		return xaUmacShdBwk(
			alTail(bs),
			star,
			func() any { if alTruthy(star) { return xaUmacShdBind([]any{alHead(b)}, bnd) }; return bnd }(),
			alCons([]any{2, 2}, alCons([]any{0, nth(1, b), bnd}, alCons([]any{1, alHead(b)}, racc))),
			tail,
		)
	}
}

// Work items rebuilding the clauses `cls` (all proper lists) before `tail`; with `keyed` (`case`) a clause's first
// element is data.
func xaUmacShdCls(rcls any, keyed any, bnd any, tail any) any {
	if (rcls == nil) {
		return tail
	} else {
		cl := alHead(rcls)
		return xaUmacShdCls(
			alTail(rcls),
			keyed,
			bnd,
			func() any { if alTruthy(keyed) { return alCons([]any{1, alHead(cl)}, xaUmacShdSeq(alTail(cl), bnd, alCons([]any{2, xaListLen(cl)}, tail))) }; return xaUmacShdSeq(cl, bnd, alCons([]any{2, xaListLen(cl)}, tail)) }(),
		)
	}
}

// Queue the rewrite of expression `x` (local names `bnd` bound) onto `wk`. Calls of builtins, `__xam_` functions and
// `__xa_b_` aliases and the forms `if`/`and`/`or`/`when`/`unless`/`progn`, `let`/`let*`/`par-let` with `(name init)`
// bindings, `lambda` with a plain parameter list, `cond` and `case` are rewritten; a shadowed builtin head that no
// local binds becomes its alias. Every other form is kept as written.
func xaUmacShdEx(x any, bnd any, snames any, wk any) any {
	if ((pairp(x) == nil) ||
		(symbolp(alHead(x)) == nil) ||
		(alHead(x) == nil) ||
		(xaProperListP(x) == nil)) {
		return alCons([]any{1, x}, wk)
	} else {
		hn := stringDowncase(alStr(alHead(x)))
		n := xaListLen(x)
		if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			if ((n >= 2) && alTruthy(xaUmacShdBndsOkP(nth(1, x)))) {
				return alCons([]any{1, alHead(x)}, xaUmacShdBwk(
					nth(1, x),
					alEqual(hn, "let*"),
					bnd,
					nil,
					alCons([]any{2, xaListLen(nth(1, x))}, xaUmacShdSeq(alTail(alTail(x)), xaUmacShdBindBs(nth(1, x), bnd), alCons([]any{2, n}, wk))),
				))
			} else {
				return alCons([]any{1, x}, wk)
			}
		} else if alEqual(hn, "lambda") {
			if ((n >= 2) &&
				alTruthy(xaUmacShdSymsP(nth(1, x))) &&
				(!((n >= 3) && symbolp(nth(2, x)) && alEqual(alStr(nth(2, x)), "->")))) {
				return alCons([]any{1, alHead(x)}, alCons([]any{1, nth(1, x)}, xaUmacShdSeq(alTail(alTail(x)), xaUmacShdBind(nth(1, x), bnd), alCons([]any{2, n}, wk))))
			} else {
				return alCons([]any{1, x}, wk)
			}
		} else if alEqual(hn, "cond") {
			if alTruthy(xaUmacShdClsOkP(alTail(x))) {
				return alCons([]any{1, alHead(x)}, xaUmacShdCls(reverse(alTail(x)), nil, bnd, alCons([]any{2, n}, wk)))
			} else {
				return alCons([]any{1, x}, wk)
			}
		} else if alEqual(hn, "case") {
			if ((n >= 2) && alTruthy(xaUmacShdClsOkP(alTail(alTail(x))))) {
				return alCons([]any{1, alHead(x)}, alCons([]any{0, nth(1, x), bnd}, xaUmacShdCls(reverse(alTail(alTail(x))), true, bnd, alCons([]any{2, n}, wk))))
			} else {
				return alCons([]any{1, x}, wk)
			}
		} else if (alEqual(hn, "if") ||
			alEqual(hn, "and") ||
			alEqual(hn, "or") ||
			alEqual(hn, "when") ||
			alEqual(hn, "unless") ||
			alEqual(hn, "progn") ||
			alTruthy(xaUmacXamPfxP(hn)) ||
			alTruthy(xaBiAliasP(hn)) ||
			(!(xaBuiltinInfo(hn) == nil))) {
			return alCons([]any{
				1,
				func() any { if (alTruthy(xaStrInListP(hn, snames)) && (xaAvlGet(hn, bnd) == nil)) { return alSym(alCat("__xa_b_", hn)) }; return alHead(x) }(),
			}, xaUmacShdSeq(alTail(x), bnd, alCons([]any{2, n}, wk)))
		} else {
			return alCons([]any{1, x}, wk)
		}
	}
}

// Explicit-stack engine of xa-umac-shield-forms: work item `(0 x bnd)` rewrites expression `x`, `(1 v)` pushes `v` and
// `(2 n)` pops the last `n` values into one list; returns the final value.
func xaUmacShdRun(wk any, vs any, snames any) any {
	if (wk == nil) {
		return alHead(vs)
	} else {
		it := alHead(wk)
		k := alHead(it)
		if (k == 0) {
			return xaUmacShdRun(xaUmacShdEx(nth(1, it), nth(2, it), snames, alTail(wk)), vs, snames)
		} else if (k == 1) {
			return xaUmacShdRun(alTail(wk), alCons(nth(1, it), vs), snames)
		} else {
			pk := xaUmacUnflatPop(nth(1, it), vs, nil)
			return xaUmacShdRun(alTail(wk), alCons(alHead(pk), alTail(pk)), snames)
		}
	}
}

// The shielded expressions `xs` (local names `bnd` bound).
func xaUmacShdExprs(xs any, bnd any, snames any) any {
	return xaUmacShdRun(xaUmacShdSeq(xs, bnd, []any{[]any{2, xaListLen(xs)}}), nil, snames)
}

// True when `bs` are the argument bindings of xa-umac-build-bnds: `(name (nth K __xam_args))` or
// `(name (__xam_drop K __xam_args))`.
func xaUmacShdArgbsP(bs any) any {
	if (bs == nil) {
		return true
	} else if (pairp(bs) &&
		pairp(alHead(bs)) &&
		alTruthy(xaProperListP(alHead(bs))) &&
		(xaListLen(alHead(bs)) == 2) &&
		alTruthy(func() any {
			e := nth(1, alHead(bs))
			return alAnd(
				alOr(xaUmacShdHeadP(e, "nth"), func() any { return xaUmacShdHeadP(e, "__xam_drop") }),
				func() any {
					return ((xaListLen(e) == 3) &&
						numberp(nth(1, e)) &&
						symbolp(nth(2, e)) &&
						alEqual(stringDowncase(alStr(nth(2, e))), "__xam_args"))
				},
			)
		}())) {
		return xaUmacShdArgbsP(alTail(bs))
	} else {
		return nil
	}
}

// Shield the argument bindings `bs` (see xa-umac-shd-argbs-p).
func xaUmacShdArgbs(bs any, bnd any, snames any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		return xaUmacShdArgbs(
			alTail(bs),
			bnd,
			snames,
			alCons([]any{alHead(alHead(bs)), alHead(xaUmacShdExprs(alTail(alHead(bs)), bnd, snames))}, acc),
		)
	}
}

// A compiled macro `(defun __xam_m<N> (__xam_args __xam_mid) (if CHECK ERROR INNER))` (xa-umac-compile-one): shield the
// argument CHECK, the ERROR call and, when INNER is the argument `let` of xa-umac-build-bnds, its initializers; the macro
// body (INNER or the body of that `let`) stays as written. Any other shape is returned as is.
func xaUmacShdMacfn(f any, bnd any, snames any) any {
	e := nth(3, f)
	if ((!(xaListLen(f) == 4)) || (xaUmacShdHeadP(e, "if") == nil) || (!(xaListLen(e) == 4))) {
		return f
	} else {
		in := nth(3, e)
		in2 := func() any {
			if (alTruthy(xaUmacShdHeadP(in, "let")) &&
				(xaListLen(in) == 3) &&
				pairp(nth(1, in)) &&
				alTruthy(xaUmacShdArgbsP(nth(1, in)))) {
				return []any{alHead(in), xaUmacShdArgbs(nth(1, in), bnd, snames, nil), nth(2, in)}
			} else {
				return in
			}
		}()
		ce := xaUmacShdExprs([]any{nth(1, e), nth(2, e)}, bnd, snames)
		return []any{alHead(f), nth(1, f), nth(2, f), []any{alHead(e), alHead(ce), nth(1, ce), in2}}
	}
}

// Shield one top-level form: a generated `__xam_` definition gets aliased builtin call heads (a compiled macro only
// outside its body); every other form is returned as is.
func xaUmacShdTop(f any, snames any) any {
	hn := func() any {
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f))) &&
			alTruthy(xaProperListP(f))) {
			return stringDowncase(alStr(alHead(f)))
		} else {
			return ""
		}
	}()
	nm := func() any { if ((alEqual(hn, "defun") || alEqual(hn, "def")) && symbolp(nth(1, f)) && (!(nth(1, f) == nil))) { return stringDowncase(alStr(nth(1, f))) }; return "" }()
	ps := func() any { if alEqual(nm, "") { return nil }; return nth(2, f) }()
	if ((xaUmacXamPfxP(nm) == nil) || alTruthy(xaModXamMangledP(nm)) || (xaUmacShdSymsP(ps) == nil)) {
		return f
	} else if alTruthy(xaUmacMacFnNameP(nm)) {
		return xaUmacShdMacfn(f, xaUmacShdBind(ps, nil), snames)
	} else {
		return alCons(alHead(f), alCons(nth(1, f), alCons(ps, xaUmacShdExprs(alTail(alTail(alTail(f))), xaUmacShdBind(ps, nil), snames))))
	}
}

// Respell the call heads of the builtins `snames` the unit shadows in the generated `__xam_` definitions of the defmacro
// expander's expanded scratch `forms` to their `__xa_b_` aliases (see the section comment).
func xaUmacShieldForms(forms any, snames any) any {
	return xaUmacShdTopLoop(forms, snames, nil)
}

// Shield each top-level form of `forms` (xa-umac-shd-top).
func xaUmacShdTopLoop(forms any, snames any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		return xaUmacShdTopLoop(alTail(forms), snames, alCons(xaUmacShdTop(alHead(forms), snames), acc))
	}
}

// Build an AVL set of lowercase macro names ready to expand in the current wave.
func xaUmacReadySet(ready any, acc any) any {
	if (ready == nil) {
		return acc
	} else {
		mn := stringDowncase(alStr(nth(1, alHead(ready))))
		return xaUmacReadySet(alTail(ready), xaAvlPut(mn, true, acc))
	}
}

// Set ASCII first-byte bit `c` in 61-bit-fixnum-safe triple mask `#(m0 m1 m2 hi-p)`.
// local
func xaUmacMaskAddByte(c any, m0 any, m1 any, m2 any, hi any) any {
	if (c < 60) {
		return []any{(m0 | alWrap(alShl(1, c))), m1, m2, hi}
	} else if (c < 120) {
		return []any{m0, (m1 | alWrap(alShl(1, alWrap((c - 60))))), m2, hi}
	} else if (c < 128) {
		return []any{m0, m1, (m2 | alWrap(alShl(1, alWrap((c - 120))))), hi}
	} else {
		return []any{m0, m1, m2, true}
	}
}

// Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
// local
func xaUmacBuildRmeta(ready any, rset any, m0 any, m1 any, m2 any, hi any) any {
	return xaUmacBuildRmetaEx(ready, rset, m0, m1, m2, hi, 0, 0, 0, 0, nil)
}

// Test whether symbol `s` could match `rmeta`, rejecting non-matching length, first byte, or last byte without hashing `rset`.
// local
func xaUmacSymInRmetaP(s any, rmeta any) any {
	raw := alStr(s)
	n := alLen(raw)
	if (n == 0) {
		return xaSbHasP("", alAt(rmeta, 0))
	} else if ((alAt(rmeta, 5) & alWrap(alShl(1, func() any { if (n < 60) { return n }; return 60 }()))) == 0) {
		return nil
	} else {
		c := alAt(raw, 0)
		cand1 := func() any {
			if (c < 60) {
				return (!((alAt(rmeta, 1) & alWrap(alShl(1, c))) == 0))
			} else if (c < 120) {
				return (!((alAt(rmeta, 2) & alWrap(alShl(1, alWrap((c - 60))))) == 0))
			} else if (c < 128) {
				return (!((alAt(rmeta, 3) & alWrap(alShl(1, alWrap((c - 120))))) == 0))
			} else {
				return alAt(rmeta, 4)
			}
		}()
		if (!alTruthy(cand1)) {
			return nil
		} else {
			lc := alAt(raw, alWrap((n - 1)))
			cand2 := func() any {
				if (lc < 60) {
					return (!((alAt(rmeta, 6) & alWrap(alShl(1, lc))) == 0))
				} else if (lc < 120) {
					return (!((alAt(rmeta, 7) & alWrap(alShl(1, alWrap((lc - 60))))) == 0))
				} else if (lc < 128) {
					return (!((alAt(rmeta, 8) & alWrap(alShl(1, alWrap((lc - 120))))) == 0))
				} else {
					return alAt(rmeta, 9)
				}
			}()
			if alTruthy(cand2) {
				rset := alAt(rmeta, 0)
				return alOr(
					xaSbHasP(raw, rset),
					func() any {
						return alAnd(xaStrHasUpperP(raw, 0, n), func() any { return xaSbHasP(stringDowncase(raw), rset) })
					},
				)
			} else {
				return nil
			}
		}
	}
}

// Fast first-byte-filtered cdr-spine scan checking whether `x` mentions any macro in `rmeta`.
// local
func xaUmacMentionsFastSpine(x any, rem any, rmeta any) any {
	if pairp(x) {
		hd := alHead(x)
		tl := alTail(x)
		if pairp(hd) {
			return xaUmacMentionsFastSpine(
				hd,
				func() any { if (tl == nil) { return rem }; return alCons(tl, rem) }(),
				rmeta,
			)
		} else if (symbolp(hd) && alTruthy(xaUmacSymInRmetaP(hd, rmeta))) {
			return true
		} else {
			return xaUmacMentionsFastSpine(tl, rem, rmeta)
		}
	} else if (symbolp(x) && alTruthy(xaUmacSymInRmetaP(x, rmeta))) {
		return true
	} else if (rem == nil) {
		return nil
	} else {
		return xaUmacMentionsFastSpine(alHead(rem), alTail(rem), rmeta)
	}
}

// Scan one cdr spine for macro name mentions, queuing only nested pairs.
func xaUmacMentionsSpine(x any, rem any, rset any) any {
	if pairp(x) {
		hd := alHead(x)
		if pairp(hd) {
			return xaUmacMentionsSpine(hd, alCons(alTail(x), rem), rset)
		} else if (symbolp(hd) && alTruthy(xaSbHasP(stringDowncase(alStr(hd)), rset))) {
			return true
		} else {
			return xaUmacMentionsSpine(alTail(x), rem, rset)
		}
	} else if (symbolp(x) && alTruthy(xaSbHasP(stringDowncase(alStr(x)), rset))) {
		return true
	} else {
		return xaUmacMentionsAny(rem, rset)
	}
}

// Fast pre-filter checking whether a top-level form mentions any macro name in `rset` before shipping it to the sandbox.
func xaUmacMentionsAny(stk any, rset any) any {
	if (stk == nil) {
		return nil
	} else {
		return xaUmacMentionsSpine(alHead(stk), alTail(stk), rset)
	}
}

// First-byte-filtered partition loop avoiding `string-downcase` on 95%+ of AST symbols.
// local
func xaUmacPartitionFast(forms any, rmeta any, idx any, skel any, work any) any {
	if (forms == nil) {
		return alCons(reverse(skel), reverse(work))
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(alEq(alHead(f), alSym("defmacro")) || alEqual(stringDowncase(alStr(alHead(f))), "defmacro")) &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			alTruthy(xaUmacSymInRmetaP(nth(1, f), rmeta))) {
			return xaUmacPartitionFast(alTail(forms), rmeta, idx, skel, work)
		} else if alTruthy(xaUmacMentionsFastSpine(f, nil, rmeta)) {
			return xaUmacPartitionFast(
				alTail(forms),
				rmeta,
				alWrap((idx + 1)),
				alCons(alCons(alSym("slot"), idx), skel),
				alCons(alCons(idx, f), work),
			)
		} else {
			return xaUmacPartitionFast(alTail(forms), rmeta, idx, alCons(alCons(alSym("keep"), f), skel), work)
		}
	}
}

// Partition program forms into untouched `(keep . form)` entries, dropped ready `defmacro`s, and `(idx . form)` sandbox work items.
func xaUmacPartition(forms any, rset any, idx any, skel any, work any) any {
	if (forms == nil) {
		return alCons(reverse(skel), reverse(work))
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "defmacro") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			(!(xaAvlGet(stringDowncase(alStr(nth(1, f))), rset) == nil))) {
			return xaUmacPartition(alTail(forms), rset, idx, skel, work)
		} else if alTruthy(xaUmacMentionsAny([]any{f}, rset)) {
			return xaUmacPartition(
				alTail(forms),
				rset,
				(idx + 1),
				alCons(alCons(alSym("slot"), idx), skel),
				alCons(alCons(idx, f), work),
			)
		} else {
			return xaUmacPartition(alTail(forms), rset, idx, alCons(alCons(alSym("keep"), f), skel), work)
		}
	}
}

// Take up to `n` work items from the front of the macro-expansion queue for one sandbox batch.
func xaUmacTakeN(xs any, n any, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaUmacTakeN(alTail(xs), (n - 1), alCons(alHead(xs), acc))
	}
}

// Record expanded `(idx . forms)` results returned by one sandbox batch into the splice lookup AVL map.
func xaUmacPutBatch(pairs any, amap any) any {
	if (pairs == nil) {
		return amap
	} else {
		p := alHead(pairs)
		return xaUmacPutBatch(alTail(pairs), xaAvlPut(alStr(alHead(p)), alTail(p), amap))
	}
}

// Reconstruct the full program form list by splicing expanded sandbox results back into the skeleton order.
func xaUmacSpliceSkel(skel any, amap any, acc any) any {
	if (skel == nil) {
		return reverse(acc)
	} else {
		it := alHead(skel)
		if alEq(alHead(it), alSym("keep")) {
			return xaUmacSpliceSkel(alTail(skel), amap, alCons(alTail(it), acc))
		} else {
			hit := xaAvlGet(alStr(alTail(it)), amap)
			return xaUmacSpliceSkel(
				alTail(skel),
				amap,
				xaRevPrepend(func() any { if (hit == nil) { return nil }; return alTail(hit) }(), acc),
			)
		}
	}
}

// Detect sandbox OOM errors so `xa-umac-exec-batches` can halve the batch size and retry.
func xaUmacIsOomErrP(msg any) any {
	return (stringp(msg) && alEqual(msg, "Sandbox memory limit exceeded"))
}

// Compile-time CPU budget for macro expansion. Every sandbox batch (at most 512 top-level forms) gets
// xa-umac-batch-fuel (5e7, the runaway-expansion guard) plus xa-umac-site-fuel (1e6) per macro CALL (macro name in
// head position outside quoted data) in the batch, at most xa-umac-pair-fuel (3e4) per code pair of the batch (so the
// bonus is also bounded by the source size); each batch also credits that same allowance to the per-compilation pool, which starts at
// xa-umac-total-fuel (2e8) and is capped at xa-umac-fuel-cap (1e9). So the total scales with the number of macro
// call sites. Compiling src/xa_compiler_all.aln needs 2.4e6 steps in total (5.5e5 in the largest batch).
func xaUmacBatchFuel() any {
	return 50000000
}

// Return the initial per-compilation macro-expansion CPU step pool (2e8 steps).
func xaUmacTotalFuel() any {
	return 200000000
}

// Return the per-macro-call-site fuel allowance (1e6 steps) added to each batch and the total pool.
func xaUmacSiteFuel() any {
	return 1000000
}

// Return the hard upper cap (1e9 steps) on the per-compilation macro-expansion fuel pool.
func xaUmacFuelCap() any {
	return 1000000000
}

// Return the per-code-pair fuel cap (3e4 steps) bounding the macro-site bonus by batch source size.
func xaUmacPairFuel() any {
	return 30000
}

// Detect sandbox fuel exhaustion errors to report a clear macro step-budget message when the total pool runs dry.
func xaUmacFuelErrP(msg any) any {
	return (stringp(msg) && alEqual(msg, "Sandbox fuel limit exceeded"))
}

// Strip lexical environments from `(expr . lex)` quasiquote-unquote pairs for macro call-site counting.
func xaUmacUnqForms(ents any, acc any) any {
	if (ents == nil) {
		return acc
	} else {
		return xaUmacUnqForms(alTail(ents), alCons(alHead(alHead(ents)), acc))
	}
}

// (calls . pairs) of a batch: macro-name occurrences in CALL position outside quote/quasiquote data (the unquote
// operands of a quasiquote are code), and the number of code pairs (the source size the per-call bonus is bounded by)
func xaUmacCountSites(stk any, rset any, n any, p any) any {
	if (stk == nil) {
		return alCons(n, p)
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (pairp(x) == nil) {
			return xaUmacCountSites(rem, rset, n, p)
		} else {
			hd := alHead(x)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") ||
					alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit"))) {
				return xaUmacCountSites(rem, rset, n, (p + 1))
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(alTail(x)) &&
				(alTail(alTail(x)) == nil)) {
				return xaUmacCountSites(
					xaUmacUnqForms(xaUmacPushQqUnq([]any{alCons(nth(1, x), 0)}, nil, nil), rem),
					rset,
					n,
					(p + 1),
				)
			} else {
				return xaUmacCountSites(
					xaModPushAny(x, rem),
					rset,
					func() any { if (symbolp(hd) && (!(xaAvlGet(stringDowncase(alStr(hd)), rset) == nil))) { return (n + 1) }; return n }(),
					(p + 1),
				)
			}
		}
	}
}

// Compute a batch's dynamic fuel bonus as `min(calls * site_fuel, pairs * pair_fuel)`.
func xaUmacAllow(stk any, rset any) any {
	cp := xaUmacCountSites(stk, rset, 0, 0)
	a := (xaUmacSiteFuel() * alHead(cp))
	b := (xaUmacPairFuel() * alTail(cp))
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Cold-bootstrap host probe: the Stage-0 VM's `xa-jit-sandbox-stats` is plain `xa-jit-sandbox` (2-slot `#(tag val)`),
// while every native result carries stats, even the `#(err msg 0 0 ns)` a NUL in the name returns before any compile.
// !caps: !jit
func xaUmacStage0HostP() any {
	return (alLen(xaJitSandboxStats(nil, alCat("__xam_probe", bytesByte(0)), nil, "none", 1, 1)) == 2)
}

// Caps of the expander's scratch sandbox: the non-forgeable `xa-macro-scratch-caps` marker on native hosts, else "none"
// on the Stage-0 VM, whose interpreted sandbox takes only caps strings and never type-checks (the marker is moot).
// !caps: !jit
func xaUmacScratchCaps() any {
	if alTruthy(xaUmacStage0HostP()) {
		return "none"
	} else {
		return xaMacroScratchCaps()
	}
}

// One expansion attempt of walker entry `fn` within `min(avail, blim)` steps (a step-budget error when none are left).
// !caps: !jit
func xaUmacRunBatch(bundle any, fn any, args any, avail any, blim any) any {
	cap_2 := func() any { if (avail < blim) { return avail }; return blim }()
	if (cap_2 <= 0) {
		return []any{alSym("err"), "Macro expansion step budget exceeded", 0, 0}
	} else {
		return xaJitSandboxStats(bundle, fn, args, xaUmacScratchCaps(), 67108864, cap_2)
	}
}

// Steps a sandbox result reports in its stats slot 2 (0 for the Stage-0 VM's plain `#(tag val)` results).
func xaUmacResUsed(res any) any {
	if (vecp(res) && (alLen(res) > 2) && numberp(alAt(res, 2))) {
		return alAt(res, 2)
	} else {
		return 0
	}
}

// The sandbox result copy refuses values nested deeper than 256 levels; the batch is then rerun flat.
func xaUmacDepthErrP(msg any) any {
	return (stringp(msg) &&
		(alEqual(msg, "Maximum recursion depth exceeded") ||
			alEqual(msg, "Maximum recursion depth exceeded\n")))
}

// Pop `n` decoder stack values: `(values-in-push-order . rest-of-stack)`.
func xaUmacUnflatPop(n any, vs any, acc any) any {
	if (n <= 0) {
		return alCons(acc, vs)
	} else {
		return xaUmacUnflatPop((n - 1), alTail(vs), alCons(alHead(vs), acc))
	}
}

// Decode the postfix tokens of `__xam_flat_l` (`(x)` pushes atom x, 0 conses the top two values, n >= 1 packs the
// top n - 1 into a vector) on an explicit stack, so any nesting depth rebuilds without native recursion.
func xaUmacUnflatLoop(toks any, vs any) any {
	if (toks == nil) {
		return alHead(vs)
	} else if pairp(alHead(toks)) {
		return xaUmacUnflatLoop(alTail(toks), alCons(alHead(alHead(toks)), vs))
	} else if alEqual(alHead(toks), 0) {
		return xaUmacUnflatLoop(
			alTail(toks),
			alCons(alCons(alHead(alTail(vs)), alHead(vs)), alTail(alTail(vs))),
		)
	} else {
		pk := xaUmacUnflatPop((alHead(toks) - 1), vs, nil)
		return xaUmacUnflatLoop(alTail(toks), alCons(alApply(vec, alHead(pk)), alTail(pk)))
	}
}

// Run macro-expansion batches inside capability-free (`xa-umac-scratch-caps`) `xa-jit-sandbox-stats`, halving batch
// size on OOM, rerunning too deeply nested results flat (`__xam_expand_batch_flat`), and accounting fuel.
// !caps: !jit
func xaUmacExecBatches(bundle any, work any, curId any, curTot any, amap any, firstP any, bsize any, left any, rset any, seedMgs any) any {
	if ((work == nil) && (firstP == nil)) {
		return alCons(true, []any{amap, curId, curTot, left})
	} else {
		tk := xaUmacTakeN(work, bsize, nil)
		chunk := alHead(tk)
		rem := alTail(tk)
		allow := xaUmacAllow([]any{chunk}, rset)
		avail := func() any {
			a := (left + allow)
			if (a < xaUmacFuelCap()) {
				return a
			} else {
				return xaUmacFuelCap()
			}
		}()
		blim := (xaUmacBatchFuel() + allow)
		args := []any{chunk, curId, curTot, seedMgs}
		res0 := xaUmacRunBatch(bundle, "__xam_expand_batch", args, avail, blim)
		used0 := xaUmacResUsed(res0)
		flatP := alAnd(
			(!(alEqual(alAt(res0, 0), alSym("ok")))),
			func() any {
				return xaUmacDepthErrP(alAt(res0, 1))
			},
		)
		avail1 := func() any { if alTruthy(flatP) { return (avail - used0) }; return avail }()
		res1 := func() any { if alTruthy(flatP) { return xaUmacRunBatch(bundle, "__xam_expand_batch_flat", args, avail1, blim) }; return res0 }()
		res := func() any { if (alTruthy(flatP) && alEqual(alAt(res1, 0), alSym("ok"))) { return []any{alSym("ok"), alCons(xaUmacUnflatLoop(alHead(alAt(res1, 1)), nil), alTail(alAt(res1, 1)))} }; return res1 }()
		used := func() any { if alTruthy(flatP) { return (used0 + xaUmacResUsed(res1)) }; return used0 }()
		left2 := (avail - used)
		if (!(alEqual(alAt(res, 0), alSym("ok")))) {
			emsg0 := func() any { if stringp(alAt(res, 1)) { return alAt(res, 1) }; return formatSexp(alAt(res, 1)) }()
			emsg := func() any { if (alTruthy(xaUmacFuelErrP(emsg0)) && (avail1 < blim)) { return "Macro expansion step budget exceeded" }; return emsg0 }()
			clen := xaListLen(chunk)
			if ((clen > 1) && alTruthy(xaUmacIsOomErrP(emsg))) {
				return xaUmacExecBatches(
					bundle,
					work,
					curId,
					curTot,
					amap,
					firstP,
					alDiv(clen, 2),
					left2,
					rset,
					seedMgs,
				)
			} else {
				return alCons(nil, emsg)
			}
		} else {
			out := alAt(res, 1)
			pairs := nth(0, out)
			nid := nth(1, out)
			ntot := nth(2, out)
			amap2 := xaUmacPutBatch(pairs, amap)
			seed2 := func() any { if (rem == nil) { return seedMgs }; return xaUmacMgUniqLoop([]any{pairs}, xaUmacListToAvl(seedMgs, nil), seedMgs) }()
			return xaUmacExecBatches(bundle, rem, nid, ntot, amap2, nil, bsize, left2, rset, seed2)
		}
	}
}

// Tail-recursive worklist loop checking top-level, `module`, and `progn` forms for forbidden `__xam_*` definitions.
func xaUmacChkNoXamDefsLoop(stk any) any {
	if (pairp(stk) == nil) {
		return true
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "def") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun-local")) {
				fn := xaDefHdrName(nth(1, f))
				if ((!(fn == nil)) && alTruthy(xaUmacXamPfxP(alStr(fn)))) {
					panic(alCat("Forbidden internal macro symbol in user code: ", alStr(fn)))
				} else {
					return xaUmacChkNoXamDefsLoop(rem)
				}
			} else if (alEqual(hn, "module") && pairp(alTail(alTail(f)))) {
				return xaUmacChkNoXamDefsLoop(xaModPushAny(alTail(alTail(f)), rem))
			} else if alEqual(hn, "progn") {
				return xaUmacChkNoXamDefsLoop(xaModPushAny(alTail(f), rem))
			} else if (alEqual(hn, "__xa_mod_top") && pairp(alTail(alTail(f)))) {
				return xaUmacChkNoXamDefsLoop(alCons(nth(2, f), rem))
			} else {
				return xaUmacChkNoXamDefsLoop(rem)
			}
		} else {
			return xaUmacChkNoXamDefsLoop(rem)
		}
	}
}

// A user program may not define names in the expander's reserved __xam_ namespace (they would shadow the sandbox
// walker's helpers) nor hide a `defmacro` in a (progn ...); matches alien-eval's checks and messages.
func xaUmacChkNoXamDefs(forms any) any {
	_pg := xaUmacChkPrognDefmacroLoop(xaUmacTagForms(forms, nil, nil))
	return xaUmacChkNoXamDefsLoop(forms)
}

// Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xa-umac-chk-progn-defmacro-loop`.
func xaUmacTagForms(xs any, inPg any, stk any) any {
	if pairp(xs) {
		return xaUmacTagForms(alTail(xs), inPg, alCons(alCons(inPg, alHead(xs)), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(alCons(inPg, xs), stk)
	}
}

// `defmacro`, `trait`, and `impl` are collected only at top level (or, for `defmacro`, directly in a module body), so
// one inside a user-written `(progn ...)` would silently be dropped or diverge from `alien-eval`: reject it up front
// (macro-emitted progns are spliced and collected later).
func xaUmacChkPrognDefmacroLoop(stk any) any {
	if (pairp(stk) == nil) {
		return true
	} else {
		it := alHead(stk)
		f := alTail(it)
		rem := alTail(stk)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alTruthy(alHead(it)) && alEqual(hn, "defmacro")) {
				panic(alCat("defmacro must be a top-level form, not inside (progn ...): ", formatSexp(nth(1, f))))
			} else if (alTruthy(alHead(it)) && (alEqual(hn, "trait") || alEqual(hn, "impl"))) {
				panic(alCat("Trait error: ", alCat(hn, " must be a top-level form, not inside (progn ...)")))
			} else if (alEqual(hn, "module") && pairp(alTail(alTail(f)))) {
				return xaUmacChkPrognDefmacroLoop(xaUmacTagForms(alTail(alTail(f)), alHead(it), rem))
			} else if alEqual(hn, "progn") {
				return xaUmacChkPrognDefmacroLoop(xaUmacTagForms(alTail(f), true, rem))
			} else {
				return xaUmacChkPrognDefmacroLoop(rem)
			}
		} else {
			return xaUmacChkPrognDefmacroLoop(rem)
		}
	}
}

// Pre-validate user forms before macro expansion, reusing fused prescan flags `pf` (`>= 0`) to skip absent passes.
// local
func xaUmacPrepOptsPf(forms0 any, allowStash any, ifm any, pf int64) any {
	forms := func() any { if ((pf >= 0) && ((pf & 1) == 0)) { return forms0 }; return xaNormVecLits(forms0) }()
	_chk := func() any { if ((pf >= 0) && ((pf & 2) == 0)) { return true }; return xaCheckNoInternalSymsOnlyOpts(forms, allowStash) }()
	_chkx := xaUmacChkNoXamDefs(forms)
	_nchk := func() any { if ((pf >= 0) && ((pf & 4) == 0)) { return true }; return xaModChkNestedModimp(forms) }()
	hasm := func() any { if ((pf >= 0) && ((pf & 8) == 0)) { return nil }; return xaModHasFormsP(forms) }()
	mres := func() any { if alTruthy(hasm) { return xaExpandModulesIfExt(forms, ifm) }; return alCons(forms, nil) }()
	mforms := alHead(mres)
	impUnqual := alTail(mres)
	_pchk := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(mforms) }; return nil }()
	_clash := xaUmacChkFnMacroClash(mforms, xaUmacTopMacroNames(mforms, nil))
	_tmc := xaTrChkMacroCollide(mforms, ifm)
	maxMg := func() any { if ((!alTruthy(hasm)) && (pf >= 0) && ((pf & 32) == 0)) { return -1 }; return xaUmacMaxMgLoop([]any{mforms}, -1) }()
	startId := func() any { if (maxMg < 0) { return 1 }; return (maxMg + 1) }()
	scope := func() any { if alTruthy(hasm) { return xaModScopeBindMap(forms, ifm) }; return nil }()
	return []any{hasm, mforms, startId, impUnqual, scope, (maxMg < 0)}
}

// Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules,
// check fn/macro clashes and trait-method/macro clashes), optionally allowing host stash ops in trusted evaluator
// builds; returns `(hasm mforms start-id imp-unqual)`.
func xaUmacPrepOpts(forms0 any, allowStash any, ifm any) any {
	return xaUmacPrepOptsPf(forms0, allowStash, ifm, -1)
}

// Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules, check fn/macro clashes).
func xaUmacPrep(forms0 any) any {
	return xaUmacPrepOpts(forms0, nil, nil)
}

// Collect all top-level `defmacro` names into an AVL set for function/macro name-clash checking.
func xaUmacTopMacroNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (alTruthy(xaUmacFormIsDefmacroP(f)) && pairp(alTail(f)) && symbolp(nth(1, f))) {
			return xaUmacTopMacroNames(alTail(forms), xaAvlPut(stringDowncase(alStr(nth(1, f))), true, acc))
		} else {
			return xaUmacTopMacroNames(alTail(forms), acc)
		}
	}
}

// Reject programs that define the same name as both a function and a macro.
func xaUmacChkFnMacroClash(forms any, mset any) any {
	if (forms == nil) {
		return true
	} else {
		f := alHead(forms)
		fn := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
		if (!(fn == nil)) {
			hn := stringDowncase(alStr(alHead(f)))
			nm := stringDowncase(alStr(fn))
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				(!(xaAvlGet(nm, mset) == nil))) {
				panic(alCat("Name defined as both a function and a macro: ", nm))
			} else {
				return xaUmacChkFnMacroClash(alTail(forms), mset)
			}
		} else {
			return xaUmacChkFnMacroClash(alTail(forms), mset)
		}
	}
}

// Prune compile-time-only private macro helpers (`def-` / `defun-local`) that were
// pulled into a macro expansion wave and are unreferenced by surviving runtime code.
func xaUmacPrivDefName(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		pairp(alTail(alTail(alTail(f))))) {
		hd := stringDowncase(alStr(alHead(f)))
		fn := xaDefHdrName(nth(1, f))
		if ((!(fn == nil)) && (alEqual(hd, "def-") || alEqual(hd, "defun-local"))) {
			return stringDowncase(alStr(fn))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extract the lowercase defined name from any top-level `def`/`defun`/`def-`/`defun-local` form.
func xaUmacAnyDefName(f any) any {
	if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
		hd := stringDowncase(alStr(alHead(f)))
		fn := xaDefHdrName(nth(1, f))
		if ((!(fn == nil)) &&
			(alEqual(hd, "def") ||
				alEqual(hd, "defun") ||
				alEqual(hd, "def-") ||
				alEqual(hd, "defun-local"))) {
			return stringDowncase(alStr(fn))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// a macro-time helper copy `<mod>/__xa_mh_<name>` stands for the module helper `<mod>/<name>`: when the macro program only reaches
// the copy, the original may be dead at run time too, so it is a pruning candidate (liveness is still decided by the run-time code)
func xaUmacMhOrigName(nm any) any {
	i := stringFind(nm, "/__xa_mh_", 0)
	if (i < 0) {
		return nil
	} else {
		return alCat(alSub(nm, 0, (i + 1)), alSub(nm, (i + 9), alLen(nm)))
	}
}

// Record private macro helpers (and their un-mangled `<mod>/<name>` originals) as dead-helper pruning candidates.
func xaUmacRecordPrivHelpers(helpers any, hset any) any {
	if (helpers == nil) {
		return hset
	} else {
		nm := xaUmacPrivDefName(alHead(helpers))
		if (nm == nil) {
			return xaUmacRecordPrivHelpers(alTail(helpers), hset)
		} else {
			orig := xaUmacMhOrigName(nm)
			return xaUmacRecordPrivHelpers(
				alTail(helpers),
				xaAvlPut(
					nm,
					true,
					func() any { if (orig == nil) { return hset }; return xaAvlPut(orig, true, hset) }(),
				),
			)
		}
	}
}

// Check whether any parameter in a definition carries a refinement predicate.
func xaUmacParamsHaveRefP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
			return true
		} else {
			return xaUmacParamsHaveRefP(alTail(ps))
		}
	}
}

// Check whether a function carries refinement types or `requires`/`ensures`/`decreases` contracts (disqualifying silent pruning).
func xaUmacDefHasSpecP(f any) any {
	if ((pairp(f) == nil) ||
		(pairp(alTail(f)) == nil) ||
		(pairp(alTail(alTail(f))) == nil) ||
		(pairp(alTail(alTail(alTail(f)))) == nil)) {
		return nil
	} else {
		sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
		cs := xaSplitDefunContracts(nth(4, sig), nil, nil, nil)
		return alOr(
			xaUmacParamsHaveRefP(nth(2, f)),
			func() any {
				return alOr(
					alAnd(alHead(sig), func() any { return xaUmacRetRefP(nth(1, sig)) }),
					func() any {
						return ((!(nth(0, cs) == nil)) || (!(nth(1, cs) == nil)) || (!(nth(2, cs) == nil)))
					},
				)
			},
		)
	}
}

// Index uniquely defined, spec-free private macro helpers as pruning candidates while marking duplicates unprunable.
func xaUmacIndexPruneCands(forms any, hset any, cmap any, dups any) any {
	if (forms == nil) {
		return alCons(cmap, dups)
	} else {
		f := alHead(forms)
		anm := xaUmacAnyDefName(f)
		if ((anm == nil) || (xaAvlGet(anm, hset) == nil)) {
			return xaUmacIndexPruneCands(alTail(forms), hset, cmap, dups)
		} else {
			pnm := xaUmacPrivDefName(f)
			if ((pnm == nil) ||
				alTruthy(xaUmacDefHasSpecP(f)) ||
				(!(xaAvlGet(anm, cmap) == nil)) ||
				(!(xaAvlGet(anm, dups) == nil))) {
				return xaUmacIndexPruneCands(alTail(forms), hset, cmap, xaAvlPut(anm, true, dups))
			} else {
				return xaUmacIndexPruneCands(alTail(forms), hset, xaAvlPut(pnm, f, cmap), dups)
			}
		}
	}
}

// Check whether a top-level form is a non-duplicate prunable private macro helper.
func xaUmacIsPrunableCandP(f any, cmap any, dups any) any {
	nm := xaUmacPrivDefName(f)
	return ((!(nm == nil)) && (!(xaAvlGet(nm, cmap) == nil)) && (xaAvlGet(nm, dups) == nil))
}

// Seed liveness pruning with candidate symbols referenced anywhere outside prunable private macro helpers.
func xaUmacCollectNoncandSyms(forms any, cmap any, dups any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		return xaUmacSymsInNext(forms, cmap, dups, xaUmacCmapSyms(mapKeys(cmap), map[any]any{}), acc)
	}
}

// Compute the transitive set of private macro helpers still referenced by surviving runtime code.
func xaUmacLivePrivLoop(todo any, cmap any, dups any, live any) any {
	if (todo == nil) {
		return live
	} else {
		nm := alHead(todo)
		rem := alTail(todo)
		hit := xaAvlGet(nm, cmap)
		if ((!(hit == nil)) && (xaAvlGet(nm, dups) == nil) && (xaAvlGet(nm, live) == nil)) {
			f := alTail(hit)
			return xaUmacLivePrivLoop(
				xaUmacAllSymsLoop([]any{alTail(alTail(f))}, rem),
				cmap,
				dups,
				xaAvlPut(nm, true, live),
			)
		} else {
			return xaUmacLivePrivLoop(rem, cmap, dups, live)
		}
	}
}

// Drop unreferenced compile-time-only private macro helpers from the post-expansion form list.
func xaUmacFilterLivePrivs(forms any, cmap any, dups any, live any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (alTruthy(xaUmacIsPrunableCandP(f, cmap, dups)) &&
			(xaAvlGet(xaUmacPrivDefName(f), live) == nil)) {
			return xaUmacFilterLivePrivs(alTail(forms), cmap, dups, live, acc)
		} else {
			return xaUmacFilterLivePrivs(alTail(forms), cmap, dups, live, alCons(f, acc))
		}
	}
}

// Prune compile-time-only private macro helpers that have no surviving runtime references after all macro waves complete.
func xaUmacPruneDeadHelpers(forms any, hset any) any {
	if (hset == nil) {
		return forms
	} else {
		idx := xaUmacIndexPruneCands(forms, hset, nil, nil)
		cmap := alHead(idx)
		dups := alTail(idx)
		if (cmap == nil) {
			return forms
		} else {
			seeds := xaUmacCollectNoncandSyms(forms, cmap, dups, nil)
			live := xaUmacLivePrivLoop(seeds, cmap, dups, nil)
			return xaUmacFilterLivePrivs(forms, cmap, dups, live, nil)
		}
	}
}

// Collect metadata `(mmod-al defids-map updated-authcounts)` for ready macros without building sandbox AST functions.
// local
func xaUmacReadyMeta(ready any, hasauth any, authcounts any, preMset any, mmodAcc any, defidsMap any) any {
	if (ready == nil) {
		return []any{reverse(mmodAcc), defidsMap, authcounts}
	} else {
		mf := alHead(ready)
		mname := stringDowncase(alStr(nth(1, mf)))
		mids := xaUmacMgIdsLoop([]any{alTail(alTail(alTail(mf)))}, nil)
		isPre := ((!(preMset == nil)) && (!(xaAvlGet(mname, preMset) == nil)))
		isXamp := xaModXamMangledP(mname)
		ownm0 := func() any { if (alTruthy(isPre) || alTruthy(isXamp)) { return nil }; return xaModPrivOfFn(mname) }()
		mkey := func() any { if ((!(ownm0 == nil)) && alTruthy(hasauth)) { return alCat("mac:", mname) }; return nil }()
		mhit := func() any { if (mkey == nil) { return nil }; return xaAvlGet(mkey, authcounts) }()
		_redef := func() any { if ((!(mhit == nil)) && (alTail(mhit) <= 0)) { return func() any { panic(alCat("Module error: identifier cannot contain '/': ", alStr(nth(1, mf)))) }() }; return true }()
		ownm := func() any { if ((!(mhit == nil)) && (alTail(mhit) > 0)) { return ownm0 }; return nil }()
		ac2 := func() any { if (ownm == nil) { return authcounts }; return xaAvlPut(mkey, (alTail(mhit) - 1), authcounts) }()
		nmmod := func() any { if (ownm == nil) { return mmodAcc }; return alCons(alCons(mname, ownm), mmodAcc) }()
		return xaUmacReadyMeta(alTail(ready), hasauth, ac2, preMset, nmmod, alPut(defidsMap, mname, mids))
	}
}

// Convert an alist of `(k . v)` pairs into a map (first occurrence wins).
// local
func xaUmacFwAlMap(al any, mp any) any {
	if (al == nil) {
		return mp
	} else {
		return xaUmacFwAlMap(
			alTail(al),
			func() any { if alHas(mp, alHead(alHead(al))) { return mp }; return alPut(mp, alHead(alHead(al)), alTail(alHead(al))) }(),
		)
	}
}

// Build `mod -> (bare-name -> qualified-sym)` resolution map from `ral`.
// local
func xaUmacFwRmap(rl any, mp any) any {
	if (rl == nil) {
		return mp
	} else {
		return xaUmacFwRmap(
			alTail(rl),
			func() any { if alHas(mp, alHead(alHead(rl))) { return mp }; return alPut(mp, alHead(alHead(rl)), xaUmacFwAlMap(alTail(alHead(rl)), map[any]any{})) }(),
		)
	}
}

// Build `priv-sym -> owning-mod` map from AVL `privmap`.
// local
func xaUmacFwPrivMap(privmap any) any {
	if (privmap == nil) {
		return map[any]any{}
	} else {
		return xaUmacFwAlMap(xaUmacPrivPairs(xaAvlKeysStk([]any{privmap}, nil), privmap, nil), map[any]any{})
	}
}

// Expand one macro call `(hn . args)` via the direct host evaluator under strict input node/depth caps, per-call and
// cumulative allocation byte caps, and bounded hygiene + module resolution; advances `st` (`#(mid tot gm fuel mem)`).
// local
func xaUmacFwInvoke(hn any, args any, lex any, ctx any, st any) any {
	mid := alAt(st, 0)
	tot := alAt(st, 1)
	gm := alAt(st, 2)
	fuel := alAt(st, 3)
	wmem := alAt(st, 4)
	if ((tot >= 200000) ||
		(wmem <= 0) ||
		(!(alTruthy(xaUmacFwArgOkP([]any{alCons(args, 0)}, 16384, 256))))) {
		return nil
	} else {
		cmem := func() any { if (wmem < 16777216) { return wmem }; return 16777216 }()
		ev := xaFevCallMacro(hn, args, mid, alAt(ctx, 0), fuel, cmem)
		if (ev == nil) {
			return nil
		} else {
			ex := nth(1, ev)
			remFuel := nth(2, ev)
			remWmem := alWrap((wmem - alWrap((cmem - nth(3, ev)))))
			bud0 := func() any { if (remFuel < 65536) { return remFuel }; return 65536 }()
			cr := xaUmacFchkOutL([]any{alCons(ex, 0)}, args, mid, 0, hn, ctx, gm, bud0)
			if (cr == nil) {
				return nil
			} else {
				mr := xaUmacFmrOut(ex, hn, lex, ctx)
				f2 := alWrap((remFuel - alWrap((bud0 - alTail(cr)))))
				if ((mr == nil) || (f2 <= 0) || (remWmem <= 0)) {
					return nil
				} else {
					return alCons(alTail(mr), []any{(mid + 1), alWrap((tot + 1)), alHead(cr), f2, remWmem})
				}
			}
		}
	}
}

// CPS expression-level macro walker helpers mirroring `__xam_qq_ev`, `__xam_ev_let`, `__xam_ev_cond`, `__xam_ev_case`,
// `__xam_ev_match`, and `__xam_ev_tstep`; returns `(cons val st)` or `nil` on fallback.
// local
func xaUmacFwQqEv(form any, depth any, lex any, ctx any, st any, kstk any) any {
	if (pairp(form) == nil) {
		return xaUmacFwCo(form, ctx, st, kstk)
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
			if (pairp(tl) == nil) {
				return xaUmacFwCo(form, ctx, st, kstk)
			} else {
				return xaUmacFwQqEv(
					alHead(tl),
					depth,
					lex,
					ctx,
					st,
					alCons([]any{17, alTail(tl), depth, lex}, alCons([]any{14, hd}, kstk)),
				)
			}
		} else if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "unquote") ||
				alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if (depth == 0) {
				return xaUmacFwEv(alHead(tl), lex, 0, ctx, st, alCons([]any{15, hd}, kstk))
			} else {
				return xaUmacFwQqEv(alHead(tl), alWrap((depth - 1)), lex, ctx, st, alCons([]any{15, hd}, kstk))
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaUmacFwQqEv(alHead(tl), alWrap((depth + 1)), lex, ctx, st, alCons([]any{15, hd}, kstk))
		} else {
			return xaUmacFwQqEv(hd, depth, lex, ctx, st, alCons([]any{13, tl, depth, lex}, kstk))
		}
	}
}

// Queue expression list `xs` onto compiled host walker continuation `kstk`.
// local
func xaUmacFwEvList(xs any, lex any, ctx any, st any, kstk any) any {
	if (xs == nil) {
		return xaUmacFwCo(nil, ctx, st, kstk)
	} else {
		return xaUmacFwEv(alHead(xs), lex, 0, ctx, st, alCons([]any{0, nil, alTail(xs), lex}, kstk))
	}
}

// Step through `let`/`let*`/`par-let` binding initializers in the compiled host walker.
// local
func xaUmacFwLetStep(hd any, nd any, td any, body any, blex any, isSt any, olex any, ctx any, st any, kstk any) any {
	if (td == nil) {
		return xaUmacFwEvList(body, blex, ctx, st, alCons([]any{1, []any{hd, reverse(nd)}}, kstk))
	} else {
		b0 := alHead(td)
		nlex := func() any { if alTruthy(isSt) { return blex }; return olex }()
		if (pairp(b0) && (xaUmacFwLen(b0, 0) == 2)) {
			return xaUmacFwEv(
				nth(1, b0),
				nlex,
				0,
				ctx,
				st,
				alCons([]any{2, hd, nd, alTail(td), body, alHead(b0), xaUmacFwBindOne(alHead(b0), blex), isSt, olex}, kstk),
			)
		} else if (pairp(b0) && (xaUmacFwLen(b0, 0) == 1)) {
			return xaUmacFwLetStep(
				hd,
				alCons(b0, nd),
				alTail(td),
				body,
				xaUmacFwBindOne(alHead(b0), blex),
				isSt,
				olex,
				ctx,
				st,
				kstk,
			)
		} else if symbolp(b0) {
			return xaUmacFwLetStep(
				hd,
				alCons(b0, nd),
				alTail(td),
				body,
				xaUmacFwBindOne(b0, blex),
				isSt,
				olex,
				ctx,
				st,
				kstk,
			)
		} else {
			return xaUmacFwEvList(
				body,
				blex,
				ctx,
				st,
				alCons([]any{1, []any{hd, xaAppendFast(reverse(nd), td)}}, kstk),
			)
		}
	}
}

// Expand one `match`/`recv-match` clause in the compiled host walker; returns `nil` on `record` pattern (fallback).
// local
func xaUmacFwMatchCl(cl any, done any, rest any, isrecv any, lex any, ctx any, st any, kstk any) any {
	if ((pairp(cl) == nil) || (xaUmacFwLen(cl, 0) < 2)) {
		return xaUmacFwCo(cl, ctx, st, alCons([]any{16, done, rest, isrecv, lex}, kstk))
	} else {
		pat := alHead(cl)
		crem := alTail(cl)
		if (alTruthy(isrecv) &&
			pairp(pat) &&
			symbolp(alHead(pat)) &&
			alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
			pairp(alTail(pat))) {
			return xaUmacFwEv(
				nth(1, pat),
				lex,
				0,
				ctx,
				st,
				alCons([]any{10, done, rest, alHead(pat), crem, isrecv, lex}, kstk),
			)
		} else {
			nlex := xaUmacFwPatLex(pat, lex)
			if (nlex == nil) {
				return nil
			} else if (symbolp(alHead(crem)) &&
				alEqual(stringDowncase(alStr(alHead(crem))), ":when") &&
				pairp(alTail(crem)) &&
				pairp(alTail(alTail(crem)))) {
				return xaUmacFwEv(
					nth(1, crem),
					nlex,
					0,
					ctx,
					st,
					alCons([]any{8, done, rest, pat, alHead(crem), alTail(alTail(crem)), isrecv, lex, nlex}, kstk),
				)
			} else {
				return xaUmacFwEvList(crem, nlex, ctx, st, alCons([]any{9, done, rest, pat, nil, isrecv, lex}, kstk))
			}
		}
	}
}

// Expand one `->>` step in the compiled host walker.
// local
func xaUmacFwTstep(tstep any, done any, rest any, lex any, ctx any, st any, kstk any) any {
	if (pairp(tstep) && (xaUmacFwLen(tstep, 0) >= 1)) {
		if symbolp(alHead(tstep)) {
			return xaUmacFwEvList(
				alTail(tstep),
				lex,
				ctx,
				st,
				alCons([]any{12, done, rest, alHead(tstep), true, lex}, kstk),
			)
		} else {
			return xaUmacFwEvList(tstep, lex, ctx, st, alCons([]any{12, done, rest, nil, nil, lex}, kstk))
		}
	} else {
		return xaUmacFwCo(tstep, ctx, st, alCons([]any{12, done, rest, nil, nil, lex}, kstk))
	}
}

// Compiled host mirror of `__xam_ev`: expands expressions under lexical scope `lex` and returns `(cons val st)` or `nil`.
// local
func xaUmacFwEv(expr any, lex any, step any, ctx any, st any, kstk any) any {
	if (pairp(expr) == nil) {
		return xaUmacFwCo(expr, ctx, st, kstk)
	} else if ((step == 0) && (xaUmacMentionsFastSpine(expr, nil, alAt(ctx, 6)) == nil)) {
		return xaUmacFwCo(expr, ctx, st, kstk)
	} else if (xaUmacFwLen(expr, 0) < 0) {
		if (symbolp(alHead(expr)) &&
			alTruthy(xaSbHasP(stringDowncase(alStr(alHead(expr))), alAt(ctx, 1))) &&
			(!(alHas(lex, stringDowncase(alStr(alHead(expr))))))) {
			return nil
		} else {
			return xaUmacFwCo(expr, ctx, st, kstk)
		}
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaUmacFwEvList(expr, lex, ctx, st, kstk)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaUmacFwCo(expr, ctx, st, kstk)
			} else if (alEqual(hn, "quasiquote") && pairp(args) && (alTail(args) == nil)) {
				return xaUmacFwQqEv(alHead(args), 0, lex, ctx, st, alCons([]any{15, hd}, kstk))
			} else if (alTruthy(xaSbHasP(hn, alAt(ctx, 1))) && (!(alHas(lex, hn)))) {
				if (step >= 256) {
					return nil
				} else {
					r := xaUmacFwInvoke(hn, args, lex, ctx, st)
					if (r == nil) {
						return nil
					} else {
						return xaUmacFwEv(alHead(r), lex, alWrap((step + 1)), ctx, alTail(r), kstk)
					}
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
				if pairp(args) {
					if ((alHead(args) == nil) || (pairp(alHead(args)) == nil)) {
						return xaUmacFwEvList(alTail(args), lex, ctx, st, alCons([]any{1, []any{hd, alHead(args)}}, kstk))
					} else {
						return xaUmacFwLetStep(
							hd,
							nil,
							alHead(args),
							alTail(args),
							lex,
							alEqual(hn, "let*"),
							lex,
							ctx,
							st,
							kstk,
						)
					}
				} else {
					return xaUmacFwCo(expr, ctx, st, kstk)
				}
			} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
				if (pairp(args) && pairp(alTail(args))) {
					return xaUmacFwEv(
						nth(1, args),
						lex,
						0,
						ctx,
						st,
						alCons([]any{3, hd, alHead(args), alTail(alTail(args)), xaUmacFwBindPs(alHead(args), lex)}, kstk),
					)
				} else {
					return xaUmacFwCo(expr, ctx, st, kstk)
				}
			} else if alEqual(hn, "lambda") {
				if pairp(args) {
					aft := alTail(args)
					blex := xaUmacFwBindPs(alHead(args), lex)
					if (pairp(aft) && symbolp(alHead(aft)) && alEqual(alStr(alHead(aft)), "->") && pairp(alTail(aft))) {
						return xaUmacFwEvList(
							alTail(alTail(aft)),
							blex,
							ctx,
							st,
							alCons([]any{1, []any{hd, alHead(args), alHead(aft), nth(1, aft)}}, kstk),
						)
					} else {
						return xaUmacFwEvList(aft, blex, ctx, st, alCons([]any{1, []any{hd, alHead(args)}}, kstk))
					}
				} else {
					return xaUmacFwCo(expr, ctx, st, kstk)
				}
			} else if alEqual(hn, "cond") {
				if (args == nil) {
					return xaUmacFwCo([]any{hd}, ctx, st, kstk)
				} else {
					cl := alHead(args)
					if (pairp(cl) && (xaUmacFwLen(cl, 0) >= 1)) {
						return xaUmacFwEvList(
							cl,
							lex,
							ctx,
							st,
							alCons([]any{5, nil, alTail(args), lex}, alCons([]any{1, []any{hd}}, kstk)),
						)
					} else {
						return xaUmacFwCo(expr, ctx, st, kstk)
					}
				}
			} else if alEqual(hn, "case") {
				if pairp(args) {
					return xaUmacFwEv(alHead(args), lex, 0, ctx, st, alCons([]any{4, hd, alTail(args), lex}, kstk))
				} else {
					return xaUmacFwCo(expr, ctx, st, kstk)
				}
			} else if alEqual(hn, "match") {
				if pairp(args) {
					return xaUmacFwEv(alHead(args), lex, 0, ctx, st, alCons([]any{7, hd, alTail(args), lex}, kstk))
				} else {
					return xaUmacFwCo(expr, ctx, st, kstk)
				}
			} else if alEqual(hn, "recv-match") {
				if (args == nil) {
					return xaUmacFwCo([]any{hd}, ctx, st, kstk)
				} else {
					return xaUmacFwMatchCl(
						alHead(args),
						nil,
						alTail(args),
						true,
						lex,
						ctx,
						st,
						alCons([]any{1, []any{hd}}, kstk),
					)
				}
			} else if alEqual(hn, "->>") {
				if pairp(args) {
					return xaUmacFwEv(alHead(args), lex, 0, ctx, st, alCons([]any{11, hd, alTail(args), lex}, kstk))
				} else {
					return xaUmacFwCo(expr, ctx, st, kstk)
				}
			} else if (pairp(args) && alTruthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match"))) {
				return nil
			} else {
				return xaUmacFwEvList(args, lex, ctx, st, alCons([]any{1, []any{hd}}, kstk))
			}
		}
	}
}

// Continuation dispatcher mirroring `__xam_co`; returns `(cons val st)` or `nil` on fallback.
// local
func xaUmacFwCo(val any, ctx any, st any, kstk any) any {
	if (kstk == nil) {
		return alCons(val, st)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if (k == 0) {
			nd := alCons(val, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo(reverse(nd), ctx, st, rem)
			} else {
				return xaUmacFwEv(
					alHead(td),
					nth(3, fr),
					0,
					ctx,
					st,
					alCons([]any{0, nd, alTail(td), nth(3, fr)}, rem),
				)
			}
		} else if (k == 1) {
			return xaUmacFwCo(xaAppendFast(nth(1, fr), val), ctx, st, rem)
		} else if (k == 2) {
			return xaUmacFwLetStep(
				nth(1, fr),
				alCons([]any{nth(5, fr), val}, nth(2, fr)),
				nth(3, fr),
				nth(4, fr),
				nth(6, fr),
				nth(7, fr),
				nth(8, fr),
				ctx,
				st,
				rem,
			)
		} else if (k == 3) {
			return xaUmacFwEvList(
				nth(3, fr),
				nth(4, fr),
				ctx,
				st,
				alCons([]any{1, []any{nth(1, fr), nth(2, fr), val}}, rem),
			)
		} else if (k == 4) {
			cls := nth(2, fr)
			if (cls == nil) {
				return xaUmacFwCo([]any{nth(1, fr), val}, ctx, st, rem)
			} else {
				cl := alHead(cls)
				if (pairp(cl) && (xaUmacFwLen(cl, 0) >= 1)) {
					return xaUmacFwEvList(
						alTail(cl),
						nth(3, fr),
						ctx,
						st,
						alCons([]any{6, nil, alTail(cls), alHead(cl), nth(3, fr)}, alCons([]any{1, []any{nth(1, fr), val}}, rem)),
					)
				} else {
					return xaUmacFwCo(xaAppendFast([]any{nth(1, fr), val}, cls), ctx, st, rem)
				}
			}
		} else if (k == 5) {
			nd := alCons(val, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo(reverse(nd), ctx, st, rem)
			} else {
				cl := alHead(td)
				if (pairp(cl) && (xaUmacFwLen(cl, 0) >= 1)) {
					return xaUmacFwEvList(cl, nth(3, fr), ctx, st, alCons([]any{5, nd, alTail(td), nth(3, fr)}, rem))
				} else {
					return xaUmacFwCo(xaAppendFast(reverse(nd), td), ctx, st, rem)
				}
			}
		} else if (k == 6) {
			nd := alCons(alCons(nth(3, fr), val), nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo(reverse(nd), ctx, st, rem)
			} else {
				cl := alHead(td)
				if (pairp(cl) && (xaUmacFwLen(cl, 0) >= 1)) {
					return xaUmacFwEvList(
						alTail(cl),
						nth(4, fr),
						ctx,
						st,
						alCons([]any{6, nd, alTail(td), alHead(cl), nth(4, fr)}, rem),
					)
				} else {
					return xaUmacFwCo(xaAppendFast(reverse(nd), td), ctx, st, rem)
				}
			}
		} else if (k == 7) {
			cls := nth(2, fr)
			if (cls == nil) {
				return xaUmacFwCo([]any{nth(1, fr), val}, ctx, st, rem)
			} else {
				return xaUmacFwMatchCl(
					alHead(cls),
					nil,
					alTail(cls),
					nil,
					nth(3, fr),
					ctx,
					st,
					alCons([]any{1, []any{nth(1, fr), val}}, rem),
				)
			}
		} else if (k == 8) {
			return xaUmacFwEvList(
				nth(5, fr),
				nth(8, fr),
				ctx,
				st,
				alCons([]any{9, nth(1, fr), nth(2, fr), nth(3, fr), []any{nth(4, fr), val}, nth(6, fr), nth(7, fr)}, rem),
			)
		} else if (k == 9) {
			cl := alCons(nth(3, fr), xaAppendFast(nth(4, fr), val))
			nd := alCons(cl, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo(reverse(nd), ctx, st, rem)
			} else {
				return xaUmacFwMatchCl(alHead(td), nd, alTail(td), nth(5, fr), nth(6, fr), ctx, st, rem)
			}
		} else if (k == 10) {
			return xaUmacFwEvList(
				nth(4, fr),
				nth(6, fr),
				ctx,
				st,
				alCons([]any{9, nth(1, fr), nth(2, fr), []any{nth(3, fr), val}, nil, nth(5, fr), nth(6, fr)}, rem),
			)
		} else if (k == 11) {
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo([]any{nth(1, fr), val}, ctx, st, rem)
			} else {
				return xaUmacFwTstep(
					alHead(td),
					nil,
					alTail(td),
					nth(3, fr),
					ctx,
					st,
					alCons([]any{1, []any{nth(1, fr), val}}, rem),
				)
			}
		} else if (k == 12) {
			st0 := func() any { if alTruthy(nth(4, fr)) { return alCons(nth(3, fr), val) }; return val }()
			nd := alCons(st0, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo(reverse(nd), ctx, st, rem)
			} else {
				return xaUmacFwTstep(alHead(td), nd, alTail(td), nth(5, fr), ctx, st, rem)
			}
		} else if (k == 13) {
			return xaUmacFwQqEv(nth(1, fr), nth(2, fr), nth(3, fr), ctx, st, alCons([]any{14, val}, rem))
		} else if (k == 14) {
			return xaUmacFwCo(alCons(nth(1, fr), val), ctx, st, rem)
		} else if (k == 15) {
			return xaUmacFwCo([]any{nth(1, fr), val}, ctx, st, rem)
		} else if (k == 17) {
			xs := nth(1, fr)
			if (pairp(xs) == nil) {
				return xaUmacFwCo(alCons(val, xs), ctx, st, rem)
			} else {
				return xaUmacFwQqEv(
					alHead(xs),
					nth(2, fr),
					nth(3, fr),
					ctx,
					st,
					alCons([]any{17, alTail(xs), nth(2, fr), nth(3, fr)}, alCons([]any{14, val}, rem)),
				)
			}
		} else {
			nd := alCons(val, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaUmacFwCo(reverse(nd), ctx, st, rem)
			} else {
				return xaUmacFwMatchCl(alHead(td), nd, alTail(td), nth(3, fr), nth(4, fr), ctx, st, rem)
			}
		}
	}
}

// Extract module context from a top-level `def` header (mirror of `__xam_def_ctx`).
// local
func xaUmacFwDefCtx(own any, hdr any) any {
	if (!(own == nil)) {
		return own
	} else {
		s := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
		if ((s == nil) || (symbolp(s) == nil)) {
			return nil
		} else {
			nm := stringDowncase(alStr(s))
			i := xaModLastSlash(nm, 0, -1)
			if ((i <= 0) ||
				(stringFind(alCat(nm, "/"), "/", alWrap((i + 1))) == alWrap((i + 1))) ||
				(stringFind(nm, "__xam_", 0) == 0) ||
				(stringFind(nm, "__xa_mh_", alWrap((i + 1))) == alWrap((i + 1)))) {
				return nil
			} else {
				return alSub(nm, 0, i)
			}
		}
	}
}

// Build initial lexical map carrying optional module owner under integer key `0`.
// local
func xaUmacFwCtx(m any) any {
	if (m == nil) {
		return map[any]any{}
	} else {
		return alPut(map[any]any{}, 0, m)
	}
}

// Expand parameter refinement predicates in `ps` under `lex`; returns `(cons ps2 st2)` or `nil`.
// local
func xaUmacFwExpPs(ps any, lex any, ctx any, st any, acc any) any {
	if (ps == nil) {
		return alCons(reverse(acc), st)
	} else {
		p := alHead(ps)
		if (pairp(p) && (xaUmacFwLen(p, 0) == 3)) {
			r := xaUmacFwEv(nth(2, p), lex, 0, ctx, st, nil)
			if (r == nil) {
				return nil
			} else {
				return xaUmacFwExpPs(
					alTail(ps),
					lex,
					ctx,
					alTail(r),
					alCons([]any{alHead(p), nth(1, p), alHead(r)}, acc),
				)
			}
		} else {
			return xaUmacFwExpPs(alTail(ps), lex, ctx, st, alCons(p, acc))
		}
	}
}

// Exact mirror of `__xam_has_res_l`: true when `result` appears unquoted inside return refinement candidate `stk`.
// local
func xaUmacFwHasResL(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if alEqual(stringDowncase(alStr(x)), "result") {
				return true
			} else {
				return xaUmacFwHasResL(rem)
			}
		} else if pairp(x) {
			hd := alHead(x)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") ||
					alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit"))) {
				return xaUmacFwHasResL(rem)
			} else {
				return xaUmacFwHasResL(alCons(alHead(x), alCons(alTail(x), rem)))
			}
		} else {
			return xaUmacFwHasResL(rem)
		}
	}
}

// Exact mirror of `__xam_ret_ref_p`: true when a 2-element return type `(T pred)` carries an expandable refinement.
// local
func xaUmacFwRetRefP(rt any) any {
	if (pairp(rt) && (xaUmacFwLen(rt, 0) == 2) && pairp(nth(1, rt))) {
		t0 := alHead(rt)
		p0 := nth(1, rt)
		if (symbolp(t0) && (!(t0 == nil))) {
			ts := stringDowncase(alStr(t0))
			if alTruthy(xaStrIn(ts, "values", "fn", "function", "struct", "?", "tuple", "record", "!record")) {
				return nil
			} else if alTruthy(xaStrIn(ts, "list", "vec", "pvec", "!vec", "map", "!map", "pair", "future")) {
				return alOr(
					xaUmacFwHasResL([]any{p0}),
					func() any {
						return alAnd(
							pairp(p0),
							func() any {
								return alAnd(
									symbolp(alHead(p0)),
									func() any {
										return xaStrIn(
											stringDowncase(alStr(alHead(p0))),
											"=",
											"<",
											">",
											"<=",
											">=",
											"fx=",
											"fx<",
											"fx>",
											"fx<=",
											"fx>=",
											"f64=",
											"f64<",
											"f64>",
											"f64<=",
											"f64>=",
											"and",
											"or",
											"not",
											"eq",
											"equal",
											"null",
											"pairp",
											"vecp",
											"pvecp",
											"mapp",
											"numberp",
											"stringp",
											"symbolp",
											"futurep",
										)
									},
								)
							},
						)
					},
				)
			} else {
				return true
			}
		} else {
			return true
		}
	} else {
		return nil
	}
}

// Expand return refinement + capability + body tail of a `def` form (mirror of `__xam_exp_rest`); returns `(cons rest2 st2)` or `nil`.
// local
func xaUmacFwExpRest(rest any, lex any, ctx any, st any) any {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		rt := nth(1, rest)
		aft := alTail(alTail(rest))
		rt2 := func() any {
			if alTruthy(xaUmacFwRetRefP(rt)) {
				r0 := xaUmacFwEv(nth(1, rt), alPut(lex, "result", true), 0, ctx, st, nil)
				if (r0 == nil) {
					return nil
				} else {
					return alCons([]any{alHead(rt), alHead(r0)}, alTail(r0))
				}
			} else {
				return alCons(rt, st)
			}
		}()
		if (rt2 == nil) {
			return nil
		} else if (pairp(aft) && alTruthy(xaUmacCapSpecP(alHead(aft))) && pairp(alTail(aft))) {
			r1 := xaUmacFwEvList(alTail(aft), lex, ctx, alTail(rt2), nil)
			if (r1 == nil) {
				return nil
			} else {
				return alCons(alCons(alHead(rest), alCons(alHead(rt2), alCons(alHead(aft), alHead(r1)))), alTail(r1))
			}
		} else {
			r1 := xaUmacFwEvList(aft, lex, ctx, alTail(rt2), nil)
			if (r1 == nil) {
				return nil
			} else {
				return alCons(alCons(alHead(rest), alCons(alHead(rt2), alHead(r1))), alTail(r1))
			}
		}
	} else if (pairp(rest) && alTruthy(xaUmacCapSpecP(alHead(rest))) && pairp(alTail(rest))) {
		r1 := xaUmacFwEvList(alTail(rest), lex, ctx, st, nil)
		if (r1 == nil) {
			return nil
		} else {
			return alCons(alCons(alHead(rest), alHead(r1)), alTail(r1))
		}
	} else {
		return xaUmacFwEvList(rest, lex, ctx, st, nil)
	}
}

// Expand a top-level macro call chain (mirror of `__xam_exp_top_mac`); returns `(cons ef st2)` or `nil`.
// local
func xaUmacFwTopMac(f any, step any, lex any, ctx any, st any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		alTruthy(xaSbHasP(stringDowncase(alStr(alHead(f))), alAt(ctx, 1)))) {
		if ((xaUmacFwLen(f, 0) < 0) || (step >= 256)) {
			return nil
		} else {
			r := xaUmacFwInvoke(stringDowncase(alStr(alHead(f))), alTail(f), lex, ctx, st)
			if (r == nil) {
				return nil
			} else {
				return xaUmacFwTopMac(alHead(r), alWrap((step + 1)), lex, ctx, alTail(r))
			}
		}
	} else {
		return alCons(f, st)
	}
}

// Wrap expanded forms `xs` in `(__xa_mod_top own form)` onto `acc`.
// local
func xaUmacFwWrapMtop(own any, xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaUmacFwWrapMtop(own, alTail(xs), alCons([]any{alSym("__xa_mod_top"), own, alHead(xs)}, acc))
	}
}

// Tail-recursive top-level walker mirroring `__xam_tl` with explicit `tk` stack for `impl` and `__xa_mod_top`;
// returns `(cons forms st)` or `nil` on fallback.
// local
func xaUmacFwTl(todo any, acc any, own any, ctx any, st any, tk any) any {
	if (todo == nil) {
		done := reverse(acc)
		if (tk == nil) {
			return alCons(done, st)
		} else {
			fr := alHead(tk)
			rtk := alTail(tk)
			if (alHead(fr) == 0) {
				return xaUmacFwTl(
					nth(1, fr),
					alCons(alCons(nth(2, fr), alCons(nth(3, fr), done)), nth(4, fr)),
					nth(5, fr),
					ctx,
					st,
					rtk,
				)
			} else {
				return xaUmacFwTl(nth(1, fr), xaUmacFwWrapMtop(nth(2, fr), done, nth(3, fr)), nth(4, fr), ctx, st, rtk)
			}
		}
	} else {
		f := alHead(todo)
		rem := alTail(todo)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") ||
				alEqual(hn, "import") ||
				alEqual(hn, "defmacro") ||
				alEqual(hn, "law") ||
				alEqual(hn, "bidi-law") ||
				alEqual(hn, "verify-theorem")) {
				return nil
			} else if alTruthy(xaSbHasP(hn, alAt(ctx, 1))) {
				r := xaUmacFwTopMac(f, 0, xaUmacFwCtx(own), ctx, st)
				if (r == nil) {
					return nil
				} else {
					ef := alHead(r)
					st1 := alTail(r)
					if (pairp(ef) &&
						symbolp(alHead(ef)) &&
						alEqual(stringDowncase(alStr(alHead(ef))), "progn") &&
						(xaUmacFwLen(ef, 0) >= 1)) {
						return xaUmacFwTl(xaAppendFast(alTail(ef), rem), acc, own, ctx, st1, tk)
					} else {
						return xaUmacFwTl(alCons(ef, rem), acc, own, ctx, st1, tk)
					}
				}
			} else if (alEqual(hn, "progn") && (xaUmacFwLen(f, 0) >= 1)) {
				return xaUmacFwTl(xaAppendFast(alTail(f), rem), acc, own, ctx, st, tk)
			} else if alTruthy(xaStrIn(
				hn,
				"struct",
				"defstruct",
				"data",
				"type",
				"trait",
				"export",
				"extern-c",
				"export-c",
				"__xa_struct_meta",
				"__xa_data_meta",
				"__xa_mod_priv_meta",
			)) {
				return xaUmacFwTl(rem, alCons(f, acc), own, ctx, st, tk)
			} else if (xaUmacMentionsFastSpine(f, nil, alAt(ctx, 6)) == nil) {
				return xaUmacFwTl(rem, alCons(f, acc), own, ctx, st, tk)
			} else if (alEqual(hn, "impl") && (xaUmacFwLen(f, 0) >= 2)) {
				return xaUmacFwTl(
					alTail(alTail(f)),
					nil,
					own,
					ctx,
					st,
					alCons([]any{0, rem, alHead(f), nth(1, f), acc, own}, tk),
				)
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				(xaUmacFwLen(f, 0) >= 4)) {
				ps := nth(2, f)
				lex := xaUmacFwBindPs(ps, xaUmacFwCtx(xaUmacFwDefCtx(own, nth(1, f))))
				pr := xaUmacFwExpPs(ps, lex, ctx, st, nil)
				if (pr == nil) {
					return nil
				} else {
					rr := xaUmacFwExpRest(alTail(alTail(alTail(f))), lex, ctx, alTail(pr))
					if (rr == nil) {
						return nil
					} else {
						return xaUmacFwTl(
							rem,
							alCons(alCons(alHead(f), alCons(nth(1, f), alCons(alHead(pr), alHead(rr)))), acc),
							own,
							ctx,
							alTail(rr),
							tk,
						)
					}
				}
			} else if (alEqual(hn, "__xa_mod_top") && (xaUmacFwLen(f, 0) == 3)) {
				return xaUmacFwTl(
					[]any{nth(2, f)},
					nil,
					nth(1, f),
					ctx,
					st,
					alCons([]any{1, rem, nth(1, f), acc, own}, tk),
				)
			} else {
				r := xaUmacFwEv(f, xaUmacFwCtx(own), 0, ctx, st, nil)
				if (r == nil) {
					return nil
				} else {
					return xaUmacFwTl(rem, alCons(alHead(r), acc), own, ctx, alTail(r), tk)
				}
			}
		} else if (xaUmacMentionsFastSpine(f, nil, alAt(ctx, 6)) == nil) {
			return xaUmacFwTl(rem, alCons(f, acc), own, ctx, st, tk)
		} else {
			r := xaUmacFwEv(f, xaUmacFwCtx(own), 0, ctx, st, nil)
			if (r == nil) {
				return nil
			} else {
				return xaUmacFwTl(rem, alCons(alHead(r), acc), own, ctx, alTail(r), tk)
			}
		}
	}
}

// Expand every `(idx . form)` item of `work` directly in host code; returns `(list amap mid tot gm rem-fuel)` or `nil`.
// local
func xaUmacFwWorkLoop(work any, amap any, ctx any, st any) any {
	if (work == nil) {
		return []any{amap, alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3)}
	} else {
		p := alHead(work)
		r := xaUmacFwTl([]any{alTail(p)}, nil, nil, ctx, st, nil)
		if (r == nil) {
			return nil
		} else {
			return xaUmacFwWorkLoop(alTail(work), xaAvlPut(alStr(alHead(p)), alHead(r), amap), ctx, alTail(r))
		}
	}
}

// Attempt direct pure host macro expansion for one wave under global fuel budget `left`; returns
// `(list amap nid ntot gm rem-left)` on success, or `nil` to fall back seamlessly to the sandbox JIT.
// local
func xaUmacFastExecWave(ready any, helpers any, work any, forms any, startId any, privmap any, mmodAl any, ral any, rset any, rmeta any, defidsMap any, prevGm any, left any) any {
	if (left <= 0) {
		return nil
	} else {
		fenv := xaFevBuildEnv(ready, helpers, forms)
		if (fenv == nil) {
			return nil
		} else {
			wcap := func() any { if (left < 20000000) { return left }; return 20000000 }()
			ctx := []any{
				fenv,
				rset,
				xaUmacFwPrivMap(privmap),
				xaUmacFwAlMap(mmodAl, map[any]any{}),
				defidsMap,
				xaUmacFwRmap(ral, map[any]any{}),
				rmeta,
			}
			gm0 := func() any { if (!(prevGm == nil)) { return prevGm }; return xaUmacFwIdsPut(xaUmacMgUniqLoop([]any{forms}, nil, nil), xaUmacFwMgc(work, nil, map[any]any{})) }()
			st0 := []any{startId, 0, gm0, wcap, 33554432}
			res := xaUmacFwWorkLoop(work, nil, ctx, st0)
			if (res == nil) {
				return nil
			} else {
				used := (wcap - nth(4, res))
				remLeft := func() any { if (left > used) { return (left - used) }; return 0 }()
				return []any{nth(0, res), nth(1, res), nth(2, res), nth(3, res), remLeft}
			}
		}
	}
}

// Materialize the sandbox bundle `(helpers + compiled macros + walker)` lazily only when the direct host fast path
// cannot handle a wave (e.g., complex helpers, shadowed builtins, errors, or fuel/depth fallbacks).
// local
func xaUmacBuildBundle(ready any, helpers any, privmap any, hasauth any, authcounts any, preMset any, ral any) any {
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
		ral,
	)
	macFns := alHead(crMacs)
	walker := xaStdParseLisp(xaUmacWalkerSrc())
	return xaAppendFast(helpers, xaAppendFast(macFns, walker))
}

// Plan one macro-expansion wave lazily (without compiling macro ASTs or parsing `xa-umac-walker-src` unless fallback
// runs); returns `(t . (ready helpers skel work rset privmap hasauth authcounts pre-mset mmod-al ral defids-map forms2 rmeta))`
// or `(nil . err-msg)`.
// local
func xaUmacPlanPassLazy(forms any, allowPre any, ifm any) any {
	_tmc := func() any { if alTruthy(allowPre) { return true }; return xaTrChkMacroCollide(forms, ifm) }()
	col := xaUmacCollectMacros(forms, nil, nil)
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
		ral := xaUmacMresTable(forms, ready, preMset)
		rmeta0 := xaUmacReadyMeta(ready, hasauth, authcounts, preMset, nil, map[any]any{})
		mmodAl := nth(0, rmeta0)
		defidsMap := nth(1, rmeta0)
		ac2 := nth(2, rmeta0)
		forms2 := func() any { if alTruthy(hasauth) { return xaModUpdatePrivmeta(forms, ac2, nil) }; return forms }()
		rset := xaUmacReadySet(ready, nil)
		rmeta := xaUmacBuildRmeta(ready, rset, 0, 0, 0, nil)
		part := xaUmacPartitionFast(forms2, rmeta, 0, nil, nil)
		return alCons(true, []any{
			ready,
			helpers,
			alHead(part),
			alTail(part),
			rset,
			privmap,
			hasauth,
			authcounts,
			preMset,
			mmodAl,
			ral,
			defidsMap,
			forms2,
			rmeta,
		})
	}
}

// Plan one macro-expansion wave: reject any trait-method/macro collision (catching wave-generated macros), split ready
// macros, compile dispatchers+walker bundle, and partition forms into work batches.
func xaUmacPlanPassIf(forms any, allowPre any, ifm any) any {
	pl := xaUmacPlanPassLazy(forms, allowPre, ifm)
	if (alHead(pl) == nil) {
		return pl
	} else {
		pi := alTail(pl)
		bundle := xaUmacBuildBundle(
			nth(0, pi),
			nth(1, pi),
			nth(5, pi),
			nth(6, pi),
			nth(7, pi),
			nth(8, pi),
			nth(10, pi),
		)
		return alCons(true, []any{bundle, nth(2, pi), nth(3, pi), nth(4, pi), nth(1, pi)})
	}
}

// Plan a standard macro-expansion wave with `__xam_p*` placeholder names disallowed.
func xaUmacPlanPass(forms any) any {
	return xaUmacPlanPassIf(forms, nil, nil)
}

// Internal wave loop threading optional cached gensym-owner map `prev-gm` across consecutive fast-path waves.
// local
// !caps: !jit
func xaUmacRunPassCoreGm(forms any, startId any, passNum any, allowPre any, hset any, left any, ifm any, seenUnit any, impUnqual any, prevGm any) any {
	uforms := func() any { if alTruthy(allowPre) { return xaXaoAfterSep(forms) }; return forms }()
	seenUnit2 := xaTrMacroNames(uforms, seenUnit)
	_tmc := xaTrChkMacroSet(uforms, ifm, seenUnit2)
	_tic := xaTrChkUnqualImports(uforms, ifm, impUnqual)
	_tnc := xaUmacChkTraitNames(uforms, impUnqual)
	if (xaUmacHasDefmacroP(forms) == nil) {
		return alCons(true, []any{forms, hset, seenUnit2})
	} else if (passNum >= 16) {
		return alCons(nil, "Macro expansion meta-pass limit exceeded (max 16)")
	} else {
		_pchk := func() any { if alEqual(passNum, 0) { return xaModChkPrivsPre(uforms) }; return true }()
		plan := xaUmacPlanPassLazy(forms, allowPre, ifm)
		if (alHead(plan) == nil) {
			return plan
		} else {
			pi := alTail(plan)
			ready := nth(0, pi)
			helpers := nth(1, pi)
			skel := nth(2, pi)
			work := nth(3, pi)
			rset := nth(4, pi)
			hset2 := xaUmacRecordPrivHelpers(helpers, hset)
			fast := xaUmacFastExecWave(
				ready,
				helpers,
				work,
				nth(12, pi),
				startId,
				nth(5, pi),
				nth(9, pi),
				nth(10, pi),
				rset,
				nth(13, pi),
				nth(11, pi),
				prevGm,
				left,
			)
			if (!(fast == nil)) {
				nforms := xaUmacSpliceSkel(skel, nth(0, fast), nil)
				return xaUmacRunPassCoreGm(
					nforms,
					nth(1, fast),
					(passNum + 1),
					allowPre,
					hset2,
					nth(4, fast),
					ifm,
					seenUnit2,
					impUnqual,
					nth(3, fast),
				)
			} else {
				bundle := xaUmacBuildBundle(ready, helpers, nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi))
				smgs := xaUmacMgUniqLoop([]any{forms}, nil, nil)
				bres := xaUmacExecBatches(bundle, work, startId, 0, nil, true, 512, left, rset, smgs)
				if (alHead(bres) == nil) {
					return bres
				} else {
					bo := alTail(bres)
					nforms := xaUmacSpliceSkel(skel, nth(0, bo), nil)
					return xaUmacRunPassCoreGm(
						nforms,
						nth(1, bo),
						(passNum + 1),
						allowPre,
						hset2,
						nth(3, bo),
						ifm,
						seenUnit2,
						impUnqual,
						nil,
					)
				}
			}
		}
	}
}

// Execute iterative macro-expansion waves (up to 16 passes), preferring the direct pure host fast path when eligible
// and falling back seamlessly to sandbox batches, tracking every macro name defined in the unit across all waves.
// Returns `(t final-forms hset seen-unit)` or `(nil . err-msg)`.
// !caps: !jit
func xaUmacRunPassCore(forms any, startId any, passNum any, allowPre any, hset any, left any, ifm any, seenUnit any, impUnqual any) any {
	return xaUmacRunPassCoreGm(
		forms,
		startId,
		passNum,
		allowPre,
		hset,
		left,
		ifm,
		seenUnit,
		impUnqual,
		nil,
	)
}

// Execute iterative macro-expansion waves (up to 16 passes) in sandbox batches, checking trait/macro collisions
// against both `forms` and sibling metadata `ifm` on every wave and accumulating private macro helper candidates.
// !caps: !jit
func xaUmacRunPassIf(forms any, startId any, passNum any, allowPre any, hset any, left any, ifm any) any {
	res := xaUmacRunPassCore(forms, startId, passNum, allowPre, hset, left, ifm, nil, nil)
	if (alHead(res) == nil) {
		return res
	} else {
		return alCons(true, alCons(nth(0, alTail(res)), nth(1, alTail(res))))
	}
}

// Execute iterative macro-expansion waves with no sibling interface metadata.
// !caps: !jit
func xaUmacRunPassH(forms any, startId any, passNum any, allowPre any, hset any, left any) any {
	return xaUmacRunPassIf(forms, startId, passNum, allowPre, hset, left, nil)
}

// Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
// imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds. When
// `mpm-allowed` is non-nil (Tier-1 private-module expansion), any Wave >= 1 macro input introducing a new
// unqualified non-gensym symbol absent from the original source fails closed so dynamic multi-wave synthesis cannot
// bypass caller ambient-shadow checks.
// !caps: (!try !jit)
func xaUmacRunPassTryMpm(forms any, startId any, passNum any, hset any, left any, seenAll any, impUnqual any, mpmAllowed any) any {
	htry := xaTry(
		func() any {
			seen2 := xaTrMacroNames(forms, seenAll)
			_tmc := xaTrChkMacroSet(forms, nil, seen2)
			_tic := xaTrChkUnqualImports(forms, nil, impUnqual)
			_tnc := xaUmacChkTraitNames(forms, impUnqual)
			hasm := xaUmacHasDefmacroP(forms)
			_symc := func() any { if (alTruthy(hasm) && (passNum > 0) && (!(mpmAllowed == nil))) { return xaMpmChkWaveSymsLoop([]any{forms}, mpmAllowed) }; return true }()
			return alCons(hasm, seen2)
		},
	)
	if (!(alEqual(alAt(htry, 0), alSym("ok")))) {
		return alCons(nil, func() any { if stringp(alAt(htry, 1)) { return alAt(htry, 1) }; return formatSexp(alAt(htry, 1)) }())
	} else if (alHead(alAt(htry, 1)) == nil) {
		return alCons(true, alCons(forms, hset))
	} else if (passNum >= 16) {
		return alCons(nil, "Macro expansion meta-pass limit exceeded (max 16)")
	} else {
		seen2 := alTail(alAt(htry, 1))
		ptry := xaTry(
			func() any {
				_pchk := func() any { if alEqual(passNum, 0) { return xaModChkPrivsPre(forms) }; return true }()
				return xaUmacPlanPassLazy(forms, nil, nil)
			},
		)
		if (!(alEqual(alAt(ptry, 0), alSym("ok")))) {
			return alCons(nil, func() any { if stringp(alAt(ptry, 1)) { return alAt(ptry, 1) }; return formatSexp(alAt(ptry, 1)) }())
		} else {
			plan := alAt(ptry, 1)
			if (alHead(plan) == nil) {
				return plan
			} else {
				pi := alTail(plan)
				ready := nth(0, pi)
				helpers := nth(1, pi)
				skel := nth(2, pi)
				work := nth(3, pi)
				rset := nth(4, pi)
				hset2 := xaUmacRecordPrivHelpers(helpers, hset)
				ftry := xaTry(
					func() any {
						return xaUmacFastExecWave(
							ready,
							helpers,
							work,
							nth(12, pi),
							startId,
							nth(5, pi),
							nth(9, pi),
							nth(10, pi),
							rset,
							nth(13, pi),
							nth(11, pi),
							nil,
							left,
						)
					},
				)
				fast := func() any { if alEqual(alAt(ftry, 0), alSym("ok")) { return alAt(ftry, 1) }; return nil }()
				if (!(fast == nil)) {
					stry := xaTry(
						func() any {
							return xaUmacSpliceSkel(skel, nth(0, fast), nil)
						},
					)
					if (!(alEqual(alAt(stry, 0), alSym("ok")))) {
						return alCons(nil, func() any { if stringp(alAt(stry, 1)) { return alAt(stry, 1) }; return formatSexp(alAt(stry, 1)) }())
					} else {
						return xaUmacRunPassTryMpm(
							alAt(stry, 1),
							nth(1, fast),
							(passNum + 1),
							hset2,
							nth(4, fast),
							seen2,
							impUnqual,
							mpmAllowed,
						)
					}
				} else {
					btry := xaTry(
						func() any {
							return xaUmacBuildBundle(ready, helpers, nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi))
						},
					)
					if (!(alEqual(alAt(btry, 0), alSym("ok")))) {
						return alCons(nil, func() any { if stringp(alAt(btry, 1)) { return alAt(btry, 1) }; return formatSexp(alAt(btry, 1)) }())
					} else {
						smgs := xaUmacMgUniqLoop([]any{forms}, nil, nil)
						bres := xaUmacExecBatches(alAt(btry, 1), work, startId, 0, nil, true, 512, left, rset, smgs)
						if (alHead(bres) == nil) {
							return bres
						} else {
							bo := alTail(bres)
							stry := xaTry(
								func() any {
									return xaUmacSpliceSkel(skel, nth(0, bo), nil)
								},
							)
							if (!(alEqual(alAt(stry, 0), alSym("ok")))) {
								return alCons(nil, func() any { if stringp(alAt(stry, 1)) { return alAt(stry, 1) }; return formatSexp(alAt(stry, 1)) }())
							} else {
								return xaUmacRunPassTryMpm(
									alAt(stry, 1),
									nth(1, bo),
									(passNum + 1),
									hset2,
									nth(3, bo),
									seen2,
									impUnqual,
									mpmAllowed,
								)
							}
						}
					}
				}
			}
		}
	}
}

// Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
// imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds.
// !caps: (!try !jit)
func xaUmacRunPassTryCore(forms any, startId any, passNum any, hset any, left any, seenAll any, impUnqual any) any {
	return xaUmacRunPassTryMpm(forms, startId, passNum, hset, left, seenAll, impUnqual, nil)
}

// macro-time helper copies (`<mod>/__xa_mh_<name>`, see xa-mod-rw-def-copy) only serve the macro program: drop them
// from the expanded program so the run-time code is exactly the module's own definitions
func xaMhCopyFormP(f any) any {
	fn := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
	return alAnd(
		(!(fn == nil)),
		func() any {
			return alAnd(
				func() any {
					hn := stringDowncase(alStr(alHead(f)))
					return (alEqual(hn, "def") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun-local"))
				}(),
				func() any {
					return (stringFind(stringDowncase(alStr(fn)), "/__xa_mh_", 0) >= 0)
				},
			)
		},
	)
}

// Filter out `<mod>/__xa_mh_*` macro-time helper copies from an expanded form list.
func xaMhStripLoop(forms any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else if alTruthy(xaMhCopyFormP(alHead(forms))) {
		return xaMhStripLoop(alTail(forms), acc)
	} else {
		return xaMhStripLoop(alTail(forms), alCons(alHead(forms), acc))
	}
}

// Entry point removing module-internal macro-time helper copies after macro expansion finishes.
func xaMhStrip(forms any) any {
	return xaMhStripLoop(forms, nil)
}

// Privacy map of the `__xa_mod_priv_meta` record that module flattening put in macro-expanded `forms` (nil without
// modules): enforcement strips the record before struct/data/trait expansion runs, so callers keep the map.
func xaUmacOutPrivmap(hasm any, forms any) any {
	if alTruthy(hasm) {
		return nth(1, xaModFindPrivmeta(forms, nil, nil, nil, nil))
	} else {
		return nil
	}
}

// Give the helpers struct/data/trait expansion generated after a user-macro expansion stripped `__xa_mod_priv_meta`
// (`make-*`, predicates, accessors, updaters, impl helpers, specializations of a private generic) the module privacy
// the final enforcement of a macro-free build gives them, so `--no-macro-cache` matches a warm Tier-1 build byte for
// byte.
func xaModLocalizeGenPrivs(forms any, pm any) any {
	return xaModLocalizePrivDefs(forms, pm, nil)
}

// Body of `xa-expand-user-macros-safe-opts` with fused prescan flags `pf` (`>= 0`) after `defmacro` detection.
// local
// !caps: !jit
func xaExpandUserMacrosSafeBodyPf(forms0 any, allowStash any, ifm any, pf int64) any {
	pr := xaUmacPrepOptsPf(forms0, allowStash, ifm, pf)
	hasm := nth(0, pr)
	mforms := nth(1, pr)
	startId := nth(2, pr)
	impUnqual := nth(3, pr)
	scope := nth(4, pr)
	zeroMg := nth(5, pr)
	res := xaUmacRunPassCoreGm(
		mforms,
		startId,
		0,
		nil,
		nil,
		xaUmacTotalFuel(),
		ifm,
		nil,
		impUnqual,
		func() any { if alTruthy(zeroMg) { return map[any]any{} }; return nil }(),
	)
	if (alHead(res) == nil) {
		return res
	} else {
		out0 := nth(0, alTail(res))
		hset := nth(1, alTail(res))
		out1 := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(xaMhStrip(out0)) }; return out0 }()
		_chk := xaCheckNoInternalOpsOpts(out1, allowStash)
		_msc := xaUmacChkScopeTraits(out1, scope)
		out := xaUmacPruneDeadHelpers(out1, hset)
		return alCons(true, alCons(out, xaUmacOutPrivmap(hasm, out0)))
	}
}

// Body of `xa-expand-user-macros-safe-opts` after `xa-umac-scan-mf-top` already confirmed a `defmacro` is present.
// local
// !caps: !jit
func xaExpandUserMacrosSafeBody(forms0 any, allowStash any, ifm any) any {
	return xaExpandUserMacrosSafeBodyPf(forms0, allowStash, ifm, -1)
}

// Expand all user `defmacro` definitions safely in `--caps none` sandboxes, enforce module privacy, and prune
// dead private helpers (optionally allowing host stash ops in trusted evaluator builds); returns
// `(t forms . privmap)` (see `xa-umac-out-privmap`) or `(nil . err-msg)`.
// !caps: !jit
func xaExpandUserMacrosSafeOpts(forms0 any, allowStash any, ifm any) any {
	if (xaUmacScanMfTop(forms0, nil, nil) == nil) {
		return alCons(true, alCons(forms0, nil))
	} else {
		return xaExpandUserMacrosSafeBody(forms0, allowStash, ifm)
	}
}

// Daemon-safe (`xa-try`) newtype desugar around `xa-expand-user-macros-try-core`, returning its `(t forms . privmap)`
// or `(nil . err-msg)`, with macro-generated newtype declarations desugared too.
// !caps: (!try !jit)
func xaExpandUserMacrosTry(forms0 any) any {
	dtry := xaTry(
		func() any {
			return xaNtDesugarForms(forms0)
		},
	)
	if (!(alEqual(alAt(dtry, 0), alSym("ok")))) {
		return alCons(nil, func() any { if stringp(alAt(dtry, 1)) { return alAt(dtry, 1) }; return formatSexp(alAt(dtry, 1)) }())
	} else {
		r := xaExpandUserMacrosTryCore(alAt(dtry, 1))
		if (alHead(r) == nil) {
			return r
		} else {
			etry := xaTry(
				func() any {
					return xaNtDesugarForms(alHead(alTail(r)))
				},
			)
			if alEqual(alAt(etry, 0), alSym("ok")) {
				return alCons(true, alCons(alAt(etry, 1), alTail(alTail(r))))
			} else {
				return alCons(nil, func() any { if stringp(alAt(etry, 1)) { return alAt(etry, 1) }; return formatSexp(alAt(etry, 1)) }())
			}
		}
	}
}

// Daemon-safe (`xa-try`) entrypoint expanding user macros and returning `(t forms . privmap)` or `(nil . err-msg)`.
// !caps: (!try !jit)
func xaExpandUserMacrosTryCore(forms0 any) any {
	htry := xaTry(
		func() any {
			return xaUmacHasDefmacroP(forms0)
		},
	)
	if (!(alEqual(alAt(htry, 0), alSym("ok")))) {
		return alCons(nil, func() any { if stringp(alAt(htry, 1)) { return alAt(htry, 1) }; return formatSexp(alAt(htry, 1)) }())
	} else if (alAt(htry, 1) == nil) {
		xtry := xaTry(
			func() any {
				return xaUmacChkNoXamDefs(forms0)
			},
		)
		if alEqual(alAt(xtry, 0), alSym("ok")) {
			return alCons(true, alCons(forms0, nil))
		} else {
			return alCons(nil, func() any { if stringp(alAt(xtry, 1)) { return alAt(xtry, 1) }; return formatSexp(alAt(xtry, 1)) }())
		}
	} else {
		ptry := xaTry(
			func() any {
				return xaUmacPrep(forms0)
			},
		)
		if (!(alEqual(alAt(ptry, 0), alSym("ok")))) {
			return alCons(nil, func() any { if stringp(alAt(ptry, 1)) { return alAt(ptry, 1) }; return formatSexp(alAt(ptry, 1)) }())
		} else {
			pr := alAt(ptry, 1)
			hasm := nth(0, pr)
			mforms := nth(1, pr)
			startId := nth(2, pr)
			impUnqual := nth(3, pr)
			scope := nth(4, pr)
			res := xaUmacRunPassTryCore(mforms, startId, 0, nil, xaUmacTotalFuel(), nil, impUnqual)
			if (alHead(res) == nil) {
				return res
			} else {
				etry := xaTry(
					func() any {
						out0 := alHead(alTail(res))
						hset := alTail(alTail(res))
						out1 := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(xaMhStrip(out0)) }; return out0 }()
						_chk := xaCheckNoInternalOps(out1)
						_msc := xaUmacChkScopeTraits(out1, scope)
						return alCons(xaUmacPruneDeadHelpers(out1, hset), xaUmacOutPrivmap(hasm, out0))
					},
				)
				if alEqual(alAt(etry, 0), alSym("ok")) {
					return alCons(true, alAt(etry, 1))
				} else {
					return alCons(nil, func() any { if stringp(alAt(etry, 1)) { return alAt(etry, 1) }; return formatSexp(alAt(etry, 1)) }())
				}
			}
		}
	}
}

// Top-level user macro expander raising a compile error on expansion failure (optionally allowing host stash ops).
// !caps: !jit
func xaExpandUserMacrosOpts(forms0 any, allowStash any) any {
	return xaExpandUserMacrosIf(forms0, allowStash, nil)
}

// Expand user macros (field type names of sibling XIF metadata `ifm` recognized), raising a compile error on failure;
// returns `(forms . privmap)` for `xa-mod-localize-gen-privs`.
// !caps: !jit
func xaExpandUserMacrosPm(forms0 any, allowStash any, ifm any) any {
	pf0 := xaUmacPrescanTop(forms0, nil, 0)
	ntClean := ((pf0 & 20) == 0)
	forms1 := func() any { if alTruthy(ntClean) { return forms0 }; return xaNtDesugarForms(forms0) }()
	pf := func() any { if alEq(forms1, forms0) { return pf0 }; return -1 }()
	spm := nil
	if (xaUmacScanMfTop(forms1, nil, nil) == nil) {
		return alCons(forms1, spm)
	} else {
		r := xaExpandUserMacrosSafeBodyPf(forms1, allowStash, ifm, pf)
		if alTruthy(alHead(r)) {
			return alCons(xaUmacNtDesugarFast(alHead(alTail(r))), func() any { if (alTail(alTail(r)) == nil) { return spm }; return alTail(alTail(r)) }())
		} else {
			panic(alCat("Macro expansion error: ", alTail(r)))
		}
	}
}

// Expand user macros after recognizing field type names supplied by sibling XIF metadata.
// !caps: !jit
func xaExpandUserMacrosIf(forms0 any, allowStash any, ifm any) any {
	return alHead(xaExpandUserMacrosPm(forms0, allowStash, ifm))
}

// Top-level user macro expander raising a compile error on expansion failure (fast no-op when no `defmacro` exists).
// !caps: !jit
func xaExpandUserMacros(forms0 any) any {
	return xaExpandUserMacrosOpts(forms0, nil)
}

// Unified program frontend expansion: runs user macro expansion if `defmacro` is present, else normalizes vec literals and expands modules.
// !caps: !jit
func xaExpandProgram(forms0 any) any {
	return xaExpandProgramIf(forms0, nil)
}

// Check whether a formatted `f64` string already contains `.`, `e`, or `E` so integer-valued floats get a `.0` suffix.
func xaFmtF64HasDotExpP(s any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		cc := alAt(s, i)
		if (alEqual(cc, 46) || alEqual(cc, 101) || alEqual(cc, 69)) {
			return true
		} else {
			return xaFmtF64HasDotExpP(s, (i + 1), n)
		}
	}
}

// Format an `f64` value as valid readable Alien source (`1e999`, `-1e999`, or decimal with `.0`), failing closed on
// `NaN` because Alien's reader has no `NaN` literal (emitting `(f64 "nan")` corrupts quoted data and invites capture).
func xaFmtSrcF64(x any) any {
	if (!(x == x)) {
		panic("Cannot serialize f64 NaN as Alien source (no NaN reader literal)")
	} else {
		s := alStr(x)
		if alEqual(s, "inf") {
			return "1e999"
		} else if alEqual(s, "-inf") {
			return "-1e999"
		} else if alTruthy(xaFmtF64HasDotExpP(s, 0, alLen(s))) {
			return s
		} else {
			return alCat(s, ".0")
		}
	}
}

// Recognize a proper `(__xa_vec_lit ...)` list form so the source printer renders it back as `#(...)`.
func xaFmtSrcIsVeclitP(v any) any {
	if (pairp(v) == nil) {
		return nil
	} else {
		hd := alHead(v)
		return alAnd(
			symbolp(hd),
			func() any {
				return alAnd(alEqual(alStr(hd), "__xa_vec_lit"), func() any { return xaStdProperListP(alTail(v)) })
			},
		)
	}
}

// Recognize a proper 2-element `(unquote x)`, `(unquote-splicing x)`, or `(quasiquote x)` form for quasiquote depth tracking.
func xaFmtSrcIsQqFormP(v any) any {
	if (pairp(v) && symbolp(alHead(v)) && pairp(alTail(v)) && (alTail(alTail(v)) == nil)) {
		hn := stringDowncase(alStr(alHead(v)))
		return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing") || alEqual(hn, "quasiquote"))
	} else {
		return nil
	}
}

// Return the element printer mode for vectors (`mode` inside `case` keys or quasiquote templates, else `4`).
func xaFmtSrcVecMode(mode any) any {
	if (alEqual(mode, 6) || (mode >= 10)) {
		return mode
	} else {
		return 4
	}
}

// Push reversed list elements onto the worklist using `(m0 m1 m2)` for indices `0`, `1`, and `>= 2`.
func xaFmtSrcPushRevModes(relems any, idx any, m0 any, m1 any, m2 any, stk any) any {
	if (relems == nil) {
		return stk
	} else {
		itm := alHead(relems)
		nxt := alTail(relems)
		em := func() any {
			if alEqual(idx, 0) {
				return m0
			} else if alEqual(idx, 1) {
				return m1
			} else {
				return m2
			}
		}()
		s1 := alCons(alCons(1, alCons(em, itm)), stk)
		if (nxt == nil) {
			return s1
		} else {
			s2 := alCons(alCons(0, " "), s1)
			return xaFmtSrcPushRevModes(nxt, (idx - 1), m0, m1, m2, s2)
		}
	}
}

// Push reversed list elements separated by spaces onto the iterative S-expression source-printer worklist.
func xaFmtSrcPushRevElems(relems any, mode any, stk any) any {
	if (relems == nil) {
		return stk
	} else {
		itm := alHead(relems)
		nxt := alTail(relems)
		s1 := alCons(alCons(1, alCons(mode, itm)), stk)
		if (nxt == nil) {
			return s1
		} else {
			s2 := alCons(alCons(0, " "), s1)
			return xaFmtSrcPushRevElems(nxt, mode, s2)
		}
	}
}

// Push vector elements separated by spaces onto the iterative source-printer worklist using `vmode`.
func xaFmtSrcPushVecElems(v any, i any, vmode any, stk any) any {
	if (i < 0) {
		return stk
	} else {
		s1 := alCons(alCons(1, alCons(vmode, alVecRef(v, i))), stk)
		s2 := func() any { if (i > 0) { return alCons(alCons(0, " "), s1) }; return s1 }()
		return xaFmtSrcPushVecElems(v, (i - 1), vmode, s2)
	}
}

// Push an improper dotted-pair tail (` . <tail>`) onto the iterative source-printer worklist.
func xaFmtSrcPairTail(tail any, mode any, stk any) any {
	if (tail == nil) {
		return stk
	} else {
		s1 := alCons(alCons(1, alCons(mode, tail)), stk)
		return alCons(alCons(0, " . "), s1)
	}
}

// Collect a list spine in reverse order with element count and terminating tail, stopping before embedded
// `__xa_vec_lit` forms (and before dotted `unquote`/`unquote-splicing`/`quasiquote` tails inside quasiquote).
func xaFmtSrcCollectList(cur any, mode any, acc any, cnt any) any {
	if (pairp(cur) == nil) {
		return []any{acc, cur, cnt}
	} else if alTruthy(xaFmtSrcIsVeclitP(cur)) {
		return []any{acc, cur, cnt}
	} else if ((mode >= 10) && (cnt > 0) && alTruthy(xaFmtSrcIsQqFormP(cur))) {
		return []any{acc, cur, cnt}
	} else {
		return xaFmtSrcCollectList(alTail(cur), mode, alCons(alHead(cur), acc), (cnt + 1))
	}
}

// Compute `(m0 m1 m2)` child modes for a list pair, mirroring `xa-nvl-modes` / `xa-nvl-visit-qq-pair` so
// code-position `(quote <f64>)` unquotes only in true code mode (never inside quotes, quasiquotes, or `case` keys).
func xaFmtSrcListModes(mode any, item any) any {
	hd := alHead(item)
	tl := alTail(item)
	hn := func() any { if symbolp(hd) { return stringDowncase(alStr(hd)) }; return "" }()
	if (mode >= 10) {
		if ((alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			nk := func() any { if alEqual(mode, 10) { return 1 }; return (mode - 1) }()
			return []any{1, nk, nk}
		} else if (alEqual(hn, "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
			return []any{1, (mode + 1), (mode + 1)}
		} else {
			return []any{mode, mode, mode}
		}
	} else if alEqual(mode, 4) {
		return []any{4, 4, 4}
	} else if alEqual(mode, 6) {
		return []any{6, 6, 6}
	} else if alEqual(mode, 5) {
		return []any{6, 1, 1}
	} else if alEqual(hn, "quote") {
		return []any{1, 4, 4}
	} else if alEqual(hn, "quasiquote") {
		return []any{1, 10, 10}
	} else if alEqual(hn, "case") {
		return []any{1, 1, 5}
	} else {
		return []any{1, 1, 1}
	}
}

// Render a pair form as `#(...)`, `'datum` (unquoting f64 only in true code mode), or a proper/dotted list.
func xaFmtSrcPair(item any, mode any, stk any, out any, lp any, rp any) any {
	if alTruthy(xaFmtSrcIsVeclitP(item)) {
		elems := alTail(item)
		if (elems == nil) {
			return xaFmtSrcLoop(stk, alCons("#()", out), lp, rp)
		} else {
			s1 := alCons(alCons(0, rp), stk)
			s2 := xaFmtSrcPushRevElems(reverse(elems), xaFmtSrcVecMode(mode), s1)
			return xaFmtSrcLoop(s2, alCons(alCat("#", lp), out), lp, rp)
		}
	} else if alTruthy(xaStdIsQuoteForm(item)) {
		qval := nth(1, item)
		if (alEqual(mode, 1) && f64p(qval)) {
			return xaFmtSrcLoop(stk, alCons(xaFmtSrcF64(qval), out), lp, rp)
		} else {
			return xaFmtSrcLoop(alCons(alCons(1, alCons(4, qval)), stk), alCons("'", out), lp, rp)
		}
	} else {
		col := xaFmtSrcCollectList(item, mode, nil, 0)
		relems := nth(0, col)
		tail := nth(1, col)
		cnt := nth(2, col)
		ms := xaFmtSrcListModes(mode, item)
		m0 := nth(0, ms)
		m1 := nth(1, ms)
		m2 := nth(2, ms)
		s1 := alCons(alCons(0, rp), stk)
		s2 := xaFmtSrcPairTail(tail, m2, s1)
		s3 := xaFmtSrcPushRevModes(relems, (cnt - 1), m0, m1, m2, s2)
		return xaFmtSrcLoop(s3, alCons(lp, out), lp, rp)
	}
}

// Iterative stack-based S-expression printer turning expanded AST values back into valid Alien source text.
func xaFmtSrcLoop(stk any, out any, lp any, rp any) any {
	if (stk == nil) {
		return xaStdJoinRev(out)
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		tag := alHead(top)
		if alEqual(tag, 0) {
			return xaFmtSrcLoop(rem, alCons(alTail(top), out), lp, rp)
		} else {
			payload := alTail(top)
			mode := alHead(payload)
			item := alTail(payload)
			if (item == nil) {
				return xaFmtSrcLoop(rem, alCons("nil", out), lp, rp)
			} else if symbolp(item) {
				return xaFmtSrcLoop(rem, alCons(xaStdSymRepr(alStr(item)), out), lp, rp)
			} else if f64p(item) {
				return xaFmtSrcLoop(rem, alCons(xaFmtSrcF64(item), out), lp, rp)
			} else if numberp(item) {
				return xaFmtSrcLoop(rem, alCons(alStr(item), out), lp, rp)
			} else if stringp(item) {
				return xaFmtSrcLoop(rem, alCons(xaStdEscapeStr(item), out), lp, rp)
			} else if vecp(item) {
				n := alLen(item)
				if alEqual(n, 0) {
					return xaFmtSrcLoop(rem, alCons("#()", out), lp, rp)
				} else {
					s1 := alCons(alCons(0, rp), rem)
					s2 := xaFmtSrcPushVecElems(item, (n - 1), xaFmtSrcVecMode(mode), s1)
					return xaFmtSrcLoop(s2, alCons(alCat("#", lp), out), lp, rp)
				}
			} else if pairp(item) {
				return xaFmtSrcPair(item, mode, rem, out, lp, rp)
			} else {
				return xaFmtSrcLoop(rem, alCons(formatSexp(item), out), lp, rp)
			}
		}
	}
}

// Format a sequence of top-level expanded forms separated by blank lines into a source program string.
func xaFmtSrcProgLoop(forms any, acc any, lp any, rp any) any {
	if (forms == nil) {
		return xaStdJoinRev(alCons("\n", acc))
	} else {
		job := alCons(1, alCons(1, alHead(forms)))
		fstr := xaFmtSrcLoop([]any{job}, nil, lp, rp)
		nxt := alTail(forms)
		if (nxt == nil) {
			return xaFmtSrcProgLoop(nxt, alCons(fstr, acc), lp, rp)
		} else {
			return xaFmtSrcProgLoop(nxt, alCons("\n\n", alCons(fstr, acc)), lp, rp)
		}
	}
}

// Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
// local
func xaUmacBuildRmetaEx(ready any, rset any, m0 any, m1 any, m2 any, hi any, lmask any, lm0 any, lm1 any, lm2 any, lhi any) any {
	if (ready == nil) {
		return []any{rset, m0, m1, m2, hi, lmask, lm0, lm1, lm2, lhi}
	} else {
		mn := stringDowncase(alStr(nth(1, alHead(ready))))
		n := alLen(mn)
		c := func() any { if (n > 0) { return alAt(mn, 0) }; return 0 }()
		lc := func() any { if (n > 0) { return alAt(mn, alWrap((n - 1))) }; return 0 }()
		nlm := (lmask | alWrap(alShl(1, func() any { if (n < 60) { return n }; return 60 }())))
		v1 := xaUmacMaskAddByte(c, m0, m1, m2, hi)
		v2 := func() any { if ((c >= 97) && (c <= 122)) { return xaUmacMaskAddByte(alWrap((c - 32)), alAt(v1, 0), alAt(v1, 1), alAt(v1, 2), alAt(v1, 3)) }; return v1 }()
		lv1 := xaUmacMaskAddByte(lc, lm0, lm1, lm2, lhi)
		lv2 := func() any { if ((lc >= 97) && (lc <= 122)) { return xaUmacMaskAddByte(alWrap((lc - 32)), alAt(lv1, 0), alAt(lv1, 1), alAt(lv1, 2), alAt(lv1, 3)) }; return lv1 }()
		return xaUmacBuildRmetaEx(
			alTail(ready),
			rset,
			alAt(v2, 0),
			alAt(v2, 1),
			alAt(v2, 2),
			alAt(v2, 3),
			nlm,
			alAt(lv2, 0),
			alAt(lv2, 1),
			alAt(lv2, 2),
			alAt(lv2, 3),
		)
	}
}

