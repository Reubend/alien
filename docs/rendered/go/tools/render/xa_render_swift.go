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
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alReturnVal(v any) any { panic(v) }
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

// Return 4-space indentation for a Swift nesting level, fast-pathing depths 0..6.
func xarSwIndent(lvl int64) string {
	return xarIndent(lvl)
}

// Format a byte as a Swift `\u{NN}` scalar escape for ASCII control bytes or invalid UTF-8 bytes.
// local
func xarSwUByte(cc int64) string {
	return alCat("\\u{", xarHexNibble((alShr(cc, 4) & 15)), xarHexNibble((cc & 15)), "}")
}

// Map ASCII control characters, quotes, and backslashes to canonical Swift string escapes.
// local
func xarSwEscAscii(cc int64) string {
	__xar_case_k := cc
	switch __xar_case_k {
	case 0:
		return "\\0"
	case 9:
		return "\\t"
	case 10:
		return "\\n"
	case 13:
		return "\\r"
	case 34:
		return "\\\""
	case 92:
		return "\\\\"
	default:
		return xarSwUByte(cc)
	}
}

// Tail-recursively build a Swift double-quoted string literal preserving valid UTF-8 and escaping control/raw bytes.
// local
func xarSwEscapeStrLoop(s string, i int64, n int64, seg int64, acc any) string {
	if (i >= n) {
		return bytesConcat(alCons("\"", reverse(alCons("\"", xarCgeFlush(s, seg, i, acc)))))
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
				return xarSwEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarSwEscAscii(cc), xarCgeFlush(s, seg, i, acc)),
				)
			} else {
				return xarSwEscapeStrLoop(s, alWrap((i + 1)), n, seg, acc)
			}
		} else {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				return xarSwEscapeStrLoop(s, alWrap((i + k)), n, seg, acc)
			} else {
				return xarSwEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarSwUByte(cc), xarCgeFlush(s, seg, i, acc)),
				)
			}
		}
	}
}

// Wrap a byte string in a Swift double-quoted string literal safe against interpolation and raw bytes.
func xarSwEscapeStr(s string) string {
	return xarSwEscapeStrLoop(s, 0, alLen(s), 0, nil)
}

// Neutralize both `*/` and `/*` (plus NUL/newlines/bad UTF-8) inside nested Swift/Kotlin block comments.
// local
func xarSkSanitizeBlkLoop(s string, i int64, n int64, seg int64, acc any) string {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(xarCgeFlush(s, seg, i, acc)))
		}
	} else {
		cc := alAt(s, i)
		if ((cc == 0) || (cc == 10) || (cc == 13)) {
			return xarSkSanitizeBlkLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				alCons(" ", xarCgeFlush(s, seg, i, acc)),
			)
		} else if ((alWrap((i + 1)) < n) &&
			alTruthy(func() any {
				d := alAt(s, alWrap((i + 1)))
				return (((cc == 42) && (d == 47)) || ((cc == 47) && (d == 42)))
			}())) {
			return xarSkSanitizeBlkLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				alCons(" ", xarCgeFlush(s, seg, alWrap((i + 1)), acc)),
			)
		} else if alTruthy(xarCoreMLsPsP(s, i, n, cc)) {
			return xarSkSanitizeBlkLoop(
				s,
				alWrap((i + 3)),
				n,
				alWrap((i + 3)),
				alCons(" ", xarCgeFlush(s, seg, i, acc)),
			)
		} else if (cc >= 128) {
			bk := xarCppBidiLen(s, i, n)
			if (bk > 0) {
				return xarSkSanitizeBlkLoop(
					s,
					alWrap((i + bk)),
					n,
					alWrap((i + bk)),
					alCons("?", xarCgeFlush(s, seg, i, acc)),
				)
			} else {
				k := xarUtf8SeqLen(s, i, n)
				if (k > 0) {
					return xarSkSanitizeBlkLoop(s, alWrap((i + k)), n, seg, acc)
				} else {
					return xarSkSanitizeBlkLoop(
						s,
						alWrap((i + 1)),
						n,
						alWrap((i + 1)),
						alCons("?", xarCgeFlush(s, seg, i, acc)),
					)
				}
			}
		} else {
			return xarSkSanitizeBlkLoop(s, alWrap((i + 1)), n, seg, acc)
		}
	}
}

// Make text safe inside a Swift or Kotlin block comment (where `/*` nests).
func xarSkSanitizeBlkCmt(s string) string {
	return xarSkSanitizeBlkLoop(s, 0, alLen(s), 0, nil)
}

// Skip a Swift/Kotlin nested `/* ... */` block comment starting right after its opening `/*`.
// local
func xarSkSkipBlkCmt(s string, i int64, n int64, cdepth int64) int64 {
	if ((cdepth <= 0) || (i >= n)) {
		return i
	} else if ((alWrap((i + 2)) <= n) && alTruthy(stringEqAt(s, i, "/*"))) {
		return xarSkSkipBlkCmt(s, alWrap((i + 2)), n, alWrap((cdepth + 1)))
	} else if ((alWrap((i + 2)) <= n) && alTruthy(stringEqAt(s, i, "*/"))) {
		return xarSkSkipBlkCmt(s, alWrap((i + 2)), n, alWrap((cdepth - 1)))
	} else {
		return xarSkSkipBlkCmt(s, alWrap((i + 1)), n, cdepth)
	}
}

// Index of the first top-level ` /* ` trailing comment outside every `[...]`, `<...>`, and `(...)`
// of rendered Swift/Kotlin type `s` (ignoring `->` and nested `/* ... */`), or -1.
// local
func xarSkTopCmt(s string, i int64, n int64, depth int64) int64 {
	if (i >= n) {
		return -1
	} else if ((depth == 0) && (alWrap((i + 4)) <= n) && alTruthy(stringEqAt(s, i, " /* "))) {
		return i
	} else if ((alWrap((i + 2)) <= n) && alTruthy(stringEqAt(s, i, "/*"))) {
		return xarSkTopCmt(s, xarSkSkipBlkCmt(s, alWrap((i + 2)), n, 1), n, depth)
	} else if ((alWrap((i + 2)) <= n) && alTruthy(stringEqAt(s, i, "->"))) {
		return xarSkTopCmt(s, alWrap((i + 2)), n, depth)
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c == 91) || (c == 60) || (c == 40))
	}()) {
		return xarSkTopCmt(s, alWrap((i + 1)), n, alWrap((depth + 1)))
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c == 93) || (c == 62) || (c == 41))
	}()) {
		return xarSkTopCmt(
			s,
			alWrap((i + 1)),
			n,
			func() any { if (depth > 0) { return alWrap((depth - 1)) }; return 0 }(),
		)
	} else {
		return xarSkTopCmt(s, alWrap((i + 1)), n, depth)
	}
}

// True when `->` appears at top level (outside `[...]`, `<...>`, `(...)`, and `/* ... */`) in Swift/Kotlin type `s`.
// local
func xarSkTopArrowP(s string, i int64, n int64, depth int64) bool {
	if (i >= n) {
		return nil
	} else if ((alWrap((i + 2)) <= n) && alTruthy(stringEqAt(s, i, "/*"))) {
		return xarSkTopArrowP(s, xarSkSkipBlkCmt(s, alWrap((i + 2)), n, 1), n, depth)
	} else if ((alWrap((i + 2)) <= n) && alTruthy(stringEqAt(s, i, "->"))) {
		if (depth == 0) {
			return true
		} else {
			return xarSkTopArrowP(s, alWrap((i + 2)), n, depth)
		}
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c == 91) || (c == 60) || (c == 40))
	}()) {
		return xarSkTopArrowP(s, alWrap((i + 1)), n, alWrap((depth + 1)))
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c == 93) || (c == 62) || (c == 41))
	}()) {
		return xarSkTopArrowP(
			s,
			alWrap((i + 1)),
			n,
			func() any { if (depth > 0) { return alWrap((depth - 1)) }; return 0 }(),
		)
	} else {
		return xarSkTopArrowP(s, alWrap((i + 1)), n, depth)
	}
}

// Insert `?` on a rendered Swift/Kotlin type before any top-level trailing ` /* ... */` comment, avoiding `??`.
func xarSkMakeOptional(inner string) string {
	n := alLen(inner)
	cp := xarSkTopCmt(inner, 0, n, 0)
	base := func() any { if (cp >= 0) { return alSub(inner, 0, cp) }; return inner }()
	tail := func() any { if (cp >= 0) { return alSub(inner, cp, n) }; return "" }()
	blen := alLen(base)
	opt := func() any {
		if alTruthy(xarSkTopArrowP(base, 0, blen, 0)) {
			return alCat("(", base, ")?")
		} else if ((blen > 0) && (alAt(base, alWrap((blen - 1))) == 63)) {
			return base
		} else {
			return alCat(base, "?")
		}
	}()
	return alCat(opt, tail)
}

// Format a Swift/Kotlin `/* 'a | 'b */` singleton symbol comment with nested `/*` and `*/` neutralized.
func xarSkSymCmt(names any) string {
	joined := stringJoin(
		xarMapList(
			names,
			func(n any) any {
				return alCat("'", n)
			},
		),
		" | ",
	)
	return alCat(" /* ", xarSkSanitizeBlkCmt(joined), " */")
}

// Pre-scan an AST form list to collect every `(setq sym ...)` target symbol string into a map for mutability checks.
func xarSkCollectMuts(forms any, acc any) map[any]any {
	if (!pairp(forms)) {
		return acc
	} else {
		a := alHead(forms)
		if symbolp(a) {
			if alEq(a, alSym("quote")) {
				return acc
			} else if (alEq(a, alSym("setq")) && pairp(alTail(forms)) && symbolp(alHead(alTail(forms)))) {
				s := alStr(alHead(alTail(forms)))
				acc1 := func() any { if alHas(acc, s) { return acc }; return alPut(acc, s, true) }()
				return xarSkCollectMuts(alTail(alTail(forms)), acc1)
			} else {
				return xarSkCollectMuts(alTail(forms), acc)
			}
		} else if pairp(a) {
			return xarSkCollectMuts(alTail(forms), xarSkCollectMuts(a, acc))
		} else {
			return xarSkCollectMuts(alTail(forms), acc)
		}
	}
}

// Check whether a local symbol is mutated by `setq` in `scope-forms`, using `stbl[key]` as an O(1) fast-path filter.
func xarSkSymMutP(sym any, scopeForms any, key string, stbl any) bool {
	if (!symbolp(sym)) {
		return nil
	} else {
		m := func() any { if (stbl == nil) { return nil }; return alGet(stbl, key) }()
		if (m == nil) {
			return alHas(xarSkCollectMuts(scopeForms, map[any]any{}), alStr(sym))
		} else {
			return (alHas(m, alStr(sym)) && alHas(xarSkCollectMuts(scopeForms, map[any]any{}), alStr(sym)))
		}
	}
}

// Return the set of Swift reserved keywords escaped with backticks when used as identifiers.
func xarSwKwMap() map[any]any {
	return xarListToSet(
		[]any{
			"associatedtype",
			"await",
			"class",
			"deinit",
			"enum",
			"extension",
			"fileprivate",
			"func",
			"import",
			"init",
			"inout",
			"internal",
			"let",
			"open",
			"operator",
			"private",
			"precedencegroup",
			"protocol",
			"public",
			"rethrows",
			"static",
			"struct",
			"subscript",
			"typealias",
			"var",
			"break",
			"case",
			"catch",
			"continue",
			"default",
			"defer",
			"do",
			"else",
			"fallthrough",
			"for",
			"guard",
			"if",
			"in",
			"repeat",
			"return",
			"throw",
			"switch",
			"where",
			"while",
			"Any",
			"as",
			"false",
			"is",
			"nil",
			"self",
			"Self",
			"super",
			"throws",
			"true",
			"try",
		},
	)
}

// Ensure a Swift identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes keywords.
// local
func xarSwFixHead(s string, kw any) string {
	s1 := func() any { if ((alLen(s) == 0) || alTruthy(xarGoAllUnderP(s, 0, alLen(s)))) { return "v_" }; return s }()
	c0 := alAt(s1, 0)
	s2 := func() any { if ((c0 >= 48) && (c0 <= 57)) { return alCat("_", s1) }; return s1 }()
	if alHas(kw, s2) {
		return alCat("`", s2, "`")
	} else {
		return s2
	}
}

// Sanitize each dot-separated segment of a module path into Swift PascalCase namespace segments.
// local
func xarSwModPascalSegs(segs any, kw any, acc any) string {
	if (segs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarSwModPascalSegs(alTail(segs), kw, alCons(xarSwPascalIdent(alHead(segs), kw), acc))
	}
}

// Convert a dotted Alien module name into its Swift PascalCase enum namespace identifier.
func xarSwModNs(mlow string, kw any) string {
	return xarSwModPascalSegs(xarSplitDotLoop(mlow, 0, alLen(mlow), 0, nil), kw, nil)
}

// Compute the base lowerCamelCase Swift identifier for a raw symbol, preserving qualified `mod/member` paths.
// local
func xarSwSanitizeIdentBase(raw string, kw any) string {
	if alEqual(raw, "_") {
		return "_"
	} else {
		n := alLen(raw)
		sl := func() any {
			if (alEqual(raw, "/") ||
				alEqual(raw, "fx/") ||
				alEqual(raw, "f64/") ||
				(bytesFindByte(raw, 0, 47) < 0)) {
				return -1
			} else {
				return xarLastSlashLoop(raw, 0, n, -1)
			}
		}()
		if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
			pfx := alSub(raw, 0, sl)
			mem := alSub(raw, alWrap((sl + 1)), n)
			return alCat(xarSwModNs(stringDowncase(pfx), kw), ".", xarSwSanitizeIdent(mem, kw))
		} else {
			return xarSwFixHead(xarGoSanLoop(raw, 0, n, nil, nil), kw)
		}
	}
}

// Look up the injective mangled Swift identifier via `scache`, `mg:` override, or base camelCase sanitization.
func xarSwSanitizeIdent(raw string, kw any) string {
	if alEqual(raw, "_") {
		return "_"
	} else {
		sc := alGet(kw, alSym("scache"))
		hit := func() any { if (sc == nil) { return nil }; return alGet(sc, raw) }()
		if (!(hit == nil)) {
			return hit
		} else {
			mg := alGet(kw, alCat("mg: ", raw))
			if (!(mg == nil)) {
				return mg
			} else {
				return xarSwSanitizeIdentBase(raw, kw)
			}
		}
	}
}

// Convert a raw Alien name into a keyword-safe PascalCase Swift type or generic parameter name.
func xarSwPascalIdent(raw string, kw any) string {
	return xarSwFixHead(xarPascalLoop(raw, 0, alLen(raw), true, nil), kw)
}

// Convert a raw Alien identifier into a clean lowerCamelCase Swift enum case or field name.
func xarSwMemberIdent(raw string, kw any) string {
	s := xarGoSanLoop(stringDowncase(raw), 0, alLen(raw), nil, nil)
	return xarSwFixHead(s, kw)
}

// Strip surrounding backticks from a Swift identifier before appending a numeric disambiguation suffix.
// local
func xarSwUnquoteIdent(s string) string {
	n := alLen(s)
	if ((n >= 2) && (alAt(s, 0) == 96) && (alAt(s, alWrap((n - 1))) == 96)) {
		return alSub(s, 1, alWrap((n - 1)))
	} else {
		return s
	}
}

// Precompute base Swift identifiers and a raw-to-base map in one pass for collision assignment.
// local
func xarSwMangleBases(names any, kw any, bases any, bmap any) (any, any) {
	if (names == nil) {
		return bases, bmap
	} else {
		raw := alHead(names)
		b := xarSwSanitizeIdentBase(raw, kw)
		return xarSwMangleBases(alTail(names), kw, alPut(bases, b, true), alPut(bmap, raw, b))
	}
}

// Assign unique Swift identifiers across all program symbols while populating the `scache` memo table.
// local
func xarSwMangleAssign(names any, kw any, bases any, bmap any, taken any, ov any, scache any) (any, any, any) {
	if (names == nil) {
		return taken, ov, scache
	} else {
		raw := alHead(names)
		b := alGet(bmap, raw)
		cacheable := (bytesFindByte(raw, 0, 47) < 0)
		if (alEqual(raw, "_") || (!(alHas(taken, b)))) {
			return xarSwMangleAssign(
				alTail(names),
				kw,
				bases,
				bmap,
				alPut(taken, b, raw),
				ov,
				func() any { if alTruthy(cacheable) { return alPut(scache, raw, b) }; return scache }(),
			)
		} else {
			stem := xarSwUnquoteIdent(b)
			cand := xarMangleFresh(stem, 2, taken, bases)
			return xarSwMangleAssign(
				alTail(names),
				kw,
				bases,
				bmap,
				alPut(taken, cand, raw),
				alPut(ov, alCat("mg: ", raw), cand),
				func() any { if alTruthy(cacheable) { return alPut(scache, raw, cand) }; return scache }(),
			)
		}
	}
}

// Build the per-program Swift keyword, `scache`, and injective mangling table.
func xarSwBuildMangle(forms any, stbl any) map[any]any {
	kw00 := alPut(xarSwKwMap(), "qm-on", true)
	kw0 := xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, map[any]any{})))
	names := xarCollectSyms(forms, nil, map[any]any{}, nil)
	taken0 := alPut(map[any]any{}, "_", true)
	bases, bmap := xarSwMangleBases(names, kw0, map[any]any{}, map[any]any{})
	taken, ov, scache := xarSwMangleAssign(names, kw0, bases, bmap, taken0, map[any]any{}, map[any]any{})
	return alNarrow[map[any]any](alPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw0, ov)), alSym("scache"), scache))
}

// Fetch the prebuilt Swift mangling/keyword table from `stbl`, falling back to the base keyword set.
func xarSwStblKw(stbl any) map[any]any {
	k := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__kw_swift") }()
	if (k == nil) {
		return xarSwKwMap()
	} else {
		return k
	}
}

// Create a fresh Swift lexical scope environment backed by the symbol table's mangling map.
func xarSwEnvEmpty(stbl any) any {
	return []any{map[any]any{}, map[any]any{}, xarSwStblKw(stbl), nil, map[any]any{}, map[any]any{}}
}

// Allocate a collision-free Swift local variable name, appending numeric suffixes on shadowing collisions.
func xarSwEnvAlloc(rawSym any, env any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_v" }()
	kw := xarEnvKw(env)
	base := xarSwSanitizeIdent(raw, kw)
	rmap := xarEnvRmap(env)
	used := xarEnvUsed(env)
	chosen := func() any { if alHas(used, base) { return xarEnvFreshLoop(xarSwUnquoteIdent(base), 2, used, kw) }; return base }()
	nrmap := alPut(rmap, raw, chosen)
	nused := alPut(used, chosen, true)
	return chosen, []any{nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
}

// Allocate a fresh Swift local name while preserving `_` as the discard wildcard.
func xarSwEnvAllocWild(rawSym any, env any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_" }()
	if alEqual(raw, "_") {
		return "_", env
	} else {
		return xarSwEnvAlloc(rawSym, env)
	}
}

// Mark sanitized imported symbol names as used in the Swift scope environment.
// local
func xarSwAddUsedIdents(ks any, kw any, used any) any {
	if (ks == nil) {
		return used
	} else {
		return xarSwAddUsedIdents(alTail(ks), kw, alPut(used, xarSwSanitizeIdent(alHead(ks), kw), true))
	}
}

// Update Swift scope aliases and unqualified imports from an `(import ...)` form.
func xarSwEnvApplyImport(env any, f any, stbl any) any {
	if (!(pairp(alTail(f)) && symbolp(alHead(alTail(f))))) {
		return env
	} else {
		tm := stringDowncase(alStr(alHead(alTail(f))))
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
		apfx := func() any { if alTruthy(hasAl) { return stringDowncase(alStr(alias)) }; return tm }()
		al0 := xarEnvAliases(env)
		al1 := alPut(func() any { if (al0 == nil) { return map[any]any{} }; return al0 }(), apfx, tm)
		uq0 := func() any {
			m := xarEnvUnqual(env)
			if (m == nil) {
				return map[any]any{}
			} else {
				return m
			}
		}()
		uq1 := func() any {
			if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
				return xarEnvAddOnly(uq0, tm, onlys)
			} else if alTruthy(hasAl) {
				return uq0
			} else {
				expAll := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exp_all_", tm)) }()
				exps := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exps_", tm)) }()
				if ((!alTruthy(expAll)) && (!(exps == nil))) {
					return xarEnvAddKeys(uq0, tm, mapKeys(exps))
				} else {
					defs := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_defs_", tm)) }()
					if (defs == nil) {
						return uq0
					} else {
						return xarEnvAddKeys(uq0, tm, mapKeys(defs))
					}
				}
			}
		}()
		kw := xarEnvKw(env)
		u1 := xarSwAddUsedIdents(mapKeys(uq1), kw, xarEnvUsed(env))
		return xarEnvWithMod(xarEnvWithUsed(env, u1), xarEnvCurmod(env), al1, uq1)
	}
}

// Seed top-level or module-local function names into the Swift rename map so calls resolve cleanly.
// local
func xarSwSeedDefNames(forms any, rmap any, kw any) any {
	if (forms == nil) {
		return rmap
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(xarProperListLen(f) >= 3) &&
			(((alEq(alHead(f), alSym("def")) ||
						alEq(alHead(f), alSym("defun")) ||
						alEq(alHead(f), alSym("def-")) ||
						alEq(alHead(f), alSym("defun-local"))) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEq(alHead(f), alSym("defmacro")) && symbolp(alHead(alTail(f)))))) {
			_, raw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarSwSeedDefNames(alTail(forms), alPut(rmap, raw, xarSwSanitizeIdent(raw, kw)), kw)
		} else {
			return xarSwSeedDefNames(alTail(forms), rmap, kw)
		}
	}
}

// Seed a Swift scope environment with definition names in the current top-level or module scope.
func xarSwEnvSeedTopDefs(forms any, env any, stbl any) any {
	kw := xarEnvKw(env)
	rm := xarSwSeedDefNames(forms, xarEnvRmap(env), kw)
	return []any{rm, xarEnvUsed(env), kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
}

// Resolve a type or ADT name to its Swift PascalCase identifier, qualifying cross-module references with `ModNs.`.
func xarSwLookupPascal(raw string, env any, stbl any, kw any) string {
	tmod, mem := xarResolveModSym(raw, true, env, stbl)
	if (!(tmod == nil)) {
		qlow := alCat(tmod, "/", stringDowncase(mem))
		hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qlow)) }()
		mbase := xarSwFixHead(
			func() any { if (hit == nil) { return xarPascalLoop(mem, 0, alLen(mem), true, nil) }; return hit }(),
			kw,
		)
		cm := xarEnvCurmod(env)
		if ((!(cm == nil)) && alEqual(cm, tmod)) {
			return mbase
		} else {
			return alCat(xarSwModNs(tmod, kw), ".", mbase)
		}
	} else {
		n := alLen(raw)
		sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
		if ((sl > 0) &&
			(alWrap((sl + 1)) < n) &&
			alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw)) &&
			(!(alTruthy(xarTopTypeP(raw, stbl))))) {
			pfx := alSub(raw, 0, sl)
			mem_2 := alSub(raw, alWrap((sl + 1)), n)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", stringDowncase(raw))) }()
			mbase := xarSwFixHead(
				func() any { if (hit == nil) { return xarPascalLoop(mem_2, 0, alLen(mem_2), true, nil) }; return hit }(),
				kw,
			)
			return alCat(xarSwModNs(stringDowncase(pfx), kw), ".", mbase)
		} else {
			low := stringDowncase(raw)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", low)) }()
			base := func() any { if (hit == nil) { return xarPascalLoop(raw, 0, alLen(raw), true, nil) }; return hit }()
			return xarSwFixHead(base, kw)
		}
	}
}

// Resolve a value/function symbol reference in Swift, honoring locals, module qualifiers, and mangling.
func xarSwEnvLookup(raw string, env any, stbl any) string {
	hit := alGet(xarEnvRmap(env), raw)
	if alTruthy(hit) {
		return hit
	} else {
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tmod, mem := xarResolveModSym(raw, nil, env, stbl)
		if (!(tmod == nil)) {
			if ((!(cm == nil)) && alEqual(cm, tmod)) {
				return xarSwSanitizeIdent(mem, kw)
			} else {
				return alCat(xarSwModNs(tmod, kw), ".", xarSwSanitizeIdent(mem, kw))
			}
		} else {
			return xarSwSanitizeIdent(raw, kw)
		}
	}
}

// Map a packed Alien primitive vector head name to its Swift element type.
// local
func xarSwPrimVecElem(hn string) string {
	if alEqual(hn, "f64-vec") {
		return "Double"
	} else if alEqual(hn, "i64-vec") {
		return "Int64"
	} else if alEqual(hn, "f32-vec") {
		return "Float"
	} else if alEqual(hn, "i32-vec") {
		return "Int32"
	} else if alEqual(hn, "u8-vec") {
		return "UInt8"
	} else {
		return "Any"
	}
}

// Translate a list of Alien type expressions into Swift type strings.
func xarSwRenderTypeList(tys any, kw any, env any, stbl any, tpset any, acc any) any {
	if (!pairp(tys)) {
		return reverse(acc)
	} else {
		return xarSwRenderTypeList(
			alTail(tys),
			kw,
			env,
			stbl,
			tpset,
			alCons(xarSwRenderTypeTp(alHead(tys), kw, env, stbl, tpset), acc),
		)
	}
}

// Translate an atomic Alien type symbol into its idiomatic Swift type spelling.
// local
func xarSwRenderAtomType(ty any, kw any, env any, stbl any, effTp any) string {
	isb, nm := xarStripBang(stringDowncase(alStr(ty)))
	rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
	if ((!(effTp == nil)) && alHas(effTp, nm)) {
		hit := alGet(effTp, nm)
		if stringp(hit) {
			return hit
		} else {
			return xarSwPascalIdent(nm, kw)
		}
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return "Int64"
	} else if alEqual(nm, "int") {
		return "Int"
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return "Double"
	} else if alEqual(nm, "f32") {
		return "Float"
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return "Bool"
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return "String"
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return "String"
	} else if alEqual(nm, "f64-vec") {
		return "[Double]"
	} else if alEqual(nm, "i64-vec") {
		return "[Int64]"
	} else if alEqual(nm, "f32-vec") {
		return "[Float]"
	} else if alEqual(nm, "i32-vec") {
		return "[Int32]"
	} else if alEqual(nm, "u8-vec") {
		return "[UInt8]"
	} else if (alEqual(nm, "any") ||
		alEqual(nm, "val") ||
		alEqual(nm, "t") ||
		alEqual(nm, "num") ||
		alEqual(nm, "number")) {
		return "Any"
	} else if (alEqual(nm, "list") ||
		alEqual(nm, "vec") ||
		alEqual(nm, "vector") ||
		alEqual(nm, "pvec") ||
		alEqual(nm, "tuple")) {
		return "[Any]"
	} else if alEqual(nm, "map") {
		return "[AnyHashable: Any]"
	} else if alEqual(nm, "pair") {
		return "(Any, Any)"
	} else if alEqual(nm, "pid") {
		return "Any /* pid */"
	} else if alEqual(nm, "future") {
		return "Any /* future */"
	} else {
		return xarSwLookupPascal(rawSym, env, stbl, kw)
	}
}

// Return true when any rendered Swift union arm is optional (ends with `?`).
// local
func xarSwAnyOptP(ts XarStrlist) bool {
	if (ts == nil) {
		return nil
	} else if alTruthy(func() any {
		s := alHead(ts)
		return ((alLen(s) > 0) && (alAt(s, alWrap((alLen(s) - 1))) == 63))
	}()) {
		return true
	} else {
		return xarSwAnyOptP(alTail(ts))
	}
}

// Translate a compound Alien type form (optional, array, dictionary, tuple, function, union, generic) into Swift.
// local
func xarSwRenderCompoundType(ty any, kw any, env any, stbl any, tpset any, effTp any) string {
	_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
	args := xarStripEffTypeArgs(alTail(ty), hn, stbl, xarEnvToModCtx(env))
	if alEqual(hn, "?") {
		inner := func() any { if pairp(args) { return xarSwRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any?" }()
		return xarSkMakeOptional(inner)
	} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec")) {
		elem := func() any { if pairp(args) { return xarSwRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any" }()
		vlen := func() any { if alEqual(hn, "list") { return -1 }; return xarVecTailLen(args) }()
		slen := xarT12LenIdent(
			func() any { if alEqual(hn, "list") { return "" }; return xarT12VecTailLenSym(args, stbl, effTp) }(),
			kw,
		)
		if (alLen(slen) > 0) {
			return alCat("[", elem, "]", xarT12LenCmtS(slen))
		} else if (vlen < 0) {
			return alCat("[", elem, "]")
		} else {
			return alCat("[", elem, "]", xarLenCmt(vlen))
		}
	} else if alTruthy(xarPrimVecHeadP(hn)) {
		vlen := xarPrimVecLen(args)
		slen := xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw)
		if (alLen(slen) > 0) {
			return alCat("[", xarSwPrimVecElem(hn), "]", xarT12LenCmtS(slen))
		} else if (vlen < 0) {
			return alCat("[", xarSwPrimVecElem(hn), "]")
		} else {
			return alCat("[", xarSwPrimVecElem(hn), "]", xarLenCmt(vlen))
		}
	} else if alEqual(hn, "map") {
		kt := func() any { if pairp(args) { return xarSwRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "AnyHashable" }()
		vt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarSwRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "Any" }()
		return alCat("[", kt, ": ", vt, "]")
	} else if alEqual(hn, "pair") {
		at := func() any { if pairp(args) { return xarSwRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any" }()
		bt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarSwRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "Any" }()
		return alCat("(", at, ", ", bt, ")")
	} else if (alEqual(hn, "tuple") || alEqual(hn, "values")) {
		ts := xarSwRenderTypeList(args, kw, env, stbl, tpset, nil)
		if (ts == nil) {
			return "Void"
		} else if (alTail(ts) == nil) {
			return alHead(ts)
		} else {
			return alCat("(", stringJoin(ts, ", "), ")")
		}
	} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
		ps := func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarSwRenderTypeList(alHead(args), kw, env, stbl, tpset, nil) }; return nil }()
		rt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarSwRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "Any" }()
		return alCat("(", stringJoin(ps, ", "), ") -> ", rt)
	} else if alEqual(hn, "or") {
		sn := xarT12SymUnionNames(xarFlattenOrArgs(args))
		if (!(sn == nil)) {
			return alCat("String", xarSkSymCmt(sn))
		} else {
			ts := xarDedupStrs(xarStripBlkCmtsList(xarSwRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, nil), nil))
			if (ts == nil) {
				return "Any?"
			} else if (alTail(ts) == nil) {
				return alHead(ts)
			} else {
				return alCat(func() any { if alTruthy(xarSwAnyOptP(ts)) { return "Any? /* " }; return "Any /* " }(), xarSkSanitizeBlkCmt(stringJoin(ts, " | ")), " */")
			}
		}
	} else if alEqual(hn, "struct") {
		if (pairp(args) && (alTail(args) == nil)) {
			return xarSwRenderTypeTp(alHead(args), kw, env, stbl, tpset)
		} else {
			return "Any?"
		}
	} else if alTruthy(xarStrEq2(hn, "pid", "future")) {
		if pairp(args) {
			inner := xarSkSanitizeBlkCmt(xarStripBlkCmts(xarSwRenderTypeTp(alHead(args), kw, env, stbl, tpset)))
			return alCat("Any /* ", hn, "<", inner, "> */")
		} else {
			return alCat("Any /* ", hn, " */")
		}
	} else {
		cname := xarSwLookupPascal(alStr(alHead(ty)), env, stbl, kw)
		ts := xarSwRenderTypeList(args, kw, env, stbl, effTp, nil)
		if (ts == nil) {
			return cname
		} else {
			return alCat(cname, "<", stringJoin(ts, ", "), ">")
		}
	}
}

// Translate any Alien gradual type expression into Swift type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
func xarSwRenderTypeTp(ty0 any, kw any, env any, stbl any, tpset any) string {
	ty := xarCanonOrNilTy(ty0)
	effTp := xarEffTpset(tpset, stbl)
	if alTruthy(xarT15RecordP(ty)) {
		return xarT15RenderRecord(ty, "swift", kw, env, stbl, effTp)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return xarT18bRenderDynType(ty, "swift", kw, env, stbl, effTp)
	} else if alTruthy(xarT15ProjectionTrait(ty, stbl)) {
		return xarT15SwRenderProjection(ty, kw, env, stbl, effTp)
	} else if alTruthy(xarT12SymLitP(ty)) {
		return alCat("String", xarSkSymCmt([]any{xarT12SymLitName(ty)}))
	} else if alTruthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env))) {
		return alCat(xarSwRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset), " /* ", xarSkSanitizeBlkCmt(xarT12RefineNote(ty)), " */")
	} else if symbolp(ty) {
		return xarSwRenderAtomType(ty, kw, env, stbl, effTp)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		return xarSwRenderCompoundType(ty, kw, env, stbl, tpset, effTp)
	} else {
		return "Any?"
	}
}

// Translate an Alien type expression into Swift without active generic type parameters.
func xarSwRenderType(ty any, kw any, env any, stbl any) string {
	return xarSwRenderTypeTp(ty, kw, env, stbl, nil)
}

// Render a Swift integer literal, preserving large values with a comment when outside 64-bit signed range.
func xarSwIntLit(q any) string {
	if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
		return alCat("\"", alStr(q), "\" /* BigInt */")
	} else {
		return alStr(q)
	}
}

// Render a Swift floating-point literal, mapping NaN and +/-Inf to standard Swift `Double` properties.
func xarSwF64Lit(x any) string {
	t0 := alStr(x)
	if (!(x == x)) {
		return "Double.nan"
	} else if alEqual(t0, "inf") {
		return "Double.infinity"
	} else if alEqual(t0, "-inf") {
		return "-Double.infinity"
	} else {
		return t0
	}
}

// Fold reversed element expressions into nested Swift 2-tuples for dotted quoted lists.
// local
func xarSwFoldCons(ritems any, tailStr any) string {
	if (ritems == nil) {
		return tailStr
	} else {
		return xarSwFoldCons(alTail(ritems), alCat("(", alHead(ritems), ", ", tailStr, ")"))
	}
}

// Render a quoted list as a Swift array literal `[...]`, falling back to nested tuples on dotted tails.
// local
func xarSwRenderQuoteList(xs any, acc any) string {
	if (xs == nil) {
		return xarFmtDelim("[", "]", reverse(acc), "    ", nil, 96)
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarSwRenderQuoteList(alTail(xs), alCons(xarSwRenderQuote(alHead(xs)), acc))
	} else {
		return xarSwFoldCons(acc, xarSwRenderQuote(xs))
	}
}

// Render a scalar quoted Alien datum into Swift syntax.
// local
func xarSwRenderQuoteAtom(q any) string {
	if (q == nil) {
		return "nil"
	} else if alEq(q, true) {
		return "true"
	} else if numberp(q) {
		return xarSwIntLit(q)
	} else if f64p(q) {
		return xarSwF64Lit(q)
	} else if stringp(q) {
		return xarSwEscapeStr(q)
	} else if symbolp(q) {
		return xarSwEscapeStr(alStr(q))
	} else {
		return xarSwEscapeStr(formatSexp(q))
	}
}

// Render quoted Alien data into idiomatic Swift literals iteratively without stack overflow or O(D^3) blowup.
func xarSwRenderQuote(q any) string {
	cfg := []any{"[", "]", "[", "]", "[]", alSym("cons"), "(", ", ", ")"}
	return xarRenderQuoteIter(
		q,
		xarSwRenderQuoteAtom,
		func(items any, _isVec any) any {
			return xarFmtDelim("[", "]", items, "    ", nil, 96)
		},
		cfg,
	)
}

// Parenthesize a Swift subexpression when spaces or a leading unary minus could change operator precedence.
func xarSwWrapRecv(s string) string {
	n := alLen(s)
	if (n == 0) {
		return "nil"
	} else {
		c0 := alAt(s, 0)
		if ((c0 == 45) ||
			(alTruthy(xarStrContainsP(s, " ")) &&
				(!(alTruthy(xarBalancedWrapP(s, 40, 41)))) &&
				(!(alTruthy(xarBalancedWrapP(s, 91, 93)))))) {
			return alCat("(", s, ")")
		} else {
			return s
		}
	}
}

// Render a list of expressions into Swift expression strings.
func xarSwRenderExprList(xs any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarSwRenderExprList(alTail(xs), env, stbl, alCons(xarSwRenderExpr(alHead(xs), env, stbl), acc))
	} else {
		return reverse(alCons(xarSwRenderExpr(xs, env, stbl), acc))
	}
}

// Render each operand of a Swift boolean condition chain.
// local
func xarSwRenderCondList(xs any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarSwRenderCondList(alTail(xs), env, stbl, alCons(xarSwRenderCond(alHead(xs), env, stbl), acc))
	}
}

// Check whether an expression statically produces a Swift `Bool` (so conditions avoid bogus `!= nil`).
func xarSwBoolExprP(expr any, env any, stbl any) bool {
	if alTruthy(xarStaticBoolP(expr, env)) {
		return true
	} else if symbolp(expr) {
		return ((!(stbl == nil)) &&
			alTruthy(func() any {
				bm := alGet(stbl, "__sw_lbools")
				return ((!(bm == nil)) && alHas(bm, xarSwEnvLookup(alStr(expr), env, stbl)))
			}()))
	} else if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		if (alEqual(hn, "__xar_t15_call") && pairp(args)) {
			rt := nth(5, alHead(args))
			return (symbolp(rt) && alTruthy(xarStrEq2(stringDowncase(alStr(rt)), "bool", "boolean")))
		} else if (alTruthy(xarStrEq2(hn, "has", "map-has")) && (xarProperListLen(args) == 2)) {
			return true
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			return (pairp(args) && alTruthy(xarSwBoolExprP(xarListLast(args), env, stbl)))
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return xarSwBoolExprP(xarListLast(alTail(args)), env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args)))) {
			return xarSwBoolExprP(xarListLast(alTail(alTail(args))), env, stbl)
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 3)) {
			return (alTruthy(xarSwBoolExprP(alHead(alTail(args)), env, stbl)) &&
				alTruthy(xarSwBoolExprP(alHead(alTail(alTail(args))), env, stbl)))
		} else if ((xarProperListLen(args) == 1) && (!(xarSwPrescanLookup("__sw_preds", hn, env, stbl) == nil))) {
			return true
		} else if (!(xarSwPrescanLookup("__sw_bfns", hn, env, stbl) == nil)) {
			return true
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Render an expression in Swift boolean context using native `!`, `&&`, `||`, and `!= nil` only for non-booleans.
func xarSwRenderCond(expr any, env any, stbl any) string {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if alTruthy(xarT18PredicateP(expr)) {
		return xarT18Expr(expr, env, stbl, "swift")
	} else if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		inner := alHead(args)
		if (pairp(inner) &&
			symbolp(alHead(inner)) &&
			alEqual(alStr(alHead(inner)), "null") &&
			(xarProperListLen(alTail(inner)) == 1) &&
			(alGet(xarEnvRmap(env), "null") == nil)) {
			return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(alTail(inner)), env, stbl)), " != nil")
		} else {
			return alCat("!", xarSwWrapRecv(xarSwRenderCond(inner, env, stbl)))
		}
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		return xarFmtBinChain(
			xarSwRenderCondList(xarFlattenAndorArgs(hn, args, env), env, stbl, nil),
			func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
			"    ",
			96,
		)
	} else {
		s := xarSwRenderExpr(expr, env, stbl)
		if alTruthy(xarSwBoolExprP(expr, env, stbl)) {
			return s
		} else {
			return alCat(xarSwWrapRecv(s), " != nil")
		}
	}
}

// Map Alien arithmetic, bitwise, and comparison primitives to Swift infix operators.
// local
func xarSwInfixOp(hn string) any {
	if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
		return "+"
	} else if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
		return "-"
	} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
		return "*"
	} else if (alEqual(hn, "/") || alEqual(hn, "fx/") || alEqual(hn, "f64/")) {
		return "/"
	} else if (alEqual(hn, "mod") || alEqual(hn, "fxmod")) {
		return "%"
	} else if alEqual(hn, "fxand") {
		return "&"
	} else if alEqual(hn, "fxor") {
		return "|"
	} else if alEqual(hn, "fxxor") {
		return "^"
	} else if alEqual(hn, "fxshl") {
		return "<<"
	} else if alEqual(hn, "fxshr") {
		return ">>"
	} else if (alEqual(hn, "<") || alEqual(hn, "fx<") || alEqual(hn, "f64<")) {
		return "<"
	} else if (alEqual(hn, "<=") || alEqual(hn, "fx<=") || alEqual(hn, "f64<=")) {
		return "<="
	} else if (alEqual(hn, ">") || alEqual(hn, "fx>") || alEqual(hn, "f64>")) {
		return ">"
	} else if (alEqual(hn, ">=") || alEqual(hn, "fx>=") || alEqual(hn, "f64>=")) {
		return ">="
	} else if (alEqual(hn, "=") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "f64=") ||
		alEqual(hn, "eq") ||
		alEqual(hn, "equal")) {
		return "=="
	} else {
		return nil
	}
}

// Check whether a Swift infix operator is a comparison requiring chained `&&` for 3+ operands.
// local
func xarSwCmpOpP(op string) bool {
	return (alEqual(op, "<") ||
		alEqual(op, "<=") ||
		alEqual(op, ">") ||
		alEqual(op, ">=") ||
		alEqual(op, "=="))
}

// Expand variadic comparisons into pairwise Swift `&&` conjunctions.
// local
func xarSwRenderCmpChain(op string, vals any, acc any) string {
	if ((vals == nil) || (alTail(vals) == nil)) {
		return stringJoin(reverse(acc), " && ")
	} else {
		return xarSwRenderCmpChain(
			op,
			alTail(vals),
			alCons(alCat(alHead(vals), " ", op, " ", alHead(alTail(vals))), acc),
		)
	}
}

// Render an infix operand in Swift, parenthesizing nested binary or ternary subexpressions for safe precedence.
// local
func xarSwRenderInfixArg(arg any, env any, stbl any) string {
	s := xarSwRenderExpr(arg, env, stbl)
	if (pairp(arg) &&
		symbolp(alHead(arg)) &&
		alTruthy(func() any {
			h := alStr(alHead(arg))
			return alOr(
				(!(xarSwInfixOp(h) == nil)),
				func() any {
					return alOr(xarStrEq2(h, "and", "or"), func() any { return (alEqual(h, "if") || alEqual(h, "null")) })
				},
			)
		}())) {
		return alCat("(", s, ")")
	} else {
		return s
	}
}

// Render a list of infix operands in Swift with precedence-safe parenthesization.
// local
func xarSwRenderInfixArgs(xs any, env any, stbl any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xarSwRenderInfixArgs(
			alTail(xs),
			env,
			stbl,
			alCons(xarSwRenderInfixArg(alHead(xs), env, stbl), acc),
		)
	}
}

// Render an Alien infix call in Swift, handling 0-ary identities, unary negation, and comparison chains.
// local
func xarSwRenderInfix(hn string, args any, env any, stbl any) string {
	op := xarSwInfixOp(hn)
	n := xarProperListLen(args)
	if (n == 0) {
		if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
			return "0"
		} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
			return "1"
		} else {
			return alCat(xarSwSanitizeIdent(hn, xarEnvKw(env)), "()")
		}
	} else if (n == 1) {
		a0 := xarSwRenderExpr(alHead(args), env, stbl)
		if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
			return alCat("-", xarSwWrapRecv(a0))
		} else if (alEqual(hn, "+") ||
			alEqual(hn, "fx+") ||
			alEqual(hn, "f64+") ||
			alEqual(hn, "*") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "f64*")) {
			return a0
		} else {
			return alCat(xarSwSanitizeIdent(hn, xarEnvKw(env)), "(", a0, ")")
		}
	} else if (alTruthy(xarSwCmpOpP(op)) && (n >= 3)) {
		return xarSwRenderCmpChain(op, xarSwRenderInfixArgs(args, env, stbl, nil), nil)
	} else {
		vals := xarSwRenderInfixArgs(args, env, stbl, nil)
		return stringJoin(vals, alCat(" ", op, " "))
	}
}

// Pair alternating key/value expressions into Swift `k: v` dictionary literal entries, boxing `nil` for `[AnyHashable: Any]`.
// local
func xarSwMapPairs(vals any, acc any) any {
	if (vals == nil) {
		return reverse(acc)
	} else {
		k := alHead(vals)
		v0 := alListHeadOr(alTail(vals), "nil")
		v := func() any { if alEqual(v0, "nil") { return "Optional<Any>.none as Any" }; return v0 }()
		rem := func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }()
		return xarSwMapPairs(rem, alCons(alCat(k, ": ", v), acc))
	}
}

// Render `(map k1 v1 ...)` as a Swift dictionary literal `[:]` or `[k1: v1, ...]`.
// local
func xarSwRenderMapExpr(args any, env any, stbl any) string {
	if (args == nil) {
		return "[:]"
	} else {
		return xarFmtDelim(
			"[",
			"]",
			xarSwMapPairs(xarSwRenderExprList(args, env, stbl, nil), nil),
			"    ",
			nil,
			96,
		)
	}
}

// Format labeled Swift memberwise struct initializer arguments (`field: value`).
// local
func xarSwLabeledArgs(fnames any, vals any, acc any) string {
	if ((fnames == nil) || (vals == nil)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarSwLabeledArgs(
			alTail(fnames),
			alTail(vals),
			alCons(alCat(alHead(fnames), ": ", alHead(vals)), acc),
		)
	}
}

// Build a Swift struct constructor call replacing a single field for `S-with-field` pure updates.
// local
func xarSwUpdaterArgs(fnames any, recv string, target string, newVal string, acc any) string {
	if (fnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		fn := alHead(fnames)
		v := func() any { if alEqual(fn, target) { return newVal }; return alCat(recv, ".", fn) }()
		return xarSwUpdaterArgs(alTail(fnames), recv, target, newVal, alCons(alCat(fn, ": ", v), acc))
	}
}

// Look up a prescanned Swift helper table entry using both module-resolved and bare lowercase keys.
func xarSwPrescanLookup(tbl string, hn string, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		m := alGet(stbl, tbl)
		if (m == nil) {
			return nil
		} else {
			tmod, mem := xarResolveModSym(hn, nil, env, stbl)
			k1 := func() any { if (tmod == nil) { return stringDowncase(hn) }; return alCat(tmod, "/", stringDowncase(mem)) }()
			h1 := alGet(m, k1)
			if (!(h1 == nil)) {
				return h1
			} else {
				cm := xarEnvCurmod(env)
				h2 := func() any { if (cm == nil) { return nil }; return alGet(m, alCat(cm, "/", stringDowncase(hn))) }()
				if (!(h2 == nil)) {
					return h2
				} else {
					return alGet(m, stringDowncase(hn))
				}
			}
		}
	}
}

// Qualify a prescanned Swift type name with its module enum prefix when referenced from outside that module.
func xarSwQualType(ownerMod any, tname string, env any, kw any) string {
	cm := xarEnvCurmod(env)
	if ((ownerMod == nil) || ((!(cm == nil)) && alEqual(cm, ownerMod))) {
		return tname
	} else {
		return alCat(xarSwModNs(ownerMod, kw), ".", tname)
	}
}

// Try rendering a prescanned struct constructor, field accessor, updater, predicate, or ADT constructor in Swift.
// local
func xarSwTryStructOrAdtCall(hn string, args any, n int64, env any, stbl any) any {
	kw := xarEnvKw(env)
	ctor := xarSwPrescanLookup("__sw_ctors", hn, env, stbl)
	acc := func() any { if ((ctor == nil) && (n == 1)) { return xarSwPrescanLookup("__sw_accs", hn, env, stbl) }; return nil }()
	upd := func() any { if ((ctor == nil) && (acc == nil) && (n == 2)) { return xarSwPrescanLookup("__sw_upds", hn, env, stbl) }; return nil }()
	pred := func() any { if ((ctor == nil) && (acc == nil) && (upd == nil) && (n == 1)) { return xarSwPrescanLookup("__sw_preds", hn, env, stbl) }; return nil }()
	vinfo := func() any { if ((ctor == nil) && (acc == nil) && (upd == nil) && (pred == nil)) { return xarSwPrescanLookup("__sw_adts", hn, env, stbl) }; return nil }()
	if (!(ctor == nil)) {
		sname := xarSwQualType(alAt(ctor, 0), alAt(ctor, 1), env, kw)
		fnames := alAt(ctor, 2)
		vals := xarSwRenderExprList(args, env, stbl, nil)
		if (xarProperListLen(vals) == xarProperListLen(fnames)) {
			return alCat(sname, "(", xarSwLabeledArgs(fnames, vals, nil), ")")
		} else {
			return alCat(sname, "(", stringJoin(vals, ", "), ")")
		}
	} else if (!(acc == nil)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".", acc)
	} else if (!(upd == nil)) {
		sname := xarSwQualType(alAt(upd, 0), alAt(upd, 1), env, kw)
		fnames := alAt(upd, 2)
		target := alAt(upd, 3)
		recv := xarSwRenderExpr(alHead(args), env, stbl)
		nval := xarSwRenderExpr(alHead(alTail(args)), env, stbl)
		if (symbolp(alHead(args)) && (xarProperListLen(fnames) <= 4)) {
			return alCat(sname, "(", xarSwUpdaterArgs(fnames, xarSwWrapRecv(recv), target, nval, nil), ")")
		} else {
			return alCat(xarSwEnvLookup(hn, env, stbl), "(", recv, ", ", nval, ")")
		}
	} else if (!(pred == nil)) {
		return alCat("(", xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), " is ", xarSwQualType(alAt(pred, 0), alAt(pred, 1), env, kw), ")")
	} else if (!(vinfo == nil)) {
		owner := xarSwQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw)
		cname := alAt(vinfo, 2)
		vals := xarSwRenderExprList(args, env, stbl, nil)
		if (vals == nil) {
			return alCat(owner, ".", cname)
		} else {
			return alCat(owner, ".", cname, "(", stringJoin(vals, ", "), ")")
		}
	} else {
		return nil
	}
}

// Render a quasiquoted list into a Swift array literal or tuple chain while threading quasiquote depth.
// local
func xarSwRenderQqList(xs any, env any, stbl any, depth int64, acc any) string {
	if (xs == nil) {
		return xarFmtDelim("[", "]", reverse(acc), "    ", nil, 96)
	} else if pairp(xs) {
		return xarSwRenderQqList(
			alTail(xs),
			env,
			stbl,
			depth,
			alCons(xarSwRenderQq(alHead(xs), env, stbl, depth), acc),
		)
	} else {
		return xarSwFoldCons(acc, xarSwRenderQq(xs, env, stbl, depth))
	}
}

// Render a quasiquoted template into Swift data expressions, evaluating `,x` / `,@x` only at depth 1.
func xarSwRenderQq(q any, env any, stbl any, depth int64) string {
	if (q == nil) {
		return "nil"
	} else if alEq(q, true) {
		return "true"
	} else if numberp(q) {
		return xarSwIntLit(q)
	} else if f64p(q) {
		return xarSwF64Lit(q)
	} else if stringp(q) {
		return xarSwEscapeStr(q)
	} else if symbolp(q) {
		return xarSwEscapeStr(alStr(q))
	} else if vecp(q) {
		return xarSwRenderQqList(xarVecToList(q), env, stbl, depth, nil)
	} else if pairp(q) {
		if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote")) && pairp(alTail(q))) {
			if (depth == 1) {
				return xarSwRenderExpr(alHead(alTail(q)), env, stbl)
			} else {
				return alCat("[\"unquote\", ", xarSwRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth - 1))), "]")
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote-splicing")) && pairp(alTail(q))) {
			if (depth == 1) {
				return alCat("alUnquoteSplice(", xarSwRenderExpr(alHead(alTail(q)), env, stbl), ")")
			} else {
				return alCat("[\"unquote-splicing\", ", xarSwRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth - 1))), "]")
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("quasiquote")) && pairp(alTail(q))) {
			return alCat("[\"quasiquote\", ", xarSwRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth + 1))), "]")
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
			return xarSwRenderQqList(alTail(q), env, stbl, depth, nil)
		} else {
			return xarSwRenderQqList(q, env, stbl, depth, nil)
		}
	} else {
		return xarSwEscapeStr(formatSexp(q))
	}
}

// Wrap a statement-oriented Alien form in a parenthesized Swift immediately invoked closure `({ ... }())`.
func xarSwRenderIife(expr any, env any, stbl any) string {
	bstr := xarSwRenderStmts([]any{expr}, "ret", 1, env, stbl, nil)
	return alCat("({\n", bstr, "}())")
}

// Render a Swift closure expression `{ (params) -> Ret in ... }`, keeping simple 1-expression lambdas inline.
// local
func xarSwRenderLambdaExpr(params any, rest any, env any, stbl any) string {
	hasRet, rawRet, body := xarSplitDefunBody(rest)
	pnames, ptypes, _, _, _, env2 := xarSwBindParams(params, nil, env, stbl)
	retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, xarEffTpset(nil, stbl), xarEnvToModCtx(env)) }; return alValues(nil, nil, nil) }()
	kw := xarEnvKw(env)
	pstr := xarSwFmtClosureParams(pnames, ptypes, nil)
	retS := func() any { if alTruthy(hasRet) { return alCat(" -> ", xarSwRenderType(retTyExpr, kw, env2, stbl)) }; return "" }()
	hdr := func() any { if ((pnames == nil) && (alLen(retS) == 0)) { return "" }; return alCat("(", pstr, ")", retS, " in") }()
	b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
	if ((alTail(b1) == nil) && (!alTruthy(xarGoCompoundFormP(alHead(b1))))) {
		es := xarSwRenderExpr(alHead(b1), env2, stbl)
		if ((stringFind(es, "\n", 0) < 0) && (alWrap((alLen(hdr) + alLen(es))) <= 84)) {
			if (alLen(hdr) == 0) {
				return alCat("{ ", es, " }")
			} else {
				return alCat("{ ", hdr, " ", es, " }")
			}
		} else {
			return alCat("{", func() any { if (alLen(hdr) == 0) { return "" }; return alCat(" ", hdr) }(), "\n", "    return ", xarIndentCont(es, "    "), "\n}")
		}
	} else {
		return alCat("{", func() any { if (alLen(hdr) == 0) { return "" }; return alCat(" ", hdr) }(), "\n", xarSwRenderStmts(b1, "ret", 1, env2, stbl, nil), "}")
	}
}

// Format closure parameter signatures for Swift (`x: Int64, y: String` or bare `x, y` when all untyped).
// local
func xarSwFmtClosureParams(pnames any, ptypes any, acc any) string {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		entry := func() any { if (alEqual(ty, "Any") || alEqual(ty, "Any?")) { return nm }; return alCat(nm, ": ", ty) }()
		return xarSwFmtClosureParams(alTail(pnames), alTail(ptypes), alCons(entry, acc))
	}
}

// Render a Swift array index expression as `Int` (bare integer literal or `Int(expr)`).
// local
func xarSwRenderIdxExpr(e any, env any, stbl any) string {
	if numberp(e) {
		return alStr(e)
	} else {
		return alCat("Int(", xarSwRenderExpr(e, env, stbl), ")")
	}
}

// Render a typed-vector or generic `vec-make` call as an idiomatic Swift repeating array initializer.
// local
func xarSwRenderVecMake(hn string, cnt any, fill any, env any, stbl any) string {
	nstr := xarSwRenderIdxExpr(cnt, env, stbl)
	fstr := xarSwRenderExpr(fill, env, stbl)
	if alEqual(hn, "i64-vec-make") {
		return alCat("[Int64](repeating: ", fstr, ", count: ", nstr, ")")
	} else if alEqual(hn, "f64-vec-make") {
		return alCat("[Double](repeating: ", fstr, ", count: ", nstr, ")")
	} else if alEqual(hn, "i32-vec-make") {
		return alCat("[Int32](repeating: ", func() any { if numberp(fill) { return fstr }; return alCat("Int32(", fstr, ")") }(), ", count: ", nstr, ")")
	} else if alEqual(hn, "f32-vec-make") {
		return alCat("[Float](repeating: ", func() any { if f64p(fill) { return fstr }; return alCat("Float(", fstr, ")") }(), ", count: ", nstr, ")")
	} else if alEqual(hn, "u8-vec-make") {
		return alCat("[UInt8](repeating: ", func() any { if numberp(fill) { return fstr }; return alCat("UInt8(", fstr, ")") }(), ", count: ", nstr, ")")
	} else {
		return alCat("Array(repeating: ", fstr, ", count: ", nstr, ")")
	}
}

// Render Swift collection, string, and conversion builtin expressions, returning nil if unhandled.
// local
func xarSwRenderStdBuiltin(hn string, args any, n int64, env any, stbl any) any {
	if alTruthy(xarStrEq2(hn, "and", "or")) {
		fargs := xarFlattenAndorArgs(hn, args, env)
		if (!pairp(fargs)) {
			if alEqual(hn, "and") {
				return "true"
			} else {
				return "false"
			}
		} else if (!pairp(alTail(fargs))) {
			return xarSwRenderExpr(alHead(fargs), env, stbl)
		} else {
			return xarFmtBinChain(
				xarSwRenderCondList(fargs, env, stbl, nil),
				func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
				"    ",
				96,
			)
		}
	} else if (alEqual(hn, "not") && (n == 1)) {
		return xarSwRenderCond(alCons(alSym("not"), args), env, stbl)
	} else if (alEqual(hn, "null") && (n == 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), " == nil")
	} else if (alEqual(hn, "string-append") || alEqual(hn, "cat") || alEqual(hn, "str-cat")) {
		if (!pairp(args)) {
			return "\"\""
		} else if (!pairp(alTail(args))) {
			return xarSwRenderExpr(alHead(args), env, stbl)
		} else {
			return stringJoin(xarSwRenderInfixArgs(args, env, stbl, nil), " + ")
		}
	} else if ((alEqual(hn, "str") || alEqual(hn, "int->str") || alEqual(hn, "number-to-string")) && (n == 1)) {
		return alCat("String(", xarSwRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "string-to-number") && (n == 1)) {
		return alCat("(Int64(", xarSwRenderExpr(alHead(args), env, stbl), ") ?? 0)")
	} else if (alEqual(hn, "int") && (n == 1)) {
		return alCat("Int64(", xarSwRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "f64") && (n == 1)) {
		return alCat("Double(", xarSwRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "f64-floor") && (n == 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".rounded(.down)")
	} else if (alEqual(hn, "f64-ceil") && (n == 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".rounded(.up)")
	} else if (alEqual(hn, "f64-trunc") && (n == 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".rounded(.towardZero)")
	} else if (alEqual(hn, "cons") && (n == 2)) {
		cnt, hs, tail := xarPeelConsChain(alCons(alSym("cons"), args), env, nil, 0)
		if (cnt >= 16) {
			return xarWrapConsChain(
				"(",
				", ",
				")",
				xarSwRenderExprList(hs, env, stbl, nil),
				xarSwRenderExpr(tail, env, stbl),
			)
		} else {
			return alCat("(", xarSwRenderExpr(alHead(args), env, stbl), ", ", xarSwRenderExpr(alHead(alTail(args)), env, stbl), ")")
		}
	} else if (alEqual(hn, "car") && (n == 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".0")
	} else if (alEqual(hn, "cdr") && (n == 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".1")
	} else if (alEqual(hn, "list") && (n == 0)) {
		return "[]"
	} else if alEqual(hn, "__xa_vec_lit") {
		cnt, inner := xarPeelSingletonVec(alCons(alSym("__xa_vec_lit"), args), 0)
		if (cnt >= 2) {
			return xarRepeatWrap("[", "]", cnt, xarSwRenderExpr(inner, env, stbl))
		} else {
			return xarFmtDelim("[", "]", xarSwRenderExprList(args, env, stbl, nil), "    ", nil, 96)
		}
	} else if (alEqual(hn, "list") || alEqual(hn, "vec")) {
		return xarFmtDelim("[", "]", xarSwRenderExprList(args, env, stbl, nil), "    ", nil, 96)
	} else if (alEqual(hn, "make-map") && (n == 0)) {
		return "[:]"
	} else if alEqual(hn, "map") {
		return xarSwRenderMapExpr(args, env, stbl)
	} else if ((alEqual(hn, "vec-make") ||
			alEqual(hn, "i64-vec-make") ||
			alEqual(hn, "f64-vec-make") ||
			alEqual(hn, "i32-vec-make") ||
			alEqual(hn, "f32-vec-make") ||
			alEqual(hn, "u8-vec-make")) &&
		(n == 2)) {
		return xarSwRenderVecMake(hn, alHead(args), alHead(alTail(args)), env, stbl)
	} else if ((alEqual(hn, "vec-ref") ||
			alEqual(hn, "at") ||
			alEqual(hn, "i64-vec-ref") ||
			alEqual(hn, "f64-vec-ref") ||
			alEqual(hn, "i32-vec-ref") ||
			alEqual(hn, "f32-vec-ref") ||
			alEqual(hn, "u8-vec-ref")) &&
		(n == 2)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), "[", xarSwRenderIdxExpr(alHead(alTail(args)), env, stbl), "]")
	} else if ((alEqual(hn, "map-get") || alEqual(hn, "get")) && (n == 2)) {
		return alOr(
			xarT15SwRecordGet(alHead(args), alHead(alTail(args)), env, stbl),
			func() any {
				return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), "[", xarSwRenderExpr(alHead(alTail(args)), env, stbl), "]")
			},
		)
	} else if ((alEqual(hn, "map-get-or") || alEqual(hn, "get-or")) && (n == 3)) {
		return alOr(
			xarT15SwRecordGetOr(alHead(args), alHead(alTail(args)), alHead(alTail(alTail(args))), env, stbl),
			func() any {
				return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), "[", xarSwRenderExpr(alHead(alTail(args)), env, stbl), ", default: ", xarSwRenderExpr(alHead(alTail(alTail(args))), env, stbl), "]")
			},
		)
	} else if (alTruthy(xarStrEq2(hn, "has", "map-has")) && (n == 2)) {
		return alCat("(", xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".index(forKey: ", xarSwRenderExpr(alHead(alTail(args)), env, stbl), ") != nil)")
	} else if (alTruthy(xarStrEq2(hn, "put", "map-put")) && (n == 3)) {
		v0 := xarSwRenderExpr(alHead(alTail(alTail(args))), env, stbl)
		v := func() any { if alEqual(v0, "nil") { return "Optional<Any>.none as Any" }; return v0 }()
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".merging([", xarSwRenderExpr(alHead(alTail(args)), env, stbl), ": ", v, "]) { _, new in new }")
	} else if (alTruthy(xarStrEq2(hn, "del", "map-del")) && (n == 2)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".filter { $0.key != ", xarSwRenderExpr(alHead(alTail(args)), env, stbl), " }")
	} else if (alEqual(hn, "map-fold") && (n == 3)) {
		fnNm, e1 := xarSwEnvAlloc(alSym("mf_fn"), env)
		initNm, e2 := xarSwEnvAlloc(alSym("mf_init"), e1)
		mapNm, e3 := xarSwEnvAlloc(alSym("mf_map"), e2)
		accNm, e4 := xarSwEnvAlloc(alSym("mf_acc"), e3)
		kvNm, _ := xarSwEnvAlloc(alSym("mf_kv"), e4)
		return alCat("({ let ", fnNm, " = ", xarSwRenderExpr(alHead(args), env, stbl), "; let ", initNm, " = ", xarSwRenderExpr(alHead(alTail(args)), env, stbl), "; let ", mapNm, " = ", xarSwRenderExpr(alHead(alTail(alTail(args))), env, stbl), "; return ", mapNm, ".reduce(", initNm, ") { ", accNm, ", ", kvNm, " in ", fnNm, "(", accNm, ", ", kvNm, ".key, ", kvNm, ".value) } }())")
	} else if ((alEqual(hn, "string-length") ||
			alEqual(hn, "vec-len") ||
			alEqual(hn, "map-len") ||
			alEqual(hn, "length") ||
			alEqual(hn, "i64-vec-len") ||
			alEqual(hn, "f64-vec-len") ||
			alEqual(hn, "i32-vec-len") ||
			alEqual(hn, "f32-vec-len") ||
			alEqual(hn, "u8-vec-len") ||
			alEqual(hn, "len")) &&
		(n == 1)) {
		return alCat("Int64(", xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), ".count)")
	} else if (alEqual(hn, "print") && (n >= 1)) {
		return alCat("print(", stringJoin(xarSwRenderExprList(args, env, stbl, nil), ", "), ")")
	} else {
		return nil
	}
}

// Dispatch symbol-headed call expressions to Swift special forms, builtins, struct/ADT ops, or user calls.
// local
func xarSwRenderBuiltinExpr(expr any, env any, stbl any) string {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	n := xarProperListLen(args)
	if alEqual(hn, "__xar_t15_call") {
		return xarT15SwRenderCall(args, env, stbl)
	} else if alEqual(hn, "__xar_t15_generic") {
		return xarT15SwRenderGenericCall(args, env, stbl)
	} else if alEqual(hn, "__xar_t18b_dyn_pack") {
		return xarT18bSwDynPack(args, env, stbl)
	} else if alEqual(hn, "__xar_t18b_dyn_call") {
		return xarT18bSwDynCall(args, env, stbl)
	} else if alEqual(hn, "__xar_t21_vecop") {
		return xarT21RenderSwift(args, env, stbl)
	} else if ((!alTruthy(xarGoSpecialHeadP(hn))) && (!(alGet(xarEnvRmap(env), hn) == nil))) {
		return xarFmtDelim(
			alCat(xarSwEnvLookup(hn, env, stbl), "("),
			")",
			xarSwRenderExprList(args, env, stbl, nil),
			"    ",
			nil,
			96,
		)
	} else if alEqual(hn, "quote") {
		if pairp(args) {
			return xarSwRenderQuote(alHead(args))
		} else {
			return "nil"
		}
	} else if alEqual(hn, "quasiquote") {
		if pairp(args) {
			return xarSwRenderQq(alHead(args), env, stbl, 1)
		} else {
			return "nil"
		}
	} else if (alEqual(hn, "unquote") && (n == 1)) {
		return xarSwRenderExpr(alHead(args), env, stbl)
	} else if (alEqual(hn, "unquote-splicing") && (n == 1)) {
		return alCat("alUnquoteSplice(", xarSwRenderExpr(alHead(args), env, stbl), ")")
	} else if alEqual(hn, "catch-return") {
		return alCat("alCatchReturn({\n", xarSwRenderStmts(
			func() any { if (args == nil) { return []any{nil} }; return args }(),
			"ret",
			1,
			env,
			stbl,
			nil,
		), "})")
	} else if alEqual(hn, "return-val") {
		return alCat("alReturnVal(", func() any { if (args == nil) { return "nil" }; return xarSwRenderExpr(alHead(args), env, stbl) }(), ")")
	} else if alEqual(hn, "->>") {
		return xarSwRenderExpr(xarDesugarThread(args, env), env, stbl)
	} else if alTruthy(xarSwInfixOp(hn)) {
		return xarSwRenderInfix(hn, args, env, stbl)
	} else if (alEqual(hn, "if") && (n >= 2)) {
		c := xarSwRenderCond(alHead(args), env, stbl)
		th := xarSwRenderExpr(alHead(alTail(args)), env, stbl)
		el := func() any { if (n >= 3) { return xarSwRenderExpr(alHead(alTail(alTail(args))), env, stbl) }; return "nil" }()
		if (alTruthy(xarStrContainsP(c, "\n")) ||
			alTruthy(xarStrContainsP(th, "\n")) ||
			alTruthy(xarStrContainsP(el, "\n"))) {
			return xarSwRenderIife(expr, env, stbl)
		} else {
			return alCat("(", c, " ? ", th, " : ", el, ")")
		}
	} else if (alEqual(hn, "funcall") && (n >= 1)) {
		return alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(args), env, stbl)), "(", stringJoin(xarSwRenderExprList(alTail(args), env, stbl, nil), ", "), ")")
	} else if alEqual(hn, "values") {
		vals := xarSwRenderExprList(args, env, stbl, nil)
		if (vals == nil) {
			return "()"
		} else if (alTail(vals) == nil) {
			return alHead(vals)
		} else {
			return alCat("(", stringJoin(vals, ", "), ")")
		}
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			return xarSwRenderLambdaExpr(alHead(args), alTail(args), env, stbl)
		} else {
			return xarSwRenderLambdaExpr(nil, nil, env, stbl)
		}
	} else if alEqual(hn, "error") {
		vals := xarSwRenderExprList(args, env, stbl, nil)
		return alCat("fatalError(", alListHeadOr(vals, "\"error\""), ")")
	} else if (alEqual(hn, "let") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "while")) {
		return xarSwRenderIife(expr, env, stbl)
	} else {
		std := xarSwRenderStdBuiltin(hn, args, n, env, stbl)
		if (!(std == nil)) {
			return std
		} else if alTruthy(xarT21aCallP(hn, env, stbl)) {
			return xarT21aSwCall(hn, args, env, stbl)
		} else {
			sa := xarSwTryStructOrAdtCall(hn, args, n, env, stbl)
			if (!(sa == nil)) {
				return sa
			} else {
				return xarFmtDelim(
					alCat(xarSwEnvLookup(hn, env, stbl), "("),
					")",
					xarSwRenderExprList(args, env, stbl, nil),
					"    ",
					nil,
					96,
				)
			}
		}
	}
}

// Render any Alien expression in value position to an idiomatic Swift expression string.
func xarSwRenderExpr(expr any, env any, stbl any) string {
	if alTruthy(xarT18MarkerP(expr)) {
		return xarT18Expr(expr, env, stbl, "swift")
	} else if (expr == nil) {
		return "nil"
	} else if (alEq(expr, true) && (alGet(xarEnvRmap(env), "t") == nil)) {
		return "true"
	} else if numberp(expr) {
		return xarSwIntLit(expr)
	} else if f64p(expr) {
		return xarSwF64Lit(expr)
	} else if stringp(expr) {
		return xarSwEscapeStr(expr)
	} else if symbolp(expr) {
		raw := alStr(expr)
		if (alGet(xarEnvRmap(env), raw) == nil) {
			vinfo := xarSwPrescanLookup("__sw_adts", raw, env, stbl)
			if ((!(vinfo == nil)) && alTruthy(alAt(vinfo, 3))) {
				return alCat(xarSwQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, xarEnvKw(env)), ".", alAt(vinfo, 2))
			} else {
				return xarSwEnvLookup(raw, env, stbl)
			}
		} else {
			return xarSwEnvLookup(raw, env, stbl)
		}
	} else if vecp(expr) {
		cnt, inner := xarPeelSingletonVec(expr, 0)
		if (cnt >= 2) {
			return xarRepeatWrap("[", "]", cnt, xarSwRenderExpr(inner, env, stbl))
		} else {
			return xarFmtDelim("[", "]", xarSwRenderExprList(xarVecToList(expr), env, stbl, nil), "    ", nil, 96)
		}
	} else if pairp(expr) {
		if symbolp(alHead(expr)) {
			return xarSwRenderBuiltinExpr(expr, env, stbl)
		} else {
			return xarFmtDelim(
				alCat(xarSwWrapRecv(xarSwRenderExpr(alHead(expr), env, stbl)), "("),
				")",
				xarSwRenderExprList(alTail(expr), env, stbl, nil),
				"    ",
				nil,
				96,
			)
		}
	} else {
		return "nil"
	}
}

