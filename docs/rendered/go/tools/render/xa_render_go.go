// [Alien pure view (go) | 86 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
func alIsVec(x any) bool { _, ok := x.([]any); return ok }
func alList(xs ...any) []any { return xs }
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alNaN() float64 { var z float64; return z / z }
func alInf(sign float64) float64 { var z float64; return sign / z }
func alNegZero() float64 { var z float64; return -z }
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alReturnVal(v any) any { panic(v) }
func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Builtin dispatch `cond` shared by the Go, Erlang and C++20 shards: a row `(helper arity name...)` becomes
// `((and <hn names> <n arity>) (call-fn pre suf call-args...))`, any other clause passes through unchanged.
// macro
func xarCgeMCond(hn any, n any, call any, clauses ...any) any {
	rowP := func(c any) any {
		return (stringp(alHead(c)) || (pairp(alHead(c)) && stringp(alHead(alHead(c)))))
	}
	eqs := func(self any, ns any, acc any) any {
		if (ns == nil) {
			return reverse(acc)
		} else {
			return self(self, alTail(ns), alCons([]any{alSym("equal"), hn, alHead(ns)}, acc))
		}
	}
	expand := func(c any) any {
		if (!alTruthy(rowP(c))) {
			return c
		} else {
			h := alHead(c)
			k := alHead(alTail(c))
			ts := eqs(eqs, alTail(alTail(c)), nil)
			nt := func() any { if (alTail(ts) == nil) { return alHead(ts) }; return alCons(alSym("or"), ts) }()
			ar := func() any { if numberp(k) { return []any{alSym("fx="), n, k} }; return []any{alSym("fx>="), n, alHead(alTail(k))} }()
			pre := func() any { if stringp(h) { return alCat(h, "(") }; return alHead(h) }()
			suf := func() any { if stringp(h) { return ")" }; return alHead(alTail(h)) }()
			return []any{[]any{alSym("and"), nt, ar}, alCons(alHead(call), alCons(pre, alCons(suf, alTail(call))))}
		}
	}
	walk := func(self any, cs any, acc any) any {
		if (cs == nil) {
			return reverse(acc)
		} else {
			return self(self, alTail(cs), alCons(expand(alHead(cs)), acc))
		}
	}
	return alCons(alSym("cond"), walk(walk, clauses, nil))
}

// Define each wrapped form twice, once per Go and C++20 backend: `xar-L-` symbols become `xar-go-` / `xar-cpp-`
// and `(xar-L-pick go-form cpp-form)` keeps only the backend's own form, so identical helpers live once.
// macro
func xarCgeMTwin(forms ...any) any {
	walk := func(self any, x any, lang any, idx any) any {
		if (symbolp(x) && (!(x == nil))) {
			s := alStr(x)
			if ((alLen(s) > 6) && alTruthy(stringEqAt(stringDowncase(s), 0, "xar-l-"))) {
				return alSym(alCat("xar-", lang, "-", alSub(s, 6, alLen(s))))
			} else {
				return x
			}
		} else if pairp(x) {
			if alEq(alHead(x), alSym("xar-l-pick")) {
				return self(
					self,
					func() any { if (idx == 0) { return alHead(alTail(x)) }; return alHead(alTail(alTail(x))) }(),
					lang,
					idx,
				)
			} else {
				return alCons(self(self, alHead(x), lang, idx), self(self, alTail(x), lang, idx))
			}
		} else {
			return x
		}
	}
	each := func(self any, fs any, acc any) any {
		if (fs == nil) {
			return reverse(acc)
		} else {
			return self(
				self,
				alTail(fs),
				alCons(walk(walk, alHead(fs), "cpp", 1), alCons(walk(walk, alHead(fs), "go", 0), acc)),
			)
		}
	}
	return alCons(alSym("progn"), each(each, forms, nil))
}

// Selective prelude builder shared by the Go, Erlang and C++20 shards: each `(keys snippet...)` entry emits its
// concatenated snippet only when the `used` set has one of `keys` (a string or a list of strings).
// macro
func xarCgeMPrelude(used any, entries ...any) any {
	hasAny := func(self any, ks any, acc any) any {
		if (ks == nil) {
			return reverse(acc)
		} else {
			return self(self, alTail(ks), alCons([]any{alSym("has"), used, alHead(ks)}, acc))
		}
	}
	entry := func(e any) any {
		ks := func() any { if stringp(alHead(e)) { return []any{alHead(e)} }; return alHead(e) }()
		ts := hasAny(hasAny, ks, nil)
		test := func() any { if (alTail(ts) == nil) { return alHead(ts) }; return alCons(alSym("or"), ts) }()
		body := func() any { if (alTail(alTail(e)) == nil) { return alHead(alTail(e)) }; return alCons(alSym("cat"), alTail(e)) }()
		return []any{alSym("if"), test, body, ""}
	}
	walk := func(self any, es any, acc any) any {
		if (es == nil) {
			return reverse(acc)
		} else {
			return self(self, alTail(es), alCons(entry(alHead(es)), acc))
		}
	}
	return alCons(alSym("cat"), walk(walk, entries, nil))
}

// Flush the pending unescaped run `s[seg..i)` onto the reversed escape-loop accumulator (shared by Go, Erlang and C++20).
// local
func xarCgeFlush(s any, seg any, i any, acc any) any {
	if (i > seg) {
		return alCons(alSub(s, seg, i), acc)
	} else {
		return acc
	}
}

// Build tab indentation strings in 4-tab chunks for Go nesting depths beyond the fast-path cache.
func xarGoTabsLoop(n any, acc any) any {
	if (n <= 0) {
		return bytesConcat(acc)
	} else if (n >= 4) {
		return xarGoTabsLoop(alWrap((n - 4)), alCons("\t\t\t\t", acc))
	} else {
		return xarGoTabsLoop(alWrap((n - 1)), alCons("\t", acc))
	}
}

// Return gofmt-style tab indentation for a Go nesting level, fast-pathing depths 0..6 and capping at 256 tabs.
func xarGoIndent(lvl any) any {
	clvl := func() any { if (lvl > 256) { return 256 }; return lvl }()
	__xar_case_k := clvl
	switch __xar_case_k {
	case 0:
		return ""
	case 1:
		return "\t"
	case 2:
		return "\t\t"
	case 3:
		return "\t\t\t"
	case 4:
		return "\t\t\t\t"
	case 5:
		return "\t\t\t\t\t"
	case 6:
		return "\t\t\t\t\t\t"
	default:
		return xarGoTabsLoop(clvl, nil)
	}
}

// Format a byte as a two-digit Go `\xNN` escape for ASCII control bytes or invalid UTF-8 sequences.
func xarGoHexByte(cc any) any {
	return alCat("\\x", xarHexNibble((alShr(cc, 4) & 15)), xarHexNibble((cc & 15)))
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLEscAscii,
			cc(),
			func() any {
				__xar_case_k := cc
				switch __xar_case_k {
				case 10:
					return "\\n"
				case 13:
					return "\\r"
				case 9:
					return "\\t"
				case 34:
					return "\\\""
				case 92:
					return "\\\\"
				default:
					return (xarLPick(xarLHexByte, xarLOctByte))(cc)
				}
			}(),
		),
	)
}

// Go double-quoted string literal: valid UTF-8 passes verbatim, ASCII ctrl/quote/backslash
// and any non-UTF-8 raw byte are escaped as \n/\r/\t/\"/\\/\xNN (100% lossless in Go).
func xarGoEscapeStrLoop(s any, i any, n any, seg any, acc any) any {
	if (i >= n) {
		return bytesConcat(alCons("\"", reverse(alCons("\"", xarCgeFlush(s, seg, i, acc)))))
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
				return xarGoEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarGoEscAscii(cc), xarCgeFlush(s, seg, i, acc)),
				)
			} else {
				return xarGoEscapeStrLoop(s, alWrap((i + 1)), n, seg, acc)
			}
		} else {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				return xarGoEscapeStrLoop(s, alWrap((i + k)), n, seg, acc)
			} else {
				return xarGoEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarGoHexByte(cc), xarCgeFlush(s, seg, i, acc)),
				)
			}
		}
	}
}

// Wrap a byte string in a lossless Go double-quoted literal, preserving valid UTF-8 and escaping raw bytes.
func xarGoEscapeStr(s any) any {
	return xarGoEscapeStrLoop(s, 0, alLen(s), 0, nil)
}

// Ensure final Go source has zero raw NUL bytes and zero invalid UTF-8 bytes anywhere
// (including comments/docblocks/annotations).
func xarGoFixUtf8Loop(s any, i any, n any, seg any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(func() any { if (n > seg) { return alCons(alSub(s, seg, n), acc) }; return acc }()))
	} else {
		cc := alAt(s, i)
		if (cc == 0) {
			return xarGoFixUtf8Loop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				alCons("?", xarCgeFlush(s, seg, i, acc)),
			)
		} else if (cc < 128) {
			return xarGoFixUtf8Loop(s, alWrap((i + 1)), n, seg, acc)
		} else {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				return xarGoFixUtf8Loop(s, alWrap((i + k)), n, seg, acc)
			} else {
				return xarGoFixUtf8Loop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons("?", xarCgeFlush(s, seg, i, acc)),
				)
			}
		}
	}
}

// Replace NUL and invalid UTF-8 bytes in rendered Go output with `?` so `gofmt` accepts comments and annotations.
func xarGoFixUtf8(s any) any {
	return xarGoFixUtf8Loop(s, 0, alLen(s), 0, nil)
}

// Return the set of Go reserved keywords that mangled identifiers must avoid colliding with.
func xarGoKwMap() map[any]any {
	return xarListToSet(
		[]any{
			"break",
			"case",
			"chan",
			"const",
			"continue",
			"default",
			"defer",
			"else",
			"fallthrough",
			"for",
			"func",
			"go",
			"goto",
			"if",
			"import",
			"interface",
			"map",
			"package",
			"range",
			"return",
			"select",
			"struct",
			"switch",
			"type",
			"var",
		},
	)
}

// List all `al*` runtime helper functions that the selective Go prelude can emit on demand.
func xarGoHelperNames() XarStrlist {
	return []any{
		"alSym",
		"alTruthy",
		"alAnd",
		"alOr",
		"alEq",
		"alEqual",
		"alDiv",
		"alMod",
		"alWrap",
		"alShl",
		"alShr",
		"alAt",
		"alVecRef",
		"alVecGetOr",
		"alVecFromList",
		"alVecSum",
		"alLen",
		"alSub",
		"alInt",
		"alStr",
		"alCat",
		"alCons",
		"alHead",
		"alListHeadOr",
		"alTail",
		"alIsPair",
		"alIsVec",
		"alList",
		"alGet",
		"alMapGetOr",
		"alMapFold",
		"alPut",
		"alHas",
		"alDel",
		"alNarrow",
		"alSliceHeadOpt",
		"alApply",
		"alAssert",
		"alBigInt",
		"alNaN",
		"alInf",
		"alNegZero",
		"alCatchReturn",
		"alReturnVal",
		"alF64Fma",
		"alF32Fma",
		"alF64Floor",
		"alF64Ceil",
		"alF64Trunc",
		"alF16Widen",
		"alF16Narrow",
		"alFuture",
		"alForce",
		"alRecv",
		"alRecvTimeout",
		"alQuasiquote",
		"alUnquote",
		"alUnquoteSplice",
		"alValues",
	}
}

// Return Go predeclared types, constants, builtins, and renderer helpers that user definitions must not shadow.
func xarGoInternalNames() XarStrset {
	return xarListToSet(
		xarAppendFast(
			[]any{
				"AlSym",
				"AlPid",
				"AlPair",
				"alMath",
				"any",
				"bool",
				"byte",
				"comparable",
				"complex64",
				"complex128",
				"error",
				"float32",
				"float64",
				"int",
				"int8",
				"int16",
				"int32",
				"int64",
				"rune",
				"string",
				"uint",
				"uint8",
				"uint16",
				"uint32",
				"uint64",
				"uintptr",
				"true",
				"false",
				"iota",
				"nil",
				"append",
				"cap",
				"clear",
				"close",
				"complex",
				"copy",
				"delete",
				"imag",
				"len",
				"make",
				"max",
				"min",
				"new",
				"panic",
				"print",
				"println",
				"real",
				"recover",
			},
			xarGoHelperNames(),
		),
	)
}

// Map Lisp punctuation (`?`, `!`, `+`, `/`, etc.) to readable camelCase tokens for Go identifiers.
func xarGoSanSpecial(cc any) any {
	__xar_case_k := cc
	switch __xar_case_k {
	case 63:
		return "P"
	case 33:
		return "Bang"
	case 35:
		return "Hash"
	case 43:
		return "Plus"
	case 42:
		return "Star"
	case 47:
		return "Div"
	case 60:
		return "Lt"
	case 62:
		return "Gt"
	case 61:
		return "Eq"
	case 46:
		return "Dot"
	case 58:
		return "_"
	default:
		return "_"
	}
}

// Convert raw Alien symbol bytes into lowerCamelCase Go identifier chunks, translating `->` to `to`/`To`.
func xarGoSanLoop(s any, i any, n any, capNext any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		cc := alAt(s, i)
		if ((cc == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 62)) {
			tok := func() any { if (acc == nil) { return "to" }; return "To" }()
			return xarGoSanLoop(s, alWrap((i + 2)), n, true, alCons(tok, acc))
		} else if (cc == 45) {
			return xarGoSanLoop(
				s,
				alWrap((i + 1)),
				n,
				(!(acc == nil)),
				func() any { if (acc == nil) { return alCons("_", acc) }; return acc }(),
			)
		} else if alTruthy(xarIsAlnumOrUnder(cc)) {
			ch := func() any { if (alTruthy(capNext) && (cc >= 97) && (cc <= 122)) { return xarCapCc(cc) }; return bytesByte(cc) }()
			return xarGoSanLoop(s, alWrap((i + 1)), n, nil, alCons(ch, acc))
		} else {
			return xarGoSanLoop(s, alWrap((i + 1)), n, nil, alCons(xarGoSanSpecial(cc), acc))
		}
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLAllUnderP,
			s(i, n),
			func() any {
				if (i >= n) {
					return true
				} else if (alAt(s, i) == 95) {
					return xarLAllUnderP(s, alWrap((i + 1)), n)
				} else {
					return nil
				}
			}(),
		),
	)
}

// Ensure a Go identifier is non-empty, not underscore-only, does not start with a digit, and appends `_` on keyword collisions.
func xarGoFixHead(s any, kw any) any {
	s1 := func() any { if ((alLen(s) == 0) || alTruthy(xarGoAllUnderP(s, 0, alLen(s)))) { return "v_" }; return s }()
	c0 := alAt(s1, 0)
	s2 := func() any { if ((c0 >= 48) && (c0 <= 57)) { return alCat("_", s1) }; return s1 }()
	if alHas(kw, s2) {
		return alCat(s2, "_")
	} else {
		return s2
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLFmtModSegs,
			segs(kw, acc),
			func() any { if (segs == nil) { return reverse(acc) }; return xarLFmtModSegs(alTail(segs), kw, alCons(xarLSanitizeIdent(alHead(segs), kw), acc)) }(),
		),
	)
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLFmtModPath,
			modraw(kw),
			func() any {
				segs := xarSplitDotLoop(modraw, 0, alLen(modraw), 0, nil)
				fsegs := xarLFmtModSegs(segs, kw, nil)
				return stringJoin(fsegs, xarLPick(".", "::"))
			}(),
		),
	)
}

// Compute the base lowerCamelCase Go identifier for a raw symbol, preserving qualified `mod/member` paths when valid.
func xarGoSanitizeIdentBase(raw any, kw any) any {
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
			return alCat(xarGoFmtModPath(pfx, kw), ".", xarGoSanitizeIdent(mem, kw))
		} else {
			return xarGoFixHead(xarGoSanLoop(raw, 0, n, nil, nil), kw)
		}
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLSanitizeIdent,
			raw(kw),
			func() any {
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
							return xarLSanitizeIdentBase(raw, kw)
						}
					}
				}
			}(),
		),
		def_2(
			xarLPascalIdent,
			raw(kw),
			func() any {
				base := xarPascalLoop(raw, 0, alLen(raw), true, nil)
				return xarLFixHead(base, kw)
			}(),
		),
	)
}

// Uppercase an ASCII leading lowercase letter so Go struct fields are exported.
func xarGoUcfirst(s any) any {
	if (alLen(s) == 0) {
		return "_"
	} else {
		c0 := alAt(s, 0)
		if ((c0 >= 97) && (c0 <= 122)) {
			return alCat(bytesByte(alWrap((c0 - 32))), alSub(s, 1, alLen(s)))
		} else {
			return s
		}
	}
}

// Format an Alien struct or ADT variant field name as an exported PascalCase Go field identifier.
func xarGoFieldName(raw any, kw any) any {
	base := xarGoSanitizeIdent(raw, kw)
	if alEqual(base, "_") {
		return "_"
	} else {
		return xarGoFixHead(xarGoUcfirst(base), kw)
	}
}

// Collect user-defined function and macro names across top-level and module forms to guard Go predeclared/helper names.
func xarGoUserDefsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		f := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarGoUserDefsLoop(rest, acc)
		} else if ((alEq(alHead(f), alSym("def")) ||
				alEq(alHead(f), alSym("defun")) ||
				alEq(alHead(f), alSym("def-")) ||
				alEq(alHead(f), alSym("defun-local"))) &&
			pairp(alTail(f)) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarGoUserDefsLoop(rest, alPut(acc, fraw, true))
		} else if (alEq(alHead(f), alSym("defmacro")) && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
			return xarGoUserDefsLoop(rest, alPut(acc, alStr(alHead(alTail(f))), true))
		} else if (alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xarGoUserDefsLoop(xarAppendFast(alTail(alTail(f)), rest), acc)
		} else {
			return xarGoUserDefsLoop(rest, acc)
		}
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLMangleBasesAndMap,
			names(kw, bases, bmap),
			func() any {
				if (names == nil) {
					return alValues(bases, bmap)
				} else {
					raw := alHead(names)
					b := xarLSanitizeIdentBase(raw, kw)
					return xarLMangleBasesAndMap(alTail(names), kw, alPut(bases, b, true), alPut(bmap, raw, b))
				}
			}(),
		),
		def_2(
			xarLMangleAssign2,
			names(kw, bases, bmap, taken, ov, scache, udefs),
			func() any {
				if (names == nil) {
					return alValues(taken, ov, scache)
				} else {
					raw := alHead(names)
					b := alGet(bmap, raw)
					ownerOk := (alEqual(alGet(taken, b), alSym("internal")) && (alGet(udefs, raw) == nil))
					cacheable := (bytesFindByte(raw, 0, 47) < 0)
					if (alEqual(raw, "_") || (!(alHas(taken, b))) || alTruthy(ownerOk)) {
						return xarLMangleAssign2(
							alTail(names),
							kw,
							bases,
							bmap,
							alPut(taken, b, raw),
							ov,
							func() any { if alTruthy(cacheable) { return alPut(scache, raw, b) }; return scache }(),
							udefs,
						)
					} else {
						cand := xarMangleFresh(b, 2, taken, bases)
						return xarLMangleAssign2(
							alTail(names),
							kw,
							bases,
							bmap,
							alPut(taken, cand, raw),
							alPut(ov, alCat("mg: ", raw), cand),
							func() any { if alTruthy(cacheable) { return alPut(scache, raw, cand) }; return scache }(),
							udefs,
						)
					}
				}
			}(),
		),
	)
}

// Build the per-program Go keyword, `scache`, and injective mangling map preventing symbol, builtin, and helper collisions.
func xarGoBuildMangle(forms any, stbl any) any {
	kw00 := alPut(xarGoKwMap(), "qm-on", true)
	kw0 := xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, map[any]any{})))
	names := xarCollectSyms(forms, nil, map[any]any{}, nil)
	udefs := xarGoUserDefsLoop(forms, map[any]any{})
	inames := xarGoInternalNames()
	res0 := alPut(xarListToSet(xarGoHelperNames()), "_", true)
	taken0 := xarMarkInternal(mapKeys(inames), res0)
	kw1 := xarMangleMarksPfx(mapKeys(inames), "int: ", kw0)
	bases, bmap := xarGoMangleBasesAndMap(names, kw0, map[any]any{}, map[any]any{})
	taken, ov, scache := xarGoMangleAssign2(names, kw0, bases, bmap, taken0, map[any]any{}, map[any]any{}, udefs)
	return alPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw1, ov)), alSym("scache"), scache)
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLStblKw,
			stbl(),
			func() any {
				k := func() any { if (stbl == nil) { return nil }; return alGet(stbl, xarLPick("__kw_go", "__kw_cpp")) }()
				if (k == nil) {
					return xarLKwMap()
				} else {
					return k
				}
			}(),
		),
	)
}

// Detect when a file consists of a single top-level `(module ...)` form so its name can drive the Go `package` clause.
func xarGoDetectSoleMod(forms any) any {
	if (pairp(forms) &&
		(alTail(forms) == nil) &&
		pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(alStr(alHead(alHead(forms))), "module") &&
		pairp(alTail(alHead(forms))) &&
		symbolp(alHead(alTail(alHead(forms))))) {
		return stringDowncase(alStr(alHead(alTail(alHead(forms)))))
	} else {
		return nil
	}
}

// Return the final segment of a dot-split module name list.
func xarGoLastDotSeg(segs any) any {
	if (alTail(segs) == nil) {
		return alHead(segs)
	} else {
		return xarGoLastDotSeg(alTail(segs))
	}
}

// Filter a module segment down to lowercase ASCII letters, digits, and underscores for a valid Go package name.
func xarGoPkgCleanLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		cc := alAt(s, i)
		if ((cc >= 97) && (cc <= 122)) {
			return xarGoPkgCleanLoop(s, alWrap((i + 1)), n, alCons(bytesByte(cc), acc))
		} else if ((cc >= 65) && (cc <= 90)) {
			return xarGoPkgCleanLoop(s, alWrap((i + 1)), n, alCons(bytesByte(alWrap((cc + 32))), acc))
		} else if ((cc >= 48) && (cc <= 57)) {
			return xarGoPkgCleanLoop(s, alWrap((i + 1)), n, alCons(bytesByte(cc), acc))
		} else if ((cc == 95) || (cc == 45)) {
			return xarGoPkgCleanLoop(s, alWrap((i + 1)), n, alCons("_", acc))
		} else {
			return xarGoPkgCleanLoop(s, alWrap((i + 1)), n, acc)
		}
	}
}

// Derive a valid Go `package` identifier from a sole top-level module, defaulting to `alien` when absent or invalid.
func xarGoPkgName(soleMod any, kw any) any {
	if (soleMod == nil) {
		return "alien"
	} else {
		segs := xarSplitDotLoop(soleMod, 0, alLen(soleMod), 0, nil)
		last := xarGoLastDotSeg(segs)
		clean := xarGoPkgCleanLoop(last, 0, alLen(last), nil)
		if ((alLen(clean) == 0) ||
			alEqual(clean, "_") ||
			((alAt(clean, 0) >= 48) && (alAt(clean, 0) <= 57)) ||
			alHas(kw, clean)) {
			return "alien"
		} else {
			return clean
		}
	}
}

// Check whether a module name is the file's sole top-level module so its declarations omit redundant prefixes.
func xarGoSoleModP(mlow any, stbl any) any {
	return ((!(mlow == nil)) && (!(stbl == nil)) && alEqual(mlow, alGet(stbl, "__go_sole_mod")))
}

// Join sanitized dot-separated module segments with `_` for flattened multi-module Go function prefixes.
func xarGoModFlatSegs(segs any, kw any, acc any) any {
	if (segs == nil) {
		return stringJoin(reverse(acc), "_")
	} else {
		return xarGoModFlatSegs(alTail(segs), kw, alCons(xarGoSanitizeIdent(alHead(segs), kw), acc))
	}
}

// Compute the flattened lowercase module prefix placed before `__` for Go functions outside a sole module.
func xarGoModFlatPfx(mlow any, kw any) any {
	return xarGoModFlatSegs(xarSplitDotLoop(mlow, 0, alLen(mlow), 0, nil), kw, nil)
}

// Concatenate PascalCase segments of a module path for flattened Go type prefixes.
func xarGoModPascalSegs(segs any, kw any, acc any) any {
	if (segs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarGoModPascalSegs(alTail(segs), kw, alCons(xarGoPascalIdent(alHead(segs), kw), acc))
	}
}

// Compute the flattened PascalCase module prefix placed before `__` for Go structs and ADTs outside a sole module.
func xarGoModPascalPfx(mlow any, kw any) any {
	return xarGoModPascalSegs(xarSplitDotLoop(mlow, 0, alLen(mlow), 0, nil), kw, nil)
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLEnvEmpty,
			stbl(),
			[]any{map[any]any{}, map[any]any{}, xarLStblKw(stbl), nil, map[any]any{}, map[any]any{}},
		),
	)
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLEnvAlloc,
			rawSym(env),
			func() any {
				raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return xarLPick("_v", "v_") }()
				kw := xarEnvKw(env)
				base := xarLSanitizeIdent(raw, kw)
				rmap := xarEnvRmap(env)
				used := xarEnvUsed(env)
				needFresh := (alHas(used, base) || alHas(kw, alCat("int: ", base)))
				chosen := func() any { if alTruthy(needFresh) { return xarEnvFreshLoop(base, 2, used, kw) }; return base }()
				nrmap := alPut(rmap, raw, chosen)
				nused := alPut(used, chosen, true)
				return alValues(chosen, []any{nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)})
			}(),
		),
	)
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLEnvAllocWild,
			rawSym(env),
			func() any {
				raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_" }()
				if alEqual(raw, "_") {
					return alValues("_", env)
				} else {
					return xarLEnvAlloc(rawSym, env)
				}
			}(),
		),
	)
}

// Resolve a type or ADT variant name to its Go PascalCase identifier, applying module prefixes and scanned source casing.
func xarGoLookupPascal(raw any, env any, stbl any, kw any) any {
	tmod, mem := xarResolveModSym(raw, true, env, stbl)
	if (!(tmod == nil)) {
		qlow := alCat(tmod, "/", stringDowncase(mem))
		hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qlow)) }()
		mbase := func() any { if (hit == nil) { return xarPascalLoop(mem, 0, alLen(mem), true, nil) }; return hit }()
		if alTruthy(xarGoSoleModP(tmod, stbl)) {
			return xarGoFixHead(mbase, kw)
		} else {
			return xarGoFixHead(alCat(xarGoModPascalPfx(tmod, kw), "__", mbase), kw)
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
			low := stringDowncase(raw)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", low)) }()
			mbase := func() any { if (hit == nil) { return xarPascalLoop(mem_2, 0, alLen(mem_2), true, nil) }; return hit }()
			return alCat(xarGoFmtModPath(pfx, kw), ".", xarGoFixHead(mbase, kw))
		} else {
			low := stringDowncase(raw)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", low)) }()
			base := func() any { if (hit == nil) { return xarPascalLoop(raw, 0, alLen(raw), true, nil) }; return hit }()
			return xarGoFixHead(base, kw)
		}
	}
}

// Resolve a symbol reference in Go by checking local bindings, module-qualified targets, and injective mangling in order.
func xarGoEnvLookup(raw any, env any, stbl any) any {
	hit := alGet(xarEnvRmap(env), raw)
	if alTruthy(hit) {
		return hit
	} else {
		kw := xarEnvKw(env)
		tmod, mem := xarResolveModSym(raw, nil, env, stbl)
		if (!(tmod == nil)) {
			if alTruthy(xarGoSoleModP(tmod, stbl)) {
				return xarGoSanitizeIdent(mem, kw)
			} else {
				return xarGoFixHead(alCat(xarGoModFlatPfx(tmod, kw), "__", xarGoSanitizeIdent(mem, kw)), kw)
			}
		} else {
			return xarGoSanitizeIdent(raw, kw)
		}
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLAddUsedIdents,
			ks(kw, used),
			func() any { if (ks == nil) { return used }; return xarLAddUsedIdents(alTail(ks), kw, alPut(used, xarLSanitizeIdent(alHead(ks), kw), true)) }(),
		),
		def_2(
			xarLEnvApplyImport,
			env(f, stbl),
			func() any {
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
					u1 := xarLAddUsedIdents(mapKeys(uq1), kw, xarEnvUsed(env))
					u2 := alPut(u1, xarLSanitizeIdent(apfx, kw), true)
					return xarEnvWithMod(xarEnvWithUsed(env, u2), xarEnvCurmod(env), al1, uq1)
				}
			}(),
		),
	)
}

// Record flattened Go function names inside a `(module ...)` body as used identifiers so locals never shadow them.
func xarGoCollectModFlatDefs(forms any, kw any, mlow any, stbl any, used any) any {
	if (forms == nil) {
		return used
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(xarProperListLen(f) >= 3) &&
			(((alEq(alHead(f), alSym("defun")) ||
						alEq(alHead(f), alSym("defun-local")) ||
						alEq(alHead(f), alSym("def")) ||
						alEq(alHead(f), alSym("def-"))) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEq(alHead(f), alSym("defmacro")) && symbolp(alHead(alTail(f)))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			baseFn := xarGoSanitizeIdent(fraw, kw)
			flatFn := func() any { if alTruthy(xarGoSoleModP(mlow, stbl)) { return baseFn }; return xarGoFixHead(alCat(xarGoModFlatPfx(mlow, kw), "__", baseFn), kw) }()
			return xarGoCollectModFlatDefs(rem, kw, mlow, stbl, alPut(used, flatFn, true))
		} else {
			return xarGoCollectModFlatDefs(rem, kw, mlow, stbl, used)
		}
	}
}

// Pre-register top-level and nested module function names in the Go used-identifier set before rendering bodies.
func xarGoCollectTopDefs(forms any, kw any, curmod any, stbl any, used any) any {
	if (forms == nil) {
		return used
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarGoCollectTopDefs(rem, kw, curmod, stbl, used)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if ((flen >= 3) &&
				(((alEqual(hn, "defun") ||
							alEqual(hn, "defun-local") ||
							alEqual(hn, "def") ||
							alEqual(hn, "def-")) &&
						alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
					(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				baseFn := xarGoSanitizeIdent(fraw, kw)
				u1 := alPut(used, baseFn, true)
				u2 := func() any { if ((!(curmod == nil)) && (!(alTruthy(xarGoSoleModP(curmod, stbl))))) { return alPut(u1, xarGoFixHead(alCat(xarGoModFlatPfx(curmod, kw), "__", baseFn), kw), true) }; return u1 }()
				return xarGoCollectTopDefs(rem, kw, curmod, stbl, u2)
			} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mlow := stringDowncase(alStr(alHead(alTail(f))))
				u1 := xarGoCollectModFlatDefs(alTail(alTail(f)), kw, mlow, stbl, used)
				return xarGoCollectTopDefs(rem, kw, curmod, stbl, u1)
			} else {
				return xarGoCollectTopDefs(rem, kw, curmod, stbl, used)
			}
		}
	}
}

// Populate the Go lexical rename map with top-level function and macro bindings for calls within the current scope.
func xarGoSeedDefNames(forms any, rmap any, kw any, curmod any, stbl any) any {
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
			base := xarGoSanitizeIdent(raw, kw)
			nm := func() any { if ((!(curmod == nil)) && (!(alTruthy(xarGoSoleModP(curmod, stbl))))) { return xarGoFixHead(alCat(xarGoModFlatPfx(curmod, kw), "__", base), kw) }; return base }()
			return xarGoSeedDefNames(alTail(forms), alPut(rmap, raw, nm), kw, curmod, stbl)
		} else {
			return xarGoSeedDefNames(alTail(forms), rmap, kw, curmod, stbl)
		}
	}
}

// Seed a Go scope environment with top-level definition names and used-identifier reservations before rendering.
func xarGoEnvSeedTopDefs(forms0 any, env any, stbl any) any {
	forms := xarExpandImplFormsIn(forms0, env, stbl, nil)
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	u1 := xarGoCollectTopDefs(forms, kw, cm, stbl, xarEnvUsed(env))
	rm := xarGoSeedDefNames(forms, xarEnvRmap(env), kw, cm, stbl)
	return []any{rm, u1, kw, cm, xarEnvAliases(env), xarEnvUnqual(env)}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLRenderTypeList,
			tys(kw, env, stbl, tpset, acc),
			func() any {
				if (!pairp(tys)) {
					return reverse(acc)
				} else {
					return xarLRenderTypeList(
						alTail(tys),
						kw,
						env,
						stbl,
						tpset,
						alCons(xarLRenderTypeTp(alHead(tys), kw, env, stbl, tpset), acc),
					)
				}
			}(),
		),
	)
}

// Translate an Alien gradual type (primitives, slices, maps, pairs, closed unions, typed actor
// handles, funcs, generic ADTs) into Go type syntax.
func xarGoRenderTypeTp(ty0 any, kw any, env any, stbl any, tpset any) any {
	ty := xarCanonOrNilTy(ty0)
	effTp := xarEffTpset(tpset, stbl)
	if alTruthy(xarT12SymLitP(ty)) {
		return xarT12SymUnionAlsym([]any{xarT12SymLitName(ty)})
	} else if alTruthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env))) {
		return xarT12RefineDecorate(
			xarGoRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset),
			xarT12RefineNote(ty),
			"go",
		)
	} else if alTruthy(xarT15RecordP(ty)) {
		return xarT15RenderRecord(ty, "go", kw, env, stbl, effTp)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return xarT18bRenderDynType(ty, "go", kw, env, stbl, effTp)
	} else if alTruthy(xarT15ProjectionTrait(ty, stbl)) {
		return xarT15GoProjType(ty, kw, env, stbl, effTp)
	} else if symbolp(ty) {
		isb, nm := xarStripBang(stringDowncase(alStr(ty)))
		rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
		if ((!(effTp == nil)) && alHas(effTp, nm)) {
			hit := alGet(effTp, nm)
			if stringp(hit) {
				return hit
			} else {
				return xarGoPascalIdent(nm, kw)
			}
		} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return "int64"
		} else if alEqual(nm, "int") {
			return xarT11IntName(stbl, "go")
		} else if alTruthy(xarStrEq2(nm, "num", "number")) {
			return "any"
		} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
			return "float64"
		} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
			return "bool"
		} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
			return "string"
		} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return "AlSym"
		} else if alEqual(nm, "f64-vec") {
			return "[]float64"
		} else if alEqual(nm, "i64-vec") {
			return "[]int64"
		} else if alEqual(nm, "f32-vec") {
			return "[]float32"
		} else if alEqual(nm, "i32-vec") {
			return "[]int32"
		} else if alEqual(nm, "u8-vec") {
			return "[]uint8"
		} else if alEqual(nm, "pid") {
			return "AlPid[any]"
		} else if (alEqual(nm, "any") || alEqual(nm, "val") || alEqual(nm, "t")) {
			return "any"
		} else if (alEqual(nm, "list") || alEqual(nm, "vec") || alEqual(nm, "vector") || alEqual(nm, "pvec")) {
			return "[]any"
		} else if alEqual(nm, "map") {
			return "map[any]any"
		} else if alEqual(nm, "pair") {
			return "AlPair"
		} else if alEqual(nm, "tuple") {
			return "[]any"
		} else if alEqual(nm, "future") {
			return "any"
		} else {
			return xarGoLookupPascal(rawSym, env, stbl, kw)
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := xarStripEffTypeArgs(alTail(ty), hn, stbl, xarEnvToModCtx(env))
		if alEqual(hn, "?") {
			inner := func() any { if pairp(args) { return xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "any" }()
			if (alEqual(inner, "any") ||
				((alLen(inner) >= 4) && alEqual(alSub(inner, 0, 4), "any ")) ||
				((alLen(inner) > 0) && (alAt(inner, 0) == 42))) {
				return inner
			} else {
				return alCat("*", inner)
			}
		} else if alEqual(hn, "tuple") {
			return "[]any"
		} else if alEqual(hn, "future") {
			return "any"
		} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec")) {
			elem := func() any { if pairp(args) { return xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "any" }()
			vlen := func() any { if alEqual(hn, "list") { return -1 }; return xarVecTailLen(args) }()
			slen := xarT12LenIdent(
				func() any { if alEqual(hn, "list") { return "" }; return xarT12VecTailLenSym(args, stbl, effTp) }(),
				kw,
			)
			if (alLen(slen) > 0) {
				return alCat("[]", elem, xarT12LenCmtS(slen))
			} else if (vlen < 0) {
				return alCat("[]", elem)
			} else if alTruthy(xarStrContainsP(elem, "/* len=")) {
				return alCat("[]", xarLenCmt(vlen), " ", elem)
			} else {
				return alCat("[]", elem, xarLenCmt(vlen))
			}
		} else if alTruthy(xarPrimVecHeadP(hn)) {
			vlen := xarPrimVecLen(args)
			slen := xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw)
			if (alLen(slen) > 0) {
				return alCat("[]", xarGoPrimVecElem(hn), xarT12LenCmtS(slen))
			} else if (vlen < 0) {
				return xarGoRenderTypeTp(alHead(ty), kw, env, stbl, tpset)
			} else {
				return alCat("[]", xarGoPrimVecElem(hn), xarLenCmt(vlen))
			}
		} else if alEqual(hn, "map") {
			kt := func() any { if pairp(args) { return xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "any" }()
			vt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarGoRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "any" }()
			return alCat("map[", kt, "]", vt)
		} else if alEqual(hn, "pair") {
			at := func() any { if pairp(args) { return xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "any" }()
			bt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarGoRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "any" }()
			return alCat("struct{ Head ", at, "; Tail ", bt, " }")
		} else if alEqual(hn, "values") {
			if (pairp(args) && (alTail(args) == nil)) {
				return xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset)
			} else {
				return "[]any"
			}
		} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
			ps := func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarGoRenderTypeList(alHead(args), kw, env, stbl, tpset, nil) }; return nil }()
			rt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarGoRenderRetTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "any" }()
			if (alLen(rt) == 0) {
				return alCat("func(", stringJoin(ps, ", "), ")")
			} else {
				return alCat("func(", stringJoin(ps, ", "), ") ", rt)
			}
		} else if alEqual(hn, "struct") {
			if (pairp(args) && (alTail(args) == nil)) {
				return xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset)
			} else {
				return "any"
			}
		} else if alEqual(hn, "or") {
			sn := xarT12SymUnionNames(xarFlattenOrArgs(args))
			if (!(sn == nil)) {
				return xarT12SymUnionAlsym(sn)
			} else {
				ts := xarDedupStrs(xarStripBlkCmtsList(xarGoRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, nil), nil))
				if (ts == nil) {
					return "any"
				} else if (alTail(ts) == nil) {
					return alHead(ts)
				} else {
					return alCat("any /* ", stringJoin(ts, " | "), " */")
				}
			}
		} else if alEqual(hn, "pid") {
			if pairp(args) {
				return alCat("AlPid[", xarGoRenderTypeTp(alHead(args), kw, env, stbl, tpset), "]")
			} else {
				return "AlPid[any]"
			}
		} else {
			cname := xarGoLookupPascal(alStr(alHead(ty)), env, stbl, kw)
			ts := xarGoRenderTypeList(args, kw, env, stbl, effTp, nil)
			if (ts == nil) {
				return cname
			} else {
				return alCat(cname, "[", stringJoin(ts, ", "), "]")
			}
		}
	} else {
		return "any"
	}
}

func init() {
	xarCgeMTwin(def_2(xarLRenderType, ty(kw, env, stbl), xarLRenderTypeTp(ty, kw, env, stbl, nil)))
}

// Format a Go function return type, mapping `(values ...)` annotations to native Go multi-return tuple syntax.
func xarGoRenderRetTypeTp(ty any, kw any, env any, stbl any, tpset any) any {
	if (pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), "values")) {
		ts := xarGoRenderTypeList(alTail(ty), kw, env, stbl, tpset, nil)
		n := xarProperListLen(ts)
		if (n == 0) {
			return "any"
		} else if (n == 1) {
			return alHead(ts)
		} else {
			return alCat("(", stringJoin(ts, ", "), ")")
		}
	} else {
		return xarGoRenderTypeTp(ty, kw, env, stbl, tpset)
	}
}

func init() {
	xarCgeMTwin(
		def_2(xarLRenderRetType, ty(kw, env, stbl), xarLRenderRetTypeTp(ty, kw, env, stbl, nil)),
		def_2(
			xarLMultiRetTyP,
			ty(),
			(pairp(ty) &&
				symbolp(alHead(ty)) &&
				alEqual(stringDowncase(alStr(alHead(ty))), "values") &&
				(xarProperListLen(alTail(ty)) >= 2)),
		),
	)
}

// Build a parenthesized Go multi-return tuple type of `any` slots for unannotated multi-value functions.
func xarGoAnyTuple(n any, acc any) any {
	if (n <= 0) {
		return alCat("(", stringJoin(acc, ", "), ")")
	} else {
		return xarGoAnyTuple(alWrap((n - 1)), alCons("any", acc))
	}
}

// Detect tail (values e1 e2 ...) arity for unannotated functions so Go emits multi-return.
func xarGoExprValuesArity(e any) any {
	if (!(pairp(e) && symbolp(alHead(e)))) {
		return 0
	} else {
		hn := alStr(alHead(e))
		args := alTail(e)
		if alEqual(hn, "values") {
			k := xarProperListLen(args)
			if (k >= 2) {
				return k
			} else {
				return 0
			}
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			if (pairp(args) && pairp(alTail(args))) {
				return xarGoBodyValuesArity(alTail(args))
			} else {
				return 0
			}
		} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
			if (pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
				return xarGoBodyValuesArity(alTail(alTail(args)))
			} else {
				return 0
			}
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			return xarGoBodyValuesArity(args)
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 2)) {
			a1 := xarGoExprValuesArity(alHead(alTail(args)))
			if (a1 >= 2) {
				return a1
			} else if pairp(alTail(alTail(args))) {
				return xarGoExprValuesArity(alHead(alTail(alTail(args))))
			} else {
				return 0
			}
		} else {
			return 0
		}
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLBodyValuesArity,
			body(),
			func() any {
				if (!pairp(body)) {
					return 0
				} else if (!pairp(alTail(body))) {
					return xarLExprValuesArity(alHead(body))
				} else {
					return xarLBodyValuesArity(alTail(body))
				}
			}(),
		),
	)
}

// Render an integer literal for Go, wrapping values outside signed 64-bit range in `alBigInt("...")`.
func xarGoIntLit(q any) any {
	if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
		return alCat("alBigInt(\"", alStr(q), "\")")
	} else {
		return alStr(q)
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLF64Lit,
			x(),
			func() any {
				t0 := alStr(x)
				if (!(x == x)) {
					return xarLPick("alNaN()", "al_nan()")
				} else if alEqual(t0, "inf") {
					return xarLPick("alInf(1)", "al_inf(1.0)")
				} else if alEqual(t0, "-inf") {
					return xarLPick("alInf(-1)", "al_inf(-1.0)")
				} else if alEqual(t0, "-0.0") {
					return xarLPick("alNegZero()", t0)
				} else {
					return t0
				}
			}(),
		),
	)
}

// Dispatch numeric literals to the Go integer or floating-point literal renderer.
func xarGoNumLit(x any) any {
	if f64p(x) {
		return xarGoF64Lit(x)
	} else {
		return xarGoIntLit(x)
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLFoldCons,
			ritems(tailStr),
			func() any {
				if (ritems == nil) {
					return tailStr
				} else {
					return xarLFoldCons(
						alTail(ritems),
						alCat(xarLPick("alCons(", "al_cons("), alHead(ritems), ", ", tailStr, ")"),
					)
				}
			}(),
		),
	)
}

// Render a quoted list as a Go `[]any{...}` slice literal, falling back to `alCons` chains for dotted tails.
func xarGoRenderQuoteList(xs any, acc any) any {
	if (xs == nil) {
		return xarFmtDelim("[]any{", "}", reverse(acc), "\t", true, 96)
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarGoRenderQuoteList(alTail(xs), alCons(xarGoRenderQuote(alHead(xs)), acc))
	} else {
		return xarGoFoldCons(acc, xarGoRenderQuote(xs))
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLRenderQuote,
			q(),
			func() any {
				if (q == nil) {
					return xarLPick("nil", "nullptr")
				} else if alEq(q, true) {
					return "true"
				} else if numberp(q) {
					return xarLIntLit(q)
				} else if f64p(q) {
					return xarLF64Lit(q)
				} else if stringp(q) {
					return xarLEscapeStr(q)
				} else if symbolp(q) {
					return alCat(xarLPick("alSym(", "al_sym("), xarLEscapeStr(alStr(q)), ")")
				} else if vecp(q) {
					return xarLRenderQuoteList(xarVecToList(q), nil)
				} else if pairp(q) {
					if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
						return xarLRenderQuoteList(alTail(q), nil)
					} else {
						return xarLRenderQuoteList(q, nil)
					}
				} else {
					return xarLEscapeStr(formatSexp(q))
				}
			}(),
		),
	)
}

// Render a quasiquoted list via `alList(...)` or `alCons` chains while threading quasiquote nesting depth.
func xarGoRenderQqList(xs any, env any, stbl any, depth any, acc any) any {
	if (xs == nil) {
		return alCat("alList(", stringJoin(reverse(acc), ", "), ")")
	} else if pairp(xs) {
		return xarGoRenderQqList(
			alTail(xs),
			env,
			stbl,
			depth,
			alCons(xarGoRenderQq(alHead(xs), env, stbl, depth), acc),
		)
	} else {
		return xarGoFoldCons(acc, xarGoRenderQq(xs, env, stbl, depth))
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLRenderQq,
			q(env, stbl, depth),
			func() any {
				if (q == nil) {
					return xarLPick("nil", "nullptr")
				} else if alEq(q, true) {
					return "true"
				} else if numberp(q) {
					return xarLIntLit(q)
				} else if f64p(q) {
					return xarLF64Lit(q)
				} else if stringp(q) {
					return xarLEscapeStr(q)
				} else if symbolp(q) {
					return alCat(xarLPick("alSym(", "al_sym("), xarLEscapeStr(alStr(q)), ")")
				} else if vecp(q) {
					return xarLRenderQqList(xarVecToList(q), env, stbl, depth, nil)
				} else if pairp(q) {
					if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote")) && pairp(alTail(q))) {
						if (depth == 1) {
							return alCat(xarLPick("alUnquote(", "al_unquote("), xarLRenderExpr(alHead(alTail(q)), env, stbl), ")")
						} else {
							return alCat(xarLPick("alList(alSym(\"unquote\"), ", "sexp(al_sym(\"unquote\"), "), xarLRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth - 1))), ")")
						}
					} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote-splicing")) && pairp(alTail(q))) {
						if (depth == 1) {
							return alCat(xarLPick("alUnquoteSplice(", "al_unquote_splice("), xarLRenderExpr(alHead(alTail(q)), env, stbl), ")")
						} else {
							return alCat(xarLPick("alList(alSym(\"unquote-splicing\"), ", "sexp(al_sym(\"unquote-splicing\"), "), xarLRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth - 1))), ")")
						}
					} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("quasiquote")) && pairp(alTail(q))) {
						return alCat(xarLPick("alList(alSym(\"quasiquote\"), ", "sexp(al_sym(\"quasiquote\"), "), xarLRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth + 1))), ")")
					} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
						return xarLRenderQqList(alTail(q), env, stbl, depth, nil)
					} else {
						return xarLRenderQqList(q, env, stbl, depth, nil)
					}
				} else {
					return xarLEscapeStr(formatSexp(q))
				}
			}(),
		),
	)
}

// Parenthesize a Go subexpression when needed so unary operators or calls bind safely.
func xarGoWrapRecv(s any) any {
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

func init() {
	xarCgeMTwin(
		def_2(
			xarLRenderCondList,
			xs(env, stbl, acc),
			func() any { if (xs == nil) { return reverse(acc) }; return xarLRenderCondList(alTail(xs), env, stbl, alCons(xarLRenderCond(alHead(xs), env, stbl), acc)) }(),
		),
	)
}

// Render an expression in Go boolean context using native `!`/`&&`/`||` and wrapping non-booleans in `alTruthy(...)`.
func xarGoRenderCond(expr any, env any, stbl any) any {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if alTruthy(xarT18PredicateP(expr)) {
		return xarT18Expr(expr, env, stbl, "go")
	} else if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		return alCat("(!", xarGoWrapRecv(xarGoRenderCond(alHead(args), env, stbl)), ")")
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		return xarFmtBinChain(
			xarGoRenderCondList(args, env, stbl, nil),
			func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
			"\t",
			96,
		)
	} else {
		s := xarGoRenderExpr(expr, env, stbl)
		if alTruthy(xarStaticBoolP(expr, env)) {
			return s
		} else {
			return alCat("alTruthy(", s, ")")
		}
	}
}

// Return capped Go tab indentation (<= 200 tabs) for chained `alAnd`/`alOr` assembly.
// local
func xarGoAndorPad(depth int64) string {
	return xarGoIndent(func() any { if (depth > 200) { return 200 }; return depth }())
}

// Assemble outer multiline Go `alAnd`/`alOr` frames in O(N) with a single `bytes-concat`.
// local
func xarGoAndorMl(fn string, frames any, acc string, depth int64, revPfxs XarStrlist, sfxs XarStrlist) string {
	if (frames == nil) {
		mid := xarIndentCont(acc, xarGoAndorPad(depth))
		return bytesConcat(xarChainRevAppend(revPfxs, alCons(mid, sfxs)))
	} else {
		firstS := alHead(frames)
		p0 := xarGoAndorPad(depth)
		p1 := xarGoAndorPad(alWrap((depth + 1)))
		p2 := xarGoAndorPad(alWrap((depth + 2)))
		pfx := alCat(fn, "(\n", p1, xarIndentCont(firstS, p1), ",\n", p1, "func() any {\n", p2, "return ")
		sfx := alCat("\n", p1, "},\n", p0, ")")
		return xarGoAndorMl(
			fn,
			alTail(frames),
			acc,
			alWrap((depth + 2)),
			alCons(pfx, revPfxs),
			alCons(sfx, sfxs),
		)
	}
}

// Fold inner Go `alAnd`/`alOr` frames inline while <= 96 chars with no newline, then assemble in O(N).
// local
func xarGoAndorFold(fn string, frames any, acc string) string {
	if (frames == nil) {
		return acc
	} else {
		firstS := alHead(frames)
		canIn := ((alLen(acc) <= 96) && (stringFind(acc, "\n", 0) < 0))
		inline := func() any { if alTruthy(canIn) { return alCat(fn, "(", firstS, ", func() any { return ", acc, " })") }; return "" }()
		if (alTruthy(canIn) && (alLen(inline) <= 96) && (stringFind(inline, "\n", 0) < 0)) {
			return xarGoAndorFold(fn, alTail(frames), inline)
		} else {
			return xarGoAndorMl(fn, reverse(frames), acc, 0, nil, nil)
		}
	}
}

// Tail-recursively collect Go `alAnd`/`alOr` operand frames left-to-right up to any static-bool suffix.
// local
func xarGoAndorCollect(hn any, fn string, args any, env any, stbl any, idx int64, btStart int64, frames any) string {
	if (!pairp(alTail(args))) {
		return xarGoAndorFold(fn, frames, xarGoRenderExpr(alHead(args), env, stbl))
	} else if (idx >= btStart) {
		vals := xarGoRenderExprList(args, env, stbl, nil)
		tailS := xarFmtBinChain(
			vals,
			func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
			"\t",
			96,
		)
		return xarGoAndorFold(fn, frames, tailS)
	} else {
		firstS := xarGoRenderExpr(alHead(args), env, stbl)
		return xarGoAndorCollect(
			hn,
			fn,
			alTail(args),
			env,
			stbl,
			alWrap((idx + 1)),
			btStart,
			alCons(firstS, frames),
		)
	}
}

// Render value-producing `and`/`or` in Go, using native `&&`/`||` when statically boolean and lazy `alAnd`/`alOr` thunks otherwise.
func xarGoRenderAndor(hn any, args any, env any, stbl any) any {
	if (!pairp(args)) {
		if alEqual(hn, "and") {
			return "true"
		} else {
			return "nil"
		}
	} else if (!pairp(alTail(args))) {
		return xarGoRenderExpr(alHead(args), env, stbl)
	} else {
		return xarGoAndorCollect(
			hn,
			func() any { if alEqual(hn, "and") { return "alAnd" }; return "alOr" }(),
			args,
			env,
			stbl,
			0,
			xarAndorBoolTailStart(args, env, 0, -1),
			nil,
		)
	}
}

// Map Alien arithmetic, bitwise, and comparison primitives to their corresponding Go infix operator tokens.
func xarGoInfixOp(hn any) any {
	if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
		return "+"
	} else if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
		return "-"
	} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
		return "*"
	} else if alEqual(hn, "f64/") {
		return "/"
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
	} else if (alEqual(hn, "=") || alEqual(hn, "fx=") || alEqual(hn, "f64=")) {
		return "=="
	} else {
		return nil
	}
}

// Check whether a Go infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
func xarGoCmpOpP(op any) any {
	return (alEqual(op, "<") ||
		alEqual(op, "<=") ||
		alEqual(op, ">") ||
		alEqual(op, ">=") ||
		alEqual(op, "=="))
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLRenderCmpChain,
			op(vals, acc),
			func() any {
				if ((vals == nil) || (alTail(vals) == nil)) {
					return alCat("(", stringJoin(reverse(acc), " && "), ")")
				} else {
					return xarLRenderCmpChain(
						op,
						alTail(vals),
						alCons(alCat("(", alHead(vals), " ", op, " ", alHead(alTail(vals)), ")"), acc),
					)
				}
			}(),
		),
	)
}

// Render an Alien infix call in Go, handling 0-ary identities, unary negation, and variadic comparison chains.
func xarGoRenderInfixRaw(hn any, args any, env any, stbl any) any {
	op := xarGoInfixOp(hn)
	n := xarProperListLen(args)
	if (n == 0) {
		if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
			return "0"
		} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
			return "1"
		} else {
			return alCat(xarGoSanitizeIdent(hn, xarEnvKw(env)), "()")
		}
	} else if (n == 1) {
		a0 := xarGoRenderExpr(alHead(args), env, stbl)
		if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
			return alCat("(-", xarGoWrapRecv(a0), ")")
		} else if (alEqual(hn, "+") ||
			alEqual(hn, "fx+") ||
			alEqual(hn, "f64+") ||
			alEqual(hn, "*") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "f64*")) {
			return a0
		} else {
			return alCat(xarGoSanitizeIdent(hn, xarEnvKw(env)), "(", a0, ")")
		}
	} else if (alTruthy(xarGoCmpOpP(op)) && (n >= 3)) {
		return xarGoRenderCmpChain(op, xarGoRenderExprList(args, env, stbl, nil), nil)
	} else if (alTruthy(xarStrEq2(hn, "fxshl", "fxshr")) && (n == 2)) {
		a0 := xarGoRenderExpr(alHead(args), env, stbl)
		a1 := xarGoRenderExpr(alHead(alTail(args)), env, stbl)
		fn := func() any { if alEqual(hn, "fxshl") { return "alShl" }; return "alShr" }()
		return alCat(fn, "(", a0, ", ", a1, ")")
	} else {
		vals := xarGoRenderExprList(args, env, stbl, nil)
		return alCat("(", stringJoin(vals, alCat(" ", op, " ")), ")")
	}
}

// Render a Go infix expression, wrapping fixnum arithmetic ops in `alWrap(...)` to preserve 61-bit wrap semantics.
func xarGoRenderInfix(hn any, args any, env any, stbl any) any {
	s := xarGoRenderInfixRaw(hn, args, env, stbl)
	if (alTruthy(xarFxWrapOpP(hn)) && (xarProperListLen(args) >= 1)) {
		return alCat("alWrap(", s, ")")
	} else {
		return s
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLRenderExprList,
			xs(env, stbl, acc),
			func() any {
				if (xs == nil) {
					return reverse(acc)
				} else if pairp(xs) {
					return xarLRenderExprList(alTail(xs), env, stbl, alCons(xarLRenderExpr(alHead(xs), env, stbl), acc))
				} else {
					return reverse(alCons(xarLRenderExpr(xs, env, stbl), acc))
				}
			}(),
		),
	)
}

// Pair alternating key/value Go expressions into `k: v` entries for a Go map literal.
func xarGoRenderMapPairs(vals XarStrlist, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		k := alHead(vals)
		v := alListHeadOr(alTail(vals), "nil")
		rem := func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }()
		return xarGoRenderMapPairs(rem, alCons(alCat(k, ": ", v), acc))
	}
}

// Render `(map k1 v1 ...)` as a Go `map[any]any{...}` composite literal.
func xarGoRenderMapExpr(args any, env any, stbl any) any {
	if (args == nil) {
		return "map[any]any{}"
	} else {
		vals := xarGoRenderExprList(args, env, stbl, nil)
		pairs := xarGoRenderMapPairs(vals, nil)
		return xarFmtDelim("map[any]any{", "}", pairs, "\t", true, 96)
	}
}

// Format struct or ADT variant constructor arguments as exported `Field: val` Go composite-literal entries.
func xarGoStructLitFields(fnames any, vals any, kw any, acc any) any {
	if ((fnames == nil) || (vals == nil)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		fnm := xarGoFieldName(alStr(alHead(fnames)), kw)
		return xarGoStructLitFields(
			alTail(fnames),
			alTail(vals),
			kw,
			alCons(alCat(fnm, ": ", alHead(vals)), acc),
		)
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLAdtVname,
			hn(env, stbl, kw),
			func() any {
				ak, _, _, _ := xarResolveAdtVar(hn, env, stbl)
				ren := func() any { if ((!(ak == nil)) && (!(stbl == nil))) { return alGet(stbl, alCat(xarLPick("__go_vrename_", "__cpp_vrename_"), ak)) }; return nil }()
				if stringp(ren) {
					return ren
				} else {
					return xarLLookupPascal(hn, env, stbl, kw)
				}
			}(),
		),
		def_2(
			xarLExtractTargs,
			tyStr(adtName),
			func() any {
				if (stringp(tyStr) &&
					stringp(adtName) &&
					(alLen(tyStr) > alLen(adtName)) &&
					alTruthy(stringEqAt(tyStr, 0, alCat(adtName, xarLPick("[", "<"))))) {
					return alSub(tyStr, alLen(adtName), alLen(tyStr))
				} else {
					return ""
				}
			}(),
		),
	)
}

// Render an ADT variant constructor call as a Go composite struct literal, applying any multi-variant
// rename and expected generic type-argument instantiation (e.g. `GBoxVariant[int64]`).
func xarGoRenderAdtLitTy(hn any, args any, env any, stbl any, expTy any) any {
	ak, bk, _, _ := xarResolveAdtVar(hn, env, stbl)
	kw := xarEnvKw(env)
	vname0 := xarGoAdtVname(hn, env, stbl, kw)
	adtTname := func() any { if ((!(ak == nil)) && (!(stbl == nil))) { return alGet(stbl, alCat("__go_vgeneric_", ak)) }; return nil }()
	targs := func() any { if (!(adtTname == nil)) { return xarGoExtractTargs(expTy, adtTname) }; return xarGoExtractTargs(expTy, vname0) }()
	vname := alCat(vname0, targs)
	fnames := func() any { if (bk == nil) { return nil }; return alGet(stbl, bk) }()
	vals := xarGoRenderExprList(args, env, stbl, nil)
	vn := xarProperListLen(vals)
	fn := xarProperListLen(fnames)
	if (vn == 0) {
		return alCat(vname, "{}")
	} else if (vn == fn) {
		return alCat(vname, "{", xarGoStructLitFields(fnames, vals, kw, nil), "}")
	} else {
		return alCat(vname, "{", stringJoin(vals, ", "), "}")
	}
}

func init() {
	xarCgeMTwin(def_2(xarLRenderAdtLit, hn(args, env, stbl), xarLRenderAdtLitTy(hn, args, env, stbl, nil)))
}

// Render function call arguments in Go while passing expected parameter types to direct generic ADT
// constructor calls and bare zero-field ADT constructors so Go structs receive their type instantiation.
func xarGoRenderCallArgs(xs any, ptys any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		a := alHead(xs)
		et := func() any { if pairp(ptys) { return alHead(ptys) }; return nil }()
		remPt := func() any { if (pairp(ptys) && pairp(alTail(ptys))) { return alTail(ptys) }; return ptys }()
		s := func() any {
			if ((!(et == nil)) &&
				pairp(a) &&
				symbolp(alHead(a)) &&
				alTruthy(xarAdtCtorHeadP(alStr(alHead(a)), env, stbl))) {
				return xarGoRenderAdtLitTy(
					alStr(alHead(a)),
					alTail(a),
					env,
					stbl,
					xarGoRenderType(et, xarEnvKw(env), env, stbl),
				)
			} else if ((!(et == nil)) &&
				symbolp(a) &&
				(alGet(xarEnvRmap(env), alStr(a)) == nil) &&
				alTruthy(xarAdtZeroFieldInP(a, env, stbl))) {
				return xarGoRenderAdtLitTy(alStr(a), nil, env, stbl, xarGoRenderType(et, xarEnvKw(env), env, stbl))
			} else {
				return xarGoRenderExpr(a, env, stbl)
			}
		}()
		return xarGoRenderCallArgs(alTail(xs), remPt, env, stbl, alCons(s, acc))
	} else {
		return reverse(alCons(xarGoRenderExpr(xs, env, stbl), acc))
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLSpecialHeadP,
			hn(),
			alOr(
				xarSpecialHeadP(hn),
				func() any {
					return (alEqual(hn, "quasiquote") ||
						alEqual(hn, "unquote") ||
						alEqual(hn, "unquote-splicing") ||
						alEqual(hn, "catch-return") ||
						alEqual(hn, "return-val") ||
						alEqual(hn, "values"))
				},
			),
		),
		def_2(
			xarLCompoundFormP,
			e(),
			alAnd(
				pairp(e),
				func() any {
					return alAnd(
						symbolp(alHead(e)),
						func() any {
							return func() any {
								hn := alStr(alHead(e))
								return (alEqual(hn, "let") ||
									alEqual(hn, "par-let") ||
									alEqual(hn, "let*") ||
									alEqual(hn, "mv-let") ||
									alEqual(hn, "bind") ||
									alEqual(hn, "progn") ||
									alEqual(hn, "with-arena") ||
									alEqual(hn, "if") ||
									alEqual(hn, "cond") ||
									alEqual(hn, "case") ||
									alEqual(hn, "match") ||
									alEqual(hn, "recv-match") ||
									alEqual(hn, "error") ||
									alEqual(hn, "catch-return") ||
									alEqual(hn, "return-val") ||
									alEqual(hn, "setq") ||
									alEqual(hn, "while") ||
									alEqual(hn, "->>"))
							}()
						},
					)
				},
			),
		),
	)
}

// Wrap a statement-oriented Alien form in an immediately invoked Go `func() any { ... }()` expression,
// clearing any enclosing concrete return type so nested ADT literals are not mis-instantiated.
func xarGoRenderIife(expr any, env any, stbl any) any {
	stblAny := func() any { if (stbl == nil) { return nil }; return alPut(stbl, "__go_cur_ret_ty", nil) }()
	bstr := xarGoRenderStmts([]any{expr}, "ret", 1, env, stblAny, nil, nil)
	return alCat("func() any {\n", bstr, "}()")
}

// Render a `(lambda ((x T) y) [-> RetType] body...)` form as a Go anonymous `func(...) RetType { ... }` literal.
func xarGoRenderLambdaExpr(params any, rest any, env any, stbl any) any {
	hasRet, rawRet, body := xarSplitDefunBody(rest)
	pnames, ptypes, hasRest, _, _, env2 := xarGoBindParams(params, nil, env, stbl)
	retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, xarEffTpset(nil, stbl), xarEnvToModCtx(env)) }; return alValues(nil, nil, nil) }()
	kw := xarEnvKw(env)
	pstr := xarGoFmtParams(pnames, ptypes, hasRest, nil)
	multiRet := alAnd(hasRet, func() any { return xarGoMultiRetTyP(retTyExpr) })
	retAnn := func() any { if alTruthy(hasRet) { return xarGoRenderRetTypeTp(retTyExpr, kw, env2, stbl, nil) }; return "any" }()
	retMode := func() any { if (alEqual(retAnn, "any") || (alLen(retAnn) == 0)) { return "ret" }; return "ret-typed" }()
	stblBody := func() any {
		if (stbl == nil) {
			return nil
		} else if (alEqual(retMode, "ret-typed") && (!alTruthy(multiRet))) {
			return alPut(stbl, "__go_cur_ret_ty", retAnn)
		} else {
			return alPut(stbl, "__go_cur_ret_ty", nil)
		}
	}()
	retSp := func() any { if (alLen(retAnn) == 0) { return "" }; return alCat(" ", retAnn) }()
	b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
	bstr := xarGoRenderStmts(b1, retMode, 1, env2, stblBody, multiRet, nil)
	return alCat("func(", pstr, ")", retSp, " {\n", bstr, "}")
}

// Render a Go expression in tail return position, propagating the enclosing function's concrete
// return type into direct and zero-field generic ADT constructors when present, and rendering a
// value-position `and`/`or` in boolean context when the function returns `bool` (the lazy
// `alAnd`/`alOr` thunks yield `any`, which Go will not return as a `bool`).
func xarGoRenderRetExpr(expr any, env any, stbl any) any {
	rty := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__go_cur_ret_ty") }()
	if (stringp(rty) &&
		(alLen(rty) > 0) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alTruthy(xarAdtCtorHeadP(alStr(alHead(expr)), env, stbl))) {
		return xarGoRenderAdtLitTy(alStr(alHead(expr)), alTail(expr), env, stbl, rty)
	} else if (stringp(rty) &&
		(alLen(rty) > 0) &&
		symbolp(expr) &&
		(alGet(xarEnvRmap(env), alStr(expr)) == nil) &&
		alTruthy(xarAdtZeroFieldInP(expr, env, stbl))) {
		return xarGoRenderAdtLitTy(alStr(expr), nil, env, stbl, rty)
	} else if (alEqual(rty, "bool") &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alTruthy(xarStrEq2(alStr(alHead(expr)), "and", "or")) &&
		(alGet(xarEnvRmap(env), alStr(alHead(expr))) == nil) &&
		alTruthy(xarProperListP(alTail(expr))) &&
		(xarProperListLen(alTail(expr)) >= 2) &&
		(!(alTruthy(xarAllStaticBoolP(alTail(expr), env))))) {
		return xarGoRenderCond(expr, env, stbl)
	} else if (stringp(rty) && (alLen(rty) > 0)) {
		t15Hit := xarT15GoRenderRetHook(expr, rty, env, stbl)
		if (!(t15Hit == nil)) {
			return t15Hit
		} else {
			return xarGoRenderExpr(expr, env, stbl)
		}
	} else {
		return xarGoRenderExpr(expr, env, stbl)
	}
}

// Render a user function call in Go, passing any prescanned parameter types so direct generic ADT
// constructor arguments receive their expected Go type instantiation.
func xarGoRenderUserCall(hn any, args any, env any, stbl any) any {
	fn := xarGoEnvLookup(hn, env, stbl)
	cm := xarEnvCurmod(env)
	low := stringDowncase(hn)
	ptys := func() any {
		if (stbl == nil) {
			return nil
		} else {
			h1 := func() any { if (cm == nil) { return nil }; return alGet(stbl, alCat("__go_fn_ptys_", cm, "/", low)) }()
			if (!(h1 == nil)) {
				return h1
			} else {
				return alGet(stbl, alCat("__go_fn_ptys_", low))
			}
		}
	}()
	vals := func() any { if (ptys == nil) { return xarGoRenderExprList(args, env, stbl, nil) }; return xarGoRenderCallArgs(args, ptys, env, stbl, nil) }()
	return xarFmtDelim(alCat(fn, "("), ")", vals, "\t", true, 96)
}

func init() {
	xarCgeMTwin(
		def(
			xarLMCall,
			pre(suf, args, env, stbl),
			alCat(pre, stringJoin(xarLRenderExprList(args, env, stbl, nil), ", "), suf),
		),
	)
}

// Dispatch symbol-headed call expressions to Go special forms, runtime helpers, ADT constructors, or ordinary function calls.
func xarGoRenderBuiltinExpr(expr any, env any, stbl any) any {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	n := xarProperListLen(args)
	return xarCgeMCond(
		hn,
		n,
		xarGoMCall(args, env, stbl),
		(alEqual(hn, "__xar_t15_call"))(xarT15GoRenderCall(args, env, stbl)),
		(alEqual(hn, "__xar_t15_generic"))(xarT15GoRenderGeneric(args, env, stbl)),
		(alEqual(hn, "__xar_t18b_dyn_pack"))(xarT18bGoDynPack(args, env, stbl)),
		(alEqual(hn, "__xar_t18b_dyn_call"))(xarT18bGoDynCall(args, env, stbl)),
		(alEqual(hn, "__xar_t21_vecop"))(xarT21RenderGo(args, env, stbl)),
		((!alTruthy(xarGoSpecialHeadP(hn))) && (!(alGet(xarEnvRmap(env), hn) == nil)))(xarGoRenderUserCall(hn, args, env, stbl)),
		xarFpxBuiltinP(hn)(xarGoMCall(alCat(xarFpxHelper(hn, n, "go"), "("), ")", args, env, stbl)),
		(alEqual(hn, "quote"))(func() any { if pairp(args) { return xarGoRenderQuote(alHead(args)) }; return "nil" }()),
		(alEqual(hn, "quasiquote"))(func() any { if pairp(args) { return alCat("alQuasiquote(", xarGoRenderQq(alHead(args), env, stbl, 1), ")") }; return "nil" }()),
		"alUnquote"(1, "unquote"),
		"alUnquoteSplice"(1, "unquote-splicing"),
		(alEqual(hn, "->>"))(xarGoRenderExpr(xarDesugarThread(args, env), env, stbl)),
		(alEqual(hn, "__xa_vec_lit"))(xarFmtDelim("[]any{", "}", xarGoRenderExprList(args, env, stbl, nil), "\t", true, 96)),
		(xarStrEq2(hn, "and", "or"))(xarGoRenderAndor(hn, args, env, stbl)),
		"alEq"(2, "eq"),
		"alEqual"(2, "equal"),
		(alAnd(xarStrEq2(hn, "/", "fx/"), func() any { return (n >= 2) }))(
			func() any {
				vals := xarGoRenderExprList(args, env, stbl, nil)
				folded := xarRenderHelperFold("alDiv", alTail(vals), alHead(vals))
				if alEqual(hn, "fx/") {
					return alCat("alWrap(", folded, ")")
				} else {
					return folded
				}
			}(),
		),
		(alAnd(xarStrEq2(hn, "mod", "fxmod"), func() any { return (n >= 2) }))(
			func() any {
				vals := xarGoRenderExprList(args, env, stbl, nil)
				return xarRenderHelperFold("alMod", alTail(vals), alHead(vals))
			}(),
		),
		xarGoInfixOp(hn)(xarGoRenderInfix(hn, args, env, stbl)),
		(alEqual(hn, "not") && (n == 1))(xarGoRenderCond(expr, env, stbl)),
		("("(" == nil)"))(1, "null"),
		(alEqual(hn, "if") && (n >= 2))(
			func() any {
				c := xarGoRenderCond(alHead(args), env, stbl)
				th := xarGoRenderExpr(alHead(alTail(args)), env, stbl)
				el := func() any { if (n >= 3) { return xarGoRenderExpr(alHead(alTail(alTail(args))), env, stbl) }; return "nil" }()
				if (alTruthy(xarStrContainsP(c, "\n")) ||
					alTruthy(xarStrContainsP(th, "\n")) ||
					alTruthy(xarStrContainsP(el, "\n"))) {
					return xarGoRenderIife(expr, env, stbl)
				} else {
					return alCat("func() any { if ", c, " { return ", th, " }; return ", el, " }()")
				}
			}(),
		),
		"alAt"(2, "at", "char-code-at", "byte"),
		"alVecRef"(
			2,
			"vec-ref",
			"i64-vec-ref",
			"f64-vec-ref",
			"f32-vec-ref",
			"i32-vec-ref",
			"u8-vec-ref",
		),
		"alVecFromList"(
			1,
			"i64-vec-from-list",
			"f64-vec-from-list",
			"f32-vec-from-list",
			"i32-vec-from-list",
			"u8-vec-from-list",
		),
		"alVecSum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
		(alAnd(xarStrEq2(hn, "map-get", "get"), func() any { return (n == 2) }))(xarT15GoRenderMapRead(hn, args, env, stbl)),
		(alAnd(xarStrEq2(hn, "map-get-or", "get-or"), func() any { return (n == 3) }))(xarT15GoRenderMapRead(hn, args, env, stbl)),
		"alVecGetOr"(3, "vec-get-or", "pvec-get-or"),
		"alListHeadOr"(2, "list-head-or"),
		"alHas"(2, "map-has", "has"),
		"alMapFold"(3, "map-fold"),
		"alPut"(3, "map-put", "put"),
		"alDel"(2, "map-del", "del"),
		"alSub"(3, "slice", "substring", "sub"),
		"alLen"(
			1,
			"string-length",
			"vec-len",
			"map-len",
			"length",
			"slice-len",
			"i64-vec-len",
			"f64-vec-len",
			"f32-vec-len",
			"i32-vec-len",
			"u8-vec-len",
			"len",
		),
		(xarStrEq2(hn, "string-append", "cat"))(
			func() any {
				vals := xarGoRenderExprList(args, env, stbl, nil)
				if (vals == nil) {
					return "\"\""
				} else if (alTail(vals) == nil) {
					return alHead(vals)
				} else {
					return alCat("alCat(", stringJoin(vals, ", "), ")")
				}
			}(),
		),
		"alStr"(1, "str", "number-to-string", "symbol-to-string", "f64->str"),
		"alSym"(1, "string-to-symbol", "sym"),
		"alInt"(1, "int", "string-to-number", "f64->int"),
		"alCons"(2, "cons"),
		(alEqual(hn, "car") && (n == 1))(
			func() any {
				pacc := xarT15GoPairFieldAccess(hn, alHead(args), env, stbl)
				if (!(pacc == nil)) {
					return pacc
				} else {
					return alCat("alHead(", xarGoRenderExpr(alHead(args), env, stbl), ")")
				}
			}(),
		),
		(alEqual(hn, "cdr") && (n == 1))(
			func() any {
				pacc := xarT15GoPairFieldAccess(hn, alHead(args), env, stbl)
				if (!(pacc == nil)) {
					return pacc
				} else {
					return alCat("alTail(", xarGoRenderExpr(alHead(args), env, stbl), ")")
				}
			}(),
		),
		"alHead(alTail("("))")(1, "cadr"),
		"alTail(alTail("("))")(1, "cddr"),
		(alEqual(hn, "list") && (n == 0))("nil"),
		(xarStrEq2(hn, "list", "vec"))(
			func() any {
				de := xarT18bGoDynListElem(args, env, stbl)
				return xarFmtDelim(
					alCat("[]", func() any { if (de == nil) { return "any" }; return de }(), "{"),
					"}",
					xarGoRenderExprList(args, env, stbl, nil),
					"\t",
					true,
					96,
				)
			}(),
		),
		(alEqual(hn, "make-map") && (n == 0))("map[any]any{}"),
		(alEqual(hn, "map"))(xarGoRenderMapExpr(args, env, stbl)),
		(alEqual(hn, "funcall") && (n >= 1))(
			func() any {
				f := xarGoWrapRecv(xarGoRenderExpr(alHead(args), env, stbl))
				restVals := xarGoRenderExprList(alTail(args), env, stbl, nil)
				return alCat(f, "(", stringJoin(restVals, ", "), ")")
			}(),
		),
		"alApply"(2, "apply"),
		(alEqual(hn, "future") && (n >= 1))(
			func() any {
				bstr := xarGoRenderStmts(args, "ret", 1, env, stbl, nil, nil)
				return alCat("alFuture(func() any {\n", bstr, "})")
			}(),
		),
		"alForce"(1, "force"),
		(alEqual(hn, "values"))(
			func() any {
				vals := xarGoRenderExprList(args, env, stbl, nil)
				if (vals == nil) {
					return "nil"
				} else if (alTail(vals) == nil) {
					return alHead(vals)
				} else {
					return alCat("alValues(", stringJoin(vals, ", "), ")")
				}
			}(),
		),
		(alEqual(hn, "lambda"))(func() any { if pairp(args) { return xarGoRenderLambdaExpr(alHead(args), alTail(args), env, stbl) }; return xarGoRenderLambdaExpr(nil, nil, env, stbl) }()),
		(alEqual(hn, "catch-return"))(
			func() any {
				bstr := xarGoRenderStmts(
					func() any { if (args == nil) { return []any{nil} }; return args }(),
					"ret",
					1,
					env,
					stbl,
					nil,
					nil,
				)
				return alCat("alCatchReturn(func() any {\n", bstr, "})")
			}(),
		),
		(alEqual(hn, "return-val"))(alCat("alReturnVal(", func() any { if (args == nil) { return "nil" }; return xarGoRenderExpr(alHead(args), env, stbl) }(), ")")),
		(alEqual(hn, "error"))(
			func() any {
				vals := xarGoRenderExprList(args, env, stbl, nil)
				return alCat("func() any { panic(", alListHeadOr(vals, "\"error\""), ") }()")
			}(),
		),
		(alEqual(hn, "let") ||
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
			alEqual(hn, "while"))(
			func() any {
				if (alEqual(hn, "setq") && (!((xarProperListLen(args) == 2) && symbolp(alHead(args))))) {
					return "nil"
				} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) && (!(pairp(args) && pairp(alTail(args))))) {
					return "nil"
				} else if ((alEqual(hn, "let") ||
						alEqual(hn, "par-let") ||
						alEqual(hn, "let*") ||
						alEqual(hn, "case") ||
						alEqual(hn, "match") ||
						alEqual(hn, "recv-match") ||
						alEqual(hn, "while")) &&
					(!pairp(args))) {
					return "nil"
				} else {
					return xarGoRenderIife(expr, env, stbl)
				}
			}(),
		),
		(xarAdtCtorHeadP(hn, env, stbl))(xarGoRenderAdtLit(hn, args, env, stbl)),
		(xarT21aCallP(hn, env, stbl))(xarT21aGoCall(hn, args, env, stbl)),
		t(xarGoRenderUserCall(hn, args, env, stbl)),
	)
}

// Render any Alien expression in value position to a Go expression string, handling atoms, zero-field ADTs, vectors, and calls.
func xarGoRenderExpr(expr any, env any, stbl any) any {
	if alTruthy(xarT18MarkerP(expr)) {
		return xarT18Expr(expr, env, stbl, "go")
	} else if (expr == nil) {
		return "nil"
	} else if (alEq(expr, true) && (alGet(xarEnvRmap(env), "t") == nil)) {
		return "true"
	} else if numberp(expr) {
		return xarGoIntLit(expr)
	} else if f64p(expr) {
		return xarGoF64Lit(expr)
	} else if stringp(expr) {
		return xarGoEscapeStr(expr)
	} else if symbolp(expr) {
		if ((alGet(xarEnvRmap(env), alStr(expr)) == nil) && alTruthy(xarAdtZeroFieldInP(expr, env, stbl))) {
			return alCat(xarGoAdtVname(alStr(expr), env, stbl, xarEnvKw(env)), "{}")
		} else {
			return xarGoEnvLookup(alStr(expr), env, stbl)
		}
	} else if vecp(expr) {
		return xarFmtDelim(
			"[]any{",
			"}",
			xarGoRenderExprList(xarVecToList(expr), env, stbl, nil),
			"\t",
			true,
			96,
		)
	} else if pairp(expr) {
		hd := alHead(expr)
		if symbolp(hd) {
			return xarGoRenderBuiltinExpr(expr, env, stbl)
		} else {
			fn := xarGoWrapRecv(xarGoRenderExpr(hd, env, stbl))
			vals := xarGoRenderExprList(alTail(expr), env, stbl, nil)
			return xarFmtDelim(alCat(fn, "("), ")", vals, "\t", true, 96)
		}
	} else {
		return "nil"
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLPatOr,
			pats(scrut, env, stbl, acc),
			func() any {
				if (!pairp(pats)) {
					if (acc == nil) {
						return "false"
					} else {
						return alCat("(", stringJoin(reverse(acc), " || "), ")")
					}
				} else {
					return xarLPatOr(
						alTail(pats),
						scrut,
						env,
						stbl,
						alCons(xarLPatCond(alHead(pats), scrut, env, stbl), acc),
					)
				}
			}(),
		),
	)
}

// Compile a fixed-length `(list ...)` match pattern into nested Go `alIsPair`/`alHead`/`alTail` checks ending in `== nil`.
func xarGoPatList(pats any, scrut any, env any, stbl any) any {
	if (!pairp(pats)) {
		return alCat("(", scrut, " == nil)")
	} else {
		c0 := xarGoPatCond(alHead(pats), alCat("alHead(", scrut, ")"), env, stbl)
		c1 := xarGoPatList(alTail(pats), alCat("alTail(", scrut, ")"), env, stbl)
		parts := func() any { if alEqual(c0, "true") { return []any{alCat("alIsPair(", scrut, ")"), c1} }; return []any{alCat("alIsPair(", scrut, ")"), c0, c1} }()
		return xarFmtBinChain(parts, "&&", "\t", 96)
	}
}

// Compile a `(vec ...)` match pattern into a Go `alIsVec` + length check conjoined with indexed element predicates.
func xarGoPatVec(pats any, idx any, n any, scrut any, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		hdr := alCat("alIsVec(", scrut, ") && (alLen(", scrut, ") == ", alStr(n), ")")
		return alCat("(", stringJoin(alCons(hdr, reverse(acc)), " && "), ")")
	} else {
		return xarGoPatVec(
			alTail(pats),
			alWrap((idx + 1)),
			n,
			scrut,
			env,
			stbl,
			alCons(xarGoPatCond(alHead(pats), alCat("alAt(", scrut, ", ", alStr(idx), ")"), env, stbl), acc),
		)
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLScrutIsStructP,
			scrut(sname, stbl),
			func() any {
				if (stbl == nil) {
					return nil
				} else {
					lt := alGet(stbl, alCat(xarLPick("__go_ltype_", "__cpp_ltype_"), scrut))
					return alAnd(
						stringp(lt),
						func() any {
							return alOr(
								alEqual(lt, sname),
								func() any {
									return alAnd(
										(alLen(lt) > alLen(sname)),
										func() any {
											return stringEqAt(lt, 0, alCat(sname, xarLPick("[", "<")))
										},
									)
								},
							)
						},
					)
				}
			}(),
		),
		def_2(
			xarLSingleAdtP,
			hn(env, stbl),
			func() any {
				ak, _, _, _ := xarResolveAdtVar(hn, env, stbl)
				return ((!(ak == nil)) &&
					(!(stbl == nil)) &&
					alHas(stbl, alCat(xarLPick("__go_single_", "__cpp_single_"), ak)))
			}(),
		),
	)
}

// Compile struct or ADT pattern sub-patterns into Go field predicates, using direct field selection
// when the scrutinee already has the concrete struct type and type assertions otherwise.
func xarGoPatStructFields(sname any, direct any, wrapAny any, fields any, args any, scrut any, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return reverse(acc)
	} else {
		f := xarGoFieldName(alStr(alHead(fields)), xarGoStblKw(stbl))
		facc := func() any {
			if alTruthy(direct) {
				return alCat(scrut, ".", f)
			} else if alTruthy(wrapAny) {
				return alCat("any(", scrut, ").(", sname, ").", f)
			} else {
				return alCat(scrut, ".(", sname, ").", f)
			}
		}()
		sub := xarGoPatCond(alHead(args), facc, env, stbl)
		return xarGoPatStructFields(
			sname,
			direct,
			wrapAny,
			alTail(fields),
			alTail(args),
			scrut,
			env,
			stbl,
			func() any { if alEqual(sub, "true") { return acc }; return alCons(sub, acc) }(),
		)
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLPatStructName,
			hn(scrut, env, stbl, kw),
			func() any {
				vname0 := xarLAdtVname(hn, env, stbl, kw)
				ak, _, _, _ := xarResolveAdtVar(hn, env, stbl)
				adtTname := func() any { if ((!(ak == nil)) && (!(stbl == nil))) { return alGet(stbl, alCat(xarLPick("__go_vgeneric_", "__cpp_vgeneric_"), ak)) }; return nil }()
				lt := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat(xarLPick("__go_ltype_", "__cpp_ltype_"), scrut)) }()
				targs := func() any { if ((!(adtTname == nil)) && stringp(lt)) { return (xarLPick(xarLExtractTargs, xarLExtractTargsAny))(lt, adtTname) }; return "" }()
				return alCat(vname0, targs)
			}(),
		),
	)
}

// Compile a struct or ADT variant pattern into a zero-import Go type-assertion check (or direct match
// when the scrutinee already holds a 1-variant concrete struct) conjoined with field predicates.
func xarGoPatStruct(hn any, fields any, args any, scrut any, env any, stbl any) any {
	kw := xarGoStblKw(stbl)
	sname := xarGoPatStructName(hn, scrut, env, stbl, kw)
	isSingle := xarGoSingleAdtP(hn, env, stbl)
	direct := alAnd(isSingle, func() any { return xarGoScrutIsStructP(scrut, sname, stbl) })
	hdr := func() any {
		if alTruthy(direct) {
			return "true"
		} else if alTruthy(isSingle) {
			return alCat("func() bool { _, ok := any(", scrut, ").(", sname, "); return ok }()")
		} else {
			return alCat("func() bool { _, ok := ", scrut, ".(", sname, "); return ok }()")
		}
	}()
	subs := xarGoPatStructFields(sname, direct, isSingle, fields, args, scrut, env, stbl, nil)
	if (subs == nil) {
		return hdr
	} else if alTruthy(direct) {
		if (alTail(subs) == nil) {
			return alHead(subs)
		} else {
			return alCat("(", stringJoin(subs, " && "), ")")
		}
	} else {
		return alCat("(", stringJoin(alCons(hdr, subs), " && "), ")")
	}
}

// Compile a quoted literal pattern into a Go `==` test for scalars/symbols or `alEqual` for compound values.
func xarGoPatQuoteEq(q any, scrut any) any {
	if (q == nil) {
		return alCat("(", scrut, " == nil)")
	} else if alEq(q, true) {
		return alCat("(", scrut, " == true)")
	} else if (numberp(q) || alTruthy(xarFiniteF64P(q)) || stringp(q) || symbolp(q)) {
		return alCat("(", scrut, " == ", xarGoRenderQuote(q), ")")
	} else {
		return alCat("alEqual(", scrut, ", ", xarGoRenderQuote(q), ")")
	}
}

// Compile a single Alien `match` pattern into a Go boolean predicate expression over the scrutinee.
func xarGoPatCond(pat any, scrut any, env any, stbl any) any {
	if (pat == nil) {
		return alCat("(", scrut, " == nil)")
	} else if alEq(pat, true) {
		return alCat("(", scrut, " == true)")
	} else if numberp(pat) {
		return alCat("(", scrut, " == ", xarGoIntLit(pat), ")")
	} else if f64p(pat) {
		if alTruthy(xarFiniteF64P(pat)) {
			return alCat("(", scrut, " == ", xarGoF64Lit(pat), ")")
		} else {
			return alCat("alEqual(", scrut, ", ", xarGoF64Lit(pat), ")")
		}
	} else if stringp(pat) {
		return alCat("(", scrut, " == ", xarGoEscapeStr(pat), ")")
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "nil") {
			return alCat("(", scrut, " == nil)")
		} else if alEqual(nm, "t") {
			return alCat("(", scrut, " == true)")
		} else if alTruthy(xarAdtZeroFieldInP(pat, env, stbl)) {
			return xarGoPatStruct(nm, nil, nil, scrut, env, stbl)
		} else {
			return "true"
		}
	} else if (!pairp(pat)) {
		return "true"
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return xarGoPatQuoteEq(alHead(alTail(pat)), scrut)
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return alCat("alEqual(", scrut, ", ", xarGoRenderQuote(pat), ")")
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			return xarGoPatOr(args, scrut, env, stbl, nil)
		} else if alEqual(hn, "cons") {
			if (xarProperListLen(args) == 2) {
				return alCat("(alIsPair(", scrut, ") && ", xarGoPatCond(alHead(args), alCat("alHead(", scrut, ")"), env, stbl), " && ", xarGoPatCond(alHead(alTail(args)), alCat("alTail(", scrut, ")"), env, stbl), ")")
			} else {
				return "false"
			}
		} else if alEqual(hn, "list") {
			return xarGoPatList(args, scrut, env, stbl)
		} else if alEqual(hn, "vec") {
			return xarGoPatVec(args, 0, xarProperListLen(args), scrut, env, stbl, nil)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			return xarGoPatStruct(hn, xarStblGetFieldsIn(hn, env, stbl), args, scrut, env, stbl)
		} else {
			return "false"
		}
	} else {
		return "false"
	}
}

func init() {
	xarCgeMTwin(
		def_2(
			xarLPatCollectListBinds,
			pats(access, env, stbl, acc),
			func() any {
				if (!pairp(pats)) {
					return acc
				} else {
					return xarLPatCollectListBinds(
						alTail(pats),
						alCat(xarLPick("alTail(", "al_tail("), access, ")"),
						env,
						stbl,
						xarLPatCollectBinds(
							alHead(pats),
							alCat(xarLPick("alHead(", "al_head("), access, ")"),
							env,
							stbl,
							acc,
						),
					)
				}
			}(),
		),
	)
}

// Collect pattern variable bindings from a `(vec ...)` pattern using indexed `alAt(scrut, i)` accessors.
func xarGoPatCollectVecBinds(pats any, idx any, access any, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		return xarGoPatCollectVecBinds(
			alTail(pats),
			alWrap((idx + 1)),
			access,
			env,
			stbl,
			xarGoPatCollectBinds(
				alHead(pats),
				alCat("alAt(", access, ", ", alStr(idx), ")"),
				env,
				stbl,
				acc,
			),
		)
	}
}

// Collect pattern variable bindings from struct or ADT pattern fields via Go field selectors.
func xarGoPatCollectStructBinds(sname any, direct any, wrapAny any, fields any, args any, access any, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return acc
	} else {
		f := xarGoFieldName(alStr(alHead(fields)), xarGoStblKw(stbl))
		facc := func() any {
			if alTruthy(direct) {
				return alCat(access, ".", f)
			} else if alTruthy(wrapAny) {
				return alCat("any(", access, ").(", sname, ").", f)
			} else {
				return alCat(access, ".(", sname, ").", f)
			}
		}()
		return xarGoPatCollectStructBinds(
			sname,
			direct,
			wrapAny,
			alTail(fields),
			alTail(args),
			access,
			env,
			stbl,
			xarGoPatCollectBinds(alHead(args), facc, env, stbl, acc),
		)
	}
}

// Walk a `match` pattern and accumulate `(var . access-expr)` pairs for every non-wildcard pattern variable.
func xarGoPatCollectBinds(pat any, access any, env any, stbl any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
			return acc
		} else {
			return alCons(alCons(pat, access), acc)
		}
	} else if (!pairp(pat)) {
		return acc
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) ||
			alEq(alHead(pat), alSym("__xa_vec_lit")) ||
			alEq(alHead(pat), alSym("or")))) {
		return acc
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if (alEqual(hn, "cons") && (xarProperListLen(args) == 2)) {
			return xarGoPatCollectBinds(
				alHead(alTail(args)),
				alCat("alTail(", access, ")"),
				env,
				stbl,
				xarGoPatCollectBinds(alHead(args), alCat("alHead(", access, ")"), env, stbl, acc),
			)
		} else if alEqual(hn, "list") {
			return xarGoPatCollectListBinds(args, access, env, stbl, acc)
		} else if alEqual(hn, "vec") {
			return xarGoPatCollectVecBinds(args, 0, access, env, stbl, acc)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			sname := xarGoPatStructName(hn, access, env, stbl, xarGoStblKw(stbl))
			isSingle := xarGoSingleAdtP(hn, env, stbl)
			direct := alAnd(isSingle, func() any { return xarGoScrutIsStructP(access, sname, stbl) })
			return xarGoPatCollectStructBinds(
				sname,
				direct,
				isSingle,
				xarStblGetFieldsIn(hn, env, stbl),
				args,
				access,
				env,
				stbl,
				acc,
			)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Collect struct sub-field predicates directly from a bound typed variable SV instead of repeating type assertions.
func xarGoPatStructFieldsDirect(fields any, args any, sv any, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return reverse(acc)
	} else {
		f := xarGoFieldName(alStr(alHead(fields)), xarGoStblKw(stbl))
		sub := xarGoPatCond(alHead(args), alCat(sv, ".", f), env, stbl)
		return xarGoPatStructFieldsDirect(
			alTail(fields),
			alTail(args),
			sv,
			env,
			stbl,
			func() any { if alEqual(sub, "true") { return acc }; return alCons(sub, acc) }(),
		)
	}
}

// Collect pattern variable bindings directly from a bound typed variable SV instead of repeating type assertions.
func xarGoPatCollectStructBindsDirect(fields any, args any, sv any, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return acc
	} else {
		f := xarGoFieldName(alStr(alHead(fields)), xarGoStblKw(stbl))
		facc := alCat(sv, ".", f)
		return xarGoPatCollectStructBindsDirect(
			alTail(fields),
			alTail(args),
			sv,
			env,
			stbl,
			xarGoPatCollectBinds(alHead(args), facc, env, stbl, acc),
		)
	}
}

// Detect whether PAT is a direct struct or ADT variant pattern, returning
// `(values t sname fields pargs is-single direct)` with generic/multi-variant resolution.
func xarGoMatchStructPatInfo(pat any, scrut any, env any, stbl any) any {
	kw := xarGoStblKw(stbl)
	if (symbolp(pat) && alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
		hn := alStr(pat)
		sname := xarGoPatStructName(hn, scrut, env, stbl, kw)
		isSingle := xarGoSingleAdtP(hn, env, stbl)
		direct := alAnd(isSingle, func() any { return xarGoScrutIsStructP(scrut, sname, stbl) })
		return alValues(true, sname, nil, nil, isSingle, direct)
	} else if (pairp(pat) && symbolp(alHead(pat)) && alTruthy(xarStblHasInP(alStr(alHead(pat)), env, stbl))) {
		hn := alStr(alHead(pat))
		sname := xarGoPatStructName(hn, scrut, env, stbl, kw)
		isSingle := xarGoSingleAdtP(hn, env, stbl)
		direct := alAnd(isSingle, func() any { return xarGoScrutIsStructP(scrut, sname, stbl) })
		return alValues(true, sname, xarStblGetFieldsIn(hn, env, stbl), alTail(pat), isSingle, direct)
	} else {
		return alValues(nil, nil, nil, nil, nil, nil)
	}
}

// Emit Go `:=` (or `_ =`) binding statements for collected pattern variables (with `_ = nm` so unused
// pattern binders never fail `go vet`) and return the extended lexical scope.
func xarGoEmitPatBinds(bnds any, lvl any, env any, acc any) (any, any) {
	if (bnds == nil) {
		return env, bytesConcat(reverse(acc))
	} else {
		sym := alHead(alHead(bnds))
		aexpr := alTail(alHead(bnds))
		pad := xarGoIndent(lvl)
		a2 := xarIndentCont(aexpr, pad)
		nm, env2 := xarGoEnvAllocWild(sym, env)
		line := func() any { if alEqual(nm, "_") { return alCat(pad, "_ = ", a2, "\n") }; return alCat(pad, nm, " := ", a2, "\n", pad, "_ = ", nm, "\n") }()
		return xarGoEmitPatBinds(alTail(bnds), lvl, env2, alCons(line, acc))
	}
}

// Build typed local `:=` binding statements (with `_ = nm` guards against unused-var errors) for
// a zero-arg Go `:when` guard IIFE so bound pattern fields keep their static Go types.
func xarGoGuardBindStmts(bnds any, env2 any, acc any) any {
	if (bnds == nil) {
		return stringJoin(reverse(acc), "; ")
	} else {
		b := alHead(bnds)
		nm := xarGoEnvLookup(alStr(alHead(b)), env2, nil)
		ax := alTail(b)
		stmt := func() any { if alEqual(nm, "_") { return alCat("_ = ", ax) }; return alCat(nm, " := ", ax, "; _ = ", nm) }()
		return xarGoGuardBindStmts(alTail(bnds), env2, alCons(stmt, acc))
	}
}

// Render a `:when` match guard in Go, wrapping it in a zero-arg `func() bool { ... }()` IIFE when
// pattern variables are in scope so Go preserves concrete inferred field types.
func xarGoRenderGuardWithBinds(guard any, bnds any, env2 any, stbl any) any {
	gstr := xarGoRenderCond(guard, env2, stbl)
	if (bnds == nil) {
		return gstr
	} else {
		return alCat("func() bool { ", xarGoGuardBindStmts(bnds, env2, nil), "; return ", gstr, " }()")
	}
}

// Emit a fallback return statement for empty/non-exhaustive Go value paths (`return nil` for `any`,
// `panic("non-exhaustive")` for concrete typed functions where `nil` is not assignable).
func xarGoEmitNilFallback(mode any, lvl any, multiRet any) any {
	if alEqual(mode, "void") {
		return ""
	} else if alEqual(mode, "ret-typed") {
		return alCat(xarGoIndent(lvl), "panic(\"non-exhaustive\")\n")
	} else {
		return xarGoEmitRetStr("nil", mode, lvl, multiRet)
	}
}

// Render a Go match-arm body at depth `blvl` after the `pre` bindings, nesting it under `if <guard>`
// when the clause carries a `:when` guard.
// local
func xarGoGuardedBody(pre any, hasG any, guard any, body any, mode any, blvl any, env any, stbl any, multiRet any) any {
	if alTruthy(hasG) {
		padk := xarGoIndent(blvl)
		gstr := xarIndentCont(xarGoRenderCond(guard, env, stbl), padk)
		bstr := xarGoRenderStmts(body, mode, alWrap((blvl + 1)), env, stbl, multiRet, nil)
		return alCat(pre, padk, "if ", gstr, " {\n", bstr, padk, "}\n")
	} else {
		return alCat(pre, xarGoRenderStmts(body, mode, blvl, env, stbl, multiRet, nil))
	}
}

// Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern in return
// mode, negating prior alternative predicates before falling through to remaining clauses.
func xarGoRenderRetMatchOrGuarded(scrut any, alts any, guard any, body any, rem any, mode any, lvl any, env any, stbl any, first any, isAdt any, multiRet any, prevConds any, acc any) any {
	if (alts == nil) {
		acc2 := func() any { if alTruthy(first) { return acc }; return alCons(alCat(xarGoIndent(lvl), "}\n"), acc) }()
		return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, acc2)
	} else {
		pat := alHead(alts)
		isWild := alOr(
			alEq(pat, alSym("_")),
			func() any {
				return alAnd(isAdt, func() any { return alEq(pat, true) })
			},
		)
		condBase := func() any { if alTruthy(isWild) { return "true" }; return xarGoPatCond(pat, scrut, env, stbl) }()
		baseTrue := alEqual(condBase, "true")
		pad := xarGoIndent(lvl)
		bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, nil)) }()
		env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
		gstr := xarGoRenderGuardWithBinds(guard, bnds, env2, stbl)
		c1 := func() any { if alTruthy(baseTrue) { return gstr }; return alCat(condBase, " && ", gstr) }()
		condS := xarIndentCont(xarPrependPrevNegs(prevConds, c1, "go"), pad)
		bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, multiRet, nil)
		hdr := alCat(pad, func() any { if alTruthy(first) { return "if " }; return "} else if " }(), condS, " {\n")
		return xarGoRenderRetMatchOrGuarded(
			scrut,
			alTail(alts),
			guard,
			body,
			rem,
			mode,
			lvl,
			env,
			stbl,
			nil,
			isAdt,
			multiRet,
			alCons(condBase, prevConds),
			alCons(bstr, alCons(bndS, alCons(hdr, acc))),
		)
	}
}

// Emit sequential return-mode Go `if` blocks for Alien `match` clauses using native `if v, ok := scrut.(T); ok`
// checks, concrete 1-variant direct struct access, and `(or ...)` binding expansion.
func xarGoRenderRetMatchClauses(scrut any, clauses any, mode any, lvl any, env any, stbl any, isAdt any, multiRet any, acc any) any {
	if (!pairp(clauses)) {
		return bytesConcat(reverse(alCons(xarGoEmitNilFallback(mode, lvl, multiRet), acc)))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			if alTruthy(xarPatHasOrBindsInP(pat, env, stbl)) {
				alts := xarPatExpandOrsIn(pat, env, stbl)
				if alTruthy(hasG) {
					return xarGoRenderRetMatchOrGuarded(
						scrut,
						alts,
						guard,
						body,
						rem,
						mode,
						lvl,
						env,
						stbl,
						true,
						isAdt,
						multiRet,
						nil,
						acc,
					)
				} else {
					return xarGoRenderRetMatchClauses(
						scrut,
						xarOrPlainClauses(alts, body, rem),
						mode,
						lvl,
						env,
						stbl,
						isAdt,
						multiRet,
						acc,
					)
				}
			} else {
				isWild := alOr(
					alEq(pat, alSym("_")),
					func() any {
						return alAnd(isAdt, func() any { return alEq(pat, true) })
					},
				)
				pad := xarGoIndent(lvl)
				pad1 := xarGoIndent(alWrap((lvl + 1)))
				isSp, sname, fields, pargs, isSingle, direct := func() any { if alTruthy(isWild) { return alValues(nil, nil, nil, nil, nil, nil) }; return xarGoMatchStructPatInfo(pat, scrut, env, stbl) }()
				if alTruthy(isSp) {
					if alTruthy(direct) {
						subConds := xarGoPatStructFieldsDirect(fields, pargs, scrut, env, stbl, nil)
						bnds := reverse(xarGoPatCollectStructBindsDirect(fields, pargs, scrut, env, stbl, nil))
						if ((subConds == nil) && (!alTruthy(hasG))) {
							env2, bs0 := xarGoEmitPatBinds(bnds, lvl, env, nil)
							b0 := xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, nil)
							return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
						} else if (subConds == nil) {
							env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
							gstr := xarIndentCont(xarGoRenderCond(guard, env2, stbl), pad1)
							bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 2)), env2, stbl, multiRet, nil)
							blk := alCat(pad, "{\n", bndS, pad1, "if ", gstr, " {\n", bstr, pad1, "}\n", pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						} else {
							subC := func() any { if (alTail(subConds) == nil) { return alHead(subConds) }; return xarFmtBinChain(subConds, "&&", "\t", 92) }()
							env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
							inner := xarGoGuardedBody(bndS, hasG, guard, body, mode, alWrap((lvl + 1)), env2, stbl, multiRet)
							blk := alCat(pad, "if ", xarIndentCont(subC, pad), " {\n", inner, pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						}
					} else {
						assertExpr := func() any { if alTruthy(isSingle) { return alCat("any(", scrut, ").(", sname, ")") }; return alCat(scrut, ".(", sname, ")") }()
						sv, envS := xarGoEnvAlloc(alSym("__xar_v"), env)
						subConds := xarGoPatStructFieldsDirect(fields, pargs, sv, env, stbl, nil)
						bnds := reverse(xarGoPatCollectStructBindsDirect(fields, pargs, sv, env, stbl, nil))
						if ((subConds == nil) && (bnds == nil)) {
							inner := xarGoGuardedBody("", hasG, guard, body, mode, alWrap((lvl + 1)), env, stbl, multiRet)
							blk := alCat(pad, "if _, ok := ", assertExpr, "; ok {\n", inner, pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						} else if (subConds == nil) {
							env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), envS, nil)
							inner := xarGoGuardedBody(bndS, hasG, guard, body, mode, alWrap((lvl + 1)), env2, stbl, multiRet)
							blk := alCat(pad, "if ", sv, ", ok := ", assertExpr, "; ok {\n", inner, pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						} else {
							subC := func() any { if (alTail(subConds) == nil) { return alHead(subConds) }; return xarFmtBinChain(subConds, "&&", "\t", 92) }()
							svUsed := alOr((!(bnds == nil)), func() any { return xarStrContainsP(subC, sv) })
							svLhs := func() any { if alTruthy(svUsed) { return sv }; return "_" }()
							pad2 := xarGoIndent(alWrap((lvl + 2)))
							env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 2)), envS, nil)
							inner2 := xarGoGuardedBody(bndS, hasG, guard, body, mode, alWrap((lvl + 2)), env2, stbl, multiRet)
							blk := alCat(pad, "if ", svLhs, ", ok := ", assertExpr, "; ok {\n", pad1, "if ", xarIndentCont(subC, pad1), " {\n", inner2, pad1, "}\n", pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						}
					}
				} else {
					condBase := func() any { if alTruthy(isWild) { return "true" }; return xarGoPatCond(pat, scrut, env, stbl) }()
					baseTrue := alEqual(condBase, "true")
					isElse := alAnd((!alTruthy(hasG)), func() any { return baseTrue })
					bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, nil)) }()
					if alTruthy(isElse) {
						env2, bs0 := xarGoEmitPatBinds(bnds, lvl, env, nil)
						b0 := xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, nil)
						return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
					} else if (alTruthy(baseTrue) && alTruthy(hasG)) {
						if (bnds == nil) {
							gstr := xarIndentCont(xarGoRenderCond(guard, env, stbl), pad)
							bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, multiRet, nil)
							blk := alCat(pad, "if ", gstr, " {\n", bstr, pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						} else {
							env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
							gstr := xarIndentCont(xarGoRenderCond(guard, env2, stbl), pad1)
							bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 2)), env2, stbl, multiRet, nil)
							blk := alCat(pad, "{\n", bndS, pad1, "if ", gstr, " {\n", bstr, pad1, "}\n", pad, "}\n")
							return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
						}
					} else {
						env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
						inner := xarGoGuardedBody(bndS, hasG, guard, body, mode, alWrap((lvl + 1)), env2, stbl, multiRet)
						blk := alCat(pad, "if ", xarIndentCont(condBase, pad), " {\n", inner, pad, "}\n")
						return xarGoRenderRetMatchClauses(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, alCons(blk, acc))
					}
				}
			}
		}
	}
}

// Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern that binds
// variables in void/if-chain mode, negating prior alternative predicates so the first match owns the guard.
func xarGoRenderMatchOrGuarded(scrut any, alts any, guard any, body any, rem any, mode any, lvl any, env any, stbl any, first any, isAdt any, multiRet any, prevConds any, acc any) any {
	if (alts == nil) {
		return xarGoRenderMatchClauses(scrut, rem, mode, lvl, env, stbl, first, isAdt, multiRet, acc)
	} else {
		pat := alHead(alts)
		isWild := alOr(
			alEq(pat, alSym("_")),
			func() any {
				return alAnd(isAdt, func() any { return alEq(pat, true) })
			},
		)
		condBase := func() any { if alTruthy(isWild) { return "true" }; return xarGoPatCond(pat, scrut, env, stbl) }()
		baseTrue := alEqual(condBase, "true")
		pad := xarGoIndent(lvl)
		bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, nil)) }()
		env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
		gstr := xarGoRenderGuardWithBinds(guard, bnds, env2, stbl)
		c1 := func() any { if alTruthy(baseTrue) { return gstr }; return alCat(condBase, " && ", gstr) }()
		condS := xarIndentCont(xarPrependPrevNegs(prevConds, c1, "go"), pad)
		bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, multiRet, nil)
		hdr := alCat(pad, func() any { if alTruthy(first) { return "if " }; return "} else if " }(), condS, " {\n")
		return xarGoRenderMatchOrGuarded(
			scrut,
			alTail(alts),
			guard,
			body,
			rem,
			mode,
			lvl,
			env,
			stbl,
			nil,
			isAdt,
			multiRet,
			alCons(condBase, prevConds),
			alCons(bstr, alCons(bndS, alCons(hdr, acc))),
		)
	}
}

// Emit an `if` / `else if` / `else` chain (or sequential `if` blocks in return mode) for Alien `match`
// clauses with pattern predicates, bindings, `(or ...)` binding expansion, and `:when` guards.
func xarGoRenderMatchClauses(scrut any, clauses any, mode any, lvl any, env any, stbl any, first any, isAdt any, multiRet any, acc any) any {
	if (alTruthy(first) && (acc == nil) && (!(alEqual(mode, "void")))) {
		return xarGoRenderRetMatchClauses(scrut, clauses, mode, lvl, env, stbl, isAdt, multiRet, nil)
	} else if (!pairp(clauses)) {
		if (!(alEqual(mode, "void"))) {
			pad := xarGoIndent(lvl)
			retNil := func() any { if alTruthy(first) { return xarGoEmitNilFallback(mode, lvl, multiRet) }; return alCat(pad, "} else {\n", xarGoEmitNilFallback(mode, alWrap((lvl + 1)), multiRet), pad, "}\n") }()
			return bytesConcat(reverse(alCons(retNil, acc)))
		} else {
			cls := func() any { if (!alTruthy(first)) { return alCons(alCat(xarGoIndent(lvl), "}\n"), acc) }; return acc }()
			return bytesConcat(reverse(cls))
		}
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarGoRenderMatchClauses(scrut, rem, mode, lvl, env, stbl, first, isAdt, multiRet, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			if alTruthy(xarPatHasOrBindsInP(pat, env, stbl)) {
				alts := xarPatExpandOrsIn(pat, env, stbl)
				if alTruthy(hasG) {
					return xarGoRenderMatchOrGuarded(
						scrut,
						alts,
						guard,
						body,
						rem,
						mode,
						lvl,
						env,
						stbl,
						first,
						isAdt,
						multiRet,
						nil,
						acc,
					)
				} else {
					return xarGoRenderMatchClauses(
						scrut,
						xarOrPlainClauses(alts, body, rem),
						mode,
						lvl,
						env,
						stbl,
						first,
						isAdt,
						multiRet,
						acc,
					)
				}
			} else {
				isWild := alOr(
					alEq(pat, alSym("_")),
					func() any {
						return alAnd(isAdt, func() any { return alEq(pat, true) })
					},
				)
				condBase := func() any { if alTruthy(isWild) { return "true" }; return xarGoPatCond(pat, scrut, env, stbl) }()
				baseTrue := alEqual(condBase, "true")
				isElse := alAnd((!alTruthy(hasG)), func() any { return baseTrue })
				pad := xarGoIndent(lvl)
				bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarGoPatCollectBinds(pat, scrut, env, stbl, nil)) }()
				env2, bndS := xarGoEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
				gstr := func() any { if alTruthy(hasG) { return xarGoRenderGuardWithBinds(guard, bnds, env2, stbl) }; return nil }()
				condS := func() any {
					if (!alTruthy(hasG)) {
						return condBase
					} else if alTruthy(baseTrue) {
						return gstr
					} else {
						return xarFmtBinChain([]any{condBase, gstr}, "&&", "\t", 92)
					}
				}()
				condI := xarIndentCont(condS, pad)
				bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, multiRet, nil)
				if (alTruthy(first) && alTruthy(isElse)) {
					_, bs0 := xarGoEmitPatBinds(bnds, lvl, env, nil)
					b0 := xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, nil)
					return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
				} else {
					hdr := func() any {
						if alTruthy(first) {
							return alCat(pad, "if ", condI, " {\n")
						} else if alTruthy(isElse) {
							return alCat(pad, "} else {\n")
						} else {
							return alCat(pad, "} else if ", condI, " {\n")
						}
					}()
					if alTruthy(isElse) {
						return bytesConcat(reverse(alCons(alCat(pad, "}\n"), alCons(bstr, alCons(bndS, alCons(hdr, acc))))))
					} else {
						return xarGoRenderMatchClauses(
							scrut,
							rem,
							mode,
							lvl,
							env,
							stbl,
							nil,
							isAdt,
							multiRet,
							alCons(bstr, alCons(bndS, alCons(hdr, acc))),
						)
					}
				}
			}
		}
	}
}

// True when S is a simple call expression safe as a bare void Go statement (no leading parens/ops).
func xarGoCallStmtP(s any) any {
	n := alLen(s)
	return alAnd(
		(n >= 3),
		func() any {
			return alAnd(
				(alAt(s, alWrap((n - 1))) == 41),
				func() any {
					return alAnd(
						func() any {
							c0 := alAt(s, 0)
							return (((c0 >= 97) && (c0 <= 122)) || ((c0 >= 65) && (c0 <= 90)) || (c0 == 95))
						}(),
						func() any {
							return func() any {
								p := stringFind(s, "(", 0)
								return ((p > 0) && (!(alTruthy(xarStrContainsP(alSub(s, 0, p), " ")))))
							}()
						},
					)
				},
			)
		},
	)
}

