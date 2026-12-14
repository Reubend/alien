// [Alien pure view (go) | 81 fns, 0 structs | 3 effectful]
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

// True when byte `c` is a Lisp delimiter matching `xa-std-is-delim` in `src/xa_stdlib.aln`.
// local
func xacWuDelimP(c int64) bool {
	return ((c == 9) ||
		(c == 10) ||
		(c == 13) ||
		(c == 32) ||
		(c == 34) ||
		(c == 39) ||
		(c == 40) ||
		(c == 41) ||
		(c == 44) ||
		(c == 59) ||
		(c == 96))
}

// Advance to the end of a bare atom starting at `i` in `s`, matching `xa-std-scan-atom`.
// local
func xacWuTokEnd(s string, i int64, n int64) int64 {
	if ((i < n) && (!(alTruthy(xacWuDelimP(alAt(s, i)))))) {
		return xacWuTokEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Skip a double-quoted string literal starting right after `"`, returning `(vec next-i next-ln next-ls)` or nil on EOF.
// local
func xacWuSkipStr(s string, i int64, n int64, ln int64, ls int64) any {
	if (i >= n) {
		return nil
	} else if (alAt(s, i) == 92) {
		if (alWrap((i + 1)) >= n) {
			return nil
		} else {
			nc := alAt(s, alWrap((i + 1)))
			return xacWuSkipStr(
				s,
				alWrap((i + 2)),
				n,
				func() any { if (nc == 10) { return alWrap((ln + 1)) }; return ln }(),
				func() any { if (nc == 10) { return alWrap((i + 2)) }; return ls }(),
			)
		}
	} else if (alAt(s, i) == 34) {
		return []any{alWrap((i + 1)), ln, ls}
	} else if (alAt(s, i) == 10) {
		return xacWuSkipStr(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)))
	} else {
		return xacWuSkipStr(s, alWrap((i + 1)), n, ln, ls)
	}
}

// Decode a single backslash escape character inside a `|...|` bar-quoted symbol, matching `xa-std-unesc`.
// local
func xacWuUnesc(c int64) string {
	if (c == 110) {
		return "\n"
	} else if (c == 116) {
		return "\t"
	} else if (c == 114) {
		return "\r"
	} else if (c == 34) {
		return "\""
	} else if (c == 92) {
		return "\\"
	} else {
		return bytesByte(c)
	}
}

// Scan a `|...|` bar-quoted symbol starting right after `|`, returning `(vec next-i next-ln next-ls text)` or nil on EOF.
// local
func xacWuReadBar(s string, i int64, n int64, ln int64, ls int64, acc XacStrlist) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if (c == 92) {
			if (alWrap((i + 1)) >= n) {
				return nil
			} else {
				nc := alAt(s, alWrap((i + 1)))
				nln := func() any { if (nc == 10) { return alWrap((ln + 1)) }; return ln }()
				nls := func() any { if (nc == 10) { return alWrap((i + 2)) }; return ls }()
				return xacWuReadBar(s, alWrap((i + 2)), n, nln, nls, alCons(xacWuUnesc(nc), acc))
			}
		} else if (c == 124) {
			return []any{alWrap((i + 1)), ln, ls, bytesConcat(reverse(acc))}
		} else if (c == 10) {
			return xacWuReadBar(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)), alCons("\n", acc))
		} else {
			return xacWuReadBar(s, alWrap((i + 1)), n, ln, ls, alCons(bytesByte(c), acc))
		}
	}
}

// Advance past contiguous ASCII decimal digits in `s` starting at `i`.
// local
func xacWuScanDigits(s string, i int64, n int64) int64 {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xacWuScanDigits(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// True when bare token `tok` matches Alien's base-10 integer or f64 literal grammar (`xa-std-parse-atom`).
// local
func xacWuNumTokP(tok string) bool {
	n := alLen(tok)
	if (n == 0) {
		return nil
	} else {
		c0 := alAt(tok, 0)
		signed := ((c0 == 45) || (c0 == 43))
		i1 := func() any { if alTruthy(signed) { return 1 }; return 0 }()
		e1 := xacWuScanDigits(tok, i1, n)
		if (e1 == i1) {
			return nil
		} else if (e1 == n) {
			return (!(c0 == 43))
		} else {
			dot := ((e1 < n) && (alAt(tok, e1) == 46))
			e2 := func() any { if alTruthy(dot) { return xacWuScanDigits(tok, alWrap((e1 + 1)), n) }; return e1 }()
			if (alTruthy(dot) && (e2 == alWrap((e1 + 1)))) {
				return nil
			} else {
				e3 := func() any {
					if ((e2 < n) && ((alAt(tok, e2) == 101) || (alAt(tok, e2) == 69))) {
						j := func() any {
							if ((alWrap((e2 + 1)) < n) &&
								((alAt(tok, alWrap((e2 + 1))) == 45) || (alAt(tok, alWrap((e2 + 1))) == 43))) {
								return alWrap((e2 + 2))
							} else {
								return alWrap((e2 + 1))
							}
						}()
						k := xacWuScanDigits(tok, j, n)
						if (k == j) {
							return -1
						} else {
							return k
						}
					} else {
						return e2
					}
				}()
				return ((e3 == n) && (alTruthy(dot) || (e3 > e2)))
			}
		}
	}
}

// Convert any stray `'dot` marker node back to an ordinary `'sym` `"."` node.
// local
func xacWuUndot(nd []any) []any {
	if alEq(alAt(nd, 0), alSym("dot")) {
		return []any{alSym("sym"), ".", alAt(nd, 2), alAt(nd, 3), alAt(nd, 4), alAt(nd, 5)}
	} else {
		return nd
	}
}

// Reverse accumulated frame elements while normalizing any stray `'dot` markers to `'sym` `"."`.
// local
func xacWuFixDots(rxs [][]any, acc [][]any) [][]any {
	if (rxs == nil) {
		return acc
	} else {
		return xacWuFixDots(alTail(rxs), alCons(xacWuUndot(alHead(rxs)), acc))
	}
}

// True when reversed frame elements `rxs` have a bare `'dot` marker in penultimate position.
// local
func xacWuDotPenultP(rxs [][]any) bool {
	return (pairp(rxs) &&
		pairp(alTail(rxs)) &&
		pairp(alTail(alTail(rxs))) &&
		alEq(alAt(nth(1, rxs), 0), alSym("dot")))
}

// Attach finished spanned node `nd` onto pending prefix frames and the enclosing list/vector or top-level list.
// local
func xacWuAttach(nd []any, open [][]any, tops [][]any) struct{ Head [][]any; Tail [][]any } {
	if (open == nil) {
		return struct{ Head [][]any; Tail [][]any }{Head: nil, Tail: alCons(nd, tops)}
	} else if alEq(alAt(alHead(open), 0), alSym("pfx")) {
		pf := alHead(open)
		return xacWuAttach(
			[]any{alAt(pf, 1), nd, alAt(pf, 2), alAt(pf, 3), alAt(pf, 4), alAt(nd, 5)},
			alTail(open),
			tops,
		)
	} else {
		fr := alHead(open)
		return struct{ Head [][]any; Tail [][]any }{Head: alCons([]any{alAt(fr, 0), alCons(nd, alAt(fr, 1)), alAt(fr, 2), alAt(fr, 3), alAt(fr, 4)}, alTail(open)), Tail: tops}
	}
}

// Close the active `'list` or `'vec` frame on `)` at byte `i`, returning `(cons open tops)` or nil on syntax error.
// local
func xacWuCloseParen(i int64, open [][]any, tops [][]any) any {
	if ((open == nil) || alEq(alAt(alHead(open), 0), alSym("pfx"))) {
		return nil
	} else {
		fr := alHead(open)
		fkind := alAt(fr, 0)
		ritems := alAt(fr, 1)
		ln := alAt(fr, 2)
		col := alAt(fr, 3)
		s0 := alAt(fr, 4)
		if alEq(fkind, alSym("vec")) {
			if alTruthy(xacWuDotPenultP(ritems)) {
				return nil
			} else {
				return xacWuAttach(
					[]any{alSym("vec"), xacWuFixDots(ritems, nil), ln, col, s0, alWrap((i + 1))},
					alTail(open),
					tops,
				)
			}
		} else if alTruthy(xacWuDotPenultP(ritems)) {
			nd := []any{
				alSym("dlist"),
				alCons(xacWuFixDots(alTail(alTail(ritems)), nil), xacWuUndot(alHead(ritems))),
				ln,
				col,
				s0,
				alWrap((i + 1)),
			}
			return xacWuAttach(nd, alTail(open), tops)
		} else {
			return xacWuAttach(
				[]any{alSym("list"), xacWuFixDots(ritems, nil), ln, col, s0, alWrap((i + 1))},
				alTail(open),
				tops,
			)
		}
	}
}

// Explicit-stack spanned S-expression reader matching `xa-std-parse-lisp` (shebang, `#(...)`, `|...|`, dotted pairs).
// local
func xacWuParseLoop(s string, i int64, n int64, ln int64, ls int64, open [][]any, tops [][]any) [][]any {
	if (i >= n) {
		if (open == nil) {
			return xacWuFixDots(tops, nil)
		} else {
			panic("non-exhaustive")
		}
	} else {
		c := alAt(s, i)
		if ((i == 0) && (c == 35) && (1 < n) && (alAt(s, 1) == 33)) {
			nl := stringFind(s, "\n", 0)
			if (nl < 0) {
				return nil
			} else {
				return xacWuParseLoop(s, alWrap((nl + 1)), n, 2, alWrap((nl + 1)), open, tops)
			}
		} else if (c == 10) {
			return xacWuParseLoop(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)), open, tops)
		} else if ((c == 32) || (c == 9) || (c == 13)) {
			return xacWuParseLoop(s, alWrap((i + 1)), n, ln, ls, open, tops)
		} else if (c == 59) {
			nl := stringFind(s, "\n", i)
			if (nl < 0) {
				if (open == nil) {
					return xacWuFixDots(tops, nil)
				} else {
					panic("non-exhaustive")
				}
			} else {
				return xacWuParseLoop(s, alWrap((nl + 1)), n, alWrap((ln + 1)), alWrap((nl + 1)), open, tops)
			}
		} else if (c == 40) {
			return xacWuParseLoop(
				s,
				alWrap((i + 1)),
				n,
				ln,
				ls,
				alCons([]any{alSym("list"), nil, ln, alWrap((alWrap((i - ls)) + 1)), i}, open),
				tops,
			)
		} else if ((c == 35) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 40)) {
			return xacWuParseLoop(
				s,
				alWrap((i + 2)),
				n,
				ln,
				ls,
				alCons([]any{alSym("vec"), nil, ln, alWrap((alWrap((i - ls)) + 1)), i}, open),
				tops,
			)
		} else if (c == 41) {
			atR := xacWuCloseParen(i, open, tops)
			if (atR == nil) {
				return nil
			} else {
				return xacWuParseLoop(s, alWrap((i + 1)), n, ln, ls, alHead(atR), alTail(atR))
			}
		} else if (c == 39) {
			return xacWuParseLoop(
				s,
				alWrap((i + 1)),
				n,
				ln,
				ls,
				alCons([]any{alSym("pfx"), alSym("quote"), ln, alWrap((alWrap((i - ls)) + 1)), i}, open),
				tops,
			)
		} else if (c == 96) {
			return xacWuParseLoop(
				s,
				alWrap((i + 1)),
				n,
				ln,
				ls,
				alCons([]any{alSym("pfx"), alSym("qq"), ln, alWrap((alWrap((i - ls)) + 1)), i}, open),
				tops,
			)
		} else if (c == 44) {
			sp := ((alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64))
			return xacWuParseLoop(
				s,
				alWrap((i + func() any { if alTruthy(sp) { return 2 }; return 1 }())),
				n,
				ln,
				ls,
				alCons([]any{
					alSym("pfx"),
					func() any { if alTruthy(sp) { return alSym("unqs") }; return alSym("unq") }(),
					ln,
					alWrap((alWrap((i - ls)) + 1)),
					i,
				}, open),
				tops,
			)
		} else if (c == 34) {
			r := xacWuSkipStr(s, alWrap((i + 1)), n, ln, ls)
			if (r == nil) {
				return nil
			} else {
				atR := xacWuAttach(
					[]any{alSym("str"), "", ln, alWrap((alWrap((i - ls)) + 1)), i, alAt(r, 0)},
					open,
					tops,
				)
				return xacWuParseLoop(s, alAt(r, 0), n, alAt(r, 1), alAt(r, 2), alHead(atR), alTail(atR))
			}
		} else if (c == 124) {
			r := xacWuReadBar(s, alWrap((i + 1)), n, ln, ls, nil)
			if (r == nil) {
				return nil
			} else {
				atR := xacWuAttach(
					[]any{alSym("bsym"), alAt(r, 3), ln, alWrap((alWrap((i - ls)) + 1)), i, alAt(r, 0)},
					open,
					tops,
				)
				return xacWuParseLoop(s, alAt(r, 0), n, alAt(r, 1), alAt(r, 2), alHead(atR), alTail(atR))
			}
		} else {
			e := xacWuTokEnd(s, alWrap((i + 1)), n)
			tok := alSub(s, i, e)
			pfxP := (pairp(open) && alEq(alAt(alHead(open), 0), alSym("pfx")))
			kind := func() any {
				if ((!alTruthy(pfxP)) && alEqual(tok, ".")) {
					return alSym("dot")
				} else if alTruthy(xacWuNumTokP(tok)) {
					return alSym("num")
				} else {
					return alSym("sym")
				}
			}()
			atR := xacWuAttach([]any{kind, tok, ln, alWrap((alWrap((i - ls)) + 1)), i, e}, open, tops)
			return xacWuParseLoop(s, e, n, ln, ls, alHead(atR), alTail(atR))
		}
	}
}

// Push paired `(cons span-elem real-elem)` entries for a proper list, returning updated worklist or nil on mismatch.
// local
func xacWuPairList(ses [][]any, r any, stk []any) any {
	if (ses == nil) {
		if (r == nil) {
			return alCons(true, stk)
		} else {
			return nil
		}
	} else if (!pairp(r)) {
		return nil
	} else {
		return xacWuPairList(alTail(ses), alTail(r), alCons(alCons(alHead(ses), alHead(r)), stk))
	}
}

// Push paired `(cons span-elem real-elem)` entries for a dotted list, returning `(cons t stk)` or nil on mismatch.
// local
func xacWuPairDlist(ses [][]any, tl []any, r any, stk []any) any {
	if (ses == nil) {
		return alCons(true, alCons(alCons(tl, r), stk))
	} else if (!pairp(r)) {
		return nil
	} else {
		return xacWuPairDlist(alTail(ses), tl, alTail(r), alCons(alCons(alHead(ses), alHead(r)), stk))
	}
}

// Push paired `(cons span-elem real-elem)` entries for a vector literal, returning `(cons t stk)` or nil on mismatch.
// local
func xacWuPairVec(ses [][]any, rv any, idx int64, stk []any) any {
	if (ses == nil) {
		return alCons(true, stk)
	} else {
		return xacWuPairVec(
			alTail(ses),
			rv,
			alWrap((idx + 1)),
			alCons(alCons(alHead(ses), alVecRef(rv, idx)), stk),
		)
	}
}

// Iterative fail-closed structural parity check verifying a spanned AST matches `xa-std-parse-lisp` output exactly.
// local
func xacWuParityStk(stk []any) bool {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		nd := alHead(it)
		r := alTail(it)
		rest := alTail(stk)
		k := alAt(nd, 0)
		if alEq(k, alSym("sym")) {
			low := stringDowncase(alAt(nd, 1))
			if alEqual(low, "nil") {
				return ((r == nil) && alTruthy(xacWuParityStk(rest)))
			} else {
				return (symbolp(r) && (!(r == nil)) && alEqual(alStr(r), low) && alTruthy(xacWuParityStk(rest)))
			}
		} else if alEq(k, alSym("bsym")) {
			low := stringDowncase(alAt(nd, 1))
			return (symbolp(r) && (!(r == nil)) && alEqual(alStr(r), low) && alTruthy(xacWuParityStk(rest)))
		} else if alEq(k, alSym("str")) {
			return (stringp(r) && alTruthy(xacWuParityStk(rest)))
		} else if alEq(k, alSym("num")) {
			return ((numberp(r) || f64p(r)) && alTruthy(xacWuParityStk(rest)))
		} else if (alEq(k, alSym("quote")) ||
			alEq(k, alSym("qq")) ||
			alEq(k, alSym("unq")) ||
			alEq(k, alSym("unqs"))) {
			qsym := func() any {
				if alEq(k, alSym("quote")) {
					return alSym("quote")
				} else if alEq(k, alSym("qq")) {
					return alSym("quasiquote")
				} else if alEq(k, alSym("unq")) {
					return alSym("unquote")
				} else {
					return alSym("unquote-splicing")
				}
			}()
			return (pairp(r) &&
				alEq(alHead(r), qsym) &&
				pairp(alTail(r)) &&
				(alTail(alTail(r)) == nil) &&
				alTruthy(xacWuParityStk(alCons(alCons(alAt(nd, 1), nth(1, r)), rest))))
		} else if alEq(k, alSym("vec")) {
			return (vecp(r) &&
				(alLen(alAt(nd, 1)) == alLen(r)) &&
				alTruthy(func() any {
					pr := xacWuPairVec(alAt(nd, 1), r, 0, rest)
					return alAnd((!(pr == nil)), func() any { return xacWuParityStk(alTail(pr)) })
				}()))
		} else if alEq(k, alSym("list")) {
			pr := xacWuPairList(alAt(nd, 1), r, rest)
			return ((!(pr == nil)) && alTruthy(xacWuParityStk(alTail(pr))))
		} else if alEq(k, alSym("dlist")) {
			pr := xacWuPairDlist(alHead(alAt(nd, 1)), alTail(alAt(nd, 1)), r, rest)
			return ((!(pr == nil)) && alTruthy(xacWuParityStk(alTail(pr))))
		} else {
			return nil
		}
	}
}

// Keep only top-level spanned forms whose structure agrees 100% with the corresponding `xa-std-parse-lisp` form.
// local
func xacWuFilterParity(sfs [][]any, rfs []any, acc [][]any) [][]any {
	if ((sfs == nil) && (rfs == nil)) {
		return reverse(acc)
	} else if ((sfs == nil) || (rfs == nil)) {
		return nil
	} else if alTruthy(xacWuParityStk([]any{alCons(alHead(sfs), alHead(rfs))})) {
		return xacWuFilterParity(alTail(sfs), alTail(rfs), alCons(alHead(sfs), acc))
	} else {
		return xacWuFilterParity(alTail(sfs), alTail(rfs), acc)
	}
}

// Back up byte index `e` past any UTF-8 continuation bytes (`0x80..0xBF`) so truncation never splits a character.
// local
func xacWuTrimUtf8(src string, s0 int64, e int64) int64 {
	if ((e > s0) && (alAt(src, e) >= 128) && (alAt(src, e) < 192)) {
		return xacWuTrimUtf8(src, s0, alWrap((e - 1)))
	} else {
		return e
	}
}

// Extract a UTF-8-safe single-line source snippet (at most 64 bytes) for spanned node `nd`.
// local
func xacWuSnippet(src string, nd []any) string {
	s0 := alAt(nd, 4)
	e0 := alAt(nd, 5)
	nl := stringFind(src, "\n", s0)
	e1 := func() any { if ((nl >= 0) && (nl < e0)) { return nl }; return e0 }()
	e2 := func() any { if ((e1 > s0) && (alAt(src, alWrap((e1 - 1))) == 13)) { return alWrap((e1 - 1)) }; return e1 }()
	e3 := func() any { if (alWrap((e2 - s0)) > 64) { return xacWuTrimUtf8(src, s0, alWrap((s0 + 64))) }; return e2 }()
	if (e3 > s0) {
		return alSub(src, s0, e3)
	} else {
		return ""
	}
}

// Lowercased symbol name of spanned node `nd`, or "" if not a `'sym` or `'bsym` node.
// local
func xacWuSymLow(nd []any) string {
	if (alEq(alAt(nd, 0), alSym("sym")) || alEq(alAt(nd, 0), alSym("bsym"))) {
		return stringDowncase(alAt(nd, 1))
	} else {
		return ""
	}
}

// Lowercased head symbol of spanned `'list` node `nd`, or "".
// local
func xacWuHead(nd []any) string {
	if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
		return xacWuSymLow(alHead(alAt(nd, 1)))
	} else {
		return ""
	}
}

// Extract lowercased binder name from a spanned parameter or let-binding LHS node.
// local
func xacWuBinderName(nd []any) string {
	if (alEq(alAt(nd, 0), alSym("sym")) || alEq(alAt(nd, 0), alSym("bsym"))) {
		return stringDowncase(alAt(nd, 1))
	} else if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
		return xacWuSymLow(alHead(alAt(nd, 1)))
	} else {
		return ""
	}
}

// Bind all parameter names of a spanned parameter list node into `env`.
// local
func xacWuBindParams(ps any, env XacStrset) XacStrset {
	if (!pairp(ps)) {
		return env
	} else {
		nm := xacWuBinderName(alHead(ps))
		return xacWuBindParams(
			alTail(ps),
			func() any { if (alEqual(nm, "") || alEqual(nm, "_")) { return env }; return alPut(env, nm, true) }(),
		)
	}
}

// Skip optional `-> Type` and effect tag clauses at the start of a spanned body list.
// local
func xacWuSkipRetEff(body [][]any) [][]any {
	b1 := func() any { if (pairp(body) && alEqual(xacWuSymLow(alHead(body)), "->") && pairp(alTail(body))) { return alTail(alTail(body)) }; return body }()
	h := func() any { if pairp(b1) { return alHead(b1) }; return nil }()
	hs := func() any { if alTruthy(h) { return xacWuSymLow(h) }; return "" }()
	hcs := func() any { if alTruthy(h) { return xacWuHead(h) }; return "" }()
	if (pairp(b1) &&
		pairp(alTail(b1)) &&
		(alTruthy(xacStartsWithP(hs, "!")) || alTruthy(xacStartsWithP(hcs, "!")))) {
		return alTail(b1)
	} else {
		return b1
	}
}

// Insert variant constructor names from one `(data ...)` variant list into `acc`.
// local
func xacWuAddDataVariants(vs [][]any, acc XacStrset) XacStrset {
	if (vs == nil) {
		return acc
	} else {
		v := alHead(vs)
		nm := func() any {
			if (alEq(alAt(v, 0), alSym("sym")) || alEq(alAt(v, 0), alSym("bsym"))) {
				return stringDowncase(alAt(v, 1))
			} else if (alEq(alAt(v, 0), alSym("list")) && pairp(alAt(v, 1))) {
				return xacWuSymLow(alHead(alAt(v, 1)))
			} else {
				return ""
			}
		}()
		return xacWuAddDataVariants(
			alTail(vs),
			func() any { if alEqual(nm, "") { return acc }; return alPut(acc, nm, true) }(),
		)
	}
}

// Insert symbol names from an `(import mod :only (...))` list into `acc`.
// local
func xacWuAddOnlySyms(xs [][]any, acc XacStrset) XacStrset {
	if (xs == nil) {
		return acc
	} else {
		nm := xacWuSymLow(alHead(xs))
		return xacWuAddOnlySyms(
			alTail(xs),
			func() any { if alEqual(nm, "") { return acc }; return alPut(acc, nm, true) }(),
		)
	}
}

// Scan `(import mod opts...)` clauses, adding `:only` names to `dvars` and flagging unqualified imports.
// local
func xacWuScanImportOpts(opts [][]any, dvars XacStrset, hasAs bool, hasOnly bool) struct{ Head XacStrset; Tail bool } {
	if (opts == nil) {
		return struct{ Head XacStrset; Tail bool }{Head: dvars, Tail: (!(alTruthy(hasAs) || alTruthy(hasOnly)))}
	} else {
		kw := xacWuSymLow(alHead(opts))
		if (alEqual(kw, ":as") && pairp(alTail(opts))) {
			return xacWuScanImportOpts(alTail(alTail(opts)), dvars, true, hasOnly)
		} else if (alEqual(kw, ":only") && pairp(alTail(opts)) && alEq(alAt(nth(1, opts), 0), alSym("list"))) {
			return xacWuScanImportOpts(
				alTail(alTail(opts)),
				xacWuAddOnlySyms(alAt(nth(1, opts), 1), dvars),
				hasAs,
				true,
			)
		} else {
			return struct{ Head XacStrset; Tail bool }{Head: dvars, Tail: true}
		}
	}
}

// Collect `(vec dvars has-unqual-imp macs)` across top-level and `(module ...)` forms.
// local
func xacWuCollectTopInfo(forms [][]any, dvars XacStrset, unqual bool, macs XacStrset) []any {
	if (forms == nil) {
		return []any{dvars, unqual, macs}
	} else {
		f := alHead(forms)
		h := xacWuHead(f)
		if (alEqual(h, "module") && pairp(alAt(f, 1)) && pairp(alTail(alAt(f, 1)))) {
			return xacWuCollectTopInfo(append(alTail(alTail(alAt(f, 1))), alTail(forms)), dvars, unqual, macs)
		} else if (alEqual(h, "data") && pairp(alAt(f, 1)) && pairp(alTail(alAt(f, 1)))) {
			return xacWuCollectTopInfo(
				alTail(forms),
				xacWuAddDataVariants(alTail(alTail(alAt(f, 1))), dvars),
				unqual,
				macs,
			)
		} else if (alEqual(h, "import") && pairp(alAt(f, 1)) && pairp(alTail(alAt(f, 1)))) {
			ir := xacWuScanImportOpts(alTail(alTail(alAt(f, 1))), dvars, nil, nil)
			return xacWuCollectTopInfo(
				alTail(forms),
				alHead(ir),
				alOr(unqual, func() any { return alTail(ir) }),
				macs,
			)
		} else if (alEqual(h, "defmacro") && pairp(alAt(f, 1)) && pairp(alTail(alAt(f, 1)))) {
			mn := xacWuSymLow(nth(1, alAt(f, 1)))
			return xacWuCollectTopInfo(
				alTail(forms),
				dvars,
				unqual,
				func() any { if alEqual(mn, "") { return macs }; return alPut(macs, mn, true) }(),
			)
		} else {
			return xacWuCollectTopInfo(alTail(forms), dvars, unqual, macs)
		}
	}
}

// Bind pattern variables from a spanned `match` pattern (list, dotted pair, or vector) into `env`.
// local
func xacWuBindPatStk(stk [][]any, env XacStrset) XacStrset {
	if (stk == nil) {
		return env
	} else {
		p := alHead(stk)
		rest := alTail(stk)
		if (alEq(alAt(p, 0), alSym("sym")) || alEq(alAt(p, 0), alSym("bsym"))) {
			nm := stringDowncase(alAt(p, 1))
			return xacWuBindPatStk(
				rest,
				func() any {
					if (alEqual(nm, "_") ||
						alEqual(nm, "nil") ||
						alEqual(nm, "t") ||
						alEqual(nm, ".") ||
						alTruthy(xacStartsWithP(nm, ":"))) {
						return env
					} else {
						return alPut(env, nm, true)
					}
				}(),
			)
		} else if alEq(alAt(p, 0), alSym("list")) {
			h := xacWuHead(p)
			if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
				return xacWuBindPatStk(rest, env)
			} else {
				return xacWuBindPatStk(
					func() any { if pairp(alAt(p, 1)) { return append(alTail(alAt(p, 1)), rest) }; return rest }(),
					env,
				)
			}
		} else if alEq(alAt(p, 0), alSym("dlist")) {
			return xacWuBindPatStk(append(alHead(alAt(p, 1)), alCons(alTail(alAt(p, 1)), rest)), env)
		} else if alEq(alAt(p, 0), alSym("vec")) {
			return xacWuBindPatStk(append(alAt(p, 1), rest), env)
		} else {
			return xacWuBindPatStk(rest, env)
		}
	}
}

// True when spanned `cond` test node `tst` is an unshadowed unconditional catch-all (`t`, `else`, or `otherwise`).
// local
func xacWuCondCatchallP(tst []any, env XacStrset) bool {
	if (!(alEq(alAt(tst, 0), alSym("sym")) || alEq(alAt(tst, 0), alSym("bsym")))) {
		return nil
	} else {
		nm := stringDowncase(alAt(tst, 1))
		return ((alEqual(nm, "t") || alEqual(nm, "else") || alEqual(nm, "otherwise")) && (!(alHas(env, nm))))
	}
}

// True when any pattern in worklist `ps` (expanding `(or ...)` iteratively) is an unconditional catch-all.
// local
func xacWuAnyCatchallP(ps [][]any, dvars XacStrset, unqual bool) bool {
	if (ps == nil) {
		return nil
	} else {
		pat := alHead(ps)
		rest := alTail(ps)
		pk := alAt(pat, 0)
		if (alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym"))) {
			raw := alAt(pat, 1)
			low := stringDowncase(raw)
			c0 := func() any { if (alLen(raw) > 0) { return alAt(raw, 0) }; return 0 }()
			if (alEqual(low, "_") || alEqual(low, "else")) {
				return true
			} else if (alEqual(low, "nil") || alEqual(low, "t") || alEqual(low, ".")) {
				return xacWuAnyCatchallP(rest, dvars, unqual)
			} else if (alTruthy(xacStartsWithP(low, ":")) || (stringFind(raw, "/", 0) >= 0)) {
				return xacWuAnyCatchallP(rest, dvars, unqual)
			} else if alHas(dvars, low) {
				return xacWuAnyCatchallP(rest, dvars, unqual)
			} else if ((c0 >= 65) && (c0 <= 90)) {
				return xacWuAnyCatchallP(rest, dvars, unqual)
			} else if alTruthy(unqual) {
				return xacWuAnyCatchallP(rest, dvars, unqual)
			} else {
				return true
			}
		} else if (alEq(pk, alSym("list")) && alEqual(xacWuHead(pat), "or")) {
			return xacWuAnyCatchallP(append(alTail(alAt(pat, 1)), rest), dvars, unqual)
		} else {
			return xacWuAnyCatchallP(rest, dvars, unqual)
		}
	}
}

// True when a spanned `match` pattern is an unconditional catch-all (`_`, `else`, safe bare variable, or `or` with one).
// local
func xacWuMatchCatchallP(pat []any, dvars XacStrset, unqual bool) bool {
	return xacWuAnyCatchallP([]any{pat}, dvars, unqual)
}

// Push `(vec node env qq)` frames for reversed spanned nodes `rxs` onto `stk`.
// local
func xacWuPushNodesRev(rxs [][]any, env XacStrset, qq int64, stk [][]any) [][]any {
	if (rxs == nil) {
		return stk
	} else {
		return xacWuPushNodesRev(alTail(rxs), env, qq, alCons([]any{alHead(rxs), env, qq}, stk))
	}
}

// Push `(vec node env qq)` frames for spanned nodes `xs` onto `stk` preserving source order.
// local
func xacWuPushNodes(xs [][]any, env XacStrset, qq int64, stk [][]any) [][]any {
	return xacWuPushNodesRev(reverse(xs), env, qq, stk)
}

// Check `cond` clauses for arms after an unconditional catch-all, pushing reachable arms onto `stk`.
// local
func xacWuCheckCond(cls [][]any, seen bool, src string, env XacStrset, stk [][]any, ws [][]any) []any {
	if (cls == nil) {
		return []any{stk, ws}
	} else {
		cl := alHead(cls)
		if alTruthy(seen) {
			w := []any{
				"unreachable",
				xacWuSnippet(src, cl),
				"unreachable cond arm after unconditional catch-all",
				alAt(cl, 2),
				alAt(cl, 3),
			}
			return xacWuCheckCond(alTail(cls), true, src, env, stk, alCons(w, ws))
		} else if (alEq(alAt(cl, 0), alSym("list")) && pairp(alAt(cl, 1))) {
			elems := alAt(cl, 1)
			tst := alHead(elems)
			ca := xacWuCondCatchallP(tst, env)
			stk2 := xacWuPushNodes(elems, env, 0, stk)
			return xacWuCheckCond(alTail(cls), ca, src, env, stk2, ws)
		} else {
			return xacWuCheckCond(alTail(cls), nil, src, env, stk, ws)
		}
	}
}

// Check `match` clauses for arms after an unguarded catch-all, pushing reachable guards/bodies onto `stk`.
// local
func xacWuCheckMatch(cls [][]any, seen bool, src string, env XacStrset, dvars XacStrset, unqual bool, stk [][]any, ws [][]any) []any {
	if (cls == nil) {
		return []any{stk, ws}
	} else {
		cl := alHead(cls)
		if alTruthy(seen) {
			w := []any{
				"unreachable",
				xacWuSnippet(src, cl),
				"unreachable match arm after unguarded catch-all pattern",
				alAt(cl, 2),
				alAt(cl, 3),
			}
			return xacWuCheckMatch(alTail(cls), true, src, env, dvars, unqual, stk, alCons(w, ws))
		} else if (alEq(alAt(cl, 0), alSym("list")) && pairp(alAt(cl, 1))) {
			elems := alAt(cl, 1)
			pat := alHead(elems)
			crest := alTail(elems)
			guarded := (pairp(crest) && alEqual(xacWuSymLow(alHead(crest)), ":when"))
			env2 := func() any { if alEqual(xacWuSymLow(pat), "else") { return env }; return xacWuBindPatStk([]any{pat}, env) }()
			bodyNodes := func() any { if alTruthy(guarded) { return alTail(crest) }; return crest }()
			stk2 := xacWuPushNodes(bodyNodes, env2, 0, stk)
			ca := alAnd((!alTruthy(guarded)), func() any { return xacWuMatchCatchallP(pat, dvars, unqual) })
			return xacWuCheckMatch(alTail(cls), ca, src, env, dvars, unqual, stk2, ws)
		} else {
			return xacWuCheckMatch(alTail(cls), nil, src, env, dvars, unqual, stk, ws)
		}
	}
}

// Check `(if test then [else])` for constant `nil`/`t` conditions with dead branches.
// local
func xacWuCheckIf(args [][]any, src string, env XacStrset, stk [][]any, ws [][]any) []any {
	if ((args == nil) || (alTail(args) == nil)) {
		return []any{xacWuPushNodes(args, env, 0, stk), ws}
	} else {
		tst := alHead(args)
		thn := nth(1, args)
		hasEls := pairp(alTail(alTail(args)))
		els := func() any { if alTruthy(hasEls) { return nth(2, args) }; return nil }()
		tlow := xacWuSymLow(tst)
		if (alEq(alAt(tst, 0), alSym("sym")) && alEqual(tlow, "nil") && (!(alHas(env, "nil")))) {
			w := []any{
				"unreachable",
				xacWuSnippet(src, thn),
				"dead then-branch in constant (if nil ...)",
				alAt(thn, 2),
				alAt(thn, 3),
			}
			return []any{
				func() any { if alTruthy(hasEls) { return alCons([]any{els, env, 0}, stk) }; return stk }(),
				alCons(w, ws),
			}
		} else if ((alEq(alAt(tst, 0), alSym("sym")) || alEq(alAt(tst, 0), alSym("bsym"))) &&
			alEqual(tlow, "t") &&
			(!(alHas(env, "t")))) {
			stk2 := alCons([]any{thn, env, 0}, stk)
			if alTruthy(hasEls) {
				return []any{
					stk2,
					alCons([]any{
						"unreachable",
						xacWuSnippet(src, els),
						"dead else-branch in constant (if t ...)",
						alAt(els, 2),
						alAt(els, 3),
					}, ws),
				}
			} else {
				return []any{stk2, ws}
			}
		} else {
			return []any{xacWuPushNodes(args, env, 0, stk), ws}
		}
	}
}

// Push `let` binding init expressions and body onto `stk` with bound names added to `benv`.
// local
func xacWuPushLet(bnds [][]any, body [][]any, env XacStrset, benv XacStrset, stk [][]any) [][]any {
	if (bnds == nil) {
		return xacWuPushNodes(body, benv, 0, stk)
	} else {
		b := alHead(bnds)
		if (alEq(alAt(b, 0), alSym("list")) && pairp(alAt(b, 1)) && pairp(alTail(alAt(b, 1)))) {
			nm := xacWuBinderName(alHead(alAt(b, 1)))
			benv2 := func() any { if (alEqual(nm, "") || alEqual(nm, "_")) { return benv }; return alPut(benv, nm, true) }()
			return xacWuPushLet(alTail(bnds), body, env, benv2, alCons([]any{nth(1, alAt(b, 1)), env, 0}, stk))
		} else {
			return xacWuPushLet(alTail(bnds), body, env, benv, stk)
		}
	}
}

// Push `let*` (or `let-some`/`let-result`) binding init expressions sequentially and body onto `stk`.
// local
func xacWuPushLetstar(bnds [][]any, body [][]any, env XacStrset, stk [][]any) [][]any {
	if (bnds == nil) {
		return xacWuPushNodes(body, env, 0, stk)
	} else {
		b := alHead(bnds)
		if (alEq(alAt(b, 0), alSym("list")) && pairp(alAt(b, 1)) && pairp(alTail(alAt(b, 1)))) {
			nm := xacWuBinderName(alHead(alAt(b, 1)))
			env2 := func() any { if (alEqual(nm, "") || alEqual(nm, "_")) { return env }; return alPut(env, nm, true) }()
			return xacWuPushLetstar(alTail(bnds), body, env2, alCons([]any{nth(1, alAt(b, 1)), env, 0}, stk))
		} else {
			return xacWuPushLetstar(alTail(bnds), body, env, stk)
		}
	}
}

// Push executable bodies of `(case scrut ((d1 ...) body...) (else body...))` without walking datum lists.
// local
func xacWuPushCase(cls [][]any, env XacStrset, stk [][]any) [][]any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (alEq(alAt(cl, 0), alSym("list")) && pairp(alAt(cl, 1))) {
			return xacWuPushCase(alTail(cls), env, xacWuPushNodes(alTail(alAt(cl, 1)), env, 0, stk))
		} else {
			return xacWuPushCase(alTail(cls), env, stk)
		}
	}
}

// Dispatch one live (`qq == 0`) spanned `'list` node for unreachable-branch analysis.
// local
func xacWuStepList(nd []any, src string, env XacStrset, info []any, rest [][]any, ws [][]any) []any {
	elems := alAt(nd, 1)
	h := func() any { if pairp(elems) { return xacWuSymLow(alHead(elems)) }; return "" }()
	args := func() any { if pairp(elems) { return alTail(elems) }; return nil }()
	dvars := alAt(info, 0)
	unqual := alAt(info, 1)
	macs := alAt(info, 2)
	if (alEqual(h, "quote") ||
		alEqual(h, "type") ||
		alEqual(h, "struct") ||
		alEqual(h, "defstruct") ||
		alEqual(h, "data") ||
		alEqual(h, "newtype") ||
		alEqual(h, "import") ||
		alEqual(h, "export") ||
		alEqual(h, "trait") ||
		alEqual(h, "extern-c") ||
		alEqual(h, "export-c") ||
		alHas(macs, h)) {
		return []any{rest, ws}
	} else if alEqual(h, "quasiquote") {
		return []any{xacWuPushNodes(args, env, 1, rest), ws}
	} else if (alEqual(h, "case") && pairp(args)) {
		return []any{xacWuPushCase(alTail(args), env, alCons([]any{alHead(args), env, 0}, rest)), ws}
	} else if alEqual(h, "cond") {
		return xacWuCheckCond(args, nil, src, env, rest, ws)
	} else if (alEqual(h, "match") && pairp(args)) {
		return xacWuCheckMatch(
			alTail(args),
			nil,
			src,
			env,
			dvars,
			unqual,
			alCons([]any{alHead(args), env, 0}, rest),
			ws,
		)
	} else if alEqual(h, "if") {
		return xacWuCheckIf(args, src, env, rest, ws)
	} else if (alEqual(h, "module") && pairp(args)) {
		return []any{xacWuPushNodes(alTail(args), env, 0, rest), ws}
	} else if (alEqual(h, "impl") && pairp(args)) {
		return []any{xacWuPushNodes(alTail(args), env, 0, rest), ws}
	} else if ((alEqual(h, "def") ||
			alEqual(h, "def-") ||
			alEqual(h, "defun") ||
			alEqual(h, "defun-local") ||
			alEqual(h, "defmacro")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(alAt(nth(1, args), 0), alSym("list"))) {
		env2 := xacWuBindParams(alAt(nth(1, args), 1), map[any]any{})
		body := xacWuSkipRetEff(alTail(alTail(args)))
		return []any{xacWuPushNodes(body, env2, 0, rest), ws}
	} else if (alEqual(h, "lambda") && pairp(args) && alEq(alAt(alHead(args), 0), alSym("list"))) {
		env2 := xacWuBindParams(alAt(alHead(args), 1), env)
		body := xacWuSkipRetEff(alTail(args))
		return []any{xacWuPushNodes(body, env2, 0, rest), ws}
	} else if (alEqual(h, "let") && pairp(args)) {
		named := ((alEq(alAt(alHead(args), 0), alSym("sym")) || alEq(alAt(alHead(args), 0), alSym("bsym"))) &&
			pairp(alTail(args)) &&
			alEq(alAt(nth(1, args), 0), alSym("list")))
		bndsNd := func() any { if alTruthy(named) { return nth(1, args) }; return alHead(args) }()
		body := func() any { if alTruthy(named) { return alTail(alTail(args)) }; return alTail(args) }()
		benv0 := func() any { if alTruthy(named) { return alPut(env, xacWuSymLow(alHead(args)), true) }; return env }()
		if alEq(alAt(bndsNd, 0), alSym("list")) {
			return []any{xacWuPushLet(alAt(bndsNd, 1), body, env, benv0, rest), ws}
		} else {
			return []any{xacWuPushNodes(args, env, 0, rest), ws}
		}
	} else if ((alEqual(h, "let*") || alEqual(h, "and-let*")) &&
		pairp(args) &&
		alEq(alAt(alHead(args), 0), alSym("list"))) {
		return []any{xacWuPushLetstar(alAt(alHead(args), 1), alTail(args), env, rest), ws}
	} else if ((alEqual(h, "let-some") || alEqual(h, "let-result")) &&
		pairp(args) &&
		alEq(alAt(alHead(args), 0), alSym("list"))) {
		a0 := alAt(alHead(args), 1)
		hasCtors := (pairp(a0) &&
			(!(alEq(alAt(alHead(a0), 0), alSym("list")))) &&
			pairp(alTail(args)) &&
			alEq(alAt(nth(1, args), 0), alSym("list")))
		bnds := func() any { if alTruthy(hasCtors) { return alAt(nth(1, args), 1) }; return a0 }()
		body := func() any { if alTruthy(hasCtors) { return alTail(alTail(args)) }; return alTail(args) }()
		return []any{xacWuPushLetstar(bnds, body, env, rest), ws}
	} else if ((alEqual(h, "if-some") || alEqual(h, "if-let") || alEqual(h, "when-let")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(alAt(alHead(args), 0), alSym("list")) &&
		pairp(alAt(alHead(args), 1)) &&
		pairp(alTail(alAt(alHead(args), 1)))) {
		spec := alAt(alHead(args), 1)
		nm := xacWuBinderName(alHead(spec))
		env2 := func() any { if (alEqual(nm, "") || alEqual(nm, "_")) { return env }; return alPut(env, nm, true) }()
		s1 := func() any { if pairp(alTail(alTail(args))) { return alCons([]any{nth(2, args), env, 0}, rest) }; return rest }()
		return []any{alCons([]any{nth(1, spec), env, 0}, alCons([]any{nth(1, args), env2, 0}, s1)), ws}
	} else if ((alEqual(h, "dolist") || alEqual(h, "dotimes")) &&
		pairp(args) &&
		alEq(alAt(alHead(args), 0), alSym("list")) &&
		pairp(alAt(alHead(args), 1)) &&
		pairp(alTail(alAt(alHead(args), 1)))) {
		spec := alAt(alHead(args), 1)
		nm := xacWuBinderName(alHead(spec))
		env2 := func() any { if (alEqual(nm, "") || alEqual(nm, "_")) { return env }; return alPut(env, nm, true) }()
		return []any{alCons([]any{nth(1, spec), env, 0}, xacWuPushNodes(alTail(args), env2, 0, rest)), ws}
	} else if ((alEqual(h, "bind") || alEqual(h, "mv-let")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(alAt(alHead(args), 0), alSym("list"))) {
		env2 := xacWuBindParams(alAt(alHead(args), 1), env)
		return []any{
			alCons([]any{nth(1, args), env, 0}, xacWuPushNodes(alTail(alTail(args)), env2, 0, rest)),
			ws,
		}
	} else {
		return []any{xacWuPushNodes(elems, env, 0, rest), ws}
	}
}

// Explicit-stack walker collecting located unreachable warnings across spanned AST nodes.
// local
func xacWuWalk(stk [][]any, src string, info []any, ws [][]any) [][]any {
	if (stk == nil) {
		return reverse(ws)
	} else {
		fr := alHead(stk)
		nd := alAt(fr, 0)
		env := alAt(fr, 1)
		qq := alAt(fr, 2)
		rest := alTail(stk)
		k := alAt(nd, 0)
		if (alEq(k, alSym("sym")) ||
			alEq(k, alSym("bsym")) ||
			alEq(k, alSym("str")) ||
			alEq(k, alSym("num")) ||
			alEq(k, alSym("quote"))) {
			return xacWuWalk(rest, src, info, ws)
		} else if alEq(k, alSym("vec")) {
			if (qq > 0) {
				return xacWuWalk(xacWuPushNodes(alAt(nd, 1), env, qq, rest), src, info, ws)
			} else {
				return xacWuWalk(rest, src, info, ws)
			}
		} else if alEq(k, alSym("dlist")) {
			if (qq > 0) {
				return xacWuWalk(
					xacWuPushNodes(alHead(alAt(nd, 1)), env, qq, alCons([]any{alTail(alAt(nd, 1)), env, qq}, rest)),
					src,
					info,
					ws,
				)
			} else {
				return xacWuWalk(rest, src, info, ws)
			}
		} else if alEq(k, alSym("qq")) {
			return xacWuWalk(alCons([]any{alAt(nd, 1), env, alWrap((qq + 1))}, rest), src, info, ws)
		} else if (alEq(k, alSym("unq")) || alEq(k, alSym("unqs"))) {
			if (qq > 0) {
				return xacWuWalk(alCons([]any{alAt(nd, 1), env, alWrap((qq - 1))}, rest), src, info, ws)
			} else {
				return xacWuWalk(rest, src, info, ws)
			}
		} else if (qq > 0) {
			h := xacWuHead(nd)
			if alEqual(h, "quasiquote") {
				return xacWuWalk(xacWuPushNodes(alTail(alAt(nd, 1)), env, alWrap((qq + 1)), rest), src, info, ws)
			} else if (alEqual(h, "unquote") || alEqual(h, "unquote-splicing")) {
				return xacWuWalk(xacWuPushNodes(alTail(alAt(nd, 1)), env, alWrap((qq - 1)), rest), src, info, ws)
			} else {
				return xacWuWalk(xacWuPushNodes(alAt(nd, 1), env, qq, rest), src, info, ws)
			}
		} else {
			r := xacWuStepList(nd, src, env, info, rest, ws)
			return xacWuWalk(alAt(r, 0), src, info, alAt(r, 1))
		}
	}
}

// Run `--warn=unreachable` analysis directly on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
// !caps: !try
func xacWarnAnalyzeUnreachable(src string) [][]any {
	pr := xaTry(
		func() any {
			return xaStdParseLisp(src)
		},
	)
	if (!(alEq(alAt(pr, 0), alSym("ok")))) {
		return nil
	} else {
		rtops := alAt(pr, 1)
		stops := xacWuParseLoop(src, 0, alLen(src), 1, 0, nil, nil)
		verified := func() any { if ((stops == nil) || (!(alLen(stops) == alLen(rtops)))) { return nil }; return xacWuFilterParity(stops, rtops, nil) }()
		if (verified == nil) {
			return nil
		} else {
			info := xacWuCollectTopInfo(stops, map[any]any{}, nil, map[any]any{})
			return xacWuWalk(xacWuPushNodes(verified, map[any]any{}, 0, nil), src, info, nil)
		}
	}
}

// Extract declared lowercased field type names (`""` when untyped or non-atomic) from variant field specs `fs`.
// local
func xacWneFieldTypes(fs [][]any, acc []string) []string {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		ft := func() any { if (alEq(alAt(f, 0), alSym("list")) && pairp(alAt(f, 1)) && pairp(alTail(alAt(f, 1)))) { return xacWuSymLow(nth(1, alAt(f, 1))) }; return "" }()
		return xacWneFieldTypes(alTail(fs), alCons(ft, acc))
	}
}

// Extract constructor descriptors `(vec low-name orig-name arity ftypes)` from `(data TypeName (Ctor ...) ...)`,
// skipping `:keyword` option pairs (e.g. `:derive (...)`).
// local
func xacWneDataCtors(vs [][]any, acc [][]any) [][]any {
	if (vs == nil) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		k := alAt(v, 0)
		if ((alEq(k, alSym("sym")) || alEq(k, alSym("bsym"))) &&
			(alLen(alAt(v, 1)) > 0) &&
			(alAt(alAt(v, 1), 0) == 58)) {
			return xacWneDataCtors(
				func() any { if pairp(alTail(vs)) { return alTail(alTail(vs)) }; return nil }(),
				acc,
			)
		} else if (alEq(k, alSym("list")) &&
			pairp(alAt(v, 1)) &&
			(alEq(alAt(alHead(alAt(v, 1)), 0), alSym("sym")) ||
				alEq(alAt(alHead(alAt(v, 1)), 0), alSym("bsym"))) &&
			(alLen(alAt(alHead(alAt(v, 1)), 1)) > 0) &&
			(alAt(alAt(alHead(alAt(v, 1)), 1), 0) == 58)) {
			return xacWneDataCtors(alTail(vs), acc)
		} else if (alEq(k, alSym("sym")) || alEq(k, alSym("bsym"))) {
			orig := alAt(v, 1)
			return xacWneDataCtors(
				alTail(vs),
				func() any { if (alLen(orig) > 0) { return alCons([]any{stringDowncase(orig), orig, 0, nil}, acc) }; return acc }(),
			)
		} else if (alEq(k, alSym("list")) &&
			pairp(alAt(v, 1)) &&
			(alEq(alAt(alHead(alAt(v, 1)), 0), alSym("sym")) ||
				alEq(alAt(alHead(alAt(v, 1)), 0), alSym("bsym")))) {
			elems := alAt(v, 1)
			orig := alAt(alHead(elems), 1)
			ar := alLen(alTail(elems))
			fts := xacWneFieldTypes(alTail(elems), nil)
			return xacWneDataCtors(
				alTail(vs),
				func() any { if (alLen(orig) > 0) { return alCons([]any{stringDowncase(orig), orig, ar, fts}, acc) }; return acc }(),
			)
		} else {
			return xacWneDataCtors(alTail(vs), acc)
		}
	}
}

// Register lowercased constructor names from `ctors` for `tlow` into `ctor-adt` (marking collisions as `""`).
// local
func xacWneRegCtors(ctors [][]any, tlow string, m map[any]any) map[any]any {
	if (ctors == nil) {
		return m
	} else {
		c := alAt(alHead(ctors), 0)
		prev := alGet(m, c)
		val := func() any {
			if (prev == nil) {
				return tlow
			} else if alEqual(prev, tlow) {
				return tlow
			} else {
				return ""
			}
		}()
		return xacWneRegCtors(alTail(ctors), tlow, alPut(m, c, val))
	}
}

// Explicit-stack collector over top-level and `(module ...)` forms building `(cons adt-m c2a)` in O(1) call stack.
// local
func xacWneCollectAdtsStk(forms [][]any, stk [][][]any, adtM map[any]any, c2a map[any]any) struct{ Head map[any]any; Tail map[any]any } {
	if (forms == nil) {
		if (stk == nil) {
			return struct{ Head map[any]any; Tail map[any]any }{Head: adtM, Tail: c2a}
		} else {
			return xacWneCollectAdtsStk(alHead(stk), alTail(stk), adtM, c2a)
		}
	} else {
		nd := alHead(forms)
		rem := alTail(forms)
		h := xacWuHead(nd)
		if (alEqual(h, "module") && alEq(alAt(nd, 0), alSym("list")) && pairp(alTail(alAt(nd, 1)))) {
			return xacWneCollectAdtsStk(
				alTail(alTail(alAt(nd, 1))),
				func() any { if (rem == nil) { return stk }; return alCons(rem, stk) }(),
				adtM,
				c2a,
			)
		} else if (alEqual(h, "data") &&
			alEq(alAt(nd, 0), alSym("list")) &&
			pairp(alTail(alAt(nd, 1))) &&
			pairp(alTail(alTail(alAt(nd, 1))))) {
			tnNd := nth(1, alAt(nd, 1))
			orig := func() any {
				if (alEq(alAt(tnNd, 0), alSym("sym")) || alEq(alAt(tnNd, 0), alSym("bsym"))) {
					return alAt(tnNd, 1)
				} else if (alEq(alAt(tnNd, 0), alSym("list")) &&
					pairp(alAt(tnNd, 1)) &&
					(alEq(alAt(alHead(alAt(tnNd, 1)), 0), alSym("sym")) ||
						alEq(alAt(alHead(alAt(tnNd, 1)), 0), alSym("bsym")))) {
					return alAt(alHead(alAt(tnNd, 1)), 1)
				} else {
					return ""
				}
			}()
			tlow := stringDowncase(orig)
			ctors := xacWneDataCtors(alTail(alTail(alAt(nd, 1))), nil)
			if ((alLen(tlow) > 0) && pairp(ctors)) {
				dup := alHas(adtM, tlow)
				return xacWneCollectAdtsStk(
					rem,
					stk,
					alPut(adtM, tlow, func() any { if alTruthy(dup) { return nil }; return []any{orig, ctors} }()),
					xacWneRegCtors(ctors, func() any { if alTruthy(dup) { return "" }; return tlow }(), c2a),
				)
			} else {
				return xacWneCollectAdtsStk(rem, stk, adtM, c2a)
			}
		} else {
			return xacWneCollectAdtsStk(rem, stk, adtM, c2a)
		}
	}
}

// Collect `(cons adt-m c2a)` from top-level `(data ...)` forms (descending into `(module ...)` bodies);
// `adt-m` maps lowercased type name -> `(vec orig-tname ctors)` (or `nil` on cross-module duplicate).
// local
func xacWneCollectAdts(forms [][]any, adtM map[any]any, c2a map[any]any) struct{ Head map[any]any; Tail map[any]any } {
	return xacWneCollectAdtsStk(forms, nil, adtM, c2a)
}

// True when match arm `elems` carries a `:when` guard keyword (case-insensitive) at position 1.
// local
func xacWneGuardedP(elems [][]any) bool {
	return (pairp(alTail(elems)) && alEqual(xacWuSymLow(nth(1, elems)), ":when"))
}

// True when spanned pattern `pat` is an irrefutable wildcard or variable binder (not a literal, keyword, bool, or ADT ctor).
// local
func xacWneIrrefutP(pat []any, c2a map[any]any) bool {
	pk := alAt(pat, 0)
	if (!(alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym")))) {
		return nil
	} else {
		nm := stringDowncase(alAt(pat, 1))
		if (alEqual(nm, "_") || alEqual(nm, "else") || alEqual(nm, "otherwise")) {
			return true
		} else if (!(alGet(c2a, nm) == nil)) {
			return nil
		} else if (alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alEqual(nm, "true") ||
			alEqual(nm, "false") ||
			((alLen(nm) > 0) && (alAt(nm, 0) == 58))) {
			return nil
		} else {
			return true
		}
	}
}

// True when every subpattern in `ps` is irrefutable.
// local
func xacWneAllIrrefutP(ps [][]any, c2a map[any]any) bool {
	if (ps == nil) {
		return true
	} else if alTruthy(xacWneIrrefutP(alHead(ps), c2a)) {
		return xacWneAllIrrefutP(alTail(ps), c2a)
	} else {
		return nil
	}
}

// Prepend a field-pattern row `row` onto constructor `cn`'s row list in `rows-m`.
// local
func xacWneAddRow(rowsM map[any]any, cn string, row [][]any) map[any]any {
	return alNarrow[map[any]any](alPut(rowsM, cn, alCons(row, alMapGetOr(rowsM, cn, nil))))
}

// Fold pattern worklist `pats` (expanding `(or ...)` case-insensitively) into `(vec wild refs seen rows-m)`.
// When `guarded` is true, only `refs` is updated so guarded arms identify the ADT without claiming coverage.
// local
func xacWneScanPats(pats [][]any, c2a map[any]any, guarded bool, wild bool, refs map[any]any, seen map[any]any, rowsM map[any]any) []any {
	if ((pats == nil) || ((!alTruthy(guarded)) && alTruthy(wild))) {
		return []any{wild, refs, seen, rowsM}
	} else {
		pat := alHead(pats)
		pk := alAt(pat, 0)
		if (alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym"))) {
			nm := stringDowncase(alAt(pat, 1))
			if (alEqual(nm, "_") || alEqual(nm, "else") || alEqual(nm, "otherwise")) {
				return xacWneScanPats(
					alTail(pats),
					c2a,
					guarded,
					func() any { if alTruthy(guarded) { return wild }; return true }(),
					refs,
					seen,
					rowsM,
				)
			} else if (!(alGet(c2a, nm) == nil)) {
				return xacWneScanPats(
					alTail(pats),
					c2a,
					guarded,
					wild,
					alPut(refs, nm, true),
					func() any { if alTruthy(guarded) { return seen }; return alPut(seen, nm, true) }(),
					rowsM,
				)
			} else if (alEqual(nm, "nil") ||
				alEqual(nm, "t") ||
				alEqual(nm, "true") ||
				alEqual(nm, "false") ||
				((alLen(nm) > 0) && (alAt(nm, 0) == 58))) {
				return xacWneScanPats(alTail(pats), c2a, guarded, wild, refs, seen, rowsM)
			} else {
				return xacWneScanPats(
					alTail(pats),
					c2a,
					guarded,
					func() any { if alTruthy(guarded) { return wild }; return true }(),
					refs,
					seen,
					rowsM,
				)
			}
		} else if (alEq(pk, alSym("list")) &&
			pairp(alAt(pat, 1)) &&
			(alEq(alAt(alHead(alAt(pat, 1)), 0), alSym("sym")) ||
				alEq(alAt(alHead(alAt(pat, 1)), 0), alSym("bsym")))) {
			elems := alAt(pat, 1)
			cn := stringDowncase(alAt(alHead(elems), 1))
			fargs := alTail(elems)
			if alEqual(cn, "or") {
				return xacWneScanPats(append(fargs, alTail(pats)), c2a, guarded, wild, refs, seen, rowsM)
			} else if (!(alGet(c2a, cn) == nil)) {
				refs1 := alPut(refs, cn, true)
				irref := alAnd((!alTruthy(guarded)), func() any { return xacWneAllIrrefutP(fargs, c2a) })
				seen1 := func() any { if alTruthy(irref) { return alPut(seen, cn, true) }; return seen }()
				rows1 := func() any { if (alTruthy(guarded) || alTruthy(irref)) { return rowsM }; return xacWneAddRow(rowsM, cn, fargs) }()
				return xacWneScanPats(alTail(pats), c2a, guarded, wild, refs1, seen1, rows1)
			} else {
				return xacWneScanPats(alTail(pats), c2a, guarded, wild, refs, seen, rowsM)
			}
		} else {
			return xacWneScanPats(alTail(pats), c2a, guarded, wild, refs, seen, rowsM)
		}
	}
}

// True when spanned top-level arm pattern `pat` is bare `t` (an ADT match catch-all wildcard in Alien).
// local
func xacWneTopTP(pat []any) bool {
	return ((alEq(alAt(pat, 0), alSym("sym")) || alEq(alAt(pat, 0), alSym("bsym"))) &&
		alEqual(stringDowncase(alAt(pat, 1)), "t"))
}

// Scan match arms `(pat [:when g] body...)` returning `(vec has-catchall refs seen rows-m)`.
// local
func xacWneScanArms(arms [][]any, c2a map[any]any, wild bool, refs map[any]any, seen map[any]any, rowsM map[any]any) []any {
	if ((arms == nil) || alTruthy(wild)) {
		return []any{wild, refs, seen, rowsM}
	} else {
		arm := alHead(arms)
		if ((!(alEq(alAt(arm, 0), alSym("list")))) || (alAt(arm, 1) == nil)) {
			return xacWneScanArms(alTail(arms), c2a, wild, refs, seen, rowsM)
		} else {
			elems := alAt(arm, 1)
			guarded := xacWneGuardedP(elems)
			pat0 := alHead(elems)
			if ((!alTruthy(guarded)) && alTruthy(xacWneTopTP(pat0))) {
				return []any{true, refs, seen, rowsM}
			} else {
				st := xacWneScanPats([]any{pat0}, c2a, guarded, wild, refs, seen, rowsM)
				return xacWneScanArms(alTail(arms), c2a, alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3))
			}
		}
	}
}

// Return element at 0-based index `idx` of pattern row `row`, or nil.
// local
func xacWneRowAt(row [][]any, idx int64) any {
	if (row == nil) {
		return nil
	} else if (idx == 0) {
		return alHead(row)
	} else {
		return xacWneRowAt(alTail(row), alWrap((idx - 1)))
	}
}

// Find the first column index in `row` holding a refutable pattern, or -1 if all irrefutable.
// local
func xacWneRowRefutCol(row [][]any, c2a map[any]any, idx int64) int64 {
	if (row == nil) {
		return -1
	} else if (!(alTruthy(xacWneIrrefutP(alHead(row), c2a)))) {
		return idx
	} else {
		return xacWneRowRefutCol(alTail(row), c2a, alWrap((idx + 1)))
	}
}

// True when any row in `rows` has all irrefutable patterns.
// local
func xacWneAnyWildRowP(rows [][][]any, c2a map[any]any) bool {
	if (rows == nil) {
		return nil
	} else if alTruthy(xacWneAllIrrefutP(alHead(rows), c2a)) {
		return true
	} else {
		return xacWneAnyWildRowP(alTail(rows), c2a)
	}
}

// Find the smallest column index across `rows` holding a refutable pattern, or -1.
// local
func xacWneFirstRefutCol(rows [][][]any, c2a map[any]any, best int64) int64 {
	if (rows == nil) {
		return best
	} else {
		c := xacWneRowRefutCol(alHead(rows), c2a, 0)
		return xacWneFirstRefutCol(
			alTail(rows),
			c2a,
			func() any { if ((c >= 0) && ((best < 0) || (c < best))) { return c }; return best }(),
		)
	}
}

// Inspect pattern `p` (expanding `(or ...)`) to update `(vec adt-name has-bool has-other)` for column classification.
// local
func xacWnePatColInfo(ps [][]any, c2a map[any]any, adt string, hbool bool, hoth bool) []any {
	if ((ps == nil) || alTruthy(hoth)) {
		return []any{adt, hbool, hoth}
	} else {
		p := alHead(ps)
		pk := alAt(p, 0)
		if alTruthy(xacWneIrrefutP(p, c2a)) {
			return xacWnePatColInfo(alTail(ps), c2a, adt, hbool, hoth)
		} else if (alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym"))) {
			nm := stringDowncase(alAt(p, 1))
			if (alEqual(nm, "t") || alEqual(nm, "true") || alEqual(nm, "nil") || alEqual(nm, "false")) {
				return xacWnePatColInfo(alTail(ps), c2a, adt, true, hoth)
			} else if (!(alGet(c2a, nm) == nil)) {
				tn := alMapGetOr(c2a, nm, "")
				if (alEqual(tn, "") || ((!(alEqual(adt, ""))) && (!(alEqual(adt, tn))))) {
					return []any{"", hbool, true}
				} else {
					return xacWnePatColInfo(alTail(ps), c2a, tn, hbool, hoth)
				}
			} else {
				return []any{"", hbool, true}
			}
		} else if (alEq(pk, alSym("list")) &&
			pairp(alAt(p, 1)) &&
			(alEq(alAt(alHead(alAt(p, 1)), 0), alSym("sym")) ||
				alEq(alAt(alHead(alAt(p, 1)), 0), alSym("bsym")))) {
			cn := stringDowncase(alAt(alHead(alAt(p, 1)), 1))
			if alEqual(cn, "or") {
				return xacWnePatColInfo(append(alTail(alAt(p, 1)), alTail(ps)), c2a, adt, hbool, hoth)
			} else if (!(alGet(c2a, cn) == nil)) {
				tn := alMapGetOr(c2a, cn, "")
				if (alEqual(tn, "") || ((!(alEqual(adt, ""))) && (!(alEqual(adt, tn))))) {
					return []any{"", hbool, true}
				} else {
					return xacWnePatColInfo(alTail(ps), c2a, tn, hbool, hoth)
				}
			} else {
				return []any{"", hbool, true}
			}
		} else {
			return []any{"", hbool, true}
		}
	}
}

// Classify column `col` across all `rows` as `(vec adt-name has-bool has-other)`.
// local
func xacWneColInfo(rows [][][]any, col int64, c2a map[any]any, adt string, hbool bool, hoth bool) []any {
	if ((rows == nil) || alTruthy(hoth)) {
		return []any{adt, hbool, hoth}
	} else {
		p := xacWneRowAt(alHead(rows), col)
		if (p == nil) {
			return xacWneColInfo(alTail(rows), col, c2a, adt, hbool, hoth)
		} else {
			st := xacWnePatColInfo([]any{p}, c2a, adt, hbool, hoth)
			return xacWneColInfo(alTail(rows), col, c2a, alAt(st, 0), alAt(st, 1), alAt(st, 2))
		}
	}
}

// Build `n` synthetic wildcard pattern nodes.
// local
func xacWneWildN(n int64, acc [][]any) [][]any {
	if (n <= 0) {
		return acc
	} else {
		return xacWneWildN(alWrap((n - 1)), alCons([]any{alSym("sym"), "_", 0, 0, 0, 0}, acc))
	}
}

// Replace column `col` in `row` with replacement pattern list `rep`.
// local
func xacWneSpliceCol(row [][]any, col int64, rep [][]any, acc [][]any) [][]any {
	if (row == nil) {
		return reverse(acc)
	} else if (col == 0) {
		return append(reverse(acc), append(rep, alTail(row)))
	} else {
		return xacWneSpliceCol(alTail(row), alWrap((col - 1)), rep, alCons(alHead(row), acc))
	}
}

// Collect subpattern lists matching constructor `(clow, arity)` from pattern worklist `ps` (expanding `(or ...)`),
// deduplicating 0-arity matches and returning `'overflow` if expansion exceeds `cap` to prevent exponential DoS.
// local
func xacWneMatchCtorPats(ps [][]any, clow string, arity int64, c2a map[any]any, cap_2 int64, cnt int64, acc [][][]any) any {
	if (cnt > cap_2) {
		return alSym("overflow")
	} else if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pk := alAt(p, 0)
		if alTruthy(xacWneIrrefutP(p, c2a)) {
			if ((arity == 0) && pairp(acc)) {
				return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, cnt, acc)
			} else {
				return xacWneMatchCtorPats(
					alTail(ps),
					clow,
					arity,
					c2a,
					cap_2,
					alWrap((cnt + 1)),
					alCons(xacWneWildN(arity, nil), acc),
				)
			}
		} else if (alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym"))) {
			nm := stringDowncase(alAt(p, 1))
			if (alEqual(nm, clow) && (arity == 0)) {
				if pairp(acc) {
					return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, cnt, acc)
				} else {
					return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, alWrap((cnt + 1)), alCons(nil, acc))
				}
			} else {
				return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, cnt, acc)
			}
		} else if (alEq(pk, alSym("list")) &&
			pairp(alAt(p, 1)) &&
			(alEq(alAt(alHead(alAt(p, 1)), 0), alSym("sym")) ||
				alEq(alAt(alHead(alAt(p, 1)), 0), alSym("bsym")))) {
			elems := alAt(p, 1)
			cn := stringDowncase(alAt(alHead(elems), 1))
			fargs := alTail(elems)
			if alEqual(cn, "or") {
				return xacWneMatchCtorPats(append(fargs, alTail(ps)), clow, arity, c2a, cap_2, cnt, acc)
			} else if (alEqual(cn, clow) && (alLen(fargs) == arity)) {
				if ((arity == 0) && pairp(acc)) {
					return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, cnt, acc)
				} else {
					return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, alWrap((cnt + 1)), alCons(fargs, acc))
				}
			} else {
				return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, cnt, acc)
			}
		} else {
			return xacWneMatchCtorPats(alTail(ps), clow, arity, c2a, cap_2, cnt, acc)
		}
	}
}

// Append spliced rows for each replacement subpattern list in `reps`, tracking row count against `cap`.
// local
func xacWnePushSpliced(row [][]any, col int64, reps [][][]any, cap_2 int64, cnt int64, acc [][][]any) any {
	if (cnt > cap_2) {
		return alSym("overflow")
	} else if (reps == nil) {
		return alCons(cnt, acc)
	} else {
		return xacWnePushSpliced(
			row,
			col,
			alTail(reps),
			cap_2,
			alWrap((cnt + 1)),
			alCons(xacWneSpliceCol(row, col, alHead(reps), nil), acc),
		)
	}
}

// Specialize pattern matrix `rows` on column `col` for ADT constructor `(clow, arity)`, returning `'overflow` past `cap` rows.
// local
func xacWneSpecCtor(rows [][][]any, col int64, clow string, arity int64, c2a map[any]any, cap_2 int64, cnt int64, acc [][][]any) any {
	if (cnt > cap_2) {
		return alSym("overflow")
	} else if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		p := xacWneRowAt(row, col)
		reps := func() any { if (p == nil) { return nil }; return xacWneMatchCtorPats([]any{p}, clow, arity, c2a, cap_2, 0, nil) }()
		if alEq(reps, alSym("overflow")) {
			return alSym("overflow")
		} else {
			pr := xacWnePushSpliced(row, col, reps, cap_2, cnt, acc)
			if alEq(pr, alSym("overflow")) {
				return alSym("overflow")
			} else {
				return xacWneSpecCtor(alTail(rows), col, clow, arity, c2a, cap_2, alHead(pr), alTail(pr))
			}
		}
	}
}

// True when pattern worklist `ps` (expanding `(or ...)`) matches boolean value `want-t`.
// local
func xacWneMatchBoolP(ps [][]any, wantT bool, c2a map[any]any) bool {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pk := alAt(p, 0)
		if alTruthy(xacWneIrrefutP(p, c2a)) {
			return true
		} else if (alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym"))) {
			nm := stringDowncase(alAt(p, 1))
			if alTruthy(func() any { if alTruthy(wantT) { return (alEqual(nm, "t") || alEqual(nm, "true")) }; return (alEqual(nm, "nil") || alEqual(nm, "false")) }()) {
				return true
			} else {
				return xacWneMatchBoolP(alTail(ps), wantT, c2a)
			}
		} else if (alEq(pk, alSym("list")) && pairp(alAt(p, 1)) && alEqual(xacWuSymLow(alHead(alAt(p, 1))), "or")) {
			return xacWneMatchBoolP(append(alTail(alAt(p, 1)), alTail(ps)), wantT, c2a)
		} else {
			return xacWneMatchBoolP(alTail(ps), wantT, c2a)
		}
	}
}

// Specialize pattern matrix `rows` on column `col` for boolean `want-t`, returning `'overflow` past `cap` rows.
// local
func xacWneSpecBool(rows [][][]any, col int64, wantT bool, c2a map[any]any, cap_2 int64, cnt int64, acc [][][]any) any {
	if (cnt > cap_2) {
		return alSym("overflow")
	} else if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		p := xacWneRowAt(row, col)
		if ((!(p == nil)) && alTruthy(xacWneMatchBoolP([]any{p}, wantT, c2a))) {
			return xacWneSpecBool(
				alTail(rows),
				col,
				wantT,
				c2a,
				cap_2,
				alWrap((cnt + 1)),
				alCons(xacWneSpliceCol(row, col, nil, nil), acc),
			)
		} else {
			return xacWneSpecBool(alTail(rows), col, wantT, c2a, cap_2, cnt, acc)
		}
	}
}

// Return string element at 0-based index `idx` of `xs`, or "".
// local
func xacWneStrAt(xs []string, idx int64) string {
	if (xs == nil) {
		return ""
	} else if (idx == 0) {
		return alHead(xs)
	} else {
		return xacWneStrAt(alTail(xs), alWrap((idx - 1)))
	}
}

// Replace column `col` in field-type list `fts` with replacement type list `rep`.
// local
func xacWneSpliceFts(fts []string, col int64, rep []string, acc []string) []string {
	if (fts == nil) {
		return reverse(acc)
	} else if (col == 0) {
		return append(reverse(acc), append(rep, alTail(fts)))
	} else {
		return xacWneSpliceFts(alTail(fts), alWrap((col - 1)), rep, alCons(alHead(fts), acc))
	}
}

// Check whether all ADT constructors `ctors` are exhausted by `rows` at column `col`, threading work `fuel`.
// local
func xacWneCtorsExhaustP(ctors [][]any, rows [][][]any, fts []string, col int64, adtM map[any]any, c2a map[any]any, depth int64, fuel int64) struct{ Head bool; Tail int64 } {
	if (ctors == nil) {
		return struct{ Head bool; Tail int64 }{Head: true, Tail: fuel}
	} else if (fuel <= 0) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: 0}
	} else {
		cd := alHead(ctors)
		spec := xacWneSpecCtor(rows, col, alAt(cd, 0), alAt(cd, 2), c2a, 256, 0, nil)
		if (alEq(spec, alSym("overflow")) || (!pairp(spec))) {
			return struct{ Head bool; Tail int64 }{Head: nil, Tail: alWrap((fuel - 1))}
		} else {
			fts1 := xacWneSpliceFts(fts, col, alAt(cd, 3), nil)
			r1 := xacWneRowsExhaustP(spec, fts1, adtM, c2a, alWrap((depth - 1)), alWrap((fuel - 1)))
			if (!alTruthy(alHead(r1))) {
				return r1
			} else {
				return xacWneCtorsExhaustP(alTail(ctors), rows, fts, col, adtM, c2a, depth, alTail(r1))
			}
		}
	}
}

// Bounded Maranget matrix exhaustiveness check over unguarded refutable field-pattern rows for one variant,
// returning `(cons exhausted-p rem-fuel)` capped at 256 rows/step and bounded total work `fuel`.
// local
func xacWneRowsExhaustP(rows [][][]any, fts []string, adtM map[any]any, c2a map[any]any, depth int64, fuel int64) struct{ Head bool; Tail int64 } {
	if (rows == nil) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: fuel}
	} else if alTruthy(xacWneAnyWildRowP(rows, c2a)) {
		return struct{ Head bool; Tail int64 }{Head: true, Tail: fuel}
	} else if ((depth <= 0) || (fuel <= 0)) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: 0}
	} else {
		col := xacWneFirstRefutCol(rows, c2a, -1)
		if (col < 0) {
			return struct{ Head bool; Tail int64 }{Head: true, Tail: fuel}
		} else {
			ci := xacWneColInfo(rows, col, c2a, "", nil, nil)
			adt := alAt(ci, 0)
			hbool := alAt(ci, 1)
			hoth := alAt(ci, 2)
			ft := xacWneStrAt(fts, col)
			if alTruthy(hoth) {
				return struct{ Head bool; Tail int64 }{Head: nil, Tail: alWrap((fuel - 1))}
			} else if ((!(alEqual(adt, ""))) && (!alTruthy(hbool)) && alEqual(ft, adt)) {
				rec := alMapGetOr(adtM, adt, nil)
				if (rec == nil) {
					return struct{ Head bool; Tail int64 }{Head: nil, Tail: alWrap((fuel - 1))}
				} else {
					return xacWneCtorsExhaustP(alAt(rec, 1), rows, fts, col, adtM, c2a, depth, alWrap((fuel - 1)))
				}
			} else if (alTruthy(hbool) && alEqual(adt, "") && alEqual(ft, "bool")) {
				fts1 := xacWneSpliceFts(fts, col, nil, nil)
				st := xacWneSpecBool(rows, col, true, c2a, 256, 0, nil)
				if alEq(st, alSym("overflow")) {
					return struct{ Head bool; Tail int64 }{Head: nil, Tail: 0}
				} else {
					r1 := xacWneRowsExhaustP(st, fts1, adtM, c2a, alWrap((depth - 1)), alWrap((fuel - 1)))
					if (!alTruthy(alHead(r1))) {
						return r1
					} else {
						sf := xacWneSpecBool(rows, col, nil, c2a, 256, 0, nil)
						if alEq(sf, alSym("overflow")) {
							return struct{ Head bool; Tail int64 }{Head: nil, Tail: 0}
						} else {
							return xacWneRowsExhaustP(sf, fts1, adtM, c2a, alWrap((depth - 1)), alTail(r1))
						}
					}
				}
			} else {
				return struct{ Head bool; Tail int64 }{Head: nil, Tail: alWrap((fuel - 1))}
			}
		}
	}
}

// Resolve referenced constructor keys to a single unambiguous lowercased ADT type name, or "".
// local
func xacWneMatchAdt(ks []string, c2a map[any]any, cur string) string {
	if (ks == nil) {
		return cur
	} else {
		tn := alMapGetOr(c2a, alHead(ks), "")
		if alEqual(tn, "") {
			return ""
		} else if alEqual(cur, "") {
			return xacWneMatchAdt(alTail(ks), c2a, tn)
		} else if alEqual(cur, tn) {
			return xacWneMatchAdt(alTail(ks), c2a, cur)
		} else {
			return ""
		}
	}
}

// Filter ADT constructor descriptors `ctors` keeping original names of variants not exhausted by `seen` or `rows-m`.
// local
func xacWneMissing(ctors [][]any, seen map[any]any, rowsM map[any]any, adtM map[any]any, c2a map[any]any, acc []string) []string {
	if (ctors == nil) {
		return reverse(acc)
	} else {
		cd := alHead(ctors)
		clow := alAt(cd, 0)
		orig := alAt(cd, 1)
		cov := alOr(
			(!(alGet(seen, clow) == nil)),
			func() any {
				return func() any {
					rs := alMapGetOr(rowsM, clow, nil)
					return alAnd(
						pairp(rs),
						func() any {
							return alHead(xacWneRowsExhaustP(rs, alAt(cd, 3), adtM, c2a, 8, 1024))
						},
					)
				}()
			},
		)
		return xacWneMissing(
			alTail(ctors),
			seen,
			rowsM,
			adtM,
			c2a,
			func() any { if alTruthy(cov) { return acc }; return alCons(orig, acc) }(),
		)
	}
}

// Push executable bodies of `(case scrut ((d1 ...) body...) ...)` onto the non-exhaustive walk stack without datum lists.
// local
func xacWnePushCase(cls [][]any, stk [][]any) [][]any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (alEq(alAt(cl, 0), alSym("list")) && pairp(alAt(cl, 1))) {
			return xacWnePushCase(alTail(cls), append(alTail(alAt(cl, 1)), stk))
		} else {
			return xacWnePushCase(alTail(cls), stk)
		}
	}
}

// Walk spanned AST stack checking `(match ...)` forms for non-exhaustive ADT coverage (skipping quoted/decl/case datum bodies).
// local
func xacWneWalk(stk [][]any, adtM map[any]any, c2a map[any]any, ws [][]any) [][]any {
	if (stk == nil) {
		return reverse(ws)
	} else {
		nd := alHead(stk)
		rest := alTail(stk)
		k := alAt(nd, 0)
		if (!(alEq(k, alSym("list")))) {
			return xacWneWalk(rest, adtM, c2a, ws)
		} else {
			elems := alAt(nd, 1)
			h := xacWuHead(nd)
			if (alEqual(h, "quote") ||
				alEqual(h, "quasiquote") ||
				alEqual(h, "defmacro") ||
				alEqual(h, "type") ||
				alEqual(h, "struct") ||
				alEqual(h, "defstruct") ||
				alEqual(h, "data") ||
				alEqual(h, "newtype") ||
				alEqual(h, "trait") ||
				alEqual(h, "import") ||
				alEqual(h, "export") ||
				alEqual(h, "extern-c") ||
				alEqual(h, "export-c")) {
				return xacWneWalk(rest, adtM, c2a, ws)
			} else if (alEqual(h, "case") && pairp(alTail(elems))) {
				return xacWneWalk(
					alCons(alHead(alTail(elems)), xacWnePushCase(alTail(alTail(elems)), rest)),
					adtM,
					c2a,
					ws,
				)
			} else {
				ws1 := func() any {
					if (alEqual(h, "match") && pairp(alTail(elems)) && pairp(alTail(alTail(elems)))) {
						sr := xacWneScanArms(alTail(alTail(elems)), c2a, nil, map[any]any{}, map[any]any{}, map[any]any{})
						tlow := func() any { if alTruthy(alAt(sr, 0)) { return "" }; return xacWneMatchAdt(mapKeys(alAt(sr, 1)), c2a, "") }()
						rec := func() any { if alEqual(tlow, "") { return nil }; return alMapGetOr(adtM, tlow, nil) }()
						miss := func() any { if (rec == nil) { return nil }; return xacWneMissing(alAt(rec, 1), alAt(sr, 2), alAt(sr, 3), adtM, c2a, nil) }()
						if pairp(miss) {
							return alCons([]any{
								"non-exhaustive",
								alAt(rec, 0),
								alCat("non-exhaustive match on ", alAt(rec, 0), ": missing ", stringJoin(miss, ", ")),
								alAt(nd, 2),
								alAt(nd, 3),
							}, ws)
						} else {
							return ws
						}
					} else {
						return ws
					}
				}()
				return xacWneWalk(append(elems, rest), adtM, c2a, ws1)
			}
		}
	}
}

// Run `--warn=non-exhaustive` static ADT match exhaustiveness check on user source `src`.
// !caps: !try
func xacWarnAnalyzeNonExhaustive(src string) [][]any {
	pr := xaTry(
		func() any {
			return xaStdParseLisp(src)
		},
	)
	if (!(alEq(alAt(pr, 0), alSym("ok")))) {
		return nil
	} else {
		rtops := alAt(pr, 1)
		stops := xacWuParseLoop(src, 0, alLen(src), 1, 0, nil, nil)
		verified := func() any { if ((stops == nil) || (!(alLen(stops) == alLen(rtops)))) { return nil }; return xacWuFilterParity(stops, rtops, nil) }()
		if (verified == nil) {
			return nil
		} else {
			adts := xacWneCollectAdts(verified, map[any]any{}, map[any]any{})
			if (alLen(alHead(adts)) == 0) {
				return nil
			} else {
				return xacWneWalk(verified, alHead(adts), alTail(adts), nil)
			}
		}
	}
}

// Check parameter list `ps` of function `fname` for untyped or explicit `any` parameters (case-insensitive).
// local
func xacWiaParams(ps [][]any, fname string, ws [][]any) [][]any {
	if (ps == nil) {
		return ws
	} else {
		p := alHead(ps)
		pk := alAt(p, 0)
		if (alEq(pk, alSym("sym")) || alEq(pk, alSym("bsym"))) {
			nm := alAt(p, 1)
			low := stringDowncase(nm)
			if (alEqual(low, "&rest") ||
				alEqual(low, "&optional") ||
				alEqual(low, "&key") ||
				alEqual(low, "&body") ||
				((alLen(nm) > 0) && (alAt(nm, 0) == 95))) {
				return xacWiaParams(alTail(ps), fname, ws)
			} else {
				return xacWiaParams(
					alTail(ps),
					fname,
					alCons([]any{
						"implicit-any",
						nm,
						alCat("parameter '", nm, "' in '", fname, "' has implicit any type"),
						alAt(p, 2),
						alAt(p, 3),
					}, ws),
				)
			}
		} else if (alEq(pk, alSym("list")) &&
			pairp(alAt(p, 1)) &&
			pairp(alTail(alAt(p, 1))) &&
			(alEq(alAt(alHead(alAt(p, 1)), 0), alSym("sym")) ||
				alEq(alAt(alHead(alAt(p, 1)), 0), alSym("bsym")))) {
			nm := alAt(alHead(alAt(p, 1)), 1)
			ty := nth(1, alAt(p, 1))
			isAny := alEqual(xacWuSymLow(ty), "any")
			return xacWiaParams(
				alTail(ps),
				fname,
				func() any {
					if alTruthy(isAny) {
						return alCons([]any{
							"implicit-any",
							nm,
							alCat("parameter '", nm, "' in '", fname, "' has explicit any type"),
							alAt(ty, 2),
							alAt(ty, 3),
						}, ws)
					} else {
						return ws
					}
				}(),
			)
		} else {
			return xacWiaParams(alTail(ps), fname, ws)
		}
	}
}

// Check top-level `def`/`def-` forms (descending into `(module ...)` bodies) for implicit/explicit `any` signatures.
// local
func xacWiaWalk(forms [][]any, ws [][]any) [][]any {
	if (forms == nil) {
		return reverse(ws)
	} else {
		nd := alHead(forms)
		h := xacWuHead(nd)
		if (alEqual(h, "module") && alEq(alAt(nd, 0), alSym("list")) && pairp(alTail(alAt(nd, 1)))) {
			return xacWiaWalk(append(alTail(alTail(alAt(nd, 1))), alTail(forms)), ws)
		} else if ((alEqual(h, "def") || alEqual(h, "def-")) &&
			alEq(alAt(nd, 0), alSym("list")) &&
			pairp(alTail(alAt(nd, 1))) &&
			pairp(alTail(alTail(alAt(nd, 1)))) &&
			pairp(alTail(alTail(alTail(alAt(nd, 1)))))) {
			elems := alAt(nd, 1)
			nmNd := nth(1, elems)
			fname := func() any {
				if (alEq(alAt(nmNd, 0), alSym("sym")) || alEq(alAt(nmNd, 0), alSym("bsym"))) {
					return alAt(nmNd, 1)
				} else if (alEq(alAt(nmNd, 0), alSym("list")) &&
					pairp(alAt(nmNd, 1)) &&
					(alEq(alAt(alHead(alAt(nmNd, 1)), 0), alSym("sym")) ||
						alEq(alAt(alHead(alAt(nmNd, 1)), 0), alSym("bsym")))) {
					return alAt(alHead(alAt(nmNd, 1)), 1)
				} else {
					return ""
				}
			}()
			pNd := nth(2, elems)
			after := alTail(alTail(alTail(elems)))
			if (alEqual(fname, "") || (alAt(fname, 0) == 95) || (!(alEq(alAt(pNd, 0), alSym("list"))))) {
				return xacWiaWalk(alTail(forms), ws)
			} else {
				ws1 := xacWiaParams(alAt(pNd, 1), fname, ws)
				hasArrow := (pairp(after) && pairp(alTail(after)) && alEqual(xacWuSymLow(alHead(after)), "->"))
				retAny := alAnd(hasArrow, func() any { return alEqual(xacWuSymLow(nth(1, after)), "any") })
				ws2 := func() any {
					if (!alTruthy(hasArrow)) {
						return alCons([]any{
							"implicit-any",
							fname,
							alCat("function '", fname, "' omits return type annotation (implicit any)"),
							alAt(nd, 2),
							alAt(nd, 3),
						}, ws1)
					} else if alTruthy(retAny) {
						return alCons([]any{
							"implicit-any",
							fname,
							alCat("function '", fname, "' returns explicit any"),
							alAt(nth(1, after), 2),
							alAt(nth(1, after), 3),
						}, ws1)
					} else {
						return ws1
					}
				}()
				return xacWiaWalk(alTail(forms), ws2)
			}
		} else {
			return xacWiaWalk(alTail(forms), ws)
		}
	}
}

// Run `--warn=implicit-any` static check on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
// !caps: !try
func xacWarnAnalyzeImplicitAny(src string) [][]any {
	pr := xaTry(
		func() any {
			return xaStdParseLisp(src)
		},
	)
	if (!(alEq(alAt(pr, 0), alSym("ok")))) {
		return nil
	} else {
		rtops := alAt(pr, 1)
		stops := xacWuParseLoop(src, 0, alLen(src), 1, 0, nil, nil)
		verified := func() any { if ((stops == nil) || (!(alLen(stops) == alLen(rtops)))) { return nil }; return xacWuFilterParity(stops, rtops, nil) }()
		if (verified == nil) {
			return nil
		} else {
			return xacWiaWalk(verified, nil)
		}
	}
}

