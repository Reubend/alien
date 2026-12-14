// [Alien pure view (go) | 146 fns, 0 structs | 0 effectful]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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

// Rebuild CST item replacing its node while preserving lead-triv & eol-cmt (single-eval).
// macro
func xafItemWithNode(it any, nd any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("it#"), alUnquote(it))), alList(alSym("xaf-mk-item"), alList(alSym("xaf-item-triv"), alSym("it#")), alUnquote(nd), alList(alSym("xaf-item-eol"), alSym("it#")))))
}

// Return (values t (xaf-mk-list-node items trail)) if chg, else (values nil orig).
// macro
func xafRetListIf(chg any, items any, trail any, orig any) any {
	return alQuasiquote(alList(alSym("if"), alUnquote(chg), alList(alSym("values"), alList(alSym("not"), nil), alList(alSym("xaf-mk-list-node"), alUnquote(items), alUnquote(trail))), alList(alSym("values"), nil, alUnquote(orig))))
}

// Eager self-test runner (runs every form without short-circuiting) + unchanged helper.
// macro
func xafAllPass(forms ...any) any {
	if (forms == nil) {
		return alQuasiquote(alList(alSym("not"), nil))
	} else if (alTail(forms) == nil) {
		return alHead(forms)
	} else {
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("ok#"), alUnquote(alHead(forms))), alList(alSym("rest#"), alList(alSym("xaf-all-pass"), alUnquoteSplice(alTail(forms))))), alList(alSym("and"), alSym("ok#"), alSym("rest#"))))
	}
}

// Self-test helper asserting that formatting leaves a source snippet byte-identical.
// macro
func xafStUnchanged(name any, src any, flags any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("s#"), alUnquote(src))), alList(alSym("xaf-st-case"), alUnquote(name), alSym("s#"), alSym("s#"), alUnquote(flags))))
}

// Shared type aliases for common formatter containers and pure higher-order callbacks.
type XafStrList = []string

type XafStrSet = map[string]bool

type XafStrMap = map[string]string

type XafParseRes = struct{ Head bool; Tail any }

type XafPred[A any] = func(A) bool

type XafCmp[A any] = func(A, A) bool

// Classify ASCII whitespace bytes (space, tab, LF, CR) for tokenization.
func xafWsP(cc int64) bool {
	return ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13))
}

// Identify delimiter bytes that terminate plain atoms in the Alien reader grammar.
func xafDelimP(cc int64) bool {
	return (alTruthy(xafWsP(cc)) ||
		(cc == 40) ||
		(cc == 41) ||
		(cc == 59) ||
		(cc == 34) ||
		(cc == 39) ||
		(cc == 44) ||
		(cc == 96))
}

// Tail-recursive accumulator measuring list length without stack growth.
func xafListLenLoop[A any](xs []A, n int64) int64 {
	if (xs == nil) {
		return n
	} else {
		return xafListLenLoop(alTail(xs), alWrap((n + 1)))
	}
}

// Compute proper list length for AST/CST arity and bounds checks.
func xafListLen[A any](xs []A) int64 {
	return xafListLenLoop(xs, 0)
}

// Prepend reversed elements onto a tail list in linear time.
func xafRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xafRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Non-destructively concatenate two lists for trivia and AST item splicing.
func xafAppend[A any](xs []A, ys []A) []A {
	return xafRevAppend(reverse(xs), ys)
}

// Check whether a pure predicate holds for at least one element of a list.
func xafAnyP[A any](xs []A, pred XafPred[A]) bool {
	if (xs == nil) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return true
	} else {
		return xafAnyP(alTail(xs), pred)
	}
}

// Check whether a pure predicate holds for every element of a list.
func xafAllP[A any](xs []A, pred XafPred[A]) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xafAllP(alTail(xs), pred)
	} else {
		return nil
	}
}

// Build an indentation string using 16-, 4-, and 1-space chunks to cut allocations.
func xafSpacesLoop(n int64, acc XafStrList) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else if (n >= 16) {
		return xafSpacesLoop(alWrap((n - 16)), alCons("                ", acc))
	} else if (n >= 4) {
		return xafSpacesLoop(alWrap((n - 4)), alCons("    ", acc))
	} else {
		return xafSpacesLoop(alWrap((n - 1)), alCons(" ", acc))
	}
}

// Produce an indentation prefix of ASCII spaces for emitted lines.
func xafSpaces(n int64) string {
	if (n <= 0) {
		return ""
	} else {
		return xafSpacesLoop(n, nil)
	}
}

// Scan backward from a byte offset to the preceding newline to find its column.
func xafLineColLoop(src string, pos int64, i int64) int64 {
	if (i < 0) {
		return pos
	} else if (alAt(src, i) == 10) {
		return alWrap((pos - alWrap((i + 1))))
	} else {
		return xafLineColLoop(src, pos, alWrap((i - 1)))
	}
}

// Compute the 0-based source column of a token for span-preserving reindentation.
func xafLineCol(src string, pos int64) int64 {
	return xafLineColLoop(src, pos, alWrap((pos - 1)))
}

// Check whether a rendered fragment spans multiple lines to decide inline vs. block layout.
func xafHasNl(s string) bool {
	return (bytesFindByte(s, 0, 10) >= 0)
}

// Strip trailing horizontal whitespace and CR bytes from the end of a comment slice.
func xafTrimRightLoop(s string, i int64) string {
	if (i <= 0) {
		return ""
	} else {
		c := alAt(s, alWrap((i - 1)))
		if ((c == 32) || (c == 9) || (c == 13)) {
			return xafTrimRightLoop(s, alWrap((i - 1)))
		} else {
			return alSub(s, 0, i)
		}
	}
}

// Normalize captured comment text by removing trailing spaces, tabs, and CR.
func xafTrimRight(s string) string {
	return xafTrimRightLoop(s, alLen(s))
}

// Locate the first newline byte in a string, or -1 if single-line.
func xafFirstNlPos(s string) int64 {
	return bytesFindByte(s, 0, 10)
}

// Scanner state shared by every raw-text scanner below; it mirrors the builtin reader's tokenizer (parse-lisp) exactly.
// Mode: nil = at a token start (after whitespace, a delimiter or a closed literal), 1 = inside a plain atom (a `|` there is an
// ordinary byte), 34 = inside "string", 124 = inside |symbol|. Inside a literal a backslash escapes the next byte and only the
// matching unescaped terminator closes it (`;` `(` `"` ... are ordinary bytes there). `esc` = previous byte was an escaping
// backslash.
// Check whether the raw-text scanner is currently inside a string or |symbol| literal.
func xafLitP(m any) any {
	return alAnd(m, func() any { return ((m == 34) || (m == 124)) })
}

// Advance the raw-text scanner mode on one non-literal, non-comment byte.
func xafStepMode(c any) any {
	if (c == 34) {
		return 34
	} else if (c == 124) {
		return 124
	} else if alTruthy(xafDelimP(c)) {
		return nil
	} else {
		return 1
	}
}

// True when s[i] starts the two-byte `,@` reader token before `end`. Like parse-lisp, the scanners consume it whole and
// stay at a token start, so `,@|a b|` opens a |symbol| literal (a lone `@` would instead begin a plain atom).
func xafSpliceAtP(s string, i int64, end int64) bool {
	return ((alAt(s, i) == 44) && (alWrap((i + 1)) < end) && (alAt(s, alWrap((i + 1))) == 64))
}

// True when a `|` at offset `lit` in `s[i..end)` starts a `|symbol|` literal rather than sitting mid-atom.
// local
func xafBarOpensLitP(s string, i int64, lit int64, m any) bool {
	if (lit == i) {
		return (!(alEq(m, 1)))
	} else {
		return (alTruthy(xafDelimP(alAt(s, alWrap((lit - 1))))) ||
			((alWrap((lit - 2)) >= i) &&
				(alAt(s, alWrap((lit - 2))) == 44) &&
				(alAt(s, alWrap((lit - 1))) == 64)))
	}
}

// SIMD-accelerated mode after consuming s[i,end). A `;` outside a literal skips to `\n`; mode 1 never survives `end`.
func xafScanMode(s any, i any, end any, m any, esc any) any {
	if (i >= end) {
		if alEq(m, 1) {
			return nil
		} else {
			return m
		}
	} else if alTruthy(xafLitP(m)) {
		start := func() any { if alTruthy(esc) { return alWrap((i + 1)) }; return i }()
		if (start >= end) {
			return m
		} else {
			ok, nxt, _ := xafSkipLitLoopQ(s, start, end, m, -1, -1)
			if alTruthy(ok) {
				return xafScanMode(s, nxt, end, nil, nil)
			} else {
				return m
			}
		}
	} else {
		q := bytesFindByteIn(s, i, end, 34)
		b := bytesFindByteIn(s, i, end, 124)
		if ((q < 0) && (b < 0)) {
			return nil
		} else {
			lit := func() any {
				if (q < 0) {
					return b
				} else if (b < 0) {
					return q
				} else if (q < b) {
					return q
				} else {
					return b
				}
			}()
			sc := bytesFindByteIn(s, i, lit, 59)
			if (sc >= 0) {
				nl := bytesFindByteIn(s, sc, end, 10)
				if (nl < 0) {
					return nil
				} else {
					return xafScanMode(s, alWrap((nl + 1)), end, nil, nil)
				}
			} else if (lit == q) {
				ok, nxt, _ := xafSkipLitLoopQ(s, alWrap((lit + 1)), end, 34, -1, -1)
				if alTruthy(ok) {
					return xafScanMode(s, nxt, end, nil, nil)
				} else {
					return 34
				}
			} else if alTruthy(xafBarOpensLitP(s, i, lit, m)) {
				ok, nxt, _ := xafSkipLitLoopQ(s, alWrap((lit + 1)), end, 124, -1, -1)
				if alTruthy(ok) {
					return xafScanMode(s, nxt, end, nil, nil)
				} else {
					return 124
				}
			} else {
				return xafScanMode(s, alWrap((lit + 1)), end, 1, nil)
			}
		}
	}
}

// Does s[i,n) (one line, starting in mode m) contain a `;` comment outside any literal?
func xafLineHasCmtLoop(s any, i any, n any, m any, esc any) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if alTruthy(xafLitP(m)) {
			if alTruthy(esc) {
				return xafLineHasCmtLoop(s, alWrap((i + 1)), n, m, nil)
			} else if (c == 92) {
				return xafLineHasCmtLoop(s, alWrap((i + 1)), n, m, true)
			} else if (c == m) {
				return xafLineHasCmtLoop(s, alWrap((i + 1)), n, nil, nil)
			} else {
				return xafLineHasCmtLoop(s, alWrap((i + 1)), n, m, nil)
			}
		} else if (c == 59) {
			return true
		} else if alTruthy(xafSpliceAtP(s, i, n)) {
			return xafLineHasCmtLoop(s, alWrap((i + 2)), n, nil, nil)
		} else if (alEq(m, 1) && (c == 124)) {
			return xafLineHasCmtLoop(s, alWrap((i + 1)), n, 1, nil)
		} else {
			return xafLineHasCmtLoop(s, alWrap((i + 1)), n, xafStepMode(c), nil)
		}
	}
}

// Detect a live `;` comment on a rendered block's final line so closing parens break safely.
// Checks the final line for `;` first so deeply nested forms with earlier `;` bytes stay O(1).
func xafHasTrailingLineCmt(s any) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		ls := xafFindLastNl(s, alWrap((n - 1)))
		st := alWrap((ls + 1))
		if ((st >= n) || (bytesFindByte(s, st, 59) < 0)) {
			return nil
		} else {
			m0 := xafScanMode(s, 0, st, nil, nil)
			return xafLineHasCmtLoop(s, st, n, m0, nil)
		}
	}
}

// Scan backward for the final newline byte to isolate a string's last line.
func xafFindLastNl(s string, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 10) {
		return i
	} else {
		return xafFindLastNl(s, alWrap((i - 1)))
	}
}

// Construct a CST item pairing a node with its leading trivia and end-of-line comment.
// macro
func xafMkItem(triv any, node any, eol any) any {
	return alQuasiquote(alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alUnquote(triv), alUnquote(node), alUnquote(eol)))
}

// Access the leading comments and blank-line markers attached to a CST item.
// macro
func xafItemTriv(it any) any {
	return alQuasiquote(alList(alSym("at"), alUnquote(it), 1))
}

// Access the underlying CST node wrapped by an item.
// macro
func xafItemNode(it any) any {
	return alQuasiquote(alList(alSym("at"), alUnquote(it), 2))
}

// Access the trailing same-line comment string attached to a CST item.
// macro
func xafItemEol(it any) any {
	return alQuasiquote(alList(alSym("at"), alUnquote(it), 3))
}

// Read the structural tag ('atom, 'quote, 'list, 'vec, or 'dot) of a CST node.
// macro
func xafNodeKind(nd any) any {
	return alQuasiquote(alList(alSym("at"), alUnquote(nd), 0))
}

// Read a CST node's original source start offset (-1 for rewritten synthetic nodes).
func xafNodeStart(nd []any) int64 {
	if alEq(alAt(nd, 0), alSym("dot")) {
		return alAt(nd, 4)
	} else {
		return alAt(nd, 3)
	}
}

// Read a CST node's original source end offset for verbatim span emission.
func xafNodeEnd(nd []any) int64 {
	if alEq(alAt(nd, 0), alSym("dot")) {
		return alAt(nd, 5)
	} else {
		return alAt(nd, 4)
	}
}

// Read a CST node's original starting column to compute reindentation deltas.
func xafNodeCol(nd []any) int64 {
	if alEq(alAt(nd, 0), alSym("dot")) {
		return alAt(nd, 6)
	} else {
		return alAt(nd, 5)
	}
}

// Distinguish symbol atoms (including |...| escapes) from strings and numeric literals.
// macro
func xafIsSymNode(nd any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("nd#"), alUnquote(nd))), alList(alSym("and"), alList(alSym("eq"), alList(alSym("at"), alSym("nd#"), 0), alList(alSym("quote"), alSym("atom"))), alList(alSym("at"), alSym("nd#"), 6))))
}

// Exactly parse-lisp's number grammar (xa-std-is-int-str / xa-std-fl-lit-p): an integer is -?DIGITS; an f64 literal is
// [+-]?DIGITS(.DIGITS)?([eE][+-]?DIGITS)? with a fraction or an exponent and nothing left over. Everything else (`+5`, `1.`,
// `.5`, `1e`, `1abc`, `0x1f`, `-`) is a symbol.
// Scan past a contiguous ASCII digit run for reader-exact number classification.
func xafDigitsEnd(s string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xafDigitsEnd(s, alWrap((i + 1)), n)
		} else {
			return i
		}
	}
}

// Validate and advance past an optional float exponent (`e`/`E` with sign and digits).
func xafExpEnd(s string, i int64, n int64) int64 {
	if ((i < n) &&
		alTruthy(func() any {
			c := alAt(s, i)
			return ((c == 101) || (c == 69))
		}())) {
		j := func() any {
			if ((alWrap((i + 1)) < n) &&
				alTruthy(func() any {
					c1 := alAt(s, alWrap((i + 1)))
					return ((c1 == 45) || (c1 == 43))
				}())) {
				return alWrap((i + 2))
			} else {
				return alWrap((i + 1))
			}
		}()
		k := xafDigitsEnd(s, j, n)
		if (k == j) {
			return -1
		} else {
			return k
		}
	} else {
		return i
	}
}

// Classify whether an unquoted atom token parses as an integer or f64 literal in parse-lisp.
func xafAtomIsNumP(raw string) bool {
	n := alLen(raw)
	if (n == 0) {
		return nil
	} else {
		c0 := alAt(raw, 0)
		if ((c0 > 57) || (!((c0 >= 48) || (c0 == 45) || (c0 == 43)))) {
			return nil
		} else {
			i1 := func() any { if ((c0 == 45) || (c0 == 43)) { return 1 }; return 0 }()
			e1 := xafDigitsEnd(raw, i1, n)
			if (e1 == i1) {
				return nil
			} else {
				dot := ((e1 < n) && (alAt(raw, e1) == 46))
				e2 := func() any { if alTruthy(dot) { return xafDigitsEnd(raw, alWrap((e1 + 1)), n) }; return e1 }()
				if (alTruthy(dot) && (e2 == alWrap((e1 + 1)))) {
					return nil
				} else if ((!alTruthy(dot)) && (e1 == n)) {
					return (!(c0 == 43))
				} else {
					e3 := xafExpEnd(raw, e2, n)
					return ((e3 == n) && (alTruthy(dot) || (e3 > e2)))
				}
			}
		}
	}
}

// Name of a |...| symbol token: the bytes between the bars with `\n` `\t` `\r` unescaped and any other `\x` read as x.
func xafBarNameLoop(raw any, i any, n any, acc any) any {
	if (i >= alWrap((n - 1))) {
		return bytesConcat(reverse(acc))
	} else if (alAt(raw, i) == 92) {
		e := alAt(raw, alWrap((i + 1)))
		return xafBarNameLoop(
			raw,
			alWrap((i + 2)),
			n,
			alCons(func() any {
				if (e == 110) {
					return "\n"
				} else if (e == 116) {
					return "\t"
				} else if (e == 114) {
					return "\r"
				} else {
					return alSub(raw, alWrap((i + 1)), alWrap((i + 2)))
				}
			}(), acc),
		)
	} else {
		return xafBarNameLoop(raw, alWrap((i + 1)), n, alCons(alSub(raw, i, alWrap((i + 1))), acc))
	}
}

// Matching key of a symbol token. A plain atom is its lower-cased text; |name| is the SAME symbol as the plain atom `name`
// (so it keys like it, including |t| / |T| -> "t"), except that names the reader would not read back as a symbol (nil,
// numbers, `.`, `"`-leading names, the empty name) or names already starting with "|" get a "|" prefix so the map is
// bijective and no plain atom, string literal, or distinct bar symbol can ever alias another.
func xafBarLow(raw any) any {
	name := xafBarNameLoop(raw, 1, alLen(raw), nil)
	low := stringDowncase(name)
	if (alEqual(low, "nil") ||
		alEqual(name, ".") ||
		(alLen(name) == 0) ||
		(alAt(low, 0) == 124) ||
		(alAt(low, 0) == 34) ||
		alTruthy(xafAtomIsNumP(name))) {
		return alCat("|", low)
	} else {
		return low
	}
}

// Return the canonical lowercased matching key of a symbol node, or nil for non-symbols.
// macro
func xafSymLow(nd any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("nd#"), alUnquote(nd))), alList(alSym("if"), alList(alSym("and"), alList(alSym("eq"), alList(alSym("at"), alSym("nd#"), 0), alList(alSym("quote"), alSym("atom"))), alList(alSym("at"), alSym("nd#"), 6)), alList(alSym("at"), alSym("nd#"), 2), nil)))
}

// Extract the lowercased head symbol name of a non-empty list node for form dispatch.
func xafListHeadLow(nd []any) any {
	if alEq(alAt(nd, 0), alSym("list")) {
		hd := alListHeadOr(alAt(nd, 1), nil)
		if (hd == nil) {
			return nil
		} else {
			return xafSymLow(xafItemNode(hd))
		}
	} else {
		return nil
	}
}

// Advance line-start offset `ls` to the byte immediately after the last `\n` in `[i, end)` using SIMD byte search.
// local
func xafLastNlIn(src string, i int64, end int64, ls int64) int64 {
	nl := bytesFindByteIn(src, i, end, 10)
	if (nl < 0) {
		return ls
	} else {
		return xafLastNlIn(src, alWrap((nl + 1)), end, alWrap((nl + 1)))
	}
}

// Scan an escaped string or |symbol| using SIMD delimiter/escape search, caching the closing delimiter `q0` across
// non-delimiter escapes so escape-heavy literals stay O(n) instead of O(n^2).
// local
func xafSkipLitLoopQ(src string, i int64, n int64, term int64, ls int64, q0 int64) (any, any, any) {
	if (i >= n) {
		return nil, func() any { if (term == 34) { return "Unterminated string literal" }; return "Unterminated |symbol|" }(), ls
	} else {
		q := func() any { if (q0 < i) { return bytesFindByteIn(src, i, n, term) }; return q0 }()
		if (q < 0) {
			return nil, func() any { if (term == 34) { return "Unterminated string literal" }; return "Unterminated |symbol|" }(), ls
		} else {
			bs := bytesFindByteIn(src, i, q, 92)
			if (bs < 0) {
				return true, alWrap((q + 1)), func() any { if (ls < 0) { return ls }; return xafLastNlIn(src, i, q, ls) }()
			} else {
				after := alWrap((bs + 2))
				if (after >= n) {
					return nil, func() any { if (term == 34) { return "Unterminated string literal" }; return "Unterminated |symbol|" }(), ls
				} else {
					return xafSkipLitLoopQ(
						src,
						after,
						n,
						term,
						func() any { if (ls < 0) { return ls }; return xafLastNlIn(src, i, after, ls) }(),
						q,
					)
				}
			}
		}
	}
}

// Scan an escaped string or |symbol| using SIMD delimiter/escape search, carrying the last line start (skip when `ls < 0`).
func xafSkipLitLoop(src string, i int64, n int64, term int64, ls int64) any {
	return xafSkipLitLoopQ(src, i, n, term, ls, -1)
}

// Return `s` lowercased via the runtime SWAR zero-alloc fast path (returns `s` directly when already lowercase).
// macro
func xafFastDowncase(s any) any {
	return alQuasiquote(alList(alSym("string-downcase"), alUnquote(s)))
}

// Advance past contiguous horizontal ASCII whitespace (` `, `\t`, `\r`) in a tight loop.
// local
func xafSkipHorizWs(src string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		c := alAt(src, i)
		if ((c == 32) || (c == 9) || (c == 13)) {
			return xafSkipHorizWs(src, alWrap((i + 1)), n)
		} else {
			return i
		}
	}
}

// Consume horizontal whitespace and an optional trailing `;` comment on the same line.
func xafScanEolCmt(src string, i int64, n int64) (any, any) {
	p := xafSkipHorizWs(src, i, n)
	if ((p < n) && (alAt(src, p) == 59)) {
		nl := bytesFindByte(src, p, 10)
		end := func() any { if (nl < 0) { return n }; return nl }()
		txt := xafTrimRight(alSub(src, p, end))
		return txt, end
	} else {
		return "", p
	}
}

// Advance past leading trivia, also tracking current line-start offset ls in O(1) via SIMD newline checks.
// Collect leading comments and blank-line separators preceding the next token.
func xafScanTriviaLoop(src string, i int64, n int64, nls int64, ls int64, acc any) (any, any, any) {
	if (i >= n) {
		return func() any { if (acc == nil) { return nil }; return reverse(acc) }(), i, ls
	} else {
		c := alAt(src, i)
		if ((c == 32) || (c == 9) || (c == 13)) {
			return xafScanTriviaLoop(src, xafSkipHorizWs(src, alWrap((i + 1)), n), n, nls, ls, acc)
		} else if (c == 10) {
			i1 := alWrap((i + 1))
			next := bytesSkipWs(src, i1)
			nl2 := bytesFindByteIn(src, i1, next, 10)
			if (nl2 < 0) {
				if ((nls == 0) && (acc == nil) && (next < n) && (!(alAt(src, next) == 59))) {
					return nil, next, i1
				} else {
					blank := (nls > 0)
					return xafScanTriviaLoop(
						src,
						next,
						n,
						func() any { if alTruthy(blank) { return 2 }; return 1 }(),
						i1,
						func() any { if (alTruthy(blank) && (nls < 2)) { return alCons(alCons(alSym("blank"), 1), acc) }; return acc }(),
					)
				}
			} else {
				ls2 := xafLastNlIn(src, alWrap((nl2 + 1)), next, alWrap((nl2 + 1)))
				return xafScanTriviaLoop(
					src,
					next,
					n,
					2,
					ls2,
					func() any { if (nls < 2) { return alCons(alCons(alSym("blank"), 1), acc) }; return acc }(),
				)
			}
		} else if (c == 59) {
			nl := bytesFindByte(src, i, 10)
			end := func() any { if (nl < 0) { return n }; return nl }()
			txt := xafTrimRight(alSub(src, i, end))
			nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
			ls2 := func() any { if (nl < 0) { return ls }; return alWrap((nl + 1)) }()
			return xafScanTriviaLoop(src, nxt, n, 1, ls2, alCons(alCons(alSym("cmt"), txt), acc))
		} else {
			return func() any { if (acc == nil) { return nil }; return reverse(acc) }(), i, ls
		}
	}
}

// Wrap pending quote prefixes inside-out, scanning for trailing comments only on the complete item.
// local
func xafAttachNode(src string, node []any, endPos int64, quotes [][]any, triv []AlPair) (any, any) {
	if (quotes == nil) {
		eol, nxt := xafScanEolCmt(src, endPos, alLen(src))
		return nxt, xafMkItem(triv, node, eol)
	} else {
		q := alHead(quotes)
		inner := xafMkItem(triv, node, "")
		wrapped := []any{alSym("quote"), alAt(q, 0), inner, alAt(q, 1), endPos, alAt(q, 2)}
		return xafAttachNode(src, wrapped, endPos, alTail(quotes), alAt(q, 3))
	}
}

// Dotted pairs follow parse-lisp exactly: a bare unquoted `.` token is a normal item until its list closes; it is the
// dotted-pair marker only when it is the PENULTIMATE item and at least one item precedes it (so `(. a)`, `(a . b c)` and
// `#(. 1)` keep `.` as an ordinary symbol, while `(a . b)` is dotted and `#(a . b)` is rejected). A quoted dot (`'.`) or
// the symbol |.| is never a marker (those are quote / bar nodes, not the bare atom ".").
// Recognize a bare unquoted `.` atom that may serve as a dotted-pair separator on list close.
func xafBareDotItemP(it any) any {
	nd := xafItemNode(it)
	return (alEq(alAt(nd, 0), alSym("atom")) && alEqual(alAt(nd, 1), "."))
}

// Check whether a reversed list's penultimate item is a bare `.` with at least one head element.
func xafDotPenultP(ritems any) any {
	return alAnd(
		pairp(ritems),
		func() any {
			return alAnd(
				pairp(alTail(ritems)),
				func() any {
					return alAnd(
						pairp(alTail(alTail(ritems))),
						func() any {
							return xafBareDotItemP(alHead(alTail(ritems)))
						},
					)
				},
			)
		},
	)
}

// Fold any leading/EOL comments on the `.` separator into the dotted tail item so none are lost.
func xafMergeDotTail(dotIt any, tailIt any) any {
	eol := xafItemEol(dotIt)
	extra := func() any { if (alLen(eol) > 0) { return []any{alCons(alSym("cmt"), eol)} }; return nil }()
	return xafMkItem(
		xafAppend(xafItemTriv(dotIt), xafAppend(extra, xafItemTriv(tailIt))),
		xafItemNode(tailIt),
		xafItemEol(tailIt),
	)
}

// Constant 94-entry printable ASCII 1-byte string table (bytes 33..126) stored in read-only data so 1-char atoms avoid `sub` and allocation.
// local
func xafAscii33() []any {
	return []any{
		"!",
		"\"",
		"#",
		"$",
		"%",
		"&",
		"'",
		"(",
		")",
		"*",
		"+",
		",",
		"-",
		".",
		"/",
		"0",
		"1",
		"2",
		"3",
		"4",
		"5",
		"6",
		"7",
		"8",
		"9",
		":",
		";",
		"<",
		"=",
		">",
		"?",
		"@",
		"A",
		"B",
		"C",
		"D",
		"E",
		"F",
		"G",
		"H",
		"I",
		"J",
		"K",
		"L",
		"M",
		"N",
		"O",
		"P",
		"Q",
		"R",
		"S",
		"T",
		"U",
		"V",
		"W",
		"X",
		"Y",
		"Z",
		"[",
		"\\",
		"]",
		"^",
		"_",
		"`",
		"a",
		"b",
		"c",
		"d",
		"e",
		"f",
		"g",
		"h",
		"i",
		"j",
		"k",
		"l",
		"m",
		"n",
		"o",
		"p",
		"q",
		"r",
		"s",
		"t",
		"u",
		"v",
		"w",
		"x",
		"y",
		"z",
		"{",
		"|",
		"}",
		"~",
	}
}

// Finish one streaming item at top level; otherwise tail-call the specialized reader.
// macro
func xafParseNext(single any, loop any, src any, pos any, n any, ls any, frames any, item any, ritems any) any {
	resume := alQuasiquote(alList(alUnquote(loop), alUnquote(src), alUnquote(pos), alUnquote(n), alUnquote(ls), alUnquote(frames), nil, alList(alSym("cons"), alUnquote(item), alUnquote(ritems))))
	if alTruthy(single) {
		return alQuasiquote(alList(alSym("if"), alList(alSym("null"), alUnquote(frames)), alList(alSym("values"), alList(alSym("quote"), alSym("ok")), alUnquote(item), alUnquote(pos), alUnquote(ls)), alUnquote(resume)))
	} else {
		return resume
	}
}

// Preserve the two reader result protocols without branching on mode at runtime.
// macro
func xafParseError(single any, msg any, pos any, ls any) any {
	if alTruthy(single) {
		return alQuasiquote(alList(alSym("values"), alList(alSym("quote"), alSym("err")), alUnquote(msg), alUnquote(pos), alUnquote(ls)))
	} else {
		return alQuasiquote(alList(alSym("values"), nil, alUnquote(msg), nil))
	}
}

// Generate the shared EOL fast path, with the appropriate top-level continuation.
// macro
func xafDefineParseAdd(single any, name any, loop any) any {
	return alQuasiquote(alList(alSym("def-"), alUnquote(name), alList(alList(alSym("src"), alSym("str")), alList(alSym("end-pos"), alSym("i64")), alList(alSym("n"), alSym("i64")), alList(alSym("ls"), alSym("i64")), alList(alSym("frames"), alList(alSym("list"), alSym("vec"))), alList(alSym("quotes"), alList(alSym("list"), alSym("vec"))), alList(alSym("triv"), alList(alSym("list"), alSym("pair"))), alList(alSym("ritems"), alList(alSym("list"), alSym("vec"))), alList(alSym("node"), alSym("vec"))), alList(alSym("cond"), alList(alList(alSym("not"), alList(alSym("null"), alSym("quotes"))), alList(alSym("bind"), alList(alSym("next"), alSym("item")), alList(alSym("xaf-attach-node"), alSym("src"), alSym("node"), alSym("end-pos"), alSym("quotes"), alSym("triv")), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alSym("src"), alSym("next"), alSym("n"), alSym("ls"), alSym("frames"), alSym("item"), alSym("ritems")))), alList(alList(alSym("fx>="), alSym("end-pos"), alSym("n")), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alSym("src"), alSym("n"), alSym("n"), alSym("ls"), alSym("frames"), alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alSym("triv"), alSym("node"), ""), alSym("ritems"))), alList(true, alList(alSym("let"), alList(alList(alSym("c1"), alList(alSym("byte"), alSym("src"), alSym("end-pos")))), alList(alSym("cond"), alList(alList(alSym("or"), alList(alSym("fx="), alSym("c1"), 41), alList(alSym("fx="), alSym("c1"), 10)), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alSym("src"), alSym("end-pos"), alSym("n"), alSym("ls"), alSym("frames"), alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alSym("triv"), alSym("node"), ""), alSym("ritems"))), alList(alList(alSym("and"), alList(alSym("fx="), alSym("c1"), 32), alList(alSym("fx<"), alList(alSym("fx+"), alSym("end-pos"), 1), alSym("n")), alList(alSym("let"), alList(alList(alSym("c2"), alList(alSym("byte"), alSym("src"), alList(alSym("fx+"), alSym("end-pos"), 1)))), alList(alSym("and"), alList(alSym("fx>"), alSym("c2"), 32), alList(alSym("not"), alList(alSym("fx="), alSym("c2"), 59))))), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alSym("src"), alList(alSym("fx+"), alSym("end-pos"), 1), alSym("n"), alSym("ls"), alSym("frames"), alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alSym("triv"), alSym("node"), ""), alSym("ritems"))), alList(true, alList(alSym("bind"), alList(alSym("eol"), alSym("next")), alList(alSym("xaf-scan-eol-cmt"), alSym("src"), alSym("end-pos"), alSym("n")), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alSym("src"), alSym("next"), alSym("n"), alSym("ls"), alSym("frames"), alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alSym("triv"), alSym("node"), alSym("eol")), alSym("ritems"))))))))))
}

// Inline common-case attach when `quotes` is nil and next byte is `)` or ` ` + non-comment token, skipping the call to `attach`.
// macro
func xafParseAttachFast(single any, loop any, attach any, src any, endPos any, n any, ls any, frames any, quotes any, triv any, ritems any, node any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("ep#"), alUnquote(endPos)), alList(alSym("nd#"), alUnquote(node))), alList(alSym("if"), alList(alSym("and"), alList(alSym("null"), alUnquote(quotes)), alList(alSym("fx<"), alSym("ep#"), alUnquote(n))), alList(alSym("let"), alList(alList(alSym("c1#"), alList(alSym("byte"), alUnquote(src), alSym("ep#")))), alList(alSym("cond"), alList(alList(alSym("or"), alList(alSym("fx="), alSym("c1#"), 41), alList(alSym("fx="), alSym("c1#"), 10)), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alUnquote(src), alSym("ep#"), alUnquote(n), alUnquote(ls), alUnquote(frames), alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alUnquote(triv), alSym("nd#"), ""), alUnquote(ritems))), alList(alList(alSym("and"), alList(alSym("fx="), alSym("c1#"), 32), alList(alSym("fx<"), alList(alSym("fx+"), alSym("ep#"), 1), alUnquote(n)), alList(alSym("let"), alList(alList(alSym("c2#"), alList(alSym("byte"), alUnquote(src), alList(alSym("fx+"), alSym("ep#"), 1)))), alList(alSym("and"), alList(alSym("fx>"), alSym("c2#"), 32), alList(alSym("not"), alList(alSym("fx="), alSym("c2#"), 59))))), alList(alSym("xaf-parse-next"), alUnquote(single), alUnquote(loop), alUnquote(src), alList(alSym("fx+"), alSym("ep#"), 1), alUnquote(n), alUnquote(ls), alUnquote(frames), alList(alSym("vec"), alList(alSym("quote"), alSym("item")), alUnquote(triv), alSym("nd#"), ""), alUnquote(ritems))), alList(true, alList(alUnquote(attach), alUnquote(src), alSym("ep#"), alUnquote(n), alUnquote(ls), alUnquote(frames), alUnquote(quotes), alUnquote(triv), alUnquote(ritems), alSym("nd#"))))), alList(alUnquote(attach), alUnquote(src), alSym("ep#"), alUnquote(n), alUnquote(ls), alUnquote(frames), alUnquote(quotes), alUnquote(triv), alUnquote(ritems), alSym("nd#")))))
}

// Generate both readers from one scanner so full and streaming mode recognize identical tokens.
// macro
func xafDefineParseLoop(single any, loop any, attach any) any {
	return alQuasiquote(alList(alSym("def-"), alUnquote(loop), alList(alList(alSym("src"), alSym("str")), alList(alSym("i"), alSym("i64")), alList(alSym("n"), alSym("i64")), alList(alSym("ls"), alSym("i64")), alList(alSym("frames"), alList(alSym("list"), alSym("vec"))), alList(alSym("quotes"), alList(alSym("list"), alSym("vec"))), alList(alSym("ritems"), alList(alSym("list"), alSym("vec")))), alList(alSym("bind"), alList(alSym("triv"), alSym("p"), alSym("ls1")), alList(alSym("if"), alList(alSym("and"), alList(alSym("fx<"), alSym("i"), alSym("n")), alList(alSym("let"), alList(alList(alSym("c0"), alList(alSym("byte"), alSym("src"), alSym("i")))), alList(alSym("and"), alList(alSym("fx>"), alSym("c0"), 32), alList(alSym("not"), alList(alSym("fx="), alSym("c0"), 59))))), alList(alSym("values"), nil, alSym("i"), alSym("ls")), alList(alSym("xaf-scan-trivia-loop"), alSym("src"), alSym("i"), alSym("n"), 0, alSym("ls"), nil)), alList(alSym("if"), alList(alSym("fx>="), alSym("p"), alSym("n")), alList(alSym("if"), alList(alSym("or"), alList(alSym("pairp"), alSym("frames")), alList(alSym("pairp"), alSym("quotes"))), alList(alSym("xaf-parse-error"), alUnquote(single), "Unclosed '(' or '#(' or dangling quote", alSym("n"), alSym("ls1")), alUnquote(func() any {
		if alTruthy(single) {
			return []any{alSym("values"), []any{alSym("quote"), alSym("eof")}, nil, alSym("n"), alSym("ls1")}
		} else {
			return []any{
				alSym("values"),
				true,
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("null"), alSym("ritems")},
						[]any{alSym("null"), []any{alSym("cdr"), alSym("ritems")}},
					},
					alSym("ritems"),
					[]any{alSym("reverse"), alSym("ritems")},
				},
				alSym("triv"),
			}
		}
	}())), alList(alSym("let"), alList(alList(alSym("c"), alList(alSym("byte"), alSym("src"), alSym("p")))), alList(alSym("cond"), alList(alList(alSym("or"), alList(alSym("fx="), alSym("c"), 39), alList(alSym("fx="), alSym("c"), 96), alList(alSym("fx="), alSym("c"), 44)), alList(alSym("let*"), alList(alList(alSym("splice"), alList(alSym("and"), alList(alSym("fx="), alSym("c"), 44), alList(alSym("fx<"), alList(alSym("fx+"), alSym("p"), 1), alSym("n")), alList(alSym("fx="), alList(alSym("byte"), alSym("src"), alList(alSym("fx+"), alSym("p"), 1)), 64))), alList(alSym("qstr"), alList(alSym("cond"), alList(alList(alSym("fx="), alSym("c"), 39), "'"), alList(alList(alSym("fx="), alSym("c"), 96), "`"), alList(alSym("splice"), ",@"), alList(true, ","))), alList(alSym("next"), alList(alSym("fx+"), alSym("p"), alList(alSym("if"), alSym("splice"), 2, 1)))), alList(alUnquote(loop), alSym("src"), alSym("next"), alSym("n"), alSym("ls1"), alSym("frames"), alList(alSym("cons"), alList(alSym("vec"), alSym("qstr"), alSym("p"), alList(alSym("fx-"), alSym("p"), alSym("ls1")), alSym("triv")), alSym("quotes")), alSym("ritems")))), alList(alList(alSym("or"), alList(alSym("fx="), alSym("c"), 40), alList(alSym("and"), alList(alSym("fx="), alSym("c"), 35), alList(alSym("fx<"), alList(alSym("fx+"), alSym("p"), 1), alSym("n")), alList(alSym("fx="), alList(alSym("byte"), alSym("src"), alList(alSym("fx+"), alSym("p"), 1)), 40))), alList(alSym("let"), alList(alList(alSym("fr"), alList(alSym("vec"), alList(alSym("if"), alList(alSym("fx="), alSym("c"), 40), alList(alSym("quote"), alSym("list")), alList(alSym("quote"), alSym("vec"))), alSym("p"), alList(alSym("fx-"), alSym("p"), alSym("ls1")), alSym("ritems"), alSym("quotes"), alSym("triv")))), alList(alUnquote(loop), alSym("src"), alList(alSym("fx+"), alSym("p"), alList(alSym("if"), alList(alSym("fx="), alSym("c"), 40), 1, 2)), alSym("n"), alSym("ls1"), alList(alSym("cons"), alSym("fr"), alSym("frames")), nil, nil))), alList(alList(alSym("fx="), alSym("c"), 41), alList(alSym("if"), alList(alSym("or"), alList(alSym("null"), alSym("frames")), alList(alSym("pairp"), alSym("quotes"))), alList(alSym("xaf-parse-error"), alUnquote(single), "Unexpected ')'", alSym("p"), alSym("ls1")), alList(alSym("let*"), alList(alList(alSym("fr"), alList(alSym("car"), alSym("frames"))), alList(alSym("kind"), alList(alSym("at"), alSym("fr"), 0)), alList(alSym("start"), alList(alSym("at"), alSym("fr"), 1)), alList(alSym("col"), alList(alSym("at"), alSym("fr"), 2)), alList(alSym("end-pos"), alList(alSym("fx+"), alSym("p"), 1)), alList(alSym("dotted"), alList(alSym("and"), alList(alSym("pairp"), alSym("ritems")), alList(alSym("pairp"), alList(alSym("cdr"), alSym("ritems"))), alList(alSym("pairp"), alList(alSym("cddr"), alSym("ritems"))), alList(alSym("let"), alList(alList(alSym("dnd"), alList(alSym("at"), alList(alSym("cadr"), alSym("ritems")), 2))), alList(alSym("and"), alList(alSym("eq"), alList(alSym("at"), alSym("dnd"), 0), alList(alSym("quote"), alSym("atom"))), alList(alSym("let"), alList(alList(alSym("draw"), alList(alSym("at"), alSym("dnd"), 1))), alList(alSym("and"), alList(alSym("fx="), alList(alSym("len"), alSym("draw")), 1), alList(alSym("fx="), alList(alSym("byte"), alSym("draw"), 0), 46)))))))), alList(alSym("if"), alList(alSym("and"), alSym("dotted"), alList(alSym("eq"), alSym("kind"), alList(alSym("quote"), alSym("vec")))), alList(alSym("xaf-parse-error"), alUnquote(single), "Dotted pair syntax not allowed inside vector literal", alSym("p"), alSym("ls1")), alList(alSym("let"), alList(alList(alSym("node"), alList(alSym("if"), alSym("dotted"), alList(alSym("vec"), alList(alSym("quote"), alSym("dot")), alList(alSym("reverse"), alList(alSym("cddr"), alSym("ritems"))), alList(alSym("xaf-merge-dot-tail"), alList(alSym("cadr"), alSym("ritems")), alList(alSym("car"), alSym("ritems"))), alSym("triv"), alSym("start"), alSym("end-pos"), alSym("col")), alList(alSym("vec"), alSym("kind"), alList(alSym("if"), alList(alSym("or"), alList(alSym("null"), alSym("ritems")), alList(alSym("null"), alList(alSym("cdr"), alSym("ritems")))), alSym("ritems"), alList(alSym("reverse"), alSym("ritems"))), alSym("triv"), alSym("start"), alSym("end-pos"), alSym("col"))))), alList(alSym("xaf-parse-attach-fast"), alUnquote(single), alUnquote(loop), alUnquote(attach), alSym("src"), alSym("end-pos"), alSym("n"), alSym("ls1"), alList(alSym("cdr"), alSym("frames")), alList(alSym("at"), alSym("fr"), 4), alList(alSym("at"), alSym("fr"), 5), alList(alSym("at"), alSym("fr"), 3), alSym("node"))))))), alList(alList(alSym("or"), alList(alSym("fx="), alSym("c"), 34), alList(alSym("fx="), alSym("c"), 124)), alList(alSym("bind"), alList(alSym("ok"), alSym("end-pos"), alSym("ls2")), alList(alSym("xaf-skip-lit-loop"), alSym("src"), alList(alSym("fx+"), alSym("p"), 1), alSym("n"), alSym("c"), alSym("ls1")), alList(alSym("if"), alList(alSym("null"), alSym("ok")), alList(alSym("xaf-parse-error"), alUnquote(single), alSym("end-pos"), alSym("p"), alSym("ls1")), alList(alSym("let*"), alList(alList(alSym("raw"), alList(alSym("sub"), alSym("src"), alSym("p"), alSym("end-pos"))), alList(alSym("node"), alList(alSym("vec"), alList(alSym("quote"), alSym("atom")), alSym("raw"), alList(alSym("if"), alList(alSym("fx="), alSym("c"), 34), alSym("raw"), alList(alSym("xaf-bar-low"), alSym("raw"))), alSym("p"), alSym("end-pos"), alList(alSym("fx-"), alSym("p"), alSym("ls1")), alList(alSym("not"), alList(alSym("fx="), alSym("c"), 34))))), alList(alUnquote(attach), alSym("src"), alSym("end-pos"), alSym("n"), alSym("ls2"), alSym("frames"), alSym("quotes"), alSym("triv"), alSym("ritems"), alSym("node")))))), alList(true, alList(alSym("let"), alList(alList(alSym("end-pos"), alList(alSym("bytes-scan-atom"), alSym("src"), alSym("p")))), alList(alSym("if"), alList(alSym("and"), alList(alSym("fx="), alList(alSym("fx-"), alSym("end-pos"), alSym("p")), 1), alList(alSym("fx>="), alSym("c"), 33), alList(alSym("fx<="), alSym("c"), 126)), alList(alSym("let*"), alList(alList(alSym("tbl"), alList(alSym("xaf-ascii33"))), alList(alSym("raw"), alList(alSym("at"), alSym("tbl"), alList(alSym("fx-"), alSym("c"), 33))), alList(alSym("low"), alList(alSym("if"), alList(alSym("and"), alList(alSym("fx>="), alSym("c"), 65), alList(alSym("fx<="), alSym("c"), 90)), alList(alSym("at"), alSym("tbl"), alList(alSym("fx-"), alSym("c"), 1)), alSym("raw"))), alList(alSym("symp"), alList(alSym("not"), alList(alSym("and"), alList(alSym("fx>="), alSym("c"), 48), alList(alSym("fx<="), alSym("c"), 57)))), alList(alSym("node"), alList(alSym("vec"), alList(alSym("quote"), alSym("atom")), alSym("raw"), alSym("low"), alSym("p"), alSym("end-pos"), alList(alSym("fx-"), alSym("p"), alSym("ls1")), alSym("symp")))), alList(alSym("xaf-parse-attach-fast"), alUnquote(single), alUnquote(loop), alUnquote(attach), alSym("src"), alSym("end-pos"), alSym("n"), alSym("ls1"), alSym("frames"), alSym("quotes"), alSym("triv"), alSym("ritems"), alSym("node"))), alList(alSym("let*"), alList(alList(alSym("raw"), alList(alSym("sub"), alSym("src"), alSym("p"), alSym("end-pos"))), alList(alSym("numeric"), alList(alSym("and"), alList(alSym("fx<="), alSym("c"), 57), alList(alSym("or"), alList(alSym("fx>="), alSym("c"), 48), alList(alSym("fx="), alSym("c"), 45), alList(alSym("fx="), alSym("c"), 43)), alList(alSym("xaf-atom-is-num-p"), alSym("raw")))), alList(alSym("node"), alList(alSym("vec"), alList(alSym("quote"), alSym("atom")), alSym("raw"), alList(alSym("string-downcase"), alSym("raw")), alSym("p"), alSym("end-pos"), alList(alSym("fx-"), alSym("p"), alSym("ls1")), alList(alSym("not"), alSym("numeric"))))), alList(alSym("xaf-parse-attach-fast"), alUnquote(single), alUnquote(loop), alUnquote(attach), alSym("src"), alSym("end-pos"), alSym("n"), alSym("ls1"), alSym("frames"), alSym("quotes"), alSym("triv"), alSym("ritems"), alSym("node"))))))))))))
}

func init() {
	xafDefineParseAdd(nil, xafParseAddFast, xafParseLoop)
}

func init() {
	xafDefineParseLoop(nil, xafParseLoop, xafParseAddFast)
}

func init() {
	xafDefineParseAdd(true, xafParseOneAdd, xafParseOneLoop)
}

func init() {
	xafDefineParseLoop(true, xafParseOneLoop, xafParseOneAdd)
}

// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
func xafShebangEnd(src string) int64 {
	n := alLen(src)
	if ((n >= 2) && (alAt(src, 0) == 35) && (alAt(src, 1) == 33)) {
		nl := bytesFindByte(src, 2, 10)
		if (nl < 0) {
			return n
		} else {
			return alWrap((nl + 1))
		}
	} else {
		return 0
	}
}

// Parse Alien source text into top-level CST items plus trailing end-of-file trivia.
func xafParseCst(src any) any {
	n := alLen(src)
	sbEnd := xafShebangEnd(src)
	start := func() any { if ((sbEnd > 0) && (alAt(src, alWrap((sbEnd - 1))) == 10)) { return alWrap((sbEnd - 1)) }; return sbEnd }()
	return xafParseLoop(src, start, n, sbEnd, nil, nil, nil)
}

// Reject special forms and control constructs that cannot be safely rewritten into `->>` steps.
func xafThreadBadHeadP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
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
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "module") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "extern-c") ||
		alEqual(hn, "export-c") ||
		alEqual(hn, "ffi-callback") ||
		alEqual(hn, "c-fn") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>"))
}

// Check whether a node is a colon-prefixed keyword symbol (e.g., `:field`).
func xafIsKwSymP(nd any) any {
	return alAnd(
		xafIsSymNode(nd),
		func() any {
			return func() any {
				s := alAt(nd, 2)
				return ((alLen(s) > 1) && (alAt(s, 0) == 58))
			}()
		},
	)
}

// Detect keyword arguments in a call so keyword-macro invocations are never threaded.
func xafHasKwArgP(items [][]any) bool {
	return xafAnyP(
		items,
		func(it any) any {
			return xafIsKwSymP(xafItemNode(it))
		},
	)
}

// Test whether `name` is registered in `bound`'s macro set without allocating a prefixed lookup key.
// local
func xafHasMacP(name string, bound map[any]any) bool {
	ms := alMapGetOr(bound, alSym("__xaf_mac_set__"), nil)
	return ((!(ms == nil)) && alHas(ms, name))
}

// Record one macro name into `bound`'s `'__xaf_mac_set__` sub-map.
// local
func xafPutMac(bmap map[any]any, name string) map[any]any {
	ms := alMapGetOr(bmap, alSym("__xaf_mac_set__"), nil)
	return alNarrow[map[any]any](alPut(bmap, alSym("__xaf_mac_set__"), alPut(func() any { if (ms == nil) { return map[any]any{} }; return ms }(), name, true)))
}

// Record one local top-level def name into `bound`'s `"__xaf_ldef_set__"` sub-map.
// local
func xafPutLdef(bmap map[any]any, name string) map[any]any {
	ls := alGet(bmap, "__xaf_ldef_set__")
	return alNarrow[map[any]any](alPut(bmap, "__xaf_ldef_set__", alPut(func() any { if (ls == nil) { return map[any]any{} }; return ls }(), name, true)))
}

// Identify calls to user-defined, compiler-internal, or opaque imported macros to block unsafe rewrites.
func xafIsUserMacP(hn any, bound any) any {
	return alAnd(
		(!(hn == nil)),
		func() any {
			return alOr(
				((alLen(hn) > 2) &&
					(alAt(hn, 0) == 120) &&
					(alEqual(hn, "xa-asm") ||
						alEqual(hn, "xa-emit") ||
						alEqual(hn, "xa-cmod-upd") ||
						alEqual(hn, "xa-fnctx-upd"))),
				func() any {
					return alOr(
						xafHasMacP(hn, bound),
						func() any {
							return alAnd(
								(!(alMapGetOr(bound, alSym("__xaf_ext_imp__"), nil) == nil)),
								func() any {
									return alAnd(
										func() any {
											ls := alGet(bound, "__xaf_ldef_set__")
											return ((ls == nil) || (!(alHas(ls, hn))))
										}(),
										func() any {
											return ((!alTruthy(xafThreadBadHeadP(hn))) && (!alTruthy(xafIsCoreFnP(hn))))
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

// Whitelist built-in core functions known not to be macros even when opaque imports are present.
func xafIsCoreFnP(hn any) any {
	return (alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "/") ||
		alEqual(hn, "mod") ||
		alEqual(hn, "=") ||
		alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "fx+") ||
		alEqual(hn, "fx-") ||
		alEqual(hn, "fx*") ||
		alEqual(hn, "fx/") ||
		alEqual(hn, "fxmod") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "cons") ||
		alEqual(hn, "car") ||
		alEqual(hn, "cdr") ||
		alEqual(hn, "cadr") ||
		alEqual(hn, "cddr") ||
		alEqual(hn, "list") ||
		alEqual(hn, "null") ||
		alEqual(hn, "not") ||
		alEqual(hn, "eq") ||
		alEqual(hn, "equal") ||
		alEqual(hn, "pairp") ||
		alEqual(hn, "symbolp") ||
		alEqual(hn, "stringp") ||
		alEqual(hn, "numberp") ||
		alEqual(hn, "append") ||
		alEqual(hn, "reverse") ||
		alEqual(hn, "nth") ||
		alEqual(hn, "len") ||
		alEqual(hn, "at") ||
		alEqual(hn, "put") ||
		alEqual(hn, "get") ||
		alEqual(hn, "has") ||
		alEqual(hn, "del") ||
		alEqual(hn, "cat") ||
		alEqual(hn, "sub") ||
		alEqual(hn, "str") ||
		alEqual(hn, "sym") ||
		alEqual(hn, "int") ||
		alEqual(hn, "vec") ||
		alEqual(hn, "map-get-or") ||
		alEqual(hn, "get-or") ||
		alEqual(hn, "vec-get-or") ||
		alEqual(hn, "pvec-get-or") ||
		alEqual(hn, "list-head-or") ||
		alEqual(hn, "try-parse-lisp") ||
		alEqual(hn, "print") ||
		alEqual(hn, "error"))
}

// Register macro names (bare or module-prefixed) into the lexical bound/macro tracking map.
func xafAddMacNames(pfx any, mns any, acc any) any {
	if (mns == nil) {
		return acc
	} else {
		return xafAddMacNames(
			pfx,
			alTail(mns),
			xafPutMac(
				acc,
				func() any { if (pfx == nil) { return alHead(mns) }; return alCat(pfx, "/", alHead(mns)) }(),
			),
		)
	}
}

// Gather `defmacro` names declared directly inside a `(module ...)` body.
func xafCollectModMacs(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "defmacro") && pairp(alTail(xs))) {
				mn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				return xafCollectModMacs(
					alTail(items),
					func() any { if (mn == nil) { return acc }; return alCons(mn, acc) }(),
				)
			} else {
				return xafCollectModMacs(alTail(items), acc)
			}
		} else {
			return xafCollectModMacs(alTail(items), acc)
		}
	}
}

// Collect exported symbol names listed inside an `(export ...)` clause.
func xafCollectExportSyms(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		s := xafSymLow(xafItemNode(alHead(items)))
		return xafCollectExportSyms(
			alTail(items),
			func() any { if (s == nil) { return acc }; return alCons(s, acc) }(),
		)
	}
}

// Aggregate all symbols exported by a `(module ...)` body for import resolution.
func xafCollectModExports(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if alEqual(hn, "export") {
				return xafCollectModExports(alTail(items), xafCollectExportSyms(alTail(xs), acc))
			} else {
				return xafCollectModExports(alTail(items), acc)
			}
		} else {
			return xafCollectModExports(alTail(items), acc)
		}
	}
}

// First-pass scope scan indexing top-level macros, local defs, and in-file module definitions.
func xafCollectTopPass1(items any, bmap any, mmods any, mexports any) (any, any, any) {
	if (items == nil) {
		return bmap, mmods, mexports
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "defmacro") && pairp(alTail(xs))) {
				mn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				return xafCollectTopPass1(
					alTail(items),
					func() any { if (mn == nil) { return bmap }; return xafPutMac(bmap, mn) }(),
					mmods,
					mexports,
				)
			} else if (alTruthy(xafDefunHeadP(hn)) && pairp(alTail(xs))) {
				fn := xafTypeHdrName(xafItemNode(alHead(alTail(xs))))
				return xafCollectTopPass1(
					alTail(items),
					func() any { if (fn == nil) { return bmap }; return xafPutLdef(bmap, fn) }(),
					mmods,
					mexports,
				)
			} else if (alEqual(hn, "module") && pairp(alTail(xs))) {
				modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if (modn == nil) {
					return xafCollectTopPass1(alTail(items), bmap, mmods, mexports)
				} else {
					mmacs := xafCollectModMacs(alTail(alTail(xs)), nil)
					mexps := xafCollectModExports(alTail(alTail(xs)), nil)
					b2 := xafAddMacNames(modn, mmacs, bmap)
					return xafCollectTopPass1(alTail(items), b2, alPut(mmods, modn, mmacs), alPut(mexports, modn, mexps))
				}
			} else {
				return xafCollectTopPass1(alTail(items), bmap, mmods, mexports)
			}
		} else {
			return xafCollectTopPass1(alTail(items), bmap, mmods, mexports)
		}
	}
}

// Second-pass scan resolving `(import ...)` forms to propagate module macro visibility and external-import flags.
// local
func xafCollectImportsPass2In(items any, mmods any, bmap any, inMod bool) any {
	if (items == nil) {
		return bmap
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "import") && pairp(alTail(xs))) {
				modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if (modn == nil) {
					return xafCollectImportsPass2In(alTail(items), mmods, bmap, inMod)
				} else if (!(alHas(mmods, modn))) {
					return xafCollectImportsPass2In(
						alTail(items),
						mmods,
						alPut(bmap, alSym("__xaf_ext_imp__"), true),
						inMod,
					)
				} else {
					mmacs := alMapGetOr(mmods, modn, nil)
					rest := alTail(alTail(xs))
					r0 := alListHeadOr(rest, nil)
					kw := func() any { if (r0 == nil) { return nil }; return xafSymLow(xafItemNode(r0)) }()
					b2 := func() any {
						if (alEqual(kw, ":as") && pairp(alTail(rest))) {
							al := xafSymLow(xafItemNode(alHead(alTail(rest))))
							if (al == nil) {
								return bmap
							} else {
								return xafAddMacNames(al, mmacs, bmap)
							}
						} else {
							return xafAddMacNames(nil, mmacs, bmap)
						}
					}()
					return xafCollectImportsPass2In(alTail(items), mmods, b2, inMod)
				}
			} else if ((!alTruthy(inMod)) && alEqual(hn, "module") && pairp(alTail(xs)) && pairp(alTail(alTail(xs)))) {
				return xafCollectImportsPass2In(
					alTail(items),
					mmods,
					xafCollectImportsPass2In(alTail(alTail(xs)), mmods, bmap, true),
					nil,
				)
			} else {
				return xafCollectImportsPass2In(alTail(items), mmods, bmap, inMod)
			}
		} else {
			return xafCollectImportsPass2In(alTail(items), mmods, bmap, inMod)
		}
	}
}

// Second-pass scan resolving top-level and direct module `(import ...)` forms without unbounded nested-module recursion.
func xafCollectImportsPass2(items any, mmods any, bmap any) any {
	return xafCollectImportsPass2In(items, mmods, bmap, nil)
}

// Collect direct `(type ...)` alias definitions and nominal `struct`/`data` declarations in one scope.
func xafCollectScopeTypes(items any, owner any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "type") && (xafListLen(xs) == 3)) {
				hdrNd := xafItemNode(alHead(alTail(xs)))
				tname := xafTypeHdrName(hdrNd)
				return xafCollectScopeTypes(
					alTail(items),
					owner,
					func() any { if (tname == nil) { return acc }; return alPut(acc, tname, []any{xafTypeHdrTparams(hdrNd), xafItemNode(nth(2, xs)), owner, tname}) }(),
				)
			} else if ((alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "newtype")) &&
				pairp(alTail(xs))) {
				hdrNd := xafItemNode(alHead(alTail(xs)))
				sname := xafTypeHdrName(hdrNd)
				tag := func() any { if (alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)) && pairp(alTail(alAt(hdrNd, 1)))) { return alSym("nominal-param") }; return alSym("nominal") }()
				return xafCollectScopeTypes(
					alTail(items),
					owner,
					func() any { if ((sname == nil) || alHas(acc, sname)) { return acc }; return alPut(acc, sname, tag) }(),
				)
			} else {
				return xafCollectScopeTypes(alTail(items), owner, acc)
			}
		} else {
			return xafCollectScopeTypes(alTail(items), owner, acc)
		}
	}
}

// Collect raw local type and struct/data tables for every top-level `(module ...)` body in the file.
func xafCollectModRawTypes(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "module") && pairp(alTail(xs))) {
				modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if (modn == nil) {
					return xafCollectModRawTypes(alTail(items), acc)
				} else {
					mt := xafCollectScopeTypes(alTail(alTail(xs)), modn, map[any]any{})
					return xafCollectModRawTypes(
						alTail(items),
						func() any { if (alLen(mt) > 0) { return alPut(acc, modn, mt) }; return acc }(),
					)
				}
			} else {
				return xafCollectModRawTypes(alTail(items), acc)
			}
		} else {
			return xafCollectModRawTypes(alTail(items), acc)
		}
	}
}

// Overlay all key-value entries from one scope map onto another.
func xafMergeMapKeys(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		return xafMergeMapKeys(alTail(ks), src, alPut(dst, k, alGet(src, k)))
	}
}

// Bind exported module type aliases and nominal types into an importing scope map respecting `:as` and `:only`.
func xafBindImpTypesLoop(exps any, mt any, pfx any, alias any, onlymap any, hasOnly any, tmap any) any {
	if (exps == nil) {
		return tmap
	} else {
		tn := alHead(exps)
		if (!(alHas(mt, tn))) {
			return xafBindImpTypesLoop(alTail(exps), mt, pfx, alias, onlymap, hasOnly, tmap)
		} else {
			ent := alGet(mt, tn)
			inOnly := ((!alTruthy(hasOnly)) || alHas(onlymap, tn))
			t1 := func() any { if ((alias == nil) || alTruthy(inOnly)) { return alPut(tmap, alCat(pfx, "/", tn), ent) }; return tmap }()
			t2 := func() any { if ((alias == nil) && alTruthy(inOnly)) { return alPut(t1, tn, ent) }; return t1 }()
			return xafBindImpTypesLoop(alTail(exps), mt, pfx, alias, onlymap, hasOnly, t2)
		}
	}
}

// Apply in-file `(import ...)` clauses in one scope to bring exported module type aliases into view.
func xafApplyTypeImports(items any, rawMtypes any, mexports any, tmap any) any {
	if (items == nil) {
		return tmap
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "import") && pairp(alTail(xs))) {
				modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if ((modn == nil) || (!(alHas(rawMtypes, modn)))) {
					return xafApplyTypeImports(alTail(items), rawMtypes, mexports, tmap)
				} else {
					ok, alias, onlymap, _, hasOnly := xafParseMacrosImpOpts(alTail(alTail(xs)), nil, map[any]any{}, nil, nil)
					if (ok == nil) {
						return xafApplyTypeImports(alTail(items), rawMtypes, mexports, tmap)
					} else {
						pfx := func() any { if (alias == nil) { return modn }; return alias }()
						exps := alMapGetOr(mexports, modn, nil)
						mt := alGet(rawMtypes, modn)
						return xafApplyTypeImports(
							alTail(items),
							rawMtypes,
							mexports,
							xafBindImpTypesLoop(exps, mt, pfx, alias, onlymap, hasOnly, tmap),
						)
					}
				}
			} else {
				return xafApplyTypeImports(alTail(items), rawMtypes, mexports, tmap)
			}
		} else {
			return xafApplyTypeImports(alTail(items), rawMtypes, mexports, tmap)
		}
	}
}

// Build per-module effective type maps combining top-level types, module imports, and local overrides.
func xafBuildModTypeMaps(items any, topRaw any, rawMtypes any, mexports any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "module") && pairp(alTail(xs))) {
				modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if (modn == nil) {
					return xafBuildModTypeMaps(alTail(items), topRaw, rawMtypes, mexports, acc)
				} else {
					mRaw := alMapGetOr(rawMtypes, modn, map[any]any{})
					mImp := xafApplyTypeImports(alTail(alTail(xs)), rawMtypes, mexports, topRaw)
					mTmap := xafMergeMapKeys(mapKeys(mRaw), mRaw, mImp)
					return xafBuildModTypeMaps(alTail(items), topRaw, rawMtypes, mexports, alPut(acc, modn, mTmap))
				}
			} else {
				return xafBuildModTypeMaps(alTail(items), topRaw, rawMtypes, mexports, acc)
			}
		} else {
			return xafBuildModTypeMaps(alTail(items), topRaw, rawMtypes, mexports, acc)
		}
	}
}

// Collect the `!`-prefixed effect-variable names of one parameterized header `(Name !e ...)`.
func xafCollectHdrEvars(pitems any, acc any) any {
	if (pitems == nil) {
		return acc
	} else {
		pn := xafItemNode(alHead(pitems))
		if (alTruthy(xafIsSymNode(pn)) &&
			alTruthy(func() any {
				s := alAt(pn, 2)
				return ((alLen(s) > 1) && (alAt(s, 0) == 33))
			}())) {
			return xafCollectHdrEvars(alTail(pitems), alPut(acc, alAt(pn, 2), true))
		} else {
			return xafCollectHdrEvars(alTail(pitems), acc)
		}
	}
}

// Scan a scope's `type`/`struct`/`data`/`def` headers (descending into inline modules) for declared
// effect variables, so `!e` in a type argument is never mistaken for a unique `!Type` marker.
func xafCollectEvarsItems(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (!(alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1)))) {
			return xafCollectEvarsItems(alTail(items), acc)
		} else {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "module") && pairp(alTail(xs))) {
				return xafCollectEvarsItems(alTail(items), xafCollectEvarsItems(alTail(alTail(xs)), acc))
			} else if (alTruthy(xafTraitImplHeadP(hn)) && pairp(alTail(xs))) {
				hdr, members := xafSplitTraitImplHdr(hn, alTail(xs))
				h0 := xafItemNode(alHead(hdr))
				acc1 := func() any {
					if (alEqual(hn, "trait") && alEq(alAt(h0, 0), alSym("list")) && pairp(alAt(h0, 1))) {
						return xafCollectHdrEvars(alTail(alAt(h0, 1)), acc)
					} else if (alEqual(hn, "impl") &&
						pairp(alTail(hdr)) &&
						alEq(alAt(h0, 0), alSym("list")) &&
						pairp(alAt(h0, 1))) {
						return xafCollectHdrEvars(alAt(h0, 1), acc)
					} else {
						return acc
					}
				}()
				return xafCollectEvarsItems(alTail(items), xafCollectEvarsItems(members, acc1))
			} else if ((alEqual(hn, "type") ||
					alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "newtype") ||
					alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(xs))) {
				hdr := xafItemNode(alHead(alTail(xs)))
				return xafCollectEvarsItems(
					alTail(items),
					func() any { if (alEq(alAt(hdr, 0), alSym("list")) && pairp(alAt(hdr, 1))) { return xafCollectHdrEvars(alTail(alAt(hdr, 1)), acc) }; return acc }(),
				)
			} else {
				return xafCollectEvarsItems(alTail(items), acc)
			}
		}
	}
}

// Attach top-level and per-module type-alias maps onto the scope map when any type declarations exist.
func xafAttachTypeMaps(items any, mexports any, bmap any) any {
	topRaw := xafCollectScopeTypes(items, "", map[any]any{})
	rawMtypes := xafCollectModRawTypes(items, map[any]any{})
	if ((alLen(topRaw) == 0) && (alLen(rawMtypes) == 0)) {
		return bmap
	} else {
		topTmap := xafApplyTypeImports(items, rawMtypes, mexports, topRaw)
		allTmaps := xafBuildModTypeMaps(items, topRaw, rawMtypes, mexports, alPut(map[any]any{}, "", topTmap))
		return alPut(alPut(bmap, "__xaf_types__", topTmap), "__xaf_mtypes__", allTmaps)
	}
}

// Run both collection passes to build the macro/def/type-alias map alongside per-module macro and export tables.
func xafCollectMacrosWithMods(items any, acc any) (any, any, any) {
	b1, mmods, mexports := xafCollectTopPass1(items, acc, map[any]any{}, map[any]any{})
	b2 := xafCollectImportsPass2(items, mmods, b1)
	evars := xafCollectEvarsItems(items, map[any]any{})
	b2e := func() any { if (alLen(evars) == 0) { return b2 }; return alPut(b2, "__xaf_evars__", evars) }()
	b3 := xafAttachTypeMaps(items, mexports, b2e)
	return b3, mmods, mexports
}

// Convenience wrapper returning the collected macro map and per-module macro table.
func xafCollectMacrosWithMmods(items any, acc any) (any, any) {
	b2, mmods, _ := xafCollectMacrosWithMods(items, acc)
	return b2, mmods
}

// Convenience wrapper returning only the collected macro/def visibility map.
func xafCollectMacrosLoop(items any, acc any) any {
	b2, _, _ := xafCollectMacrosWithMods(items, acc)
	return b2
}

// Push the CST nodes of an item list onto an explicit traversal stack.
func xafPushItemNodes(items any, stk any) any {
	if (items == nil) {
		return stk
	} else {
		return xafPushItemNodes(alTail(items), alCons(xafItemNode(alHead(items)), stk))
	}
}

// Push CST nodes paired with their current quasiquote nesting depth onto a traversal stack.
func xafPushItemNodesQq(items any, qq any, stk any) any {
	if (items == nil) {
		return stk
	} else {
		return xafPushItemNodesQq(alTail(items), qq, alCons(alCons(xafItemNode(alHead(items)), qq), stk))
	}
}

// Expand a compound CST node onto the mention-search stack while updating quasiquote depth accurately.
func xafMentionsPushChildren(nd any, qq any, rem any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("quote")) {
		qstr := alAt(nd, 1)
		inner := xafItemNode(alAt(nd, 2))
		if alEqual(qstr, "'") {
			if (qq == 0) {
				return rem
			} else {
				return alCons(alCons(inner, qq), rem)
			}
		} else if alEqual(qstr, "`") {
			return alCons(alCons(inner, alWrap((qq + 1))), rem)
		} else if (alEqual(qstr, ",") || alEqual(qstr, ",@")) {
			return alCons(alCons(inner, func() any { if (qq > 0) { return alWrap((qq - 1)) }; return 0 }()), rem)
		} else {
			return alCons(alCons(inner, qq), rem)
		}
	} else if alEq(k, alSym("vec")) {
		return xafPushItemNodesQq(alAt(nd, 1), qq, rem)
	} else if alEq(k, alSym("dot")) {
		return alCons(alCons(xafItemNode(alAt(nd, 2)), qq), xafPushItemNodesQq(alAt(nd, 1), qq, rem))
	} else if alEq(k, alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return rem
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				if (qq == 0) {
					return rem
				} else {
					return xafPushItemNodesQq(alTail(items), qq, rem)
				}
			} else if alEqual(hn, "quasiquote") {
				return xafPushItemNodesQq(alTail(items), alWrap((qq + 1)), rem)
			} else if (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) {
				return xafPushItemNodesQq(
					alTail(items),
					func() any { if (qq > 0) { return alWrap((qq - 1)) }; return 0 }(),
					rem,
				)
			} else {
				return xafPushItemNodesQq(items, qq, rem)
			}
		}
	} else {
		return rem
	}
}

// Explicit-stack search checking whether a target symbol appears evaluated (qq=0) in a subtree.
func xafMentionsSymLoop(stk any, target any) any {
	if (stk == nil) {
		return nil
	} else {
		ent := alHead(stk)
		nd := alHead(ent)
		qq := alTail(ent)
		rem := alTail(stk)
		if alEq(alAt(nd, 0), alSym("atom")) {
			if ((qq == 0) && alTruthy(xafIsSymNode(nd)) && alEqual(alAt(nd, 2), target)) {
				return true
			} else {
				return xafMentionsSymLoop(rem, target)
			}
		} else {
			return xafMentionsSymLoop(xafMentionsPushChildren(nd, qq, rem), target)
		}
	}
}

// Determine if a CST subtree references a symbol in evaluated position (guarding against capture).
func xafMentionsSym(nd any, target any) any {
	return xafMentionsSymLoop([]any{alCons(nd, 0)}, target)
}

// Explicit-stack search checking if any symbol from a map appears evaluated in a subtree.
func xafMentionsAnyLoop(stk any, tmap any) any {
	if (stk == nil) {
		return nil
	} else {
		ent := alHead(stk)
		nd := alHead(ent)
		qq := alTail(ent)
		rem := alTail(stk)
		if alEq(alAt(nd, 0), alSym("atom")) {
			if ((qq == 0) && alTruthy(xafIsSymNode(nd)) && alHas(tmap, alAt(nd, 2))) {
				return true
			} else {
				return xafMentionsAnyLoop(rem, tmap)
			}
		} else {
			return xafMentionsAnyLoop(xafMentionsPushChildren(nd, qq, rem), tmap)
		}
	}
}

// Determine if a CST subtree references any symbol in a set (used for parallel-let safety).
func xafMentionsAny(nd any, tmap any) any {
	if (alLen(tmap) == 0) {
		return nil
	} else {
		return xafMentionsAnyLoop([]any{alCons(nd, 0)}, tmap)
	}
}

// t if nd contains (at quasiquote depth 0, outside quotes) a call whose head is a user/opaque macro.
// Such calls may expand to arbitrary symbols, so textual capture checks are unsound.
func xafHasUserMacCallLoop(stk any, bound any) any {
	if (stk == nil) {
		return nil
	} else {
		ent := alHead(stk)
		nd := alHead(ent)
		qq := alTail(ent)
		rem := alTail(stk)
		k := alAt(nd, 0)
		if (alEq(k, alSym("list")) && (qq == 0)) {
			items := alAt(nd, 1)
			hn := func() any { if pairp(items) { return xafSymLow(xafItemNode(alHead(items))) }; return nil }()
			if alEqual(hn, "quote") {
				return xafHasUserMacCallLoop(rem, bound)
			} else if alTruthy(xafIsUserMacP(hn, bound)) {
				return true
			} else {
				return xafHasUserMacCallLoop(xafMentionsPushChildren(nd, qq, rem), bound)
			}
		} else if (alEq(k, alSym("quote")) ||
			alEq(k, alSym("vec")) ||
			alEq(k, alSym("dot")) ||
			alEq(k, alSym("list"))) {
			return xafHasUserMacCallLoop(xafMentionsPushChildren(nd, qq, rem), bound)
		} else {
			return xafHasUserMacCallLoop(rem, bound)
		}
	}
}

// Check whether an expression contains an unquoted user/opaque macro call whose expansion could capture variables.
func xafHasUserMacCallP(nd any, bound any) any {
	return xafHasUserMacCallLoop([]any{alCons(nd, 0)}, bound)
}

// Check whether any item in a list contains an unquoted user or opaque macro call.
func xafItemsHaveUserMacCallP(items any, bound any) any {
	if (items == nil) {
		return nil
	} else if alTruthy(xafHasUserMacCallP(xafItemNode(alHead(items)), bound)) {
		return true
	} else {
		return xafItemsHaveUserMacCallP(alTail(items), bound)
	}
}

// t if nd contains (anywhere, including inside quotes) a compiler-internal __xa*/__xam* symbol.
func xafHasInternalSymLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		nd := alHead(stk)
		rem := alTail(stk)
		k := alAt(nd, 0)
		if alEq(k, alSym("atom")) {
			low := alAt(nd, 2)
			if (alTruthy(xafIsSymNode(nd)) && (alLen(low) >= 4) && alTruthy(stringEqAt(low, 0, "__xa"))) {
				return true
			} else {
				return xafHasInternalSymLoop(rem)
			}
		} else if alEq(k, alSym("quote")) {
			return xafHasInternalSymLoop(alCons(xafItemNode(alAt(nd, 2)), rem))
		} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
			return xafHasInternalSymLoop(xafPushItemNodes(alAt(nd, 1), rem))
		} else if alEq(k, alSym("dot")) {
			return xafHasInternalSymLoop(alCons(xafItemNode(alAt(nd, 2)), xafPushItemNodes(alAt(nd, 1), rem)))
		} else {
			return xafHasInternalSymLoop(rem)
		}
	}
}

// Check whether any item in a list references compiler-internal `__xa*` symbols.
func xafItemsHaveInternalSymP(items any) any {
	return xafHasInternalSymLoop(xafPushItemNodes(items, nil))
}

// Test whether any item in a list references a given symbol in evaluated position.
func xafItemsMentionSym(items any, target any) any {
	if (items == nil) {
		return nil
	} else if alTruthy(xafMentionsSym(xafItemNode(alHead(items)), target)) {
		return true
	} else {
		return xafItemsMentionSym(alTail(items), target)
	}
}

// Check whether a node is an atom or simple quote that cannot have evaluation side effects.
func xafPureAtomP(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return true
	} else if alEq(k, alSym("quote")) {
		return alEqual(alAt(nd, 1), "'")
	} else if (alEq(k, alSym("list")) && alEqual(xafListHeadLow(nd), "quote")) {
		return true
	} else {
		return nil
	}
}

// Verify that all intermediate arguments in a nested call are pure atoms so unwrapping preserves evaluation order.
func xafAllPureAtomsP(items [][]any) bool {
	return xafAllP(
		items,
		func(it any) any {
			return xafPureAtomP(xafItemNode(it))
		},
	)
}

// Recognize pure constant literals (nil, t, numbers, strings, quoted atoms) safe to deduplicate in guards.
func xafPureLiteralP(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		raw := alAt(nd, 1)
		low := alAt(nd, 2)
		return alOr(
			alEqual(low, "nil"),
			func() any {
				return alOr(
					alEqual(low, "t"),
					func() any {
						return alOr(((alLen(raw) > 0) && (alAt(raw, 0) == 34)), func() any { return xafAtomIsNumP(raw) })
					},
				)
			},
		)
	} else if alEq(k, alSym("quote")) {
		return (alEqual(alAt(nd, 1), "'") && alEq(alAt(xafItemNode(alAt(nd, 2)), 0), alSym("atom")))
	} else if (alEq(k, alSym("list")) &&
		alEqual(xafListHeadLow(nd), "quote") &&
		(xafListLen(alAt(nd, 1)) == 2)) {
		return alEq(alAt(xafItemNode(alHead(alTail(alAt(nd, 1)))), 0), alSym("atom"))
	} else {
		return nil
	}
}

// Recursively compare two item lists for structural AST equality ignoring comments and spans.
func xafNodeStructEqList(xs any, ys any) any {
	if ((xs == nil) && (ys == nil)) {
		return true
	} else if ((xs == nil) || (ys == nil)) {
		return nil
	} else if alTruthy(xafNodeStructEq(xafItemNode(alHead(xs)), xafItemNode(alHead(ys)))) {
		return xafNodeStructEqList(alTail(xs), alTail(ys))
	} else {
		return nil
	}
}

// Compare two CST nodes for canonical structural equality (using lowercased symbol keys and atom-kind parity).
func xafNodeStructEq(a any, b any) any {
	ka := alAt(a, 0)
	kb := alAt(b, 0)
	if (!(alEq(ka, kb))) {
		return nil
	} else if alEq(ka, alSym("atom")) {
		return (alEq(xafIsSymNode(a), xafIsSymNode(b)) && alEqual(alAt(a, 2), alAt(b, 2)))
	} else if alEq(ka, alSym("quote")) {
		return alAnd(
			alEqual(alAt(a, 1), alAt(b, 1)),
			func() any {
				return xafNodeStructEq(xafItemNode(alAt(a, 2)), xafItemNode(alAt(b, 2)))
			},
		)
	} else if (alEq(ka, alSym("list")) || alEq(ka, alSym("vec"))) {
		return xafNodeStructEqList(alAt(a, 1), alAt(b, 1))
	} else if alEq(ka, alSym("dot")) {
		return alAnd(
			xafNodeStructEqList(alAt(a, 1), alAt(b, 1)),
			func() any {
				return xafNodeStructEq(xafItemNode(alAt(a, 2)), xafItemNode(alAt(b, 2)))
			},
		)
	} else {
		return nil
	}
}

// Extract the bound variable name from either a plain `x` or typed `(x Type)` binding LHS.
func xafBndLhsSym(bndNd any) any {
	if (alEq(alAt(bndNd, 0), alSym("list")) && (xafListLen(alAt(bndNd, 1)) == 2)) {
		lhs := xafItemNode(alHead(alAt(bndNd, 1)))
		if alTruthy(xafIsSymNode(lhs)) {
			return alAt(lhs, 2)
		} else if (alEq(alAt(lhs, 0), alSym("list")) &&
			pairp(alAt(lhs, 1)) &&
			alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(lhs, 1)))))) {
			return alAt(xafItemNode(alHead(alAt(lhs, 1))), 2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extract the bound variable name only when the binding LHS is an untyped plain symbol.
func xafBndPlainSym(bndNd any) any {
	if (alEq(alAt(bndNd, 0), alSym("list")) && (xafListLen(alAt(bndNd, 1)) == 2)) {
		lhs := xafItemNode(alHead(alAt(bndNd, 1)))
		if alTruthy(xafIsSymNode(lhs)) {
			return alAt(lhs, 2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return the RHS expression item of a two-element `(lhs rhs)` let-binding node.
func xafBndRhsItem(bndNd any) any {
	return alHead(alTail(alAt(bndNd, 1)))
}

// Verify that a let-binding node is a well-formed 2-element list with a recognizable LHS symbol.
func xafBndValidP(bndNd any) any {
	return (alEq(alAt(bndNd, 0), alSym("list")) &&
		(xafListLen(alAt(bndNd, 1)) == 2) &&
		(!(xafBndLhsSym(bndNd) == nil)))
}

// Ensure every binding in a let/let* header is well-formed before attempting flattening.
func xafAllBndsValidP(bitems [][]any) bool {
	return xafAllP(
		bitems,
		func(it any) any {
			return xafBndValidP(xafItemNode(it))
		},
	)
}

// Walk parallel `let` bindings checking that no RHS or typed-binder annotation mentions an earlier binder in the same header.
func xafParLetSeqSafeLoop(bitems any, seen any, bound any) any {
	if (bitems == nil) {
		return true
	} else {
		bnd := xafItemNode(alHead(bitems))
		nm := xafBndLhsSym(bnd)
		lhs := xafItemNode(alHead(alAt(bnd, 1)))
		lhsTys := func() any { if (alEq(alAt(lhs, 0), alSym("list")) && pairp(alAt(lhs, 1))) { return alTail(alAt(lhs, 1)) }; return nil }()
		rhs := xafItemNode(xafBndRhsItem(bnd))
		if (alTruthy(xafMentionsAny(rhs, seen)) ||
			alTruthy(xafAnyP(
				lhsTys,
				func(it any) any {
					return xafMentionsAny(xafItemNode(it), seen)
				},
			)) ||
			((alLen(seen) > 0) &&
				(alTruthy(xafHasUserMacCallP(rhs, bound)) || alTruthy(xafItemsHaveUserMacCallP(lhsTys, bound))))) {
			return nil
		} else {
			return xafParLetSeqSafeLoop(
				alTail(bitems),
				func() any { if (nm == nil) { return seen }; return alPut(seen, nm, true) }(),
				bound,
			)
		}
	}
}

// Decide whether a parallel `let` can be safely converted to sequential `let*` without changing scoping.
func xafParLetSeqSafeP(bitems any, bound any) any {
	if ((bitems == nil) || (alTail(bitems) == nil)) {
		return true
	} else {
		return xafParLetSeqSafeLoop(bitems, map[any]any{}, bound)
	}
}

// Distinguish effect capability markers (`!io`, `!fs`, `!ffi`, etc.) from linear/unique `!Type` annotations.
func xafCapSymP(s any) any {
	return (alEqual(s, "!io") ||
		alEqual(s, "!fs") ||
		alEqual(s, "!fs-ro") ||
		alEqual(s, "!fs-rw") ||
		alEqual(s, "!net") ||
		alEqual(s, "!exec") ||
		alEqual(s, "!actors") ||
		alEqual(s, "!jit") ||
		alEqual(s, "!try") ||
		alEqual(s, "!dyn") ||
		alEqual(s, "!ffi") ||
		alEqual(s, "!pure"))
}

// Recognize built-in Alien type names and keywords so unresolved external types can be distinguished.
func xafIsBuiltinTypeNameP(s any) any {
	return (alEqual(s, "any") ||
		alEqual(s, "t") ||
		alEqual(s, "nil") ||
		alEqual(s, "_") ||
		alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "fixnum") ||
		alEqual(s, "num") ||
		alEqual(s, "number") ||
		alEqual(s, "f64") ||
		alEqual(s, "float") ||
		alEqual(s, "bool") ||
		alEqual(s, "boolean") ||
		alEqual(s, "str") ||
		alEqual(s, "string") ||
		alEqual(s, "sym") ||
		alEqual(s, "symbol") ||
		alEqual(s, "slice") ||
		alEqual(s, "bytes") ||
		alEqual(s, "chan") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec") ||
		alEqual(s, "vec") ||
		alEqual(s, "vector") ||
		alEqual(s, "pvec") ||
		alEqual(s, "map") ||
		alEqual(s, "record") ||
		alEqual(s, "pid") ||
		alEqual(s, "pair") ||
		alEqual(s, "list") ||
		alEqual(s, "?") ||
		alEqual(s, "or") ||
		alEqual(s, "tuple") ||
		alEqual(s, "future") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "values") ||
		alEqual(s, "struct") ||
		alEqual(s, "data") ||
		alEqual(s, "type") ||
		alEqual(s, "module") ||
		alEqual(s, "import"))
}

// Test whether a symbol string is a non-capability linear/unique `!Type` marker.
func xafBangTypeSymP(s any) any {
	return ((alLen(s) > 1) && (alAt(s, 0) == 33) && (!alTruthy(xafCapSymP(s))))
}

// Push type-argument CST nodes onto the uniqueness-resolution worklist under the caller's scope.
func xafPushTypeItems(items any, tmap any, tps any, topP any, stk any) any {
	if (items == nil) {
		return stk
	} else {
		return xafPushTypeItems(
			alTail(items),
			tmap,
			tps,
			topP,
			alCons([]any{xafItemNode(alHead(items)), tmap, tps, topP}, stk),
		)
	}
}

// Recognize nominal `struct`/`data` entries (0-arity or parameterized) in a scope type table.
func xafNominalEntryP(ent any) any {
	return (alEq(ent, alSym("nominal")) || alEq(ent, alSym("nominal-param")))
}

// Recognize a singleton symbol literal type (`'ok` or `(quote ok)`).
func xafIsSingletonTypeP(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("quote")) {
		return alAnd(alEqual(alAt(nd, 1), "'"), func() any { return xafIsSymNode(xafItemNode(alAt(nd, 2))) })
	} else if alEq(k, alSym("list")) {
		items := alAt(nd, 1)
		return alAnd(
			pairp(items),
			func() any {
				return alAnd(
					pairp(alTail(items)),
					func() any {
						return alAnd(
							(alTail(alTail(items)) == nil),
							func() any {
								return alAnd(
									alEqual(xafSymLow(xafItemNode(alHead(items))), "quote"),
									func() any {
										return xafIsSymNode(xafItemNode(alHead(alTail(items))))
									},
								)
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Check whether any item in a union type arm list is a singleton symbol literal type.
func xafItemsHaveSingletonTypeP(items [][]any) bool {
	return xafAnyP(
		items,
		func(it any) any {
			return xafIsSingletonTypeP(xafItemNode(it))
		},
	)
}

// Recognize built-in non-parameterized atomic base types valid as refinement bases.
func xafIsAtomicBaseTypeP(s any) any {
	return (alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "fixnum") ||
		alEqual(s, "f64") ||
		alEqual(s, "float") ||
		alEqual(s, "num") ||
		alEqual(s, "number") ||
		alEqual(s, "str") ||
		alEqual(s, "string") ||
		alEqual(s, "bool") ||
		alEqual(s, "boolean") ||
		alEqual(s, "sym") ||
		alEqual(s, "symbol") ||
		alEqual(s, "bytes") ||
		alEqual(s, "slice") ||
		alEqual(s, "any"))
}

// Recognize built-in parameterized type constructor heads (used to reject non-predicate type arguments).
func xafIsTypeCtorHeadP(s any) any {
	return (alEqual(s, "?") ||
		alEqual(s, "list") ||
		alEqual(s, "vec") ||
		alEqual(s, "vector") ||
		alEqual(s, "pvec") ||
		alEqual(s, "map") ||
		alEqual(s, "record") ||
		alEqual(s, "!record") ||
		alEqual(s, "pair") ||
		alEqual(s, "tuple") ||
		alEqual(s, "future") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "values") ||
		alEqual(s, "pid") ||
		alEqual(s, "chan") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Reject parameterized type constructors, keywords, and parameterized user types as refinement bases.
func xafIsRefinementBaseSymP(s any, tmap any) any {
	return alAnd(
		(!(s == nil)),
		func() any {
			return alAnd(
				(alLen(s) > 0),
				func() any {
					return alAnd(
						(!(alAt(s, 0) == 58)),
						func() any {
							return alAnd(
								(!(alAt(s, 0) == 33)),
								func() any {
									return alAnd(
										(!(alAt(s, 0) == 38)),
										func() any {
											return alAnd(
												(!(alEqual(s, "or") ||
													alEqual(s, "+") ||
													alEqual(s, "-") ||
													alEqual(s, "*") ||
													alTruthy(xafIsTypeCtorHeadP(s)) ||
													alEqual(s, "quote") ||
													alEqual(s, "quasiquote") ||
													alEqual(s, "unquote") ||
													alEqual(s, "unquote-splicing") ||
													alEqual(s, "struct") ||
													alEqual(s, "defstruct") ||
													alEqual(s, "data") ||
													alEqual(s, "type") ||
													alEqual(s, "module") ||
													alEqual(s, "import") ||
													alEqual(s, "trait") ||
													alEqual(s, "impl") ||
													alEqual(s, "->") ||
													alEqual(s, "nil") ||
													alEqual(s, "t") ||
													alEqual(s, "_"))),
												func() any {
													return func() any {
														if ((!(tmap == nil)) && alHas(tmap, s)) {
															ent := alGet(tmap, s)
															if alEq(ent, alSym("nominal")) {
																return true
															} else if alEq(ent, alSym("nominal-param")) {
																return nil
															} else {
																return (alLen(alAt(ent, 0)) == 0)
															}
														} else {
															return true
														}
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

// Disambiguate a Wave-T12 refinement type `(Base b p1 p2 ...)`: length >= 3, allowed base symbol,
// non-nil symbol binder, and all predicate elements are non-empty pair expressions; unknown imported
// heads additionally require the binder to occur in the predicates and reject type-constructor arms.
func xafIsRefinementTypeP(nd any, tmap any) any {
	return alAnd(
		alEq(alAt(nd, 0), alSym("list")),
		func() any {
			return func() any {
				items := alAt(nd, 1)
				return alAnd(
					pairp(items),
					func() any {
						return alAnd(
							pairp(alTail(items)),
							func() any {
								return alAnd(
									pairp(alTail(alTail(items))),
									func() any {
										return func() any {
											base := xafItemNode(alHead(items))
											binder := xafItemNode(alHead(alTail(items)))
											preds := alTail(alTail(items))
											return alAnd(
												xafIsSymNode(base),
												func() any {
													return func() any {
														bs := alAt(base, 2)
														return alAnd(
															xafIsRefinementBaseSymP(bs, tmap),
															func() any {
																return alAnd(
																	xafIsSymNode(binder),
																	func() any {
																		return func() any {
																			bnm := alAt(binder, 2)
																			return alAnd(
																				(!(alEqual(bnm, "nil"))),
																				func() any {
																					return alAnd(
																						(!alTruthy(xafIsKwSymP(binder))),
																						func() any {
																							return alAnd(
																								xafAllP(
																									preds,
																									func(it any) any {
																										pnd := xafItemNode(it)
																										return (alEq(alAt(pnd, 0), alSym("list")) && pairp(alAt(pnd, 1)))
																									},
																								),
																								func() any {
																									return alOr(
																										xafIsAtomicBaseTypeP(bs),
																										func() any {
																											return alOr(
																												((!(tmap == nil)) && alHas(tmap, bs)),
																												func() any {
																													return alAnd(
																														xafItemsMentionSym(preds, bnm),
																														func() any {
																															return xafAllP(
																																preds,
																																func(it any) any {
																																	ph := xafListHeadLow(xafItemNode(it))
																																	return ((ph == nil) || (!alTruthy(xafIsTypeCtorHeadP(ph))))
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
																		}()
																	},
																)
															},
														)
													}()
												},
											)
										}()
									},
								)
							},
						)
					},
				)
			}()
		},
	)
}

// Check whether an untouched single-line CST node extends past the given column budget.
func xafNodeOverColP(nd any, src any, limit any) any {
	st := xafNodeStart(nd)
	return alAnd(
		(st >= 0),
		func() any {
			return alAnd(
				(!(src == nil)),
				func() any {
					return func() any {
						en := xafNodeEnd(nd)
						col := xafNodeCol(nd)
						nl := bytesFindByte(src, st, 10)
						return (((nl < 0) || (nl >= en)) && (alWrap((col + alWrap((en - st)))) > limit))
					}()
				},
			)
		},
	)
}

// Return true when a parameterized type alias body can expose a type argument at top-level position.
func xafTypeAliasArgTopP(ebody any, etps any, ntmap any) any {
	if alTruthy(xafIsSymNode(ebody)) {
		return alHas(etps, alAt(ebody, 2))
	} else if (alEq(alAt(ebody, 0), alSym("list")) && pairp(alAt(ebody, 1))) {
		hd := xafItemNode(alHead(alAt(ebody, 1)))
		if (!alTruthy(xafIsSymNode(hd))) {
			return nil
		} else {
			hs := alAt(hd, 2)
			return (alEqual(hs, "or") ||
				((!alTruthy(xafIsBuiltinTypeNameP(hs))) &&
					(!((!(ntmap == nil)) && alTruthy(xafNominalEntryP(alGet(ntmap, hs)))))))
		}
	} else {
		return nil
	}
}

// True when a `!`-prefixed type argument names an effect variable declared by a header in this file
// (`(struct (Router !e) ...)`) rather than a linear/unique `!Type` ownership marker.
func xafEvarSymP(s any, evars any) bool {
	return ((!(evars == nil)) && alHas(evars, s))
}

// Search a type annotation AST (resolving local and module-scoped `(type ...)` aliases safely
// with cycle/DAG memoization) for any linear/unique `!Type` ownership marker.
func xafNodeHasBangTypeLoop(stk any, allTmaps any, hasExtImp any, evars any, seen any) any {
	if (stk == nil) {
		return nil
	} else {
		fr := alHead(stk)
		rem := alTail(stk)
		nd := alAt(fr, 0)
		tmap := alAt(fr, 1)
		tps := alAt(fr, 2)
		topP := alAt(fr, 3)
		k := alAt(nd, 0)
		if alTruthy(xafIsSymNode(nd)) {
			s := alAt(nd, 2)
			if alTruthy(xafBangTypeSymP(s)) {
				if alTruthy(xafEvarSymP(s, evars)) {
					return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
				} else {
					return true
				}
			} else if ((!(tps == nil)) && alHas(tps, s)) {
				return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
			} else if ((!(tmap == nil)) && alHas(tmap, s)) {
				ent := alGet(tmap, s)
				if (alTruthy(xafNominalEntryP(ent)) || (alLen(alAt(ent, 0)) > 0)) {
					return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
				} else {
					eowner := alAt(ent, 2)
					ckey := alCat(alStr(alLen(eowner)), ":", eowner, ":", alAt(ent, 3))
					if alHas(seen, ckey) {
						return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
					} else {
						ntmap := func() any { if (allTmaps == nil) { return tmap }; return alMapGetOr(allTmaps, eowner, tmap) }()
						return xafNodeHasBangTypeLoop(
							alCons([]any{alAt(ent, 1), ntmap, alAt(ent, 0), topP}, rem),
							allTmaps,
							hasExtImp,
							evars,
							alPut(seen, ckey, true),
						)
					}
				}
			} else if (alTruthy(topP) && alTruthy(hasExtImp) && (!alTruthy(xafIsBuiltinTypeNameP(s)))) {
				return true
			} else {
				return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
			}
		} else if alEq(k, alSym("list")) {
			items := alAt(nd, 1)
			if (items == nil) {
				return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
			} else {
				hdNd := xafItemNode(alHead(items))
				args := alTail(items)
				if (!alTruthy(xafIsSymNode(hdNd))) {
					return xafNodeHasBangTypeLoop(
						xafPushTypeItems(items, tmap, tps, nil, rem),
						allTmaps,
						hasExtImp,
						evars,
						seen,
					)
				} else {
					hs := alAt(hdNd, 2)
					if alTruthy(xafBangTypeSymP(hs)) {
						return true
					} else if (alEqual(hs, "struct") || alEqual(hs, "fn") || alEqual(hs, "function") || alEqual(hs, "quote")) {
						return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
					} else if alTruthy(xafIsRefinementTypeP(nd, tmap)) {
						return xafNodeHasBangTypeLoop(
							alCons([]any{hdNd, tmap, tps, topP}, rem),
							allTmaps,
							hasExtImp,
							evars,
							seen,
						)
					} else if ((!((!(tps == nil)) && alHas(tps, hs))) && (!(tmap == nil)) && alHas(tmap, hs)) {
						ent := alGet(tmap, hs)
						if alTruthy(xafNominalEntryP(ent)) {
							return xafNodeHasBangTypeLoop(
								xafPushTypeItems(args, tmap, tps, nil, rem),
								allTmaps,
								hasExtImp,
								evars,
								seen,
							)
						} else {
							etps := alAt(ent, 0)
							ebody := alAt(ent, 1)
							eowner := alAt(ent, 2)
							ntmap := func() any { if (allTmaps == nil) { return tmap }; return alMapGetOr(allTmaps, eowner, tmap) }()
							argTop := alAnd(topP, func() any { return xafTypeAliasArgTopP(ebody, etps, ntmap) })
							rem1 := xafPushTypeItems(args, tmap, tps, argTop, rem)
							ckey := alCat(alStr(alLen(eowner)), ":", eowner, ":", alAt(ent, 3))
							if alHas(seen, ckey) {
								return xafNodeHasBangTypeLoop(rem1, allTmaps, hasExtImp, evars, seen)
							} else {
								return xafNodeHasBangTypeLoop(
									alCons([]any{ebody, ntmap, etps, topP}, rem1),
									allTmaps,
									hasExtImp,
									evars,
									alPut(seen, ckey, true),
								)
							}
						}
					} else if (alTruthy(topP) &&
						alTruthy(hasExtImp) &&
						(!((!(tps == nil)) && alHas(tps, hs))) &&
						(!alTruthy(xafIsBuiltinTypeNameP(hs)))) {
						return true
					} else {
						return xafNodeHasBangTypeLoop(
							xafPushTypeItems(
								args,
								tmap,
								tps,
								func() any { if alEqual(hs, "or") { return topP }; return nil }(),
								rem,
							),
							allTmaps,
							hasExtImp,
							evars,
							seen,
						)
					}
				}
			}
		} else {
			return xafNodeHasBangTypeLoop(rem, allTmaps, hasExtImp, evars, seen)
		}
	}
}

// Walk the CST list spines to find uniqueness annotations or imports without a work cell per token.
// local
func xafItemsHaveUqOrImpLoop(items [][]any, stack [][][]any) bool {
	if (items == nil) {
		return (pairp(stack) && alTruthy(xafItemsHaveUqOrImpLoop(alHead(stack), alTail(stack))))
	} else {
		nd := xafItemNode(alHead(items))
		rest := alTail(items)
		kind := alAt(nd, 0)
		if alEq(kind, alSym("list")) {
			children := alAt(nd, 1)
			if (children == nil) {
				return xafItemsHaveUqOrImpLoop(rest, stack)
			} else if alEqual(xafSymLow(xafItemNode(alHead(children))), "import") {
				return true
			} else {
				return xafItemsHaveUqOrImpLoop(
					children,
					func() any { if (rest == nil) { return stack }; return alCons(rest, stack) }(),
				)
			}
		} else if (alEq(kind, alSym("atom")) &&
			alTruthy(alAt(nd, 6)) &&
			alTruthy(func() any {
				name := alAt(nd, 2)
				return ((alLen(name) > 1) && (alAt(name, 0) == 33) && (!alTruthy(xafCapSymP(name))))
			}())) {
			return true
		} else {
			return xafItemsHaveUqOrImpLoop(rest, stack)
		}
	}
}

// Check whether a typed binding or parameter carries (directly or via `(type ...)` aliases) a unique `!Type` annotation.
func xafLhsIsUniqP(lhsNd any, bmap any) any {
	return alAnd(
		alEq(alAt(lhsNd, 0), alSym("list")),
		func() any {
			return alAnd(
				pairp(alAt(lhsNd, 1)),
				func() any {
					return alAnd(
						pairp(alTail(alAt(lhsNd, 1))),
						func() any {
							return func() any {
								tmap := func() any { if (bmap == nil) { return nil }; return alGet(bmap, "__xaf_types__") }()
								allTmaps := func() any { if (bmap == nil) { return nil }; return alGet(bmap, "__xaf_mtypes__") }()
								fnTps := func() any { if (bmap == nil) { return nil }; return alGet(bmap, "__xaf_fn_tparams__") }()
								evars := func() any { if (bmap == nil) { return nil }; return alGet(bmap, "__xaf_evars__") }()
								hasExt := ((!(bmap == nil)) && (!(alMapGetOr(bmap, alSym("__xaf_ext_imp__"), nil) == nil)))
								return xafNodeHasBangTypeLoop(
									[]any{[]any{xafItemNode(alHead(alTail(alAt(lhsNd, 1)))), tmap, fnTps, true}},
									allTmaps,
									hasExt,
									evars,
									map[any]any{},
								)
							}()
						},
					)
				},
			)
		},
	)
}

// Record function/lambda/bind parameter names (tagging unique `!Type` and Wave-T18 `&` borrow params like unique ones,
// so no `->>` fold threads through them, and skipping `&rest`) in the lexical scope map.
func xafBindParamsMap(pitems any, bmap any) any {
	if (pitems == nil) {
		return bmap
	} else {
		pn := xafItemNode(alHead(pitems))
		if alTruthy(xafIsSymNode(pn)) {
			s := alAt(pn, 2)
			return xafBindParamsMap(
				alTail(pitems),
				func() any { if alEqual(s, "&rest") { return bmap }; return alPut(bmap, s, true) }(),
			)
		} else if (alEq(alAt(pn, 0), alSym("list")) &&
			pairp(alAt(pn, 1)) &&
			alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(pn, 1)))))) {
			nm := alAt(xafItemNode(alHead(alAt(pn, 1))), 2)
			if alEqual(nm, "&rest") {
				return xafBindParamsMap(alTail(pitems), bmap)
			} else {
				tag := func() any { if (alTruthy(xafLhsIsUniqP(pn, bmap)) || alTruthy(xafT18cBorParamP(pn))) { return alSym("uniq") }; return true }()
				return xafBindParamsMap(alTail(pitems), alPut(bmap, nm, tag))
			}
		} else {
			return xafBindParamsMap(alTail(pitems), bmap)
		}
	}
}

// Record let-binding LHS names (tagging unique `!Type` bindings) in the lexical scope map.
func xafBindLetBndsMap(bitems any, bmap any) any {
	if (bitems == nil) {
		return bmap
	} else {
		bnd := xafItemNode(alHead(bitems))
		nm := xafBndLhsSym(bnd)
		if (nm == nil) {
			return xafBindLetBndsMap(alTail(bitems), bmap)
		} else {
			lhsNd := xafItemNode(alHead(alAt(bnd, 1)))
			tag := func() any { if alTruthy(xafLhsIsUniqP(lhsNd, bmap)) { return alSym("uniq") }; return true }()
			return xafBindLetBndsMap(alTail(bitems), alPut(bmap, nm, tag))
		}
	}
}

// Record let-binding LHS names as shadowed in the lexical scope map.
func xafBindBndsMap(bitems any, bmap any) any {
	if (bitems == nil) {
		return bmap
	} else {
		nm := xafBndLhsSym(xafItemNode(alHead(bitems)))
		return xafBindBndsMap(
			alTail(bitems),
			func() any { if (nm == nil) { return bmap }; return alPut(bmap, nm, true) }(),
		)
	}
}

// Filter blank-line entries out of trivia lists, retaining only actual comment entries.
func xafStripBlankTriv(triv any, acc any) any {
	if (triv == nil) {
		return reverse(acc)
	} else if alEq(alHead(alHead(triv)), alSym("cmt")) {
		return xafStripBlankTriv(alTail(triv), alCons(alHead(triv), acc))
	} else {
		return xafStripBlankTriv(alTail(triv), acc)
	}
}

// Attach relocated comments to the front of a CST item's leading trivia so comments survive rewrites.
func xafPrependTrivToItem(extra any, it any) any {
	if (extra == nil) {
		return it
	} else {
		return xafMkItem(xafAppend(extra, xafItemTriv(it)), xafItemNode(it), xafItemEol(it))
	}
}

// Collect both leading and EOL comments from an absorbed wrapper item for lossless relocation.
func xafItemExtraCmts(it any) any {
	lead := xafStripBlankTriv(xafItemTriv(it), nil)
	eol := xafItemEol(it)
	if (alLen(eol) > 0) {
		return xafAppend(lead, []any{alCons(alSym("cmt"), eol)})
	} else {
		return lead
	}
}

// Create a synthetic symbol CST item with no trivia for newly synthesized form heads.
func xafMkSymItem(name any) any {
	return xafMkItem(nil, []any{alSym("atom"), name, stringDowncase(name), -1, -1, -1, true}, "")
}

// Create a synthetic list CST node (start=-1) that will be formatted by the emitter.
func xafMkListNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1}
}

// Create a synthetic type-position singleton `(or ...)` list node tagged for 88-column layout.
func xafMkTypeOrNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("type-or")}
}

// Split a non-empty list into its leading prefix elements and its final element.
func xafSplitLastLoop[A any](xs []A, acc []A) (any, any) {
	if (alTail(xs) == nil) {
		return reverse(acc), alHead(xs)
	} else {
		return xafSplitLastLoop(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Check whether a CST item carries any leading or end-of-line comments.
func xafItemHasCmtsP(it []any) bool {
	return ((!(xafStripBlankTriv(xafItemTriv(it), nil) == nil)) || (alLen(xafItemEol(it)) > 0))
}

// Check whether any item in a list carries comments that would be lost or reordered by a rewrite.
func xafItemsHaveCmtsP(items [][]any) bool {
	return xafAnyP(items, xafItemHasCmtsP)
}

// Match call (fn a1 ... ak target) or nested pure-arg (fn1 a... (fn2 b... target))
// where target does not occur in intermediate args and comments will not be dropped/reordered.
// Returns (values t step-pairs-list) in execution order, or (values nil nil).
func xafMatchThreadStep(nd any, target any, allowUnwrap any, bound any) (any, any) {
	if ((!(alEq(alAt(nd, 0), alSym("list")))) || (!(xafStripBlankTriv(alAt(nd, 2), nil) == nil))) {
		return nil, nil
	} else {
		items := alAt(nd, 1)
		if ((items == nil) || (alTail(items) == nil)) {
			return nil, nil
		} else {
			hdIt := alHead(items)
			hdNd := xafItemNode(hdIt)
			hn := xafSymLow(hdNd)
			if ((hn == nil) ||
				alEqual(hn, target) ||
				alTruthy(xafThreadBadHeadP(hn)) ||
				alTruthy(xafIsUserMacP(hn, bound)) ||
				alTruthy(xafHasKwArgP(alTail(items))) ||
				alTruthy(xafItemHasCmtsP(hdIt))) {
				return nil, nil
			} else {
				mid, lastIt := xafSplitLastLoop(alTail(items), nil)
				lastNd := xafItemNode(lastIt)
				if (alTruthy(xafItemsMentionSym(mid, target)) ||
					alTruthy(xafItemsHaveUserMacCallP(mid, bound)) ||
					alTruthy(xafItemHasCmtsP(lastIt))) {
					return nil, nil
				} else if (alTruthy(xafIsSymNode(lastNd)) && alEqual(alAt(lastNd, 2), target)) {
					stepNd := func() any { if (mid == nil) { return hdNd }; return xafMkListNode(alCons(xafMkItem(nil, hdNd, ""), mid), nil) }()
					return true, []any{alCons(nil, stepNd)}
				} else if (alTruthy(allowUnwrap) &&
					(!(alEqual(hn, "f64-vec-axpy"))) &&
					alEq(alAt(lastNd, 0), alSym("list")) &&
					alTruthy(xafAllPureAtomsP(mid)) &&
					(!alTruthy(xafItemsHaveCmtsP(mid)))) {
					ok, innerPairs := xafMatchThreadStep(lastNd, target, allowUnwrap, bound)
					if (ok == nil) {
						return nil, nil
					} else {
						stepNd := func() any { if (mid == nil) { return hdNd }; return xafMkListNode(alCons(xafMkItem(nil, hdNd, ""), mid), nil) }()
						return true, xafAppend(innerPairs, []any{alCons(nil, stepNd)})
					}
				} else {
					return nil, nil
				}
			}
		}
	}
}

// Convert matched thread-step nodes into CST items, attaching absorbed leading and EOL comments.
func xafPairsToStepItems(pairs any, leadCmts any, tailEol any, firstp any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := alHead(pairs)
		extra := alHead(p)
		nd := alTail(p)
		triv := func() any { if alTruthy(firstp) { return xafAppend(leadCmts, extra) }; return extra }()
		eol := func() any { if (alTail(pairs) == nil) { return tailEol }; return "" }()
		it := xafMkItem(triv, nd, eol)
		return xafPairsToStepItems(alTail(pairs), leadCmts, tailEol, nil, alCons(it, acc))
	}
}

// Walk bindings backwards from body to find longest sound thread-last suffix.
// rbitems: reversed list of binding items (b_N, b_{N-1}, ...)
// cur-step-items: accumulated step items (in forward order)
// absorbed: number of bindings absorbed so far
// Returns (values prefix-bitems-rev init-item steps-items absorbed-cnt)
func xafThreadSuffixLoop(rbitems any, curVar any, curStepItems any, absorbed any, allowUnwrap any, bound any) (any, any, any, any) {
	if (rbitems == nil) {
		return nil, nil, curStepItems, absorbed
	} else {
		bi := alHead(rbitems)
		bnd := xafItemNode(bi)
		vnm := xafBndPlainSym(bnd)
		if ((vnm == nil) || (!(alEqual(vnm, curVar)))) {
			return rbitems, nil, curStepItems, absorbed
		} else {
			lhsIt := alHead(alAt(bnd, 1))
			rhsIt := xafBndRhsItem(bnd)
			rhsNd := xafItemNode(rhsIt)
			remRb := alTail(rbitems)
			bPre := xafAppend(xafStripBlankTriv(xafItemTriv(bi), nil), xafItemExtraCmts(lhsIt))
			bPost := xafAppend(
				xafStripBlankTriv(alAt(bnd, 2), nil),
				func() any { if (alLen(xafItemEol(bi)) > 0) { return []any{alCons(alSym("cmt"), xafItemEol(bi))} }; return nil }(),
			)
			stepsPost := func() any { if (pairp(curStepItems) && (!(bPost == nil))) { return alCons(xafPrependTrivToItem(bPost, alHead(curStepItems)), alTail(curStepItems)) }; return curStepItems }()
			if (remRb == nil) {
				return nil, xafPrependTrivToItem(bPre, rhsIt), stepsPost, alWrap((absorbed + 1))
			} else {
				prevBnd := xafItemNode(alHead(remRb))
				prevVar := xafBndPlainSym(prevBnd)
				if (prevVar == nil) {
					return remRb, xafPrependTrivToItem(bPre, rhsIt), stepsPost, alWrap((absorbed + 1))
				} else {
					ok, stPairs := xafMatchThreadStep(rhsNd, prevVar, allowUnwrap, bound)
					if ((ok == nil) ||
						((!(alEqual(prevVar, curVar))) &&
							(alTruthy(xafItemsMentionSym(stepsPost, prevVar)) ||
								alTruthy(xafItemsHaveUserMacCallP(stepsPost, bound))))) {
						return remRb, xafPrependTrivToItem(bPre, rhsIt), stepsPost, alWrap((absorbed + 1))
					} else {
						lead := xafAppend(bPre, xafStripBlankTriv(xafItemTriv(rhsIt), nil))
						newIts := xafPairsToStepItems(stPairs, lead, xafItemEol(rhsIt), true, nil)
						return xafThreadSuffixLoop(
							remRb,
							prevVar,
							xafAppend(newIts, stepsPost),
							alWrap((absorbed + 1)),
							allowUnwrap,
							bound,
						)
					}
				}
			}
		}
	}
}

// Return the peelable leaf symbol key if an initial call peels safely to a non-unique symbol
// without reordering side effects, borrows, or comments; otherwise nil.
func xafPeelLeafSafeSym(nd any, bound any) any {
	if alTruthy(xafIsSymNode(nd)) {
		s := alAt(nd, 2)
		if alEq(alGet(bound, s), alSym("uniq")) {
			return nil
		} else {
			return s
		}
	} else if (alEq(alAt(nd, 0), alSym("list")) &&
		(xafStripBlankTriv(alAt(nd, 2), nil) == nil) &&
		pairp(alAt(nd, 1)) &&
		pairp(alTail(alAt(nd, 1)))) {
		items := alAt(nd, 1)
		hdIt := alHead(items)
		hn := xafSymLow(xafItemNode(hdIt))
		if ((hn == nil) ||
			alEqual(hn, "f64-vec-axpy") ||
			alTruthy(xafThreadBadHeadP(hn)) ||
			alTruthy(xafIsUserMacP(hn, bound)) ||
			alTruthy(xafHasKwArgP(alTail(items))) ||
			alTruthy(xafItemHasCmtsP(hdIt))) {
			return nil
		} else {
			mid, lastIt := xafSplitLastLoop(alTail(items), nil)
			if (alTruthy(xafAllPureAtomsP(mid)) &&
				(!alTruthy(xafItemsHaveCmtsP(mid))) &&
				(!alTruthy(xafItemHasCmtsP(lastIt)))) {
				leaf := xafPeelLeafSafeSym(xafItemNode(lastIt), bound)
				if ((!(leaf == nil)) && (!(alTruthy(xafItemsMentionSym(mid, leaf))))) {
					return leaf
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Optionally peel init-item = (fn a1 ... ak init0) -> init0 + (fn a1 ... ak)
// recursively while evaluation order, borrow/consume order, comment order, and !T uniqueness are preserved.
func xafMaybePeelInit(initIt any, steps any, bound any, allowNested any) (any, any) {
	nd := xafItemNode(initIt)
	if ((!(alEq(alAt(nd, 0), alSym("list")))) || (!(xafStripBlankTriv(alAt(nd, 2), nil) == nil))) {
		return initIt, steps
	} else {
		items := alAt(nd, 1)
		if ((items == nil) || (alTail(items) == nil)) {
			return initIt, steps
		} else {
			hdIt := alHead(items)
			hdNd := xafItemNode(hdIt)
			hn := xafSymLow(hdNd)
			if ((hn == nil) ||
				alEqual(hn, "f64-vec-axpy") ||
				alTruthy(xafThreadBadHeadP(hn)) ||
				alTruthy(xafIsUserMacP(hn, bound)) ||
				alTruthy(xafHasKwArgP(alTail(items))) ||
				alTruthy(xafItemHasCmtsP(hdIt))) {
				return initIt, steps
			} else {
				mid, lastIt := xafSplitLastLoop(alTail(items), nil)
				lastNd := xafItemNode(lastIt)
				okSym := alAnd(
					xafIsSymNode(lastNd),
					func() any {
						return ((!(alEq(alGet(bound, alAt(lastNd, 2)), alSym("uniq")))) &&
							(!(alTruthy(xafItemsMentionSym(mid, alAt(lastNd, 2))))) &&
							(!(alTruthy(xafItemsHaveUserMacCallP(mid, bound)))))
					},
				)
				nestLeaf := func() any {
					if (alTruthy(allowNested) &&
						alEq(alAt(lastNd, 0), alSym("list")) &&
						alTruthy(xafAllPureAtomsP(mid))) {
						return xafPeelLeafSafeSym(lastNd, bound)
					} else {
						return nil
					}
				}()
				okNest := ((!(nestLeaf == nil)) && (!(alTruthy(xafItemsMentionSym(mid, nestLeaf)))))
				if ((alTruthy(okSym) || alTruthy(okNest)) &&
					(!alTruthy(xafItemHasCmtsP(lastIt))) &&
					(!alTruthy(xafItemsHaveCmtsP(mid)))) {
					initCmts := xafStripBlankTriv(xafItemTriv(initIt), nil)
					stNd := func() any { if (mid == nil) { return hdNd }; return xafMkListNode(alCons(xafMkItem(nil, hdNd, ""), mid), nil) }()
					stIt := xafMkItem(nil, stNd, xafItemEol(initIt))
					newInit := xafMkItem(initCmts, lastNd, "")
					return xafMaybePeelInit(newInit, alCons(stIt, steps), bound, allowNested)
				} else {
					return initIt, steps
				}
			}
		}
	}
}

// Match body against last-var: either a normal call (fn ... last-var) OR an existing (->> init s1 ...)
// where init is last-var (or matches last-var) and last-var does not occur in s1...
func xafMatchThreadBody(bodyIt any, lastVar any, allowUnwrap any, bound any) (any, any, any) {
	bnd := xafItemNode(bodyIt)
	if (alEqual(xafListHeadLow(bnd), "->>") &&
		pairp(alTail(alAt(bnd, 1))) &&
		(!(alTruthy(xafItemHasCmtsP(alHead(alAt(bnd, 1))))))) {
		args := alTail(alAt(bnd, 1))
		initIt := alHead(args)
		initNd := xafItemNode(initIt)
		steps := alTail(args)
		blead := xafStripBlankTriv(xafItemTriv(bodyIt), nil)
		beol := func() any { if (alLen(xafItemEol(bodyIt)) > 0) { return []any{alCons(alSym("cmt"), xafItemEol(bodyIt))} }; return nil }()
		btr := xafAppend(xafStripBlankTriv(alAt(bnd, 2), nil), beol)
		if (alTruthy(xafItemsMentionSym(steps, lastVar)) ||
			alTruthy(xafItemsHaveUserMacCallP(steps, bound))) {
			return nil, nil, nil
		} else if (alTruthy(xafIsSymNode(initNd)) && alEqual(alAt(initNd, 2), lastVar) && pairp(steps)) {
			icmts := xafAppend(blead, xafItemExtraCmts(initIt))
			steps2 := alCons(xafPrependTrivToItem(icmts, alHead(steps)), alTail(steps))
			return true, steps2, btr
		} else {
			ok, bpairs := xafMatchThreadStep(initNd, lastVar, allowUnwrap, bound)
			if (ok == nil) {
				return nil, nil, nil
			} else {
				ilead := xafAppend(blead, xafStripBlankTriv(xafItemTriv(initIt), nil))
				psteps := xafPairsToStepItems(bpairs, ilead, xafItemEol(initIt), true, nil)
				return true, xafAppend(psteps, steps), btr
			}
		}
	} else {
		ok, bpairs := xafMatchThreadStep(bnd, lastVar, allowUnwrap, bound)
		if (ok == nil) {
			return nil, nil, nil
		} else {
			blead := xafStripBlankTriv(xafItemTriv(bodyIt), nil)
			firstSteps := xafPairsToStepItems(bpairs, blead, xafItemEol(bodyIt), true, nil)
			return true, firstSteps, nil
		}
	}
}

// Try turning suffix of (let* bnds-it body-it) into (->> ...)
// Requires >= 2 chained bindings (i.e. >= 3 expressions) so trivial 1-let stays readable.
func xafTryThreadLetstar(hdIt any, bndsIt any, bodyIt any, trail any, bound any) (any, any) {
	if alHas(bound, "->>") {
		return nil, nil
	} else {
		bndsNd := xafItemNode(bndsIt)
		bitems := alAt(bndsNd, 1)
		allowUnwrap := (alGet(bound, "__xaf_uq_file__") == nil)
		if ((bitems == nil) || (alTail(bitems) == nil)) {
			return nil, nil
		} else {
			rbitems := reverse(bitems)
			lastBnd := xafItemNode(alHead(rbitems))
			lastVar := xafBndPlainSym(lastBnd)
			if (lastVar == nil) {
				return nil, nil
			} else {
				ok, firstSteps0, btrail := xafMatchThreadBody(bodyIt, lastVar, allowUnwrap, bound)
				if (ok == nil) {
					return nil, nil
				} else {
					bAfter := xafAppend(
						xafStripBlankTriv(alAt(bndsNd, 2), nil),
						func() any { if (alLen(xafItemEol(bndsIt)) > 0) { return []any{alCons(alSym("cmt"), xafItemEol(bndsIt))} }; return nil }(),
					)
					firstSteps := func() any { if (pairp(firstSteps0) && (!(bAfter == nil))) { return alCons(xafPrependTrivToItem(bAfter, alHead(firstSteps0)), alTail(firstSteps0)) }; return firstSteps0 }()
					remRb, initIt, steps, absorbed := xafThreadSuffixLoop(rbitems, lastVar, firstSteps, 0, allowUnwrap, bound)
					if (absorbed < 2) {
						return nil, nil
					} else {
						hdCmts := xafAppend(xafItemExtraCmts(hdIt), xafStripBlankTriv(xafItemTriv(bndsIt), nil))
						pfx := reverse(remRb)
						initBound := xafBindLetBndsMap(pfx, bound)
						if (alHas(initBound, "->>") ||
							((!(pfx == nil)) && (!(alTail(pfx) == nil)) && alHas(bound, "let*"))) {
							return nil, nil
						} else {
							init2, steps2 := xafMaybePeelInit(initIt, steps, initBound, allowUnwrap)
							init3 := func() any { if ((pfx == nil) && (!(hdCmts == nil))) { return xafPrependTrivToItem(hdCmts, init2) }; return init2 }()
							thNd := xafMkListNode(alCons(xafMkSymItem("->>"), alCons(init3, steps2)), xafAppend(btrail, trail))
							if (pfx == nil) {
								return true, thNd
							} else {
								hdSym := func() any { if (alTail(pfx) == nil) { return "let" }; return "let*" }()
								pfx2 := func() any { if (hdCmts == nil) { return pfx }; return alCons(xafPrependTrivToItem(hdCmts, alHead(pfx)), alTail(pfx)) }()
								return true, xafMkListNode(
									[]any{
										xafMkSymItem(hdSym),
										xafMkItem(nil, xafMkListNode(pfx2, nil), ""),
										xafMkItem(nil, thNd, ""),
									},
									nil,
								)
							}
						}
					}
				}
			}
		}
	}
}

// Push CST item child nodes at `depth` onto the explicit depth-check worklist.
// local
func xafDepthPushItems(items [][]any, depth int64, stk []AlPair) []AlPair {
	if (items == nil) {
		return stk
	} else {
		return xafDepthPushItems(alTail(items), depth, alCons(alCons(xafItemNode(alHead(items)), depth), stk))
	}
}

// Explicit-stack O(1)-call-stack check returning true when any CST list, vec, dot, or quote nests deeper than `limit`.
// local
func xafDepthGtLoop(stk []AlPair, limit int64) bool {
	if (stk == nil) {
		return nil
	} else {
		fr := alHead(stk)
		nd := alHead(fr)
		d := alTail(fr)
		rem := alTail(stk)
		k := alAt(nd, 0)
		if (d > limit) {
			return true
		} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
			return xafDepthGtLoop(xafDepthPushItems(alAt(nd, 1), alWrap((d + 1)), rem), limit)
		} else if alEq(k, alSym("dot")) {
			return xafDepthGtLoop(
				alCons(alCons(xafItemNode(alAt(nd, 2)), alWrap((d + 1))), xafDepthPushItems(alAt(nd, 1), alWrap((d + 1)), rem)),
				limit,
			)
		} else if alEq(k, alSym("quote")) {
			return xafDepthGtLoop(alCons(alCons(xafItemNode(alAt(nd, 2)), alWrap((d + 1))), rem), limit)
		} else {
			return xafDepthGtLoop(rem, limit)
		}
	}
}

// Return true when CST node `nd` exceeds safe recursive transform depth `limit` without using call-stack frames.
func xafNodeDepthGtP(nd []any, limit int64) bool {
	return xafDepthGtLoop([]any{alCons(nd, 0)}, limit)
}

// Transform A: Flatten nested (let ...) / (let* ...) into a single (let* ...) in O(N) time.
// Accumulates merged bindings in reverse (`racc-bnds`) and preserves every comment in exact source order.
func xafFlattenLetLoop(curNd any, raccBnds any, accTrail any, anyMerged any, bound any) (any, any) {
	items := alAt(curNd, 1)
	body := alTail(alTail(items))
	if ((anyMerged == nil) &&
		((body == nil) ||
			(!(alTail(body) == nil)) ||
			alTruthy(func() any {
				b0Hn := xafListHeadLow(xafItemNode(alHead(body)))
				return (!(alEqual(b0Hn, "let") || alEqual(b0Hn, "let*")))
			}()))) {
		return nil, curNd
	} else {
		hdIt := alHead(items)
		hn := xafSymLow(xafItemNode(hdIt))
		bndsIt := alHead(alTail(items))
		bndsNd := xafItemNode(bndsIt)
		curTrail := xafStripBlankTriv(alAt(curNd, 2), nil)
		if ((!(alEq(alAt(bndsNd, 0), alSym("list")))) ||
			(body == nil) ||
			(!(alTruthy(xafAllBndsValidP(alAt(bndsNd, 1)))))) {
			return nil, curNd
		} else {
			bitems := alAt(bndsNd, 1)
			isLet := alEqual(hn, "let")
			seqOk := func() any { if alTruthy(isLet) { return xafParLetSeqSafeP(bitems, bound) }; return true }()
			if ((anyMerged == nil) && (!alTruthy(seqOk))) {
				return nil, curNd
			} else {
				preBnds := xafAppend(xafItemExtraCmts(hdIt), xafStripBlankTriv(xafItemTriv(bndsIt), nil))
				bitems2 := func() any { if (pairp(bitems) && (!(preBnds == nil))) { return alCons(xafPrependTrivToItem(preBnds, alHead(bitems)), alTail(bitems)) }; return bitems }()
				nacc := xafRevAppend(bitems2, raccBnds)
				afterBnds0 := xafAppend(
					func() any { if (bitems == nil) { return preBnds }; return nil }(),
					xafStripBlankTriv(alAt(bndsNd, 2), nil),
				)
				afterBnds := func() any { if (alLen(xafItemEol(bndsIt)) > 0) { return xafAppend(afterBnds0, []any{alCons(alSym("cmt"), xafItemEol(bndsIt))}) }; return afterBnds0 }()
				ntrail := xafAppend(curTrail, accTrail)
				if (alTail(body) == nil) {
					b0It := alHead(body)
					b0Nd := xafItemNode(b0It)
					b0Hn := xafListHeadLow(b0Nd)
					if ((alEqual(b0Hn, "let") || alEqual(b0Hn, "let*")) &&
						(xafListLen(alAt(b0Nd, 1)) >= 3) &&
						alTruthy(func() any {
							ib := xafItemNode(alHead(alTail(alAt(b0Nd, 1))))
							return alAnd(
								alEq(alAt(ib, 0), alSym("list")),
								func() any {
									return alAnd(
										xafAllBndsValidP(alAt(ib, 1)),
										func() any {
											return alOr(alEqual(b0Hn, "let*"), func() any { return xafParLetSeqSafeP(alAt(ib, 1), bound) })
										},
									)
								},
							)
						}())) {
						b0Lead := xafAppend(afterBnds, xafStripBlankTriv(xafItemTriv(b0It), nil))
						b0Eol := func() any { if (alLen(xafItemEol(b0It)) > 0) { return []any{alCons(alSym("cmt"), xafItemEol(b0It))} }; return nil }()
						iitems := alAt(b0Nd, 1)
						ihdIt := xafPrependTrivToItem(b0Lead, alHead(iitems))
						nextNd := xafMkListNode(alCons(ihdIt, alTail(iitems)), alAt(b0Nd, 2))
						return xafFlattenLetLoop(nextNd, nacc, xafAppend(b0Eol, ntrail), true, bound)
					} else if alTruthy(anyMerged) {
						body2 := func() any { if (afterBnds == nil) { return body }; return alCons(xafPrependTrivToItem(afterBnds, alHead(body)), alTail(body)) }()
						return true, xafMkListNode(
							alCons(xafMkSymItem("let*"), alCons(xafMkItem(nil, xafMkListNode(reverse(nacc), nil), ""), body2)),
							ntrail,
						)
					} else {
						return nil, curNd
					}
				} else if alTruthy(anyMerged) {
					body2 := func() any { if (afterBnds == nil) { return body }; return alCons(xafPrependTrivToItem(afterBnds, alHead(body)), alTail(body)) }()
					return true, xafMkListNode(
						alCons(xafMkSymItem("let*"), alCons(xafMkItem(nil, xafMkListNode(reverse(nacc), nil), ""), body2)),
						ntrail,
					)
				} else {
					return nil, curNd
				}
			}
		}
	}
}

// Transform C: Nested else-if chains -> (cond ...)
// Reject `t`/`else`/`otherwise` as `if` tests when building `cond` so default clauses aren't misread.
func xafCondTestSafeP(tstNd any) any {
	low := xafSymLow(tstNd)
	return (!(alEqual(low, "t") || alEqual(low, "else") || alEqual(low, "otherwise")))
}

// Flatten a right-nested chain of 3-arg `if` forms (and trailing `cond`) into `cond` clauses while preserving comments.
func xafCollectElseifLoop(curNd any, accCls any, accTrail any) any {
	hn := xafListHeadLow(curNd)
	if (alEqual(hn, "if") && (xafListLen(alAt(curNd, 1)) == 4)) {
		items := alAt(curNd, 1)
		hdIt := alHead(items)
		tstIt := alHead(alTail(items))
		thnIt := nth(2, items)
		elsIt := nth(3, items)
		if (!alTruthy(xafCondTestSafeP(xafItemNode(tstIt)))) {
			return alValues(reverse(accCls), xafMkItem(nil, curNd, ""), accTrail)
		} else {
			clLead := xafAppend(xafItemExtraCmts(hdIt), xafStripBlankTriv(xafItemTriv(tstIt), nil))
			clNd := xafMkListNode([]any{xafMkItem(nil, xafItemNode(tstIt), xafItemEol(tstIt)), thnIt}, nil)
			clIt := xafMkItem(clLead, clNd, "")
			elsCmts := xafStripBlankTriv(xafItemTriv(elsIt), nil)
			elsEol := func() any { if (alLen(xafItemEol(elsIt)) > 0) { return []any{alCons(alSym("cmt"), xafItemEol(elsIt))} }; return nil }()
			elsNd := xafItemNode(elsIt)
			curTr := xafStripBlankTriv(alAt(curNd, 2), nil)
			ntrail := xafAppend(curTr, accTrail)
			if (alEqual(xafListHeadLow(elsNd), "if") &&
				(xafListLen(alAt(elsNd, 1)) == 4) &&
				alTruthy(xafCondTestSafeP(xafItemNode(alHead(alTail(alAt(elsNd, 1))))))) {
				eitems := alAt(elsNd, 1)
				ehd := xafPrependTrivToItem(elsCmts, alHead(eitems))
				nxt := xafMkListNode(alCons(ehd, alTail(eitems)), alAt(elsNd, 2))
				return xafCollectElseifLoop(nxt, alCons(clIt, accCls), xafAppend(elsEol, ntrail))
			} else if (alEqual(xafListHeadLow(elsNd), "cond") && pairp(alTail(alAt(elsNd, 1)))) {
				icls := alTail(alAt(elsNd, 1))
				ihdCmts := xafAppend(elsCmts, xafItemExtraCmts(alHead(alAt(elsNd, 1))))
				icls2 := func() any { if (ihdCmts == nil) { return icls }; return alCons(xafPrependTrivToItem(ihdCmts, alHead(icls)), alTail(icls)) }()
				allCls := xafAppend(reverse(alCons(clIt, accCls)), icls2)
				innerTr := xafStripBlankTriv(alAt(elsNd, 2), nil)
				return alValues(allCls, nil, xafAppend(innerTr, xafAppend(elsEol, ntrail)))
			} else {
				return alValues(reverse(alCons(clIt, accCls)), elsIt, ntrail)
			}
		}
	} else {
		return alValues(reverse(accCls), xafMkItem(nil, curNd, ""), accTrail)
	}
}

// Transform C: rewrite nested else-if chains into `(cond ...)` when `t` and `cond` are unshadowed.
func xafTryElseifToCond(nd any, bound any) (any, any) {
	if (alHas(bound, "t") || alHas(bound, "cond")) {
		return nil, nd
	} else {
		items := alAt(nd, 1)
		if (!(xafListLen(items) == 4)) {
			return nil, nd
		} else {
			elsNd := xafItemNode(nth(3, items))
			ehn := xafListHeadLow(elsNd)
			if ((alEqual(ehn, "if") && (xafListLen(alAt(elsNd, 1)) == 4)) ||
				(alEqual(ehn, "cond") && pairp(alTail(alAt(elsNd, 1))))) {
				cls, lastEls, trail := xafCollectElseifLoop(nd, nil, nil)
				if ((cls == nil) || ((!(lastEls == nil)) && (alTail(cls) == nil))) {
					return nil, nd
				} else {
					allCls := func() any {
						if (lastEls == nil) {
							return cls
						} else {
							tCl := xafMkItem(
								xafStripBlankTriv(xafItemTriv(lastEls), nil),
								xafMkListNode(
									[]any{xafMkSymItem("t"), xafMkItem(nil, xafItemNode(lastEls), xafItemEol(lastEls))},
									nil,
								),
								"",
							)
							return xafAppend(cls, []any{tCl})
						}
					}()
					return true, xafMkListNode(alCons(xafMkSymItem("cond"), allCls), trail)
				}
			} else {
				return nil, nd
			}
		}
	}
}

// Transform D: (if c1 (if c2 body alt) alt) -> (if (and c1 c2) body alt)
// Check that an existing `(and ...)` test has no inner wrapper comments blocking argument splicing.
func xafAndSpliceOkP(nd any) any {
	if (alEqual(xafListHeadLow(nd), "and") && pairp(alTail(alAt(nd, 1)))) {
		return ((!(alTruthy(xafItemHasCmtsP(alHead(alAt(nd, 1)))))) &&
			(xafStripBlankTriv(alAt(nd, 2), nil) == nil))
	} else {
		return true
	}
}

// Extract the operand list of an `(and ...)` node, or wrap a non-`and` test as a singleton list.
func xafAndParts(nd any) any {
	if (alEqual(xafListHeadLow(nd), "and") && pairp(alTail(alAt(nd, 1)))) {
		return alTail(alAt(nd, 1))
	} else {
		return []any{xafMkItem(nil, nd, "")}
	}
}

// Transform D: collapse `(if c1 (if c2 body alt) alt)` with identical pure-literal `alt` into `(if (and c1 c2) body alt)`.
func xafTryThenGuard(nd any, bound any) (any, any) {
	if alHas(bound, "and") {
		return nil, nd
	} else {
		items := alAt(nd, 1)
		if (!(xafListLen(items) == 4)) {
			return nil, nd
		} else {
			hd1It := alHead(items)
			tst1It := alHead(alTail(items))
			thn1It := nth(2, items)
			els1It := nth(3, items)
			thn1Nd := xafItemNode(thn1It)
			els1Nd := xafItemNode(els1It)
			if (alEqual(xafListHeadLow(thn1Nd), "if") &&
				(xafListLen(alAt(thn1Nd, 1)) == 4) &&
				alTruthy(xafPureLiteralP(els1Nd)) &&
				alTruthy(xafNodeStructEq(els1Nd, xafItemNode(nth(3, alAt(thn1Nd, 1)))))) {
				titems := alAt(thn1Nd, 1)
				hd2It := alHead(titems)
				tst2It := alHead(alTail(titems))
				bodyIt := nth(2, titems)
				els2It := nth(3, titems)
				if (alTruthy(xafItemHasCmtsP(hd1It)) ||
					alTruthy(xafItemHasCmtsP(hd2It)) ||
					(alLen(xafItemEol(tst1It)) > 0) ||
					(alLen(xafItemEol(tst2It)) > 0) ||
					(alLen(xafItemEol(thn1It)) > 0) ||
					alTruthy(xafItemHasCmtsP(els2It)) ||
					(!(xafStripBlankTriv(alAt(thn1Nd, 2), nil) == nil)) ||
					(!alTruthy(xafAndSpliceOkP(xafItemNode(tst1It)))) ||
					(!alTruthy(xafAndSpliceOkP(xafItemNode(tst2It))))) {
					return nil, nd
				} else {
					p1 := xafAndParts(xafItemNode(tst1It))
					p2 := xafAndParts(xafItemNode(tst2It))
					andNd := xafMkListNode(alCons(xafMkSymItem("and"), xafAppend(p1, p2)), nil)
					cmts := xafAppend(
						xafStripBlankTriv(xafItemTriv(tst1It), nil),
						xafAppend(
							xafStripBlankTriv(xafItemTriv(thn1It), nil),
							xafStripBlankTriv(xafItemTriv(tst2It), nil),
						),
					)
					return true, xafMkListNode(
						[]any{xafMkSymItem("if"), xafMkItem(cmts, andNd, ""), bodyIt, els1It},
						alAt(nd, 2),
					)
				}
			} else {
				return nil, nd
			}
		}
	}
}

// True for an exact Wave-T18 borrow head name, never a prefix (`&rest` is not a borrow).
func xafT18cBorNameP(s any) bool {
	return (stringp(s) &&
		alTruthy(func() any {
			l := stringDowncase(s)
			return (alEqual(l, "&vec") ||
				alEqual(l, "&map") ||
				alEqual(l, "&record") ||
				alEqual(l, "&strbuf") ||
				alEqual(l, "&i64-vec") ||
				alEqual(l, "&f64-vec") ||
				alEqual(l, "&f32-vec") ||
				alEqual(l, "&i32-vec") ||
				alEqual(l, "&u8-vec"))
		}()))
}

// True when a `(name Type ...)` parameter node's type is a borrow type (`&strbuf` or `(&vec T)`).
func xafT18cBorParamP(pn any) bool {
	return (alEq(alAt(pn, 0), alSym("list")) &&
		pairp(alAt(pn, 1)) &&
		pairp(alTail(alAt(pn, 1))) &&
		alTruthy(func() any {
			tn := xafItemNode(alHead(alTail(alAt(pn, 1))))
			if alTruthy(xafIsSymNode(tn)) {
				return xafT18cBorNameP(alAt(tn, 2))
			} else if (alEq(alAt(tn, 0), alSym("list")) &&
				pairp(alAt(tn, 1)) &&
				alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(tn, 1)))))) {
				return xafT18cBorNameP(alAt(xafItemNode(alHead(alAt(tn, 1))), 2))
			} else {
				return nil
			}
		}()))
}

