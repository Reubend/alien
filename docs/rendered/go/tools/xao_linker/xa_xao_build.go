// [Alien pure view (go) | 144 fns, 0 structs | 49 effectful]
// effects: sys-exec=7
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Fold an ASCII uppercase byte to lowercase during fast defmacro prescanning.
func xalMacTolower(c int64) int64 {
	if ((c >= 65) && (c <= 90)) {
		return alWrap((c + 32))
	} else {
		return c
	}
}

// Check whether a byte terminates a Lisp symbol token during defmacro prescanning.
func xalMacDelimP(c int64) bool {
	return ((c <= 32) ||
		(c == 40) ||
		(c == 41) ||
		(c == 59) ||
		(c == 34) ||
		(c == 39) ||
		(c == 44) ||
		(c == 96))
}

// Skip from ';' to the end of the line during defmacro prescanning using vectorized byte search.
func xalMacSkipCmt(s string, i int64, n int64) int64 {
	nl := bytesFindByte(s, i, 10)
	if (nl < 0) {
		return n
	} else {
		return nl
	}
}

// Skip a double-quoted string literal (respecting backslash escapes) during defmacro prescanning.
func xalMacSkipStr(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		c := alAt(s, i)
		if (c == 34) {
			return alWrap((i + 1))
		} else if ((c == 92) && (alWrap((i + 1)) < n)) {
			return xalMacSkipStr(s, alWrap((i + 2)), n)
		} else {
			return xalMacSkipStr(s, alWrap((i + 1)), n)
		}
	}
}

// Test whether index i begins a delimiter-terminated case-insensitive 'defmacro' keyword.
func xalMacMatchAtP(s string, i int64, n int64) bool {
	return ((alWrap((i + 8)) <= n) &&
		(xalMacTolower(alAt(s, i)) == 100) &&
		(xalMacTolower(alAt(s, alWrap((i + 1)))) == 101) &&
		(xalMacTolower(alAt(s, alWrap((i + 2)))) == 102) &&
		(xalMacTolower(alAt(s, alWrap((i + 3)))) == 109) &&
		(xalMacTolower(alAt(s, alWrap((i + 4)))) == 97) &&
		(xalMacTolower(alAt(s, alWrap((i + 5)))) == 99) &&
		(xalMacTolower(alAt(s, alWrap((i + 6)))) == 114) &&
		(xalMacTolower(alAt(s, alWrap((i + 7)))) == 111) &&
		((alWrap((i + 8)) == n) || alTruthy(xalMacDelimP(alAt(s, alWrap((i + 8)))))))
}

// Decode a backslash escape inside a '|...|' escaped symbol during defmacro prescanning.
func xalMacBarUnesc(c int64) int64 {
	if (c == 110) {
		return 10
	} else if (c == 116) {
		return 9
	} else if (c == 114) {
		return 13
	} else if (c == 34) {
		return 34
	} else if (c == 92) {
		return 92
	} else {
		return c
	}
}

// Return the expected lowercase ASCII byte at offset pos of 'defmacro'.
func xalMacDefmacroByte(pos int64) int64 {
	if (pos == 0) {
		return 100
	} else if (pos == 1) {
		return 101
	} else if (pos == 2) {
		return 102
	} else if (pos == 3) {
		return 109
	} else if (pos == 4) {
		return 97
	} else if (pos == 5) {
		return 99
	} else if (pos == 6) {
		return 114
	} else if (pos == 7) {
		return 111
	} else {
		return -1
	}
}

// Scan a '|...|' escaped symbol token to test whether its unescaped spelling is 'defmacro'.
func xalMacScanBar(s string, idx int64, n int64, pos int64, ok bool) struct{ Head bool; Tail int64 } {
	if (idx >= n) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: n}
	} else {
		c := alAt(s, idx)
		if (c == 124) {
			return struct{ Head bool; Tail int64 }{Head: alAnd(ok, func() any { return (pos == 8) }), Tail: alWrap((idx + 1))}
		} else if (c == 92) {
			if (alWrap((idx + 1)) >= n) {
				return struct{ Head bool; Tail int64 }{Head: nil, Tail: n}
			} else {
				uc := xalMacBarUnesc(alAt(s, alWrap((idx + 1))))
				nok := alAnd(ok, func() any { return ((pos < 8) && (xalMacTolower(uc) == xalMacDefmacroByte(pos))) })
				return xalMacScanBar(s, alWrap((idx + 2)), n, alWrap((pos + 1)), nok)
			}
		} else {
			nok := alAnd(ok, func() any { return ((pos < 8) && (xalMacTolower(c) == xalMacDefmacroByte(pos))) })
			return xalMacScanBar(s, alWrap((idx + 1)), n, alWrap((pos + 1)), nok)
		}
	}
}

// Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro.
func xalMayHaveDefmacroLoop(s string, i int64, n int64, prevDelim bool) bool {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if (c == 59) {
			return xalMayHaveDefmacroLoop(s, xalMacSkipCmt(s, alWrap((i + 1)), n), n, true)
		} else if (c == 34) {
			return xalMayHaveDefmacroLoop(s, xalMacSkipStr(s, alWrap((i + 1)), n), n, true)
		} else if (alTruthy(prevDelim) && (c == 124)) {
			res := xalMacScanBar(s, alWrap((i + 1)), n, 0, true)
			if alTruthy(alHead(res)) {
				return true
			} else {
				return xalMayHaveDefmacroLoop(s, alTail(res), n, true)
			}
		} else if alTruthy(xalMacDelimP(c)) {
			return xalMayHaveDefmacroLoop(s, alWrap((i + 1)), n, true)
		} else if (alTruthy(prevDelim) && alTruthy(xalMacMatchAtP(s, i, n))) {
			return true
		} else {
			return xalMayHaveDefmacroLoop(s, alWrap((i + 1)), n, nil)
		}
	}
}

// Rule out ordinary macro-free units with native byte search before the exact lexical scan.
// A vertical bar keeps the slow path: escapes can spell defmacro without that byte substring.
// local
func xalMayHaveDefmacroP(s *string) bool {
	return (alTruthy(s) &&
		((bytesFindByte(s, 0, 124) >= 0) || (stringFind(stringDowncase(s), "defmacro", 0) >= 0)) &&
		alTruthy(func() any {
			n := alLen(s)
			return xalMayHaveDefmacroLoop(s, xalSkipShebang(s, n), n, true)
		}()))
}

// Check all TOCTOU-verified manifest sources (reusing in-memory src-map when present) to see if any unit contains a defmacro.
// !caps: (!fs-ro !try)
func xalAnyHasDefmacroLoopWith(fstats any, srcMap any) (any, any) {
	if (fstats == nil) {
		return nil, nil
	} else {
		fs := alHead(fstats)
		idx := alAt(fs, 0)
		p := alAt(fs, 1)
		h16 := alAt(fs, 4)
		cached := func() any { if alTruthy(srcMap) { return alGet(srcMap, idx) }; return nil }()
		src := alOr(cached, func() any { return xalReadMatchingSource(p, h16) })
		if (src == nil) {
			return nil, alCat("Source changed during XAO build: ", p)
		} else if alTruthy(xalMayHaveDefmacroP(src)) {
			return true, nil
		} else {
			return xalAnyHasDefmacroLoopWith(alTail(fstats), srcMap)
		}
	}
}

// Read every manifest unit source (reusing in-memory src-map when present, verified against scan-time SHA-256), returning digests and sources in order.
// !caps: (!fs-ro !try)
func xalPackageUnitSrcsLoopWith(fstats XalVeclist, srcMap any, shasRev XalStrlist, srcsRev XalStrlist) (any, any, any) {
	if (fstats == nil) {
		return reverse(shasRev), reverse(srcsRev), nil
	} else {
		fs := alHead(fstats)
		idx := alAt(fs, 0)
		p := alAt(fs, 1)
		h16 := alAt(fs, 4)
		cached := func() any { if alTruthy(srcMap) { return alGet(srcMap, idx) }; return nil }()
		src := alOr(cached, func() any { return xalReadMatchingSource(p, h16) })
		if (src == nil) {
			return nil, nil, alCat("Source changed during XAO build: ", p)
		} else {
			return xalPackageUnitSrcsLoopWith(alTail(fstats), srcMap, alCons(h16, shasRev), alCons(src, srcsRev))
		}
	}
}

// Read every manifest unit source (verified against its scan-time SHA-256), returning the digests and sources in order.
// !caps: (!fs-ro !try)
func xalPackageUnitSrcsLoop(fstats XalVeclist, shasRev XalStrlist, srcsRev XalStrlist) any {
	return xalPackageUnitSrcsLoopWith(fstats, nil, shasRev, srcsRev)
}

// Extract all lowercase macro names defined inside parsed XAO macro prelude items, returning nil on non-standard items.
func xalPreludeMacroNamesLoop(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if (pairp(it) && symbolp(alHead(it))) {
			tag := stringDowncase(alStr(alHead(it)))
			if (alEqual(tag, "xao-pre-item") &&
				pairp(alTail(it)) &&
				pairp(alTail(alTail(it))) &&
				(alTail(alTail(alTail(it))) == nil)) {
				form := nth(2, it)
				if (pairp(form) &&
					symbolp(alHead(form)) &&
					alEqual(stringDowncase(alStr(alHead(form))), "defmacro") &&
					pairp(alTail(form)) &&
					symbolp(nth(1, form))) {
					return xalPreludeMacroNamesLoop(alTail(items), alPut(acc, stringDowncase(alStr(nth(1, form))), true))
				} else {
					return xalPreludeMacroNamesLoop(alTail(items), acc)
				}
			} else if (alEqual(tag, "xao-pre-alias") ||
				(alEqual(tag, "xao-pre-types") && pairp(alTail(it)) && (alTail(alTail(it)) == nil)) ||
				(alEqual(tag, "xao-pre-mods") && pairp(alTail(it)) && (alTail(alTail(it)) == nil))) {
				return xalPreludeMacroNamesLoop(alTail(items), acc)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Parse cached macro prelude text into a lowercase macro-name set, or return nil to force conservative full expansion.
// !caps: !try
func xalPreludeMacroNames(preTxt any) any {
	pr := xalDupParse(preTxt)
	if alTruthy(alHead(pr)) {
		return xalPreludeMacroNamesLoop(alTail(pr), map[any]any{})
	} else {
		return nil
	}
}

// Conservatively scan a unit's source for defmacro/module/import/__xam_*/escapes/control bytes or any macro name in pmset.
func xalUnitNeedsMexpLoop(s any, i any, n any, pmset any) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
			return xalUnitNeedsMexpLoop(s, bytesSkipWs(s, alWrap((i + 1))), n, pmset)
		} else if (c < 32) {
			return true
		} else if (c == 59) {
			return xalUnitNeedsMexpLoop(s, xalMacSkipCmt(s, alWrap((i + 1)), n), n, pmset)
		} else if (c == 34) {
			return xalUnitNeedsMexpLoop(s, xalMacSkipStr(s, alWrap((i + 1)), n), n, pmset)
		} else if ((c == 124) || (c == 92)) {
			return true
		} else if alTruthy(xalPrescanDelimP(c)) {
			return xalUnitNeedsMexpLoop(s, alWrap((i + 1)), n, pmset)
		} else {
			e := xalPrescanAtomEnd(s, i, n)
			if ((e < n) &&
				((alAt(s, e) == 124) ||
					(alAt(s, e) == 92) ||
					((alAt(s, e) < 32) && (!((alAt(s, e) == 9) || (alAt(s, e) == 10) || (alAt(s, e) == 13)))))) {
				return true
			} else {
				tok := stringDowncase(alSub(s, i, e))
				tl := alLen(tok)
				if (alEqual(tok, "defmacro") || alEqual(tok, "module") || alEqual(tok, "import")) {
					return true
				} else if ((tl >= 6) && alTruthy(stringEqAt(tok, 0, "__xam_"))) {
					return true
				} else if alHas(pmset, tok) {
					return true
				} else {
					return xalUnitNeedsMexpLoop(s, e, n, pmset)
				}
			}
		}
	}
}

// Return true if a unit may require xa-xao-expand-unit against prelude macro set pmset (nil pmset forces conservative true).
func xalUnitNeedsMexpP(src any, pmset any) any {
	if ((pmset == nil) || (src == nil)) {
		return true
	} else {
		n := alLen(src)
		return xalUnitNeedsMexpLoop(src, xalSkipShebang(src, n), n, pmset)
	}
}

// Compute the content-addressed cache path ('xme_<sha256>.xme') for one macro-expanded unit using narrow keys.
func xalXmePathNarrow(cacheDir string, compKey string, idx int64, srcSha string, typesSha string, macSha string, modsSha string) string {
	return xalPathJoin(
		cacheDir,
		alCat("xme_", xalSha256MultiHex([]any{compKey, "xme6", alStr(idx), srcSha, typesSha, macSha, modsSha}), ".xme"),
	)
}

// Index `(mname exps typs nullaries macs)` entries of `(xao-pre-mods (...))` into `lowercase-mname -> formatted-entry`.
func xalIndexPreModEntries(ents any, acc any) any {
	if (!pairp(ents)) {
		return acc
	} else {
		e := alHead(ents)
		return xalIndexPreModEntries(
			alTail(ents),
			func() any { if (pairp(e) && stringp(alHead(e))) { return alPut(acc, stringDowncase(alHead(e)), formatSexp(e)) }; return acc }(),
		)
	}
}

// Partition parsed macro prelude forms into `(types-sha mod-map all-mods-sha mac-items-sha)` for narrow `.xme` keys.
func xalSplitPreludeParts(items any, typesSha any, modMap any, allModsSha any, macAcc any) any {
	if (!pairp(items)) {
		return []any{typesSha, modMap, allModsSha, xalSha256MultiHex(reverse(macAcc))}
	} else {
		it := alHead(items)
		if (pairp(it) && symbolp(alHead(it))) {
			tag := stringDowncase(alStr(alHead(it)))
			if (alEqual(tag, "xao-pre-types") && pairp(alTail(it)) && (alTail(alTail(it)) == nil)) {
				return xalSplitPreludeParts(alTail(items), xalSha256Hex(formatSexp(it)), modMap, allModsSha, macAcc)
			} else if (alEqual(tag, "xao-pre-mods") && pairp(alTail(it)) && (alTail(alTail(it)) == nil)) {
				return xalSplitPreludeParts(
					alTail(items),
					typesSha,
					xalIndexPreModEntries(alHead(alTail(it)), modMap),
					xalSha256Hex(formatSexp(it)),
					macAcc,
				)
			} else {
				return xalSplitPreludeParts(
					alTail(items),
					typesSha,
					modMap,
					allModsSha,
					alCons(formatSexp(it), macAcc),
				)
			}
		} else {
			return xalSplitPreludeParts(
				alTail(items),
				typesSha,
				modMap,
				allModsSha,
				alCons(formatSexp(it), macAcc),
			)
		}
	}
}

// Parse `pre-txt` into its narrow-key prelude components; falls back cleanly to hashing full `pre-txt` if unparsable.
// !caps: !try
func xalSplitPrelude(preTxt string, preSha string) []any {
	pr := xalDupParse(preTxt)
	if alTruthy(alHead(pr)) {
		return xalSplitPreludeParts(alTail(pr), "", map[any]any{}, "", nil)
	} else {
		return []any{preSha, map[any]any{}, preSha, preSha}
	}
}

// Scan a unit's source for `(module ...)`, `(import M ...)`, and `M/...` references to modules in `mod-map`.
// Returns `(values has-mod-imp ref-set conservative-p)`.
func xalUnitModRefsLoop(s string, i int64, n int64, modMap map[string]string, afterLp bool, wantImp bool, hasMi bool, refs XalStrset) (any, any, any) {
	if (i >= n) {
		return hasMi, refs, nil
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
			return xalUnitModRefsLoop(s, bytesSkipWs(s, alWrap((i + 1))), n, modMap, afterLp, wantImp, hasMi, refs)
		} else if (c < 32) {
			return true, refs, true
		} else if (c == 59) {
			return xalUnitModRefsLoop(
				s,
				xalMacSkipCmt(s, alWrap((i + 1)), n),
				n,
				modMap,
				afterLp,
				wantImp,
				hasMi,
				refs,
			)
		} else if (c == 34) {
			return xalUnitModRefsLoop(s, xalMacSkipStr(s, alWrap((i + 1)), n), n, modMap, nil, nil, hasMi, refs)
		} else if ((c == 124) || (c == 92)) {
			return true, refs, true
		} else if (c == 40) {
			return xalUnitModRefsLoop(s, alWrap((i + 1)), n, modMap, true, nil, hasMi, refs)
		} else if alTruthy(xalPrescanDelimP(c)) {
			return xalUnitModRefsLoop(s, alWrap((i + 1)), n, modMap, nil, nil, hasMi, refs)
		} else {
			e := xalPrescanAtomEnd(s, i, n)
			if ((e < n) &&
				((alAt(s, e) == 124) ||
					(alAt(s, e) == 92) ||
					((alAt(s, e) < 32) && (!((alAt(s, e) == 9) || (alAt(s, e) == 10) || (alAt(s, e) == 13)))))) {
				return true, refs, true
			} else {
				tok := stringDowncase(alSub(s, i, e))
				sl := stringFind(tok, "/", 0)
				pfx := func() any { if (sl > 0) { return alSub(tok, 0, sl) }; return "" }()
				refs1 := func() any { if alTruthy(wantImp) { return alPut(refs, tok, true) }; return refs }()
				refs2 := func() any { if ((sl > 0) && alHas(modMap, pfx)) { return alPut(refs1, pfx, true) }; return refs1 }()
				isImp := alAnd(afterLp, func() any { return alEqual(tok, "import") })
				isMod := alAnd(afterLp, func() any { return alEqual(tok, "module") })
				return xalUnitModRefsLoop(
					s,
					e,
					n,
					modMap,
					nil,
					isImp,
					alOr(hasMi, func() any { return alOr(isImp, func() any { return isMod }) }),
					refs2,
				)
			}
		}
	}
}

// Compute narrow `(values unit-types-sha unit-mods-sha)` for one unit against `pre-parts`.
func xalUnitNarrowPreShas(src string, preParts []any) any {
	typesSha := alAt(preParts, 0)
	modMap := alAt(preParts, 1)
	allModsSha := alAt(preParts, 2)
	n := alLen(src)
	hasMi, refs, consP := xalUnitModRefsLoop(src, xalSkipShebang(src, n), n, modMap, nil, nil, nil, map[any]any{})
	if (!alTruthy(hasMi)) {
		return alValues("", "")
	} else if alTruthy(consP) {
		return alValues(typesSha, allModsSha)
	} else {
		ks := xalSortStrList(mapKeys(refs))
		ms := xalRefModEntriesLoop(ks, modMap, nil)
		return alValues(typesSha, func() any { if (ms == nil) { return "" }; return xalSha256MultiHex(ms) }())
	}
}

// Collect deterministic `"mname:entry"` strings for sorted referenced module names `ks`.
func xalRefModEntriesLoop(ks XalStrlist, modMap map[string]string, acc XalStrlist) XalStrlist {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xalRefModEntriesLoop(alTail(ks), modMap, alCons(alCat(k, ":", alMapGetOr(modMap, k, "")), acc))
	}
}

// Return the index of the first `/` byte in `s[i..n)`, or -1 if absent.
// local
func xalFirstSlash(s string, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xalFirstSlash(s, alWrap((i + 1)), n)
	}
}

// Insert lowercased macro name `nm` plus its suffixes after the first and last `/` (if qualified) into `acc`.
// local
func xalPreAddMacName(nm string, acc XalStrset) XalStrset {
	low := stringDowncase(nm)
	n := alLen(low)
	a1 := alPut(acc, low, true)
	sf := xalFirstSlash(low, 0, n)
	a2 := func() any { if ((sf > 0) && (alWrap((sf + 1)) < n)) { return alPut(a1, alSub(low, alWrap((sf + 1)), n), true) }; return a1 }()
	sl := xalXifLastSlash(low, 0, n, -1)
	if ((sl > 0) && (alWrap((sl + 1)) < n) && (!(sl == sf))) {
		return alNarrow[XalStrset](alPut(a2, alSub(low, alWrap((sl + 1)), n), true))
	} else {
		return a2
	}
}

// Insert all exported macro names of one module `mnm` into `acc` (both `mnm/mac` and bare `mac`).
// local
func xalPreAddModMacs(mnm string, macs any, acc XalStrset) XalStrset {
	if (!pairp(macs)) {
		return acc
	} else {
		m := alHead(macs)
		return xalPreAddModMacs(
			mnm,
			alTail(macs),
			func() any { if stringp(m) { return xalPreAddMacName(alCat(mnm, "/", m), acc) }; return acc }(),
		)
	}
}

// Collect all exported macro names from `(xao-pre-mods (...))` entries into `acc`.
// local
func xalPreCollectModsMacs(ms any, acc XalStrset) XalStrset {
	if (!pairp(ms)) {
		return acc
	} else {
		e := alHead(ms)
		mnm := func() any { if (pairp(e) && stringp(alHead(e))) { return stringDowncase(alHead(e)) }; return "" }()
		macs := func() any { if (pairp(e) && (xalListLen(e) >= 5)) { return nth(4, e) }; return nil }()
		return xalPreCollectModsMacs(
			alTail(ms),
			func() any { if ((alLen(mnm) > 0) && pairp(macs)) { return xalPreAddModMacs(mnm, macs, acc) }; return acc }(),
		)
	}
}

// Scan parsed prelude forms to build a header-only prelude `(xao-pre-types + xao-pre-mods)` and the complete set of
// prelude macro names (qualified and bare); fails closed returning nil on `xao-pre-alias`, non-`__xam_` helper defs,
// or any unrecognized prelude form.
// local
func xalPreHdrScan(items any, hdrRev any, mnames XalStrset, hasItems bool) any {
	if (items == nil) {
		if (alTruthy(hasItems) && (!(hdrRev == nil))) {
			return []any{xalFormatSexpLines(reverse(hdrRev), nil), mnames}
		} else {
			return nil
		}
	} else {
		it := alHead(items)
		if (pairp(it) && symbolp(alHead(it))) {
			tag := stringDowncase(alStr(alHead(it)))
			if (alEqual(tag, "xao-pre-types") && pairp(alTail(it)) && (alTail(alTail(it)) == nil)) {
				return xalPreHdrScan(alTail(items), alCons(it, hdrRev), mnames, hasItems)
			} else if (alEqual(tag, "xao-pre-mods") && pairp(alTail(it)) && (alTail(alTail(it)) == nil)) {
				return xalPreHdrScan(
					alTail(items),
					alCons(it, hdrRev),
					xalPreCollectModsMacs(alHead(alTail(it)), mnames),
					hasItems,
				)
			} else if (alEqual(tag, "xao-pre-item") &&
				pairp(alTail(it)) &&
				pairp(alTail(alTail(it))) &&
				(alTail(alTail(alTail(it))) == nil)) {
				fm := nth(2, it)
				if (pairp(fm) && symbolp(alHead(fm)) && pairp(alTail(fm)) && symbolp(nth(1, fm))) {
					ft := stringDowncase(alStr(alHead(fm)))
					fn := stringDowncase(alStr(nth(1, fm)))
					if alEqual(ft, "defmacro") {
						return xalPreHdrScan(alTail(items), hdrRev, xalPreAddMacName(fn, mnames), true)
					} else if ((alEqual(ft, "def") || alEqual(ft, "def-") || alEqual(ft, "defun")) &&
						(alLen(fn) >= 6) &&
						alTruthy(stringEqAt(fn, 0, "__xam_"))) {
						return xalPreHdrScan(alTail(items), hdrRev, mnames, true)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Build `#(hdr-pre-txt mnames)` for macro-free unit fast-path expansion, or nil to stay on the full prelude.
// local
// !caps: !try
func xalPreHdrInfo(preTxt string) any {
	pr := xalDupParse(preTxt)
	if alTruthy(alHead(pr)) {
		return xalPreHdrScan(alTail(pr), nil, map[any]any{}, nil)
	} else {
		return nil
	}
}

// Return true when `tok` (or its suffix after its first or last `/`) matches a prelude macro name in `mnames`.
// local
func xalTokHitsMacP(tok string, tl int64, mnames XalStrset) bool {
	if alHas(mnames, tok) {
		return true
	} else {
		sf := xalFirstSlash(tok, 0, tl)
		if (sf <= 0) {
			return nil
		} else {
			return (((alWrap((sf + 1)) < tl) && alHas(mnames, alSub(tok, alWrap((sf + 1)), tl))) ||
				alTruthy(func() any {
					sl := xalXifLastSlash(tok, 0, tl, -1)
					return ((sl > sf) && (alWrap((sl + 1)) < tl) && alHas(mnames, alSub(tok, alWrap((sl + 1)), tl)))
				}()))
		}
	}
}

// Fail-closed lexical scan testing whether a unit may invoke any prelude macro in `mnames` in head position `(<mac> ...)`
// (or in any position if the unit uses `(->> ...)` or `(progn ...)`), or contains `defmacro`, `macroexpand`,
// `load`/`include`/`require`, `__xam_*`, `|...|`, `#|`, `\`, or control bytes. Non-head tokens like return-type `->`
// never trigger false positives unless `(->> ...)` or `(progn ...)` also appears.
// local
func xalUnitUsesPreMacrosLoop(s string, i int64, n int64, mnames XalStrset, afterLp bool, hasThr bool, anyHit bool) bool {
	if (i >= n) {
		return (alTruthy(hasThr) && alTruthy(anyHit))
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
			return xalUnitUsesPreMacrosLoop(s, bytesSkipWs(s, alWrap((i + 1))), n, mnames, afterLp, hasThr, anyHit)
		} else if (c < 32) {
			return true
		} else if (c == 59) {
			return xalUnitUsesPreMacrosLoop(
				s,
				xalMacSkipCmt(s, alWrap((i + 1)), n),
				n,
				mnames,
				afterLp,
				hasThr,
				anyHit,
			)
		} else if (c == 34) {
			return xalUnitUsesPreMacrosLoop(
				s,
				xalMacSkipStr(s, alWrap((i + 1)), n),
				n,
				mnames,
				nil,
				hasThr,
				anyHit,
			)
		} else if ((c == 35) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 124)) {
			return true
		} else if ((c == 124) || (c == 92)) {
			return true
		} else if ((c == 44) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64)) {
			return xalUnitUsesPreMacrosLoop(s, alWrap((i + 2)), n, mnames, nil, hasThr, anyHit)
		} else if (c == 40) {
			return xalUnitUsesPreMacrosLoop(s, alWrap((i + 1)), n, mnames, true, hasThr, anyHit)
		} else if alTruthy(xalPrescanDelimP(c)) {
			return xalUnitUsesPreMacrosLoop(s, alWrap((i + 1)), n, mnames, nil, hasThr, anyHit)
		} else {
			e := xalPrescanAtomEnd(s, i, n)
			if ((e < n) &&
				((alAt(s, e) == 124) ||
					(alAt(s, e) == 92) ||
					((alAt(s, e) < 32) && (!((alAt(s, e) == 9) || (alAt(s, e) == 10) || (alAt(s, e) == 13)))))) {
				return true
			} else {
				tok := stringDowncase(alSub(s, i, e))
				tl := alLen(tok)
				mhit := xalTokHitsMacP(tok, tl, mnames)
				if (alEqual(tok, "defmacro") || alEqual(tok, "macroexpand")) {
					return true
				} else if (alTruthy(afterLp) &&
					(alEqual(tok, "load") || alEqual(tok, "include") || alEqual(tok, "require"))) {
					return true
				} else if ((tl >= 6) && alTruthy(stringEqAt(tok, 0, "__xam_"))) {
					return true
				} else if (alTruthy(mhit) && (alTruthy(afterLp) || alTruthy(hasThr))) {
					return true
				} else if (alTruthy(afterLp) && (alEqual(tok, "->>") || alEqual(tok, "progn"))) {
					if alTruthy(anyHit) {
						return true
					} else {
						return xalUnitUsesPreMacrosLoop(s, e, n, mnames, nil, true, nil)
					}
				} else {
					return xalUnitUsesPreMacrosLoop(s, e, n, mnames, nil, hasThr, alOr(anyHit, func() any { return mhit }))
				}
			}
		}
	}
}

// Return true if `src` may reference any macro in `mnames` (nil `mnames` forces conservative true).
// local
func xalUnitUsesPreMacrosP(src any, mnames any) bool {
	if ((mnames == nil) || (src == nil)) {
		return true
	} else {
		n := alLen(src)
		return xalUnitUsesPreMacrosLoop(src, xalSkipShebang(src, n), n, mnames, nil, nil, nil)
	}
}

// Probe HMAC-authenticated .xme expanded units (keyed narrowly on imported module sigs + macro items, using the
// header-only prelude `hdr-ctx` for provably macro-free units to avoid JIT-compiling unused prelude macros) and enqueue parallel 'mexp' jobs for misses.
// !caps: (!fs-ro !try)
func xalXmeCollectLoopEx(fstats XalVeclist, srcShas XalStrlist, srcs XalStrlist, pmset any, prePath string, preSha string, preParts []any, hdrCtx any, compKey string, cacheDir string, compilerBin string, secret string, queued XalStrset, jobsRev XalVeclist, entriesRev []any, needHdr bool) (any, any, any) {
	if (fstats == nil) {
		return reverse(jobsRev), reverse(entriesRev), needHdr
	} else {
		fs := alHead(fstats)
		idx := alAt(fs, 0)
		p := alAt(fs, 1)
		sz := alAt(fs, 2)
		h16 := alAt(fs, 4)
		srcSha := alHead(srcShas)
		src := alHead(srcs)
		if (!(alTruthy(xalUnitNeedsMexpP(src, pmset)))) {
			return xalXmeCollectLoopEx(
				alTail(fstats),
				alTail(srcShas),
				alTail(srcs),
				pmset,
				prePath,
				preSha,
				preParts,
				hdrCtx,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				queued,
				jobsRev,
				alCons(alCons(nil, fs), entriesRev),
				needHdr,
			)
		} else {
			uTypesSha, uModsSha := xalUnitNarrowPreShas(src, preParts)
			useHdr := ((!(hdrCtx == nil)) && (!(alTruthy(xalUnitUsesPreMacrosP(src, alAt(hdrCtx, 2))))))
			effMacSha := func() any { if alTruthy(useHdr) { return "nomac" }; return alAt(preParts, 3) }()
			effPrePath := func() any { if alTruthy(useHdr) { return alAt(hdrCtx, 0) }; return prePath }()
			effPreSha := func() any { if alTruthy(useHdr) { return alAt(hdrCtx, 1) }; return preSha }()
			xp := xalXmePathNarrow(cacheDir, compKey, idx, srcSha, uTypesSha, effMacSha, uModsSha)
			need := ((!(alHas(queued, xp))) && (!(alTruthy(xalAuthenticP(secret, xp)))))
			queued2 := func() any { if alTruthy(need) { return alPut(queued, xp, true) }; return queued }()
			jobs2 := func() any {
				if alTruthy(need) {
					return alCons([]any{
						alSym("mexp"),
						compilerBin,
						p,
						effPrePath,
						[]any{cacheDir, idx, h16, srcSha, effPreSha, compKey},
						xp,
						sz,
						secret,
					}, jobsRev)
				} else {
					return jobsRev
				}
			}()
			return xalXmeCollectLoopEx(
				alTail(fstats),
				alTail(srcShas),
				alTail(srcs),
				pmset,
				prePath,
				preSha,
				preParts,
				hdrCtx,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				queued2,
				jobs2,
				alCons(alCons(true, xp), entriesRev),
				alOr(needHdr, func() any { return alAnd(need, func() any { return useHdr }) }),
			)
		}
	}
}

// Probe HMAC-authenticated .xme expanded units (compatibility wrapper without header-only prelude fast path).
// !caps: (!fs-ro !try)
func xalXmeCollectLoop(fstats XalVeclist, srcShas XalStrlist, srcs XalStrlist, pmset any, prePath string, preSha string, preParts []any, compKey string, cacheDir string, compilerBin string, secret string, queued XalStrset, jobsRev XalVeclist, entriesRev []any) (any, any) {
	jobs, entries, _ := xalXmeCollectLoopEx(
	fstats,
	srcShas,
	srcs,
	pmset,
	prePath,
	preSha,
	preParts,
	nil,
	compKey,
	cacheDir,
	compilerBin,
	secret,
	queued,
	jobsRev,
	entriesRev,
	nil,
)
	return jobs, entries
}

// Authenticate and hash cached .xme expanded units while collecting per-unit wave-defined macro and unqualified
// import owners from each authenticated `.xme` header and passing skipped no-op unit fstats through directly.
// !caps: (!fs-ro !try)
func xalXmeLoadFstats(entries []any, secret string, idx int64, pathsRev XalStrlist, fstatsRev XalVeclist, mowners map[string]int64, iowners map[string]int64) (any, any, any, any, any) {
	if (entries == nil) {
		return reverse(pathsRev), reverse(fstatsRev), mowners, iowners, nil
	} else {
		ent := alHead(entries)
		if (alHead(ent) == nil) {
			fs := alTail(ent)
			return xalXmeLoadFstats(
				alTail(entries),
				secret,
				alWrap((idx + 1)),
				alCons(alAt(fs, 1), pathsRev),
				alCons(fs, fstatsRev),
				mowners,
				iowners,
			)
		} else {
			xp := alTail(ent)
			txt := xalReadAuthentic(secret, xp)
			if (txt == nil) {
				return nil, nil, map[any]any{}, map[any]any{}, alCat("Cannot read cached macro expansion: ", xp)
			} else {
				meta := xalParseXmeMeta(txt)
				if (meta == nil) {
					return nil, nil, map[any]any{}, map[any]any{}, alCat("Malformed cached macro expansion metadata: ", xp)
				} else {
					return xalXmeLoadFstats(
						alTail(entries),
						secret,
						alWrap((idx + 1)),
						alCons(xp, pathsRev),
						alCons([]any{idx, xp, alLen(txt), 0, xalHash16(txt)}, fstatsRev),
						xalPutOwner(alHead(meta), idx, mowners),
						xalPutOwner(alTail(meta), idx, iowners),
					)
				}
			}
		}
	}
}

// Compute the per-unit prelude slice cache path (`xpu_<sha256>.xpu`), mixing unit index only when `defmacro` may appear.
func xalUprePath(cacheDir string, compKey string, idx int64, srcSha string, mayMac bool) string {
	parts := func() any { if alTruthy(mayMac) { return []any{compKey, "xpu4", alStr(idx), srcSha} }; return []any{compKey, "xpu4", srcSha} }()
	return xalPathJoin(cacheDir, alCat("xpu_", xalSha256MultiHex(parts), ".xpu"))
}

// Validate and parse one cached `(xao-unit-pre types mods has-exp self-items need-full pub-defs ext-refs)` record.
// !caps: !try
func xalParseUpre(txt string) any {
	r := tryParseLisp(txt)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1)) && (alTail(alAt(r, 1)) == nil)) {
		f := alHead(alAt(r, 1))
		if (pairp(f) &&
			alTruthy(xalXifProperListP(f)) &&
			(xalListLen(f) == 8) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "xao-unit-pre")) {
			return f
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Clean up temporary files created by a failed or aborted `'upre` job.
// !caps: !fs
func xalCleanupUpreTmps(job []any, ts string) any {
	meta := alAt(job, 4)
	cdir := alAt(meta, 0)
	idx := alAt(meta, 1)
	suffix := alCat("p", alStr(idx), "_", ts, ".aln")
	sysUnlink(xalPathJoin(cdir, alCat(".tmp_upresrc_", suffix)))
	sysUnlink(xalPathJoin(cdir, alCat(".tmp_upreout_", suffix)))
	return xalCleanupAtomicTmps(alAt(job, 5), alCat("upre", alStr(idx)), ts)
}

// Execute a `'upre` job: verify source, run `xa-xao-unit-prelude-slice`, validate, and HMAC-cache `.xpu`.
// !caps: (!io !fs !exec)
func xalExecUpreJobNt(job []any, ts string) any {
	comp := alAt(job, 1)
	srcPath := alAt(job, 2)
	meta := alAt(job, 4)
	out := alAt(job, 5)
	secret := alAt(job, 7)
	cdir := alAt(meta, 0)
	idx := alAt(meta, 1)
	srcH16 := alAt(meta, 2)
	srcSha := alAt(meta, 3)
	source := xalReadMatchingSourceNotry(srcPath, srcH16)
	suffix := alCat("p", alStr(idx), "_", ts, ".aln")
	srcTmp := xalPathJoin(cdir, alCat(".tmp_upresrc_", suffix))
	outTmp := xalPathJoin(cdir, alCat(".tmp_upreout_", suffix))
	if ((source == nil) || (!(alEqual(xalSha256Hex(source), srcSha)))) {
		return alCat("Source changed during XAO build: ", srcPath)
	} else {
		bytesWriteFile(source, srcTmp, 420)
		res := sysExec(
			[]any{
				comp,
				"--call",
				"xa-xao-unit-prelude-slice",
				"--aln-file-arg",
				srcTmp,
				"--arg",
				alStr(idx),
				"--format-program",
				"--out",
				outTmp,
			},
			"",
		)
		rc := alHead(res)
		sysUnlink(srcTmp)
		if (!(rc == 0)) {
			sysUnlink(outTmp)
			if alTruthy(xalXao6MissingErrP(alHead(alTail(res)), nth(2, res))) {
				return "__xal_upre_unsupported__"
			} else {
				return bytesConcat(
					[]any{
						"Compiler failed for ",
						srcPath,
						" (prelude slice, rc=",
						alStr(rc),
						"):\nstdout: ",
						xalTailStr(alHead(alTail(res)), 800),
						"\nstderr: ",
						xalTailStr(nth(2, res), 800),
					},
				)
			}
		} else {
			st := sysStat(outTmp)
			if ((st == nil) || (alHead(st) <= 0)) {
				sysUnlink(outTmp)
				return alCat("Compiler produced empty prelude slice for ", srcPath)
			} else {
				txt := readFile(outTmp)
				sysUnlink(outTmp)
				if (xalParseUpre(txt) == nil) {
					return alCat("Compiler produced malformed prelude slice for ", srcPath)
				} else if alTruthy(xalAtomicWriteAuthTs(secret, txt, out, 420, alCat("upre", alStr(idx)), ts)) {
					return nil
				} else {
					return alCat("Failed writing prelude slice for ", srcPath)
				}
			}
		}
	}
}

// Probe cached per-unit `.xpu` slices and queue parallel `'upre` jobs for misses.
// !caps: (!fs-ro !try)
func xalUpreCollectLoop(fstats XalVeclist, srcShas XalStrlist, srcs XalStrlist, compKey string, cacheDir string, compilerBin string, secret string, queued XalStrset, jobsRev XalVeclist, entriesRev []any) (any, any) {
	if (fstats == nil) {
		return reverse(jobsRev), reverse(entriesRev)
	} else {
		fs := alHead(fstats)
		idx := alAt(fs, 0)
		p := alAt(fs, 1)
		sz := alAt(fs, 2)
		h16 := alAt(fs, 4)
		srcSha := alHead(srcShas)
		src := alHead(srcs)
		xp := xalUprePath(cacheDir, compKey, idx, srcSha, xalMayHaveDefmacroP(src))
		hit := xalReadAuthentic(secret, xp)
		if alTruthy(hit) {
			return xalUpreCollectLoop(
				alTail(fstats),
				alTail(srcShas),
				alTail(srcs),
				compKey,
				cacheDir,
				compilerBin,
				secret,
				queued,
				jobsRev,
				alCons(alCons(alSym("hit"), hit), entriesRev),
			)
		} else {
			need := (!(alHas(queued, xp)))
			queued2 := func() any { if alTruthy(need) { return alPut(queued, xp, true) }; return queued }()
			jobs2 := func() any { if alTruthy(need) { return alCons([]any{alSym("upre"), compilerBin, p, nil, []any{cacheDir, idx, h16, srcSha}, xp, sz, secret}, jobsRev) }; return jobsRev }()
			return xalUpreCollectLoop(
				alTail(fstats),
				alTail(srcShas),
				alTail(srcs),
				compKey,
				cacheDir,
				compilerBin,
				secret,
				queued2,
				jobs2,
				alCons(alCons(alSym("miss"), xp), entriesRev),
			)
		}
	}
}

// Merge `(name arity)` type pairs into `tmap` (last definition wins, matching `xa-xao-prescan-types`).
func xalUpreMergeTypes(ts any, tmap any) any {
	if (!pairp(ts)) {
		return tmap
	} else {
		e := alHead(ts)
		nm := func() any { if (pairp(e) && stringp(alHead(e))) { return stringDowncase(alHead(e)) }; return "" }()
		return xalUpreMergeTypes(
			alTail(ts),
			func() any { if (alLen(nm) == 0) { return tmap }; return alPut(tmap, nm, e) }(),
		)
	}
}

// Convert a merged type-entry map into a deterministically sorted list of `(name arity)` pairs.
func xalUpreTypesList(ks XalStrlist, tmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xalUpreTypesList(alTail(ks), tmap, alCons(alGet(tmap, alHead(ks)), acc))
	}
}

// Insert a list of lowercase symbol names into a set map.
func xalUprePutStrs(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xalUprePutStrs(
			alTail(xs),
			func() any { if stringp(alHead(xs)) { return alPut(acc, stringDowncase(alHead(xs)), true) }; return acc }(),
		)
	}
}

// Insert qualified `mname/exp` names for each module's export list into `pub-set`.
func xalUprePutModPubs(ms any, pubSet any) any {
	if (!pairp(ms)) {
		return pubSet
	} else {
		e := alHead(ms)
		mnm := func() any { if (pairp(e) && stringp(alHead(e))) { return stringDowncase(alHead(e)) }; return "" }()
		exps := func() any { if (pairp(e) && pairp(alTail(e))) { return alHead(alTail(e)) }; return nil }()
		return xalUprePutModPubs(
			alTail(ms),
			func() any { if (alLen(mnm) == 0) { return pubSet }; return xalUprePutModExps(mnm, exps, pubSet) }(),
		)
	}
}

// Insert `mnm/exp` and `@t:mnm/exp` entries for one module's export list into `pub-set`.
func xalUprePutModExps(mnm string, exps any, pubSet any) any {
	if (!pairp(exps)) {
		return pubSet
	} else {
		return xalUprePutModExps(
			mnm,
			alTail(exps),
			func() any {
				if stringp(alHead(exps)) {
					q := alCat(mnm, "/", stringDowncase(alHead(exps)))
					return alPut(alPut(pubSet, q, true), alCat("@t:", q), true)
				} else {
					return pubSet
				}
			}(),
		)
	}
}

// Return true if any external macro reference in `refs` matches a public definition in `pub-set`.
func xalUpreRefsHitPubP(refs XalStrlist, pubSet any) bool {
	if (refs == nil) {
		return nil
	} else if alHas(pubSet, alHead(refs)) {
		return true
	} else {
		return xalUpreRefsHitPubP(alTail(refs), pubSet)
	}
}

// Merge `(mname exps typs nullaries macs)` entries from one unit slice, rejecting duplicate module names.
func xalUpreMergeMods(ms any, seen any, accRev any) (any, any, any) {
	if (!pairp(ms)) {
		return seen, accRev, nil
	} else {
		e := alHead(ms)
		nm := func() any { if (pairp(e) && stringp(alHead(e))) { return stringDowncase(alHead(e)) }; return "" }()
		if (alLen(nm) == 0) {
			return xalUpreMergeMods(alTail(ms), seen, accRev)
		} else if alHas(seen, nm) {
			return seen, accRev, alCat("Module error: duplicate module ", nm)
		} else {
			return xalUpreMergeMods(alTail(ms), alPut(seen, nm, true), alCons(e, accRev))
		}
	}
}

// Merge self-contained `xao-pre-item`/`xao-pre-alias` items, flagging duplicate exported macro names as `dup-p`.
func xalUpreMergeItems(items any, mseen any, accRev any, dupP any) (any, any, any) {
	if (!pairp(items)) {
		return mseen, accRev, dupP
	} else {
		it := alHead(items)
		isMac := alAnd(
			pairp(it),
			func() any {
				return alAnd(
					symbolp(alHead(it)),
					func() any {
						return alAnd(
							alEqual(stringDowncase(alStr(alHead(it))), "xao-pre-item"),
							func() any {
								return alAnd(
									pairp(alTail(it)),
									func() any {
										return alAnd(
											pairp(alTail(alTail(it))),
											func() any {
												return func() any {
													fm := nth(2, it)
													return (pairp(fm) &&
														symbolp(alHead(fm)) &&
														alEqual(stringDowncase(alStr(alHead(fm))), "defmacro") &&
														pairp(alTail(fm)) &&
														symbolp(nth(1, fm)))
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
		mnm := func() any { if alTruthy(isMac) { return stringDowncase(alStr(nth(1, nth(2, it)))) }; return "" }()
		if (alTruthy(isMac) && alHas(mseen, mnm)) {
			return xalUpreMergeItems(alTail(items), mseen, alCons(it, accRev), true)
		} else {
			return xalUpreMergeItems(
				alTail(items),
				func() any { if alTruthy(isMac) { return alPut(mseen, mnm, true) }; return mseen }(),
				alCons(it, accRev),
				dupP,
			)
		}
	}
}

// Format a list of S-expressions separated by newlines.
func xalFormatSexpLines(xs any, acc any) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalFormatSexpLines(alTail(xs), alCons("\n", alCons(formatSexp(alHead(xs)), acc)))
	}
}

// Load and merge all cached `.xpu` slices; returns `(values status pre-txt err upres-info)` where `upres-info` is
// `#(upres-list types-list mods-list)` when `status` is `'full`, else nil.
// local
// !caps: (!fs-ro !try)
func xalUpreLoadMergeEx(entries any, secret any, tmap any, mseen any, modsRev any, macseen any, itemsRev any, pubSet any, extSet any, hasExp any, needFull any, upresRev any) (any, any, any, any) {
	if (entries == nil) {
		typesList := func() any { if (alLen(tmap) == 0) { return nil }; return xalUpreTypesList(xalSortStrList(mapKeys(tmap)), tmap, nil) }()
		modsList := reverse(modsRev)
		hitPub := xalUpreRefsHitPubP(mapKeys(extSet), pubSet)
		if (alTruthy(needFull) || alTruthy(hitPub)) {
			return alSym("full"), "", nil, []any{reverse(upresRev), typesList, modsList}
		} else if (!alTruthy(hasExp)) {
			i1 := func() any { if (modsList == nil) { return nil }; return []any{[]any{alSym("xao-pre-mods"), modsList}} }()
			i2 := func() any { if (typesList == nil) { return i1 }; return alCons([]any{alSym("xao-pre-types"), typesList}, i1) }()
			if (i2 == nil) {
				return alSym("empty"), "", nil, nil
			} else {
				return alSym("priv-only"), xalFormatSexpLines(i2, nil), nil, nil
			}
		} else {
			i0 := reverse(itemsRev)
			i1 := func() any { if (modsList == nil) { return i0 }; return alCons([]any{alSym("xao-pre-mods"), modsList}, i0) }()
			i2 := func() any { if (typesList == nil) { return i1 }; return alCons([]any{alSym("xao-pre-types"), typesList}, i1) }()
			return alSym("ok"), xalFormatSexpLines(i2, nil), nil, nil
		}
	} else {
		ent := alHead(entries)
		txt := func() any { if alEq(alHead(ent), alSym("hit")) { return alTail(ent) }; return xalReadAuthentic(secret, alTail(ent)) }()
		if (txt == nil) {
			return alSym("full"), "", alCat("Cannot read cached prelude slice: ", func() any { if alEq(alHead(ent), alSym("hit")) { return "<hit>" }; return alTail(ent) }()), nil
		} else {
			f := xalParseUpre(txt)
			if (f == nil) {
				return alSym("full"), "", "Malformed cached prelude slice", nil
			} else {
				tmap2 := xalUpreMergeTypes(nth(1, f), tmap)
				mseen2, mods2, merr := xalUpreMergeMods(nth(2, f), mseen, modsRev)
				if alTruthy(merr) {
					return alSym("full"), "", merr, nil
				} else {
					macseen2, items2, dupP := xalUpreMergeItems(nth(4, f), macseen, itemsRev, nil)
					pub2 := xalUprePutModPubs(nth(2, f), xalUprePutStrs(nth(6, f), pubSet))
					ext2 := xalUprePutStrs(nth(7, f), extSet)
					return xalUpreLoadMergeEx(
						alTail(entries),
						secret,
						tmap2,
						mseen2,
						mods2,
						macseen2,
						items2,
						pub2,
						ext2,
						alOr(hasExp, func() any { return (!(nth(3, f) == nil)) }),
						alOr(needFull, func() any { return alOr((!(nth(5, f) == nil)), func() any { return dupP }) }),
						alCons(f, upresRev),
					)
				}
			}
		}
	}
}

// Insert a lowercased token (plus `@t:` and slash-split components for `mod/sym`) into `tok-set`.
// local
func xalPreAddTok(tok string, tokSet XalStrset) XalStrset {
	low := stringDowncase(tok)
	s1 := alPut(alPut(tokSet, low, true), alCat("@t:", low), true)
	sl := stringFind(low, "/", 0)
	if ((sl > 0) && (alWrap((sl + 1)) < alLen(low))) {
		mod := alSub(low, 0, sl)
		mem := alSub(low, alWrap((sl + 1)), alLen(low))
		return alNarrow[XalStrset](alPut(alPut(alPut(s1, mod, true), mem, true), alCat("@t:", mem), true))
	} else {
		return s1
	}
}

// Linearly scan all symbol tokens in Alien source `s` (skipping comments and string literals) into `tok-set`.
// local
func xalPreScanToks(s string, i int64, n int64, tokSet XalStrset) XalStrset {
	if (i >= n) {
		return tokSet
	} else {
		c := alAt(s, i)
		if alTruthy(xalIsLispWs(c)) {
			return xalPreScanToks(s, bytesSkipWs(s, i), n, tokSet)
		} else if (c == 59) {
			nl := bytesFindByte(s, alWrap((i + 1)), 10)
			if (nl < 0) {
				return tokSet
			} else {
				return xalPreScanToks(s, alWrap((nl + 1)), n, tokSet)
			}
		} else if (c == 34) {
			return xalPreScanToks(s, xalSkipLispStr(s, alWrap((i + 1)), n), n, tokSet)
		} else if (c == 124) {
			e := xalSkipBarSym(s, alWrap((i + 1)), n)
			raw := alSub(s, i, e)
			nm := xalBarName(raw)
			return xalPreScanToks(
				s,
				e,
				n,
				func() any { if (alLen(nm) > 0) { return xalPreAddTok(nm, tokSet) }; return tokSet }(),
			)
		} else if ((c == 44) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64)) {
			return xalPreScanToks(s, alWrap((i + 2)), n, tokSet)
		} else if alTruthy(xalIsLispDelim(c)) {
			return xalPreScanToks(s, alWrap((i + 1)), n, tokSet)
		} else {
			e, hasUp := xalScanLispAtom(s, i, n, nil)
			tok := alSub(s, i, e)
			return xalPreScanToks(
				s,
				e,
				n,
				func() any {
					if (alLen(tok) > 0) {
						return xalPreAddTok(
							func() any { if alTruthy(hasUp) { return stringDowncase(tok) }; return tok }(),
							tokSet,
						)
					} else {
						return tokSet
					}
				}(),
			)
		}
	}
}

// Return true if any symbol in AST worklist `stk` equals `target` (case-insensitively).
// local
func xalPreAstHasSymP(stk []any, target string) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), target)) {
			return true
		} else if pairp(x) {
			return xalPreAstHasSymP(alCons(alHead(x), alCons(alTail(x), rem)), target)
		} else if vecp(x) {
			return xalPreAstHasSymP(xalPrePushVec(x, 0, alLen(x), rem), target)
		} else {
			return xalPreAstHasSymP(rem, target)
		}
	}
}

// Push vector elements onto an iterative AST worklist.
// local
func xalPrePushVec(v []any, i int64, n int64, stk []any) []any {
	if (i >= n) {
		return stk
	} else {
		return xalPrePushVec(v, alWrap((i + 1)), n, alCons(alAt(v, i), stk))
	}
}

// Collect exported names of a `(module ...)` body from its `(export ...)` clauses (`'*` sentinel if wildcard).
// local
func xalPreModExpSet(body any, acc any) any {
	if (!pairp(body)) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "export")) {
			syms := alTail(f)
			if (pairp(syms) && symbolp(alHead(syms)) && alEqual(alStr(alHead(syms)), "*")) {
				return alSym("star")
			} else {
				return xalPreModExpSet(alTail(body), xalPrePutSyms(syms, acc))
			}
		} else {
			return xalPreModExpSet(alTail(body), acc)
		}
	}
}

// Insert lowercased symbols from `syms` into `acc`.
// local
func xalPrePutSyms(syms any, acc any) any {
	if (!pairp(syms)) {
		return acc
	} else {
		s := alHead(syms)
		return xalPrePutSyms(
			alTail(syms),
			func() any { if (symbolp(s) && (!(s == nil))) { return alPut(acc, stringDowncase(alStr(s)), true) }; return acc }(),
		)
	}
}

// Push elements of proper or dotted list `xs` onto AST worklist `stk` without treating list tails as call heads.
// local
func xalPrePushList(xs any, stk []any) []any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xalPrePushList(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// True when lowercased call head `hn` can dynamically synthesize symbols from strings at macro-expand time.
// local
func xalPreDynSymFnP(hn string) bool {
	return (alEqual(hn, "sym") ||
		alEqual(hn, "string-to-symbol") ||
		alEqual(hn, "parse-lisp") ||
		alEqual(hn, "try-parse-lisp"))
}

// Return true if AST worklist `stk` calls `sym`/`string-to-symbol`/`parse-lisp`/`try-parse-lisp`
// (or passes any of them to `apply`/`funcall`), ignoring `sym` in type positions like `((name sym))` or `(list sym)`.
// local
func xalPreAstCallsSymP(stk []any) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if pairp(x) {
			hd := alHead(x)
			if (symbolp(hd) && (!(hd == nil))) {
				hn := stringDowncase(alStr(hd))
				if alTruthy(xalPreDynSymFnP(hn)) {
					return true
				} else if (alEqual(hn, "funcall") || alEqual(hn, "apply")) {
					if (pairp(alTail(x)) &&
						symbolp(alHead(alTail(x))) &&
						(!(alHead(alTail(x)) == nil)) &&
						alTruthy(xalPreDynSymFnP(stringDowncase(alStr(alHead(alTail(x))))))) {
						return true
					} else {
						return xalPreAstCallsSymP(xalPrePushList(alTail(x), rem))
					}
				} else {
					return xalPreAstCallsSymP(xalPrePushList(alTail(x), rem))
				}
			} else {
				return xalPreAstCallsSymP(alCons(hd, xalPrePushList(alTail(x), rem)))
			}
		} else if vecp(x) {
			return xalPreAstCallsSymP(xalPrePushVec(x, 0, alLen(x), rem))
		} else {
			return xalPreAstCallsSymP(rem)
		}
	}
}

// Verify a macro-bearing unit has no macro-generating `defmacro` and track `(has-priv . has-sym)` across top-level & `(module ...)` forms.
// local
func xalPreFormsSafeP(forms any, expSet any, inMod bool, hasPriv bool, hasSym bool) struct{ Head bool; Tail struct{ Head bool; Tail bool } } {
	if (!pairp(forms)) {
		return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: (!(alTruthy(hasPriv) && alTruthy(hasSym))), Tail: alCons(hasPriv, hasSym)}
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xalPreFormsSafeP(
				alTail(forms),
				expSet,
				inMod,
				hasPriv,
				alOr(hasSym, func() any { return xalPreAstCallsSymP([]any{f}) }),
			)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") && pairp(alTail(f))) {
				es := xalPreModExpSet(alTail(alTail(f)), map[any]any{})
				sub := xalPreFormsSafeP(alTail(alTail(f)), es, true, nil, nil)
				hp2 := alOr(hasPriv, func() any { return alHead(alTail(sub)) })
				hs2 := alOr(hasSym, func() any { return alTail(alTail(sub)) })
				if ((!alTruthy(alHead(sub))) || (alTruthy(hp2) && alTruthy(hs2))) {
					return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: nil, Tail: alCons(true, true)}
				} else {
					return xalPreFormsSafeP(alTail(forms), expSet, inMod, hp2, hs2)
				}
			} else if alEqual(hn, "defmacro") {
				body := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) { return alTail(alTail(alTail(f))) }; return nil }()
				mn := func() any { if (pairp(alTail(f)) && symbolp(alHead(alTail(f))) && (!(alHead(alTail(f)) == nil))) { return stringDowncase(alStr(alHead(alTail(f)))) }; return "" }()
				isPriv := alAnd(inMod, func() any { return ((!(alEq(expSet, alSym("star")))) && (!(alHas(expSet, mn)))) })
				hp2 := alOr(hasPriv, func() any { return isPriv })
				hs2 := alOr(hasSym, func() any { return xalPreAstCallsSymP([]any{body}) })
				if (alTruthy(xalPreAstHasSymP([]any{body}, "defmacro")) || (alTruthy(hp2) && alTruthy(hs2))) {
					return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: nil, Tail: alCons(true, true)}
				} else {
					return xalPreFormsSafeP(alTail(forms), expSet, inMod, hp2, hs2)
				}
			} else {
				hs2 := alOr(hasSym, func() any { return xalPreAstCallsSymP([]any{f}) })
				if (alTruthy(hasPriv) && alTruthy(hs2)) {
					return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: nil, Tail: alCons(true, true)}
				} else {
					return xalPreFormsSafeP(alTail(forms), expSet, inMod, hasPriv, hs2)
				}
			}
		}
	}
}

// Classify unit source `src` for filtered prelude extraction: returns `(cons safe-p (cons has-priv has-sym))`.
// local
func xalUnitPreSafety(src string) struct{ Head bool; Tail struct{ Head bool; Tail bool } } {
	if alTruthy(xalMayHaveDefmacroP(src)) {
		pr := tryParseLisp(src)
		if alEq(alAt(pr, 0), alSym("ok")) {
			return xalPreFormsSafeP(alAt(pr, 1), alSym("star"), nil, nil, nil)
		} else {
			return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: nil, Tail: alCons(true, true)}
		}
	} else {
		low := stringDowncase(src)
		if ((stringFind(low, "sym", 0) < 0) && (stringFind(low, "parse-lisp", 0) < 0)) {
			return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: true, Tail: alCons(nil, nil)}
		} else {
			pr := tryParseLisp(src)
			if alEq(alAt(pr, 0), alSym("ok")) {
				return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: true, Tail: alCons(nil, xalPreAstCallsSymP(alAt(pr, 1)))}
			} else {
				return struct{ Head bool; Tail struct{ Head bool; Tail bool } }{Head: nil, Tail: alCons(true, true)}
			}
		}
	}
}

// True when any `(name arity)` pair in `types` matches `tok-set`.
// local
func xalPreTypesHitP(ts any, tokSet XalStrset) bool {
	if (!pairp(ts)) {
		return nil
	} else if (pairp(alHead(ts)) &&
		stringp(alHead(alHead(ts))) &&
		alTruthy(func() any {
			nm := stringDowncase(alHead(alHead(ts)))
			return (alHas(tokSet, nm) || alHas(tokSet, alCat("@t:", nm)))
		}())) {
		return true
	} else {
		return xalPreTypesHitP(alTail(ts), tokSet)
	}
}

// True when any module name or exported member in `mods` matches `tok-set`.
// local
func xalPreModsHitP(ms any, tokSet XalStrset) bool {
	if (!pairp(ms)) {
		return nil
	} else {
		e := alHead(ms)
		mnm := func() any { if (pairp(e) && stringp(alHead(e))) { return stringDowncase(alHead(e)) }; return "" }()
		exps := func() any { if (pairp(e) && pairp(alTail(e))) { return alHead(alTail(e)) }; return nil }()
		if (((alLen(mnm) > 0) && alHas(tokSet, mnm)) || alTruthy(xalPreModExpsHitP(mnm, exps, tokSet))) {
			return true
		} else {
			return xalPreModsHitP(alTail(ms), tokSet)
		}
	}
}

// True when any exported symbol name in `exps` (bare or `mnm/exp`) hits `tok-set`.
// local
func xalPreModExpsHitP(mnm string, exps any, tokSet XalStrset) bool {
	if (!pairp(exps)) {
		return nil
	} else if (stringp(alHead(exps)) &&
		alTruthy(func() any {
			nm := stringDowncase(alHead(exps))
			return (alHas(tokSet, nm) ||
				alHas(tokSet, alCat(mnm, "/", nm)) ||
				alHas(tokSet, alCat("@t:", mnm, "/", nm)))
		}())) {
		return true
	} else {
		return xalPreModExpsHitP(mnm, alTail(exps), tokSet)
	}
}

// True when any public definition name in `pdefs` hits `tok-set`.
// local
func xalPrePdefsHitP(pdefs any, tokSet XalStrset) bool {
	if (!pairp(pdefs)) {
		return nil
	} else if (stringp(alHead(pdefs)) && alHas(tokSet, stringDowncase(alHead(pdefs)))) {
		return true
	} else {
		return xalPrePdefsHitP(alTail(pdefs), tokSet)
	}
}

// True when cached `.xpu` record `u` exposes any type, module, or public definition referenced in `tok-set`.
// local
func xalUpreHitsToksP(u any, tokSet XalStrset) bool {
	return (alTruthy(xalPreTypesHitP(nth(1, u), tokSet)) ||
		alTruthy(xalPreModsHitP(nth(2, u), tokSet)) ||
		alTruthy(xalPrePdefsHitP(nth(6, u), tokSet)))
}

// Build index map `idx -> (cons src upre)` and seed initial macro-active unit indices from verified `.xpu` slices.
// local
func xalPreSeedActive(srcs XalStrlist, upres []any, idx int64, umap map[int64]any, rset map[int64]bool, wl XalIntlist) []any {
	if ((srcs == nil) || (upres == nil)) {
		return []any{umap, rset, wl, idx}
	} else {
		s := alHead(srcs)
		u := alHead(upres)
		act := ((!(nth(3, u) == nil)) || pairp(nth(4, u)) || (!(nth(5, u) == nil)) || pairp(nth(7, u)))
		umap1 := alPut(umap, idx, alCons(s, u))
		rset1 := func() any { if alTruthy(act) { return alPut(rset, idx, true) }; return rset }()
		wl1 := func() any { if alTruthy(act) { return alCons(idx, wl) }; return wl }()
		return xalPreSeedActive(alTail(srcs), alTail(upres), alWrap((idx + 1)), umap1, rset1, wl1)
	}
}

// Add exact compiler-computed `ext-refs` from a `need-full = nil` `.xpu` slice into `tok-set`.
// local
func xalPreAddExtRefs(refs any, tokSet XalStrset) XalStrset {
	if (!pairp(refs)) {
		return tokSet
	} else {
		return xalPreAddExtRefs(
			alTail(refs),
			func() any { if stringp(alHead(refs)) { return xalPreAddTok(alHead(refs), tokSet) }; return tokSet }(),
		)
	}
}

// Add every symbol occurring anywhere in AST worklist `stk` (including inside quotes, matching `xa-xao-reach-all-ext` line 996) into `tok-set`.
// local
func xalPreAddAstSyms(stk []any, tokSet XalStrset) XalStrset {
	if (stk == nil) {
		return tokSet
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (symbolp(x) && (!(x == nil))) {
			return xalPreAddAstSyms(rem, xalPreAddTok(alStr(x), tokSet))
		} else if pairp(x) {
			return xalPreAddAstSyms(alCons(alHead(x), alCons(alTail(x), rem)), tokSet)
		} else if vecp(x) {
			return xalPreAddAstSyms(xalPrePushVec(x, 0, alLen(x), rem), tokSet)
		} else {
			return xalPreAddAstSyms(rem, tokSet)
		}
	}
}

// Collect imported module names and all symbols inside every `(defmacro ...)` body (for cross-unit macro chains) into `tok-set`.
// local
func xalPreAddFormImpsMacs(forms any, tokSet XalStrset) XalStrset {
	if (!pairp(forms)) {
		return tokSet
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "import") && symbolp(alHead(alTail(f))) && (!(alHead(alTail(f)) == nil))) {
				return xalPreAddFormImpsMacs(
					alTail(forms),
					alPut(tokSet, stringDowncase(alStr(alHead(alTail(f)))), true),
				)
			} else if alEqual(hn, "module") {
				return xalPreAddFormImpsMacs(alTail(forms), xalPreAddFormImpsMacs(alTail(alTail(f)), tokSet))
			} else if (alEqual(hn, "defmacro") && pairp(alTail(alTail(f)))) {
				return xalPreAddFormImpsMacs(alTail(forms), xalPreAddAstSyms([]any{alTail(alTail(alTail(f)))}, tokSet))
			} else {
				return xalPreAddFormImpsMacs(alTail(forms), tokSet)
			}
		} else {
			return xalPreAddFormImpsMacs(alTail(forms), tokSet)
		}
	}
}

// Collect `(import <mod> ...)` names and `defmacro` body symbols of `s` into `tok-set`.
// local
func xalPreAddSrcImps(s string, tokSet XalStrset) XalStrset {
	pr := tryParseLisp(s)
	if alEq(alAt(pr, 0), alSym("ok")) {
		return xalPreAddFormImpsMacs(alAt(pr, 1), tokSet)
	} else {
		return tokSet
	}
}

// Scan tokens of every unit index in `wl` into `tok-set` and check cross-unit filtered-prelude safety `(has-priv, has-sym)`.
// Units with a complete `.xpu` slice (`need-full = nil`) contribute their exact compiler-computed `ext-refs`
// plus their imported module names instead of blindly scanning quoted datums (e.g. HTML5 tag lists containing `'main`).
// local
func xalPreScanWl(wl XalIntlist, umap map[int64]any, tokSet XalStrset, seedP bool, hasPriv bool, hasSym bool) []any {
	if (wl == nil) {
		return []any{true, tokSet, hasPriv, hasSym}
	} else {
		ent := umap[alHead(wl)]
		s := alHead(ent)
		u := alTail(ent)
		sf := xalUnitPreSafety(s)
		hp2 := alOr(hasPriv, func() any { return alHead(alTail(sf)) })
		hs2 := alOr(hasSym, func() any { return alTail(alTail(sf)) })
		if ((!alTruthy(alHead(sf))) || (alTruthy(hp2) && alTruthy(hs2))) {
			return []any{nil, tokSet, true, true}
		} else {
			ts1 := func() any { if (alTruthy(seedP) && (nth(5, u) == nil)) { return xalPreAddSrcImps(s, xalPreAddExtRefs(nth(7, u), tokSet)) }; return xalPreScanToks(s, xalSkipShebang(s, alLen(s)), alLen(s), tokSet) }()
			return xalPreScanWl(alTail(wl), umap, ts1, seedP, hp2, hs2)
		}
	}
}

// Pull any non-`rset` unit `i..n-1` whose `.xpu` intersects `tok-set` into `rset` and `new-wl`.
// local
func xalPrePullDeps(i int64, n int64, umap map[int64]any, tokSet XalStrset, rset map[int64]bool, newWl XalIntlist) struct{ Head map[int64]bool; Tail XalIntlist } {
	if (i >= n) {
		return struct{ Head map[int64]bool; Tail XalIntlist }{Head: rset, Tail: newWl}
	} else if alHas(rset, i) {
		return xalPrePullDeps(alWrap((i + 1)), n, umap, tokSet, rset, newWl)
	} else {
		u := alTail(umap[i])
		if alTruthy(xalUpreHitsToksP(u, tokSet)) {
			return xalPrePullDeps(alWrap((i + 1)), n, umap, tokSet, alPut(rset, i, true), alCons(i, newWl))
		} else {
			return xalPrePullDeps(alWrap((i + 1)), n, umap, tokSet, rset, newWl)
		}
	}
}

// Compute the exact fixed-point syntactic token closure `rset`, or nil when all units are relevant or a macro-generator/dynamic-sym is present.
// local
func xalPreClosureLoop(wl XalIntlist, n int64, umap map[int64]any, tokSet XalStrset, rset map[int64]bool, seedP bool, hasPriv bool, hasSym bool) any {
	if (wl == nil) {
		if (alLen(rset) < n) {
			return rset
		} else {
			return nil
		}
	} else {
		sc := xalPreScanWl(wl, umap, tokSet, seedP, hasPriv, hasSym)
		if (!(alTruthy(alAt(sc, 0)))) {
			return nil
		} else {
			pr := xalPrePullDeps(0, n, umap, alAt(sc, 1), rset, nil)
			return xalPreClosureLoop(alTail(pr), n, umap, alAt(sc, 1), alHead(pr), nil, alAt(sc, 2), alAt(sc, 3))
		}
	}
}

// Skip one balanced S-expression starting at `(` at index `i`, returning index after matching `)` or -1.
// local
func xalPreSkipBalanced(s string, i int64, n int64, depth int64) int64 {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if alTruthy(xalIsLispWs(c)) {
			return xalPreSkipBalanced(s, bytesSkipWs(s, i), n, depth)
		} else if (c == 59) {
			nl := bytesFindByte(s, alWrap((i + 1)), 10)
			if (nl < 0) {
				return -1
			} else {
				return xalPreSkipBalanced(s, alWrap((nl + 1)), n, depth)
			}
		} else if (c == 34) {
			return xalPreSkipBalanced(s, xalSkipLispStr(s, alWrap((i + 1)), n), n, depth)
		} else if (c == 124) {
			return xalPreSkipBalanced(s, xalSkipBarSym(s, alWrap((i + 1)), n), n, depth)
		} else if (c == 40) {
			return xalPreSkipBalanced(s, alWrap((i + 1)), n, alWrap((depth + 1)))
		} else if (c == 41) {
			if (depth <= 1) {
				return alWrap((i + 1))
			} else {
				return xalPreSkipBalanced(s, alWrap((i + 1)), n, alWrap((depth - 1)))
			}
		} else if ((c == 44) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64)) {
			return xalPreSkipBalanced(s, alWrap((i + 2)), n, depth)
		} else if alTruthy(xalIsLispDelim(c)) {
			return xalPreSkipBalanced(s, alWrap((i + 1)), n, depth)
		} else {
			e, _ := xalScanLispAtom(s, i, n, nil)
			return xalPreSkipBalanced(
				s,
				func() any { if (e > i) { return e }; return alWrap((i + 1)) }(),
				n,
				depth,
			)
		}
	}
}

// Strip leading `(xao-pre-types ...)` and `(xao-pre-mods ...)` forms from `raw-pre`, returning remaining `items0` text or nil on parse issue.
// local
func xalPreStripHdrs(s string, i int64, n int64) any {
	p := bytesSkipWs(s, i)
	if (p >= n) {
		return ""
	} else if (((alWrap((p + 15)) <= n) && alTruthy(stringEqAt(s, p, "(xao-pre-types "))) ||
		((alWrap((p + 14)) <= n) && alTruthy(stringEqAt(s, p, "(xao-pre-mods ")))) {
		end := xalPreSkipBalanced(s, alWrap((p + 1)), n, 1)
		if (end < 0) {
			return nil
		} else {
			return xalPreStripHdrs(s, end, n)
		}
	} else {
		return alSub(s, p, n)
	}
}

// Build filtered source list (`src_k` when `k` is in `rset`, `""` otherwise) and narrow memo key parts.
// local
func xalPreFilterInputs(srcs XalStrlist, shas XalStrlist, idx int64, rset map[int64]bool, fsrcsRev XalStrlist, kpartsRev XalStrlist) struct{ Head XalStrlist; Tail XalStrlist } {
	if (srcs == nil) {
		return struct{ Head XalStrlist; Tail XalStrlist }{Head: reverse(fsrcsRev), Tail: reverse(kpartsRev)}
	} else if alHas(rset, idx) {
		return xalPreFilterInputs(
			alTail(srcs),
			alTail(shas),
			alWrap((idx + 1)),
			rset,
			alCons(alHead(srcs), fsrcsRev),
			alCons(alCat(alStr(idx), ":", alHead(shas)), kpartsRev),
		)
	} else {
		return xalPreFilterInputs(
			alTail(srcs),
			alTail(shas),
			alWrap((idx + 1)),
			rset,
			alCons("", fsrcsRev),
			kpartsRev,
		)
	}
}

// Extract or reuse the filtered macro prelude memo over relevant subset `rset`, then splice full `.xpu` types/mods headers.
// local
// !caps: (!io !fs !exec !actors !try)
func xalPrepareMacroFstatsFiltered(rset map[int64]bool, allTypes []any, allMods []any, userPaths XalStrlist, fstats XalVeclist, srcShas XalStrlist, srcs XalStrlist, compKey string, cacheDir string, compilerBin string, secret string, nw int64, ts string) any {
	fi := xalPreFilterInputs(srcs, srcShas, 0, rset, nil, nil)
	fsrcs := alHead(fi)
	memoPath := xalPathJoin(
		cacheDir,
		alCat("xmq_", xalSha256MultiHex(alCons(compKey, alCons("xmpq2", alCons(alStr(xalListLen(srcs)), alTail(fi))))), ".xmq"),
	)
	memo := xalReadAuthentic(secret, memoPath)
	rawPre, perr := func() any {
	if (!(memo == nil)) {
		return alValues(memo, nil)
	} else {
		pt, err := xalExtractMacroPrelude(fsrcs, compilerBin, cacheDir, ts)
		if alTruthy(err) {
			return alValues(nil, err)
		} else {
			mw := xaTry(
				func() any {
					return xalAtomicWriteAuthTs(secret, pt, memoPath, 420, "xmq", ts)
				},
			)
			if (alEq(alAt(mw, 0), alSym("ok")) && alTruthy(alAt(mw, 1))) {
				_ = nil
			} else {
				xalCleanupAtomicTmps(memoPath, "xmq", ts)
			}
			return alValues(pt, nil)
		}
	}
}()
	if alTruthy(perr) {
		return alValues(nil, nil, "", map[any]any{}, map[any]any{}, perr)
	} else if (alLen(rawPre) == 0) {
		return xalMacroFstatsFromPrelude(
			"",
			userPaths,
			fstats,
			srcShas,
			srcs,
			compKey,
			cacheDir,
			compilerBin,
			secret,
			nw,
			ts,
		)
	} else {
		itemsTxt := xalPreStripHdrs(rawPre, 0, alLen(rawPre))
		if (itemsTxt == nil) {
			return xalPrepareMacroFstatsFull(
				userPaths,
				fstats,
				srcShas,
				srcs,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				nw,
				ts,
			)
		} else if (alLen(itemsTxt) == 0) {
			return xalMacroFstatsFromPrelude(
				"",
				userPaths,
				fstats,
				srcShas,
				srcs,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				nw,
				ts,
			)
		} else {
			tHdr := func() any { if (allTypes == nil) { return "" }; return alCat(formatSexp([]any{alSym("xao-pre-types"), allTypes}), "\n") }()
			mHdr := func() any { if (allMods == nil) { return "" }; return alCat(formatSexp([]any{alSym("xao-pre-mods"), allMods}), "\n") }()
			preTxt := bytesConcat([]any{tHdr, mHdr, itemsTxt})
			return xalMacroFstatsFromPrelude(
				preTxt,
				userPaths,
				fstats,
				srcShas,
				srcs,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				nw,
				ts,
			)
		}
	}
}

// When any manifest file has a defmacro, build or assemble the prelude from cached per-unit slices (falling back to
// filtered or whole-manifest extraction only when exported macros reference manifest-defined helpers/overrides or macro generators)
// and expand affected units in parallel (.xme).
// !caps: (!io !fs !exec !actors !try)
func xalPrepareMacroFstatsWith(userPaths any, fstats any, srcMap any, compKey any, cacheDir any, compilerBin any, secret any, nw any) any {
	hasMac, herr := xalAnyHasDefmacroLoopWith(fstats, srcMap)
	if alTruthy(herr) {
		return alValues(nil, nil, nil, "", map[any]any{}, map[any]any{}, herr)
	} else if (hasMac == nil) {
		return alValues(userPaths, fstats, srcMap, "", map[any]any{}, map[any]any{}, nil)
	} else {
		srcShas, srcs, cerr := xalPackageUnitSrcsLoopWith(fstats, srcMap, nil, nil)
		if alTruthy(cerr) {
			return alValues(nil, nil, nil, "", map[any]any{}, map[any]any{}, cerr)
		} else {
			ts := alStr(sysTimeNs())
			ujobs, uentries := xalUpreCollectLoop(
	fstats,
	srcShas,
	srcs,
	compKey,
	cacheDir,
	compilerBin,
	secret,
	map[any]any{},
	nil,
	nil,
)
			uerr := xalRunCompileJobs(ujobs, nw)
			if (alTruthy(uerr) && alEqual(uerr, "__xal_upre_unsupported__")) {
				effP, effF, preTxt, xmeM, xmeI, err := xalPrepareMacroFstatsFull(
	userPaths,
	fstats,
	srcShas,
	srcs,
	compKey,
	cacheDir,
	compilerBin,
	secret,
	nw,
	ts,
)
				return alValues(effP, effF, func() any { if (alLen(preTxt) == 0) { return srcMap }; return nil }(), preTxt, xmeM, xmeI, err)
			} else if alTruthy(uerr) {
				return alValues(nil, nil, nil, "", map[any]any{}, map[any]any{}, uerr)
			} else {
				ust, preTxt, merr, uinfo := xalUpreLoadMergeEx(
	uentries,
	secret,
	map[any]any{},
	map[any]any{},
	nil,
	map[any]any{},
	nil,
	map[any]any{},
	map[any]any{},
	nil,
	nil,
	nil,
)
				if alTruthy(merr) {
					return alValues(nil, nil, nil, "", map[any]any{}, map[any]any{}, merr)
				} else if alEq(ust, alSym("empty")) {
					return alValues(userPaths, fstats, srcMap, "", map[any]any{}, map[any]any{}, nil)
				} else if (alEq(ust, alSym("ok")) || alEq(ust, alSym("priv-only"))) {
					effP, effF, pt, xmeM, xmeI, err := xalMacroFstatsFromPrelude(
	preTxt,
	userPaths,
	fstats,
	srcShas,
	srcs,
	compKey,
	cacheDir,
	compilerBin,
	secret,
	nw,
	ts,
)
					return alValues(effP, effF, nil, pt, xmeM, xmeI, err)
				} else {
					seed := func() any { if alTruthy(uinfo) { return xalPreSeedActive(srcs, alAt(uinfo, 0), 0, map[any]any{}, map[any]any{}, nil) }; return nil }()
					rset := func() any {
						if alTruthy(seed) {
							return xalPreClosureLoop(
								alAt(seed, 2),
								alAt(seed, 3),
								alAt(seed, 0),
								map[any]any{},
								alAt(seed, 1),
								true,
								nil,
								nil,
							)
						} else {
							return nil
						}
					}()
					effP, effF, pt, xmeM, xmeI, err := func() any {
	if alTruthy(rset) {
		return xalPrepareMacroFstatsFiltered(
			rset,
			alAt(uinfo, 1),
			alAt(uinfo, 2),
			userPaths,
			fstats,
			srcShas,
			srcs,
			compKey,
			cacheDir,
			compilerBin,
			secret,
			nw,
			ts,
		)
	} else {
		return xalPrepareMacroFstatsFull(
			userPaths,
			fstats,
			srcShas,
			srcs,
			compKey,
			cacheDir,
			compilerBin,
			secret,
			nw,
			ts,
		)
	}
}()
					return alValues(effP, effF, func() any { if (alLen(pt) == 0) { return srcMap }; return nil }(), pt, xmeM, xmeI, err)
				}
			}
		}
	}
}

// Path of the authenticated memo of the macro prelude extracted from one exact ordered list of unit sources: the
// extraction is a pure function of the compiler and those sources, so a plan miss over unchanged sources (warm objects)
// skips re-parsing every unit in a compiler process.
func xalPreludeMemoPath(cacheDir string, compKey string, srcShas XalStrlist) string {
	return xalPathJoin(
		cacheDir,
		alCat("xmq_", xalSha256MultiHex(alCons(compKey, alCons("xmpq1", srcShas))), ".xmq"),
	)
}

// Package the unit sources (one quoted string per unit, in manifest order) as the macro-prelude extractor's input.
func xalPackageAllSrc(srcs XalStrlist, acc XalStrlist) string {
	if (srcs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalPackageAllSrc(alTail(srcs), alCons("\n", alCons(formatSexp(alHead(srcs)), acc)))
	}
}

// Run the compiler's whole-manifest macro-prelude extraction over the packaged unit sources, returning
// (values prelude-text nil) or (values nil error).
// !caps: (!fs !exec !try)
func xalExtractMacroPrelude(srcs XalStrlist, compilerBin string, cacheDir string, ts string) (any, any) {
	allTmp := xalPathJoin(cacheDir, alCat(".tmp_mall_", ts, ".aln"))
	preTmp := xalPathJoin(cacheDir, alCat(".tmp_mpre_out_", ts, ".aln"))
	wr := xaTry(
		func() any {
			return bytesWriteFile(xalPackageAllSrc(srcs, nil), allTmp, 420)
		},
	)
	if (!(alEq(alAt(wr, 0), alSym("ok")))) {
		sysUnlink(allTmp)
		return nil, alCat("Failed writing macro prelude input: ", alAt(wr, 1))
	} else {
		res := sysExec(
			[]any{
				compilerBin,
				"--call",
				"xa-xao-macro-prelude-srcs",
				"--aln-file-arg",
				allTmp,
				"--format-program",
				"--out",
				preTmp,
			},
			"",
		)
		rc := alHead(res)
		sysUnlink(allTmp)
		if (!(rc == 0)) {
			sysUnlink(preTmp)
			return nil, bytesConcat(
				[]any{
					"Compiler failed extracting manifest macro prelude (rc=",
					alStr(rc),
					"):\nstdout: ",
					xalTailStr(alHead(alTail(res)), 800),
					"\nstderr: ",
					xalTailStr(nth(2, res), 800),
				},
			)
		} else {
			st := sysStat(preTmp)
			if ((st == nil) || (alHead(st) < 0)) {
				sysUnlink(preTmp)
				return nil, "Compiler produced no macro prelude output"
			} else {
				rd := func() any {
					if (alHead(st) == 0) {
						return []any{alSym("ok"), ""}
					} else {
						return xaTry(
							func() any {
								return readFile(preTmp)
							},
						)
					}
				}()
				sysUnlink(preTmp)
				if (!(alEq(alAt(rd, 0), alSym("ok")))) {
					return nil, alCat("Failed reading macro prelude output: ", alAt(rd, 1))
				} else if (!(alEq(alAt(tryParseLisp(alAt(rd, 1)), 0), alSym("ok")))) {
					return nil, "Compiler produced malformed manifest macro prelude"
				} else {
					return alAt(rd, 1), nil
				}
			}
		}
	}
}

// Cache the extracted prelude (.xmp) and expand only the units that use its macros (.xme), in parallel, using narrow per-unit keys.
// !caps: (!io !fs !exec !actors !try)
func xalMacroFstatsFromPrelude(preTxt string, userPaths XalStrlist, fstats XalVeclist, srcShas XalStrlist, srcs XalStrlist, compKey string, cacheDir string, compilerBin string, secret string, nw int64, ts string) (any, any, any, any, any, any) {
	if (alLen(preTxt) == 0) {
		return userPaths, fstats, "", map[any]any{}, map[any]any{}, nil
	} else {
		preSha := xalSha256MultiHex([]any{compKey, "xmac2", preTxt})
		prePath := xalPathJoin(cacheDir, alCat("xmp_", preSha, ".xmp"))
		existingPre := xalReadAuthentic(secret, prePath)
		preRes := func() any {
			if ((!(existingPre == nil)) && alEqual(existingPre, preTxt)) {
				return []any{alSym("ok"), true}
			} else {
				return xaTry(
					func() any {
						return xalAtomicWriteAuthTs(secret, preTxt, prePath, 420, "xmp", ts)
					},
				)
			}
		}()
		if (!(alEq(alAt(preRes, 0), alSym("ok")))) {
			xalCleanupAtomicTmps(prePath, "xmp", ts)
			return nil, nil, "", map[any]any{}, map[any]any{}, alCat("Failed writing macro prelude cache: ", prePath, " (", alAt(preRes, 1), ")")
		} else if (!(alTruthy(alAt(preRes, 1)))) {
			return nil, nil, "", map[any]any{}, map[any]any{}, alCat("Failed writing macro prelude cache: ", prePath)
		} else {
			pmset := xalPreludeMacroNames(preTxt)
			preParts := xalSplitPrelude(preTxt, preSha)
			hinfo := xalPreHdrInfo(preTxt)
			hdrCtx := func() any {
				if (hinfo == nil) {
					return nil
				} else {
					htxt := alAt(hinfo, 0)
					hsha := xalSha256MultiHex([]any{compKey, "xmac2", htxt})
					hpath := xalPathJoin(cacheDir, alCat("xmp_", hsha, ".xmp"))
					return []any{hpath, hsha, alAt(hinfo, 1), htxt}
				}
			}()
			jobs, entries, needHdr := xalXmeCollectLoopEx(
	fstats,
	srcShas,
	srcs,
	pmset,
	prePath,
	preSha,
	preParts,
	hdrCtx,
	compKey,
	cacheDir,
	compilerBin,
	secret,
	map[any]any{},
	nil,
	nil,
	nil,
)
			hres := func() any {
				if (alTruthy(needHdr) && (!(hdrCtx == nil))) {
					hpath := alAt(hdrCtx, 0)
					htxt := alAt(hdrCtx, 3)
					exH := xalReadAuthentic(secret, hpath)
					if ((!(exH == nil)) && alEqual(exH, htxt)) {
						return []any{alSym("ok"), true}
					} else {
						return xaTry(
							func() any {
								return xalAtomicWriteAuthTs(secret, htxt, hpath, 420, "xmh", ts)
							},
						)
					}
				} else {
					return []any{alSym("ok"), true}
				}
			}()
			if ((!(alEq(alAt(hres, 0), alSym("ok")))) || (!(alTruthy(alAt(hres, 1))))) {
				if alTruthy(hdrCtx) {
					xalCleanupAtomicTmps(alAt(hdrCtx, 0), "xmh", ts)
				}
				return nil, nil, "", map[any]any{}, map[any]any{}, "Failed writing header-only macro prelude cache"
			} else {
				jerr := xalRunCompileJobs(jobs, nw)
				if alTruthy(jerr) {
					return nil, nil, "", map[any]any{}, map[any]any{}, jerr
				} else {
					effPaths, effFstats, xmeM, xmeI, lerr := xalXmeLoadFstats(entries, secret, 0, nil, nil, map[any]any{}, map[any]any{})
					if alTruthy(lerr) {
						return nil, nil, "", map[any]any{}, map[any]any{}, lerr
					} else {
						return effPaths, effFstats, preTxt, xmeM, xmeI, nil
					}
				}
			}
		}
	}
}

// Fallback whole-manifest prelude extraction (used only when a unit has cross-unit macro helpers/generators).
// !caps: (!io !fs !exec !actors !try)
func xalPrepareMacroFstatsFull(userPaths XalStrlist, fstats XalVeclist, srcShas XalStrlist, srcs XalStrlist, compKey string, cacheDir string, compilerBin string, secret string, nw int64, ts string) (any, any, any, any, any, any) {
	memoPath := xalPreludeMemoPath(cacheDir, compKey, srcShas)
	memo := xalReadAuthentic(secret, memoPath)
	if (!(memo == nil)) {
		return xalMacroFstatsFromPrelude(
			memo,
			userPaths,
			fstats,
			srcShas,
			srcs,
			compKey,
			cacheDir,
			compilerBin,
			secret,
			nw,
			ts,
		)
	} else {
		preTxt, perr := xalExtractMacroPrelude(srcs, compilerBin, cacheDir, ts)
		if alTruthy(perr) {
			return nil, nil, "", map[any]any{}, map[any]any{}, perr
		} else {
			mw := xaTry(
				func() any {
					return xalAtomicWriteAuthTs(secret, preTxt, memoPath, 420, "xmq", ts)
				},
			)
			if (alEq(alAt(mw, 0), alSym("ok")) && alTruthy(alAt(mw, 1))) {
				_ = nil
			} else {
				xalCleanupAtomicTmps(memoPath, "xmq", ts)
			}
			return xalMacroFstatsFromPrelude(
				preTxt,
				userPaths,
				fstats,
				srcShas,
				srcs,
				compKey,
				cacheDir,
				compilerBin,
				secret,
				nw,
				ts,
			)
		}
	}
}

// When any manifest file has a defmacro, extract (or reuse per-unit slices) shared macro prelude (.xmp) and expand only
// affected units in parallel (.xme).
// !caps: (!io !fs !exec !actors !try)
func xalPrepareMacroFstats(userPaths XalStrlist, fstats XalVeclist, compKey string, cacheDir string, compilerBin string, secret string, nw int64) (any, any, any, any, any, any) {
	effP, effF, _, preTxt, xmeM, xmeI, err := xalPrepareMacroFstatsWith(userPaths, fstats, nil, compKey, cacheDir, compilerBin, secret, nw)
	return effP, effF, preTxt, xmeM, xmeI, err
}

// Compute each unit's obj-id, externs + XIF1 slice, and content cache key, keeping authenticated hit .xao2 bytes in raws-map and queuing parallel 'user' compile jobs for misses.
// !caps: (!fs-ro !try)
func xalPlanUserObjs(origPaths any, paths any, hashes any, sizes any, sums any, idx any, compilerBin any, compilerKey any, cacheDir any, secret any, gmap any, umap any, cmap any, modSigMap any, globalDeclsH16 any, ictx any, tgtTag any, usedIds any, x2pathsRev any, jobsRev any, uhits any, umisses any, rawsMap any) any {
	if (paths == nil) {
		return []any{reverse(x2pathsRev), reverse(jobsRev), uhits, umisses, rawsMap}
	} else {
		origPath := alHead(origPaths)
		srcPath := alHead(paths)
		srcH16 := alHead(hashes)
		srcSz := alHead(sizes)
		sum := alHead(sums)
		baseId := alCat("o", xalHash8(origPath), "_")
		objId := func() any { if alHas(usedIds, baseId) { return alCat(baseId, alStr(idx), "_") }; return baseId }()
		nused := alPut(usedIds, objId, true)
		cbin := alAt(sum, 5)
		pbin := alAt(sum, 10)
		ibin := alAt(sum, 6)
		xms := xalXifModsFor(idx, cbin, pbin, ibin, ictx)
		xcbin := func() any { if (alLen(alAt(xms, 2)) == 0) { return cbin }; return alCat(cbin, alAt(xms, 2)) }()
		extsRaw := func() any {
			if (alLen(ibin) == 0) {
				return xalCollectExternsBin(xcbin, 0, alLen(xcbin), gmap, umap, cmap, nil)
			} else {
				selfSigs := xalCollectTbinSet(alAt(sum, 4), 0, alLen(alAt(sum, 4)), map[any]any{})
				var em0 XalUniqanymap = xalCollectExternsMap(xcbin, 0, alLen(xcbin), gmap, umap, cmap, map[any]any{})
				em1 := xalCollectImportExterns(ibin, 0, alLen(ibin), modSigMap, selfSigs, em0)
				return xalMapToAlist(mapKeys(em1), em1, nil)
			}
		}()
		selfrec := alGet(alAt(ictx, 0), idx)
		exts := xalSortByCarStr(
			xalXifDropSelf(
				xalTgenAddExterns(extsRaw, alAt(xms, 3)),
				xalXifSelfNames(alAt(selfrec, 2), map[any]any{}),
				nil,
			),
		)
		extBytes := alCat(xalFormatExterns(exts), xalXifItemsWithPins(xalXifTextOf(xms, xcbin, ictx), xalXifPinFor(ictx, idx)))
		keyParts := func() any { if (alLen(globalDeclsH16) == 0) { return []any{compilerKey, "xif5", objId, srcH16, extBytes} }; return []any{compilerKey, "xif5", objId, srcH16, extBytes, globalDeclsH16} }()
		key16 := xalHash16Multi(keyParts)
		rawStem := xalStripExt(xalPathBasename(origPath))
		stem := xalSafeStem(rawStem, alCat("eng", alStr(idx)))
		x2path := xalPathJoin(cacheDir, alCat(stem, "_", key16, ".xao2"))
		rawHit := xalReadAuthentic(secret, x2path)
		if alTruthy(rawHit) {
			return xalPlanUserObjs(
				alTail(origPaths),
				alTail(paths),
				alTail(hashes),
				alTail(sizes),
				alTail(sums),
				alWrap((idx + 1)),
				compilerBin,
				compilerKey,
				cacheDir,
				secret,
				gmap,
				umap,
				cmap,
				modSigMap,
				globalDeclsH16,
				ictx,
				tgtTag,
				nused,
				alCons(x2path, x2pathsRev),
				jobsRev,
				alWrap((uhits + 1)),
				umisses,
				alPut(rawsMap, x2path, rawHit),
			)
		} else {
			tcMode := func() any { if pairp(tgtTag) { return alTail(tgtTag) }; return "" }()
			realTgt := func() any { if pairp(tgtTag) { return alHead(tgtTag) }; return tgtTag }()
			job := []any{
				alSym("user"),
				compilerBin,
				srcPath,
				objId,
				[]any{stem, extBytes, cacheDir, idx, srcH16, origPath, realTgt, tcMode},
				x2path,
				srcSz,
				secret,
			}
			return xalPlanUserObjs(
				alTail(origPaths),
				alTail(paths),
				alTail(hashes),
				alTail(sizes),
				alTail(sums),
				alWrap((idx + 1)),
				compilerBin,
				compilerKey,
				cacheDir,
				secret,
				gmap,
				umap,
				cmap,
				modSigMap,
				globalDeclsH16,
				ictx,
				tgtTag,
				nused,
				alCons(x2path, x2pathsRev),
				alCons(job, jobsRev),
				uhits,
				alWrap((umisses + 1)),
				rawsMap,
			)
		}
	}
}

// Plan all manifest user .xao2 objects using merged signatures, module index, global decl hash, and XIF1 context, returning hit raw bytes in raws-map.
// !caps: (!fs-ro !try)
func xalPlanAllObjs(origPaths any, paths any, hashes any, sizes any, sums any, cfg any, rawsMap any) (any, any, any, any, any) {
	gmap := alAt(cfg, 3)
	umap := alAt(cfg, 4)
	cmap := alAt(cfg, 5)
	tgtTag := alVecGetOr(cfg, 8, nil)
	modSigMap := xalBuildModSigMap(sums, gmap, umap, cmap)
	gdecls := xalCollectGlobalDeclsH16(sums, nil, nil)
	r := xalPlanUserObjs(
		origPaths,
		paths,
		hashes,
		sizes,
		sums,
		0,
		alAt(cfg, 0),
		alAt(cfg, 1),
		alAt(cfg, 2),
		alAt(cfg, 6),
		gmap,
		umap,
		cmap,
		modSigMap,
		gdecls,
		alAt(cfg, 7),
		tgtTag,
		map[any]any{},
		nil,
		nil,
		0,
		0,
		rawsMap,
	)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

// Convert nanoseconds to rounded tenths of a millisecond for build timing summaries.
func xalNsToMs10(ns int64) int64 {
	return alWrap(alDiv(alWrap((ns + 50000)), 100000))
}

// Format tenths of a millisecond as '<whole>.<frac>'.
func xalFmtMs10(ms10 int64) string {
	return alCat(alStr(alWrap(alDiv(ms10, 10))), ".", alStr(alMod(ms10, 10)))
}

// Clean up an unused preflight staging directory when a build aborts before ELF publication.
// !caps: !exec
func xalCleanupStageInfo(stageInfo any) any {
	if (alTruthy(stageInfo) && alEq(alAt(stageInfo, 0), alSym("stage"))) {
		return xalRmEmptyStage(alAt(stageInfo, 1))
	} else {
		return nil
	}
}

// Abort a build: drop the preflight staging dir (if any) and return `(values nil err)`.
// local
// !caps: !exec
func xalFailStaged(stageInfo any, err any) (any, any) {
	xalCleanupStageInfo(stageInfo)
	return nil, err
}

// Shared load+link tail for both plan-hit fast path and full incremental build path
// !caps: (!io !fs !exec !actors !try)
func xalFinishBuildStaged(allX2s any, verifiedRaws any, rawsMap any, meta any, tTot0 any, scanNs any, compNs any, stageInfo any) (any, any) {
	outElf := alAt(meta, 0)
	manifestPath := alAt(meta, 1)
	compilerBin := alAt(meta, 2)
	cacheDir := alAt(meta, 3)
	nUser := alAt(meta, 4)
	includeStdlib := alAt(meta, 5)
	hits := alAt(meta, 6)
	missesTot := alAt(meta, 7)
	uhits := alAt(meta, 8)
	umisses := alAt(meta, 9)
	rtHit := alAt(meta, 10)
	stdHit := alAt(meta, 11)
	nw := alAt(meta, 12)
	bssSize := alAt(meta, 13)
	tLoad0 := sysTimeNs()
	effStage := func() any { if (alTruthy(stageInfo) && alEq(alAt(stageInfo, 0), alSym("priv"))) { return []any{alSym("priv"), alAt(stageInfo, 1), alStr(sysTimeNs())} }; return stageInfo }()
	loaded, lerr := xalLoadXao2SeqMap(alAt(meta, 14), allX2s, verifiedRaws, rawsMap, nil)
	if alTruthy(lerr) {
		return xalFailStaged(stageInfo, lerr)
	} else {
		rtObj := alPut(alHead(loaded), 2, true)
		allObjs := alCons(rtObj, alTail(loaded))
		loadNs := alWrap((sysTimeNs() - tLoad0))
		tLink0 := sysTimeNs()
		lstats, lkerr := xalLinkXaoObjectsStaged(allObjs, outElf, bssSize, nw, effStage)
		if alTruthy(lkerr) {
			return xalFailStaged(stageInfo, lkerr)
		} else {
			linkNs := alWrap((sysTimeNs() - tLink0))
			totNs := alWrap((sysTimeNs() - tTot0))
			return []any{
				outElf,
				manifestPath,
				compilerBin,
				cacheDir,
				xalListLen(allObjs),
				nUser,
				includeStdlib,
				hits,
				missesTot,
				uhits,
				umisses,
				rtHit,
				stdHit,
				xalNsToMs10(scanNs),
				xalNsToMs10(compNs),
				xalNsToMs10(loadNs),
				xalNsToMs10(linkNs),
				xalNsToMs10(totNs),
				alAt(lstats, 1),
				alAt(lstats, 2),
				alAt(lstats, 3),
				alAt(lstats, 5),
				alAt(lstats, 6),
				alAt(lstats, 7),
				alAt(lstats, 8),
			}, nil
		}
	}
}

// Main incremental build entry: returns (values stats-vec err-or-nil)
// Reap temp files orphaned by a killed link: ONLY regular, user-owned, non-symlink files named
// `.tmp_*` directly inside the validated cache dir and older than ALIEN_XAO_TMP_AGE_MIN minutes
// (default 60; a non-numeric value falls back to 60). Live links keep their temps younger than that.
func xalReapStaleTmpsScript() string {
	return alCat("age=${ALIEN_XAO_TMP_AGE_MIN:-60}; case \"$age\" in ''|*[!0-9]*) age=60;; esac; ", "if xp_bsd; then (cd -P -- \"$directory\" && /usr/bin/find . ! -name . -prune -type f -user \"$me\" ", "-name '.tmp_*' -mmin \"+$age\" -exec /bin/rm -f -- {} +) 2>/dev/null || true; else ", "/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" ", "-name '.tmp_*' -mmin \"+$age\" -delete 2>/dev/null || true; fi; ")
}

// Remove cache files of the pre-SHA-256 formats (exact names this tool used to generate, never produced by
// the current formats): `_sigs_v1..v5.bin`, `_plan_v1.bin`, `<stem>_<16 hex>.xao2` (current objects carry a 64-hex
// key, so the last `_` is followed by 64 hex digits and cannot match), `xif_<16 hex>.xif`, `xme_<16 hex>.xme`.
// Every file this tool ever wrote carries an HMAC sidecar `<file>.mac`, so a name match alone is not enough: an
// old-format file is removed ONLY together with its regular, user-owned, non-symlink sidecar (look-alike user files
// without a sidecar stay), and an old-format sidecar whose data file is gone is removed as an orphan.
// Regular, user-owned, non-symlink files directly inside the validated cache dir only.
func xalReapOldFormatScript() string {
	return alCat("(if xp_bsd; then cd -P -- \"$directory\" || exit 1; set -- -E . ! -name . -prune -type f -user \"$me\"; else ", "set -- \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" -regextype posix-extended; fi; ", "/usr/bin/find \"$@\" -regex '.*/(_sigs_v[1-5][.]bin|_plan_v1[.]bin|[^/]+_[0-9a-f]{16}[.]xao2|xif_[0-9a-f]{16}[.]xif|xme_[0-9a-f]{16}[.]xme)([.]mac)?' ", "-exec /bin/sh -c 'for f; do case \"$f\" in ", "*.mac) d=${f%.mac}; if [ ! -e \"$d\" ] && [ ! -L \"$d\" ]; then /bin/rm -f -- \"$f\"; fi;; ", "*) m=\"$f.mac\"; if [ -f \"$m\" ] && [ ! -L \"$m\" ] && [ -O \"$m\" ]; then /bin/rm -f -- \"$f\" \"$m\"; fi;; ", "esac; done' _ {} +) 2>/dev/null || true; ")
}

// Return true if string `s` contains `rem` consecutive lowercase hex bytes starting at `i`.
func xalHexRunP(s any, i any, rem any) any {
	if (rem <= 0) {
		return true
	} else {
		b := alAt(s, i)
		if (((b >= 48) && (b <= 57)) || ((b >= 97) && (b <= 102))) {
			return xalHexRunP(s, alWrap((i + 1)), alWrap((rem - 1)))
		} else {
			return nil
		}
	}
}

// Return true if `s` has `_<16 lowercase hex>` immediately before `end` (matching legacy 16-hex cache keys, not 64-hex SHA-256 keys).
func xalLegacyHex16BeforeP(s any, end any) any {
	return alAnd(
		(end >= 18),
		func() any {
			return alAnd(
				(alAt(s, alWrap((end - 17))) == 95),
				func() any {
					return xalHexRunP(s, alWrap((end - 16)), 16)
				},
			)
		},
	)
}

// Test whether a filename matches a pre-SHA-256 legacy cache file (_sigs_v1..5, _plan_v1, or _<16 hex>.{xao2,xif,xme}[.mac]).
func xalMayBeLegacyEntryP(name any) any {
	n := alLen(name)
	if ((n >= 12) &&
		alTruthy(stringEqAt(name, 0, "_sigs_v")) &&
		(alAt(name, 7) >= 49) &&
		(alAt(name, 7) <= 53)) {
		return true
	} else if ((n >= 12) && alTruthy(stringEqAt(name, 0, "_plan_v1.bin"))) {
		return true
	} else if ((n >= 23) && alTruthy(stringEqAt(name, alWrap((n - 5)), ".xao2"))) {
		return xalLegacyHex16BeforeP(name, alWrap((n - 5)))
	} else if ((n >= 27) && alTruthy(stringEqAt(name, alWrap((n - 9)), ".xao2.mac"))) {
		return xalLegacyHex16BeforeP(name, alWrap((n - 9)))
	} else if ((n >= 22) && alTruthy(stringEqAt(name, alWrap((n - 4)), ".xif"))) {
		return xalLegacyHex16BeforeP(name, alWrap((n - 4)))
	} else if ((n >= 26) && alTruthy(stringEqAt(name, alWrap((n - 8)), ".xif.mac"))) {
		return xalLegacyHex16BeforeP(name, alWrap((n - 8)))
	} else if ((n >= 22) && alTruthy(stringEqAt(name, alWrap((n - 4)), ".xme"))) {
		return xalLegacyHex16BeforeP(name, alWrap((n - 4)))
	} else if ((n >= 26) && alTruthy(stringEqAt(name, alWrap((n - 8)), ".xme.mac"))) {
		return xalLegacyHex16BeforeP(name, alWrap((n - 8)))
	} else {
		return nil
	}
}

// Scan sys-readdir entries of a cache directory to decide whether stale-.tmp_ or legacy-format reaping is needed.
func xalScanReapNeedsLoop(ents any, needTmp any, needOld any) (any, any) {
	if ((ents == nil) || (alTruthy(needTmp) && alTruthy(needOld))) {
		return needTmp, needOld
	} else {
		nm := alHead(ents)
		nt := alOr(
			needTmp,
			func() any {
				return alAnd((alLen(nm) >= 5), func() any { return stringEqAt(nm, 0, ".tmp_") })
			},
		)
		no := alOr(needOld, func() any { return xalMayBeLegacyEntryP(nm) })
		return xalScanReapNeedsLoop(alTail(ents), nt, no)
	}
}

// Inspect a directory natively with sys-readdir to skip unnecessary reap find subprocesses on clean caches.
// !caps: (!fs-ro !try)
func xalCacheReapNeeds(dir any) (any, any) {
	rd := xaTry(
		func() any {
			return sysReaddir(dir)
		},
	)
	if alEq(alAt(rd, 0), alSym("ok")) {
		return xalScanReapNeedsLoop(alAt(rd, 1), nil, nil)
	} else {
		return true, true
	}
}

// POSIX shell snippet verifying every direct child of $directory is a regular, user-owned, non-group/world-writable, nlink==1 file
// using one batched stat call (<=200 entries) with automatic /usr/bin/find fallback for large directories or concurrent races.
func xalCheckCacheEntriesScript() any {
	return alCat("_ce_find() { if xp_bsd; then for _ce in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do ", "[ -e \"$_ce\" ] || [ -L \"$_ce\" ] || continue; _cs=$(st '%u %a %h %F' \"$_ce\") || return 1; _ce_check || return 1; done; return 0; fi; ", "bad=$(/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 \\( ! -type f -o ! -uid \"$me\" -o -perm /022 -o -links +1 \\) -print -quit); [ -z \"$bad\" ]; }; ", "_ce_check() ( _nl=$(printf '\\n_'); _nl=${_nl%_}; ", "set -f; IFS=$_nl; for _ln in $_cs; do ", "_eu=${_ln%% *}; _r=${_ln#* }; _ea=${_r%% *}; _r=${_r#* }; _eh=${_r%% *}; _ef=${_r#* }; ", "[ \"$_eu\" = \"$me\" ] && [ $((0$_ea & 022)) -eq 0 ] && [ \"$_eh\" = 1 ] && ", "{ [ \"$_ef\" = 'regular file' ] || [ \"$_ef\" = 'regular empty file' ]; } || exit 1; ", "done; ); ", "set --; _cnt=0; _over=0; for _e in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do ", "[ -e \"$_e\" ] || [ -L \"$_e\" ] || continue; _cnt=$((_cnt+1)); if [ \"$_cnt\" -gt 200 ]; then _over=1; break; fi; ", "set -- \"$@\" \"$_e\"; done; if [ \"$_over\" -eq 1 ]; then _ce_find; elif [ $# -gt 0 ]; then ", "if _cs=$(st '%u %a %h %F' \"$@\" 2>/dev/null); then _ce_check; else _ce_find; fi; fi; ")
}

// Tail-recursively scan a string for disallowed ASCII control bytes (NUL..US or DEL).
func xalHasBadCtrlLoop(s any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if ((alAt(s, i) < 32) || (alAt(s, i) == 127)) {
		return true
	} else {
		return xalHasBadCtrlLoop(s, alWrap((i + 1)), n)
	}
}

// Return true if a path contains unsafe ASCII control bytes.
func xalHasBadCtrlP(s any) any {
	if (s == nil) {
		return nil
	} else {
		return xalHasBadCtrlLoop(s, 0, alLen(s))
	}
}

// Check whether a path is non-empty and begins with '/'.
func xalAbsPathP(p any) any {
	return ((!(p == nil)) && (alLen(p) > 0) && (alAt(p, 0) == 47))
}

// Check whether a path segment list contains "." or ".." dot segments.
func xalHasDotSegP(segs any) any {
	if (segs == nil) {
		return nil
	} else if (alEqual(alHead(segs), ".") || alEqual(alHead(segs), "..")) {
		return true
	} else {
		return xalHasDotSegP(alTail(segs))
	}
}

// Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK); an entry that cannot be probed
// (EACCES, ENOTDIR, ELOOP) counts as one, so prefix walks over user-supplied cache paths fail closed.
// !caps: (!fs-ro !try)
func xalLstatSymlinkP(p any) any {
	st := xalLstatOrErr(p)
	return (alEq(st, alSym("err")) || ((!(st == nil)) && ((nth(2, st) & 61440) == 40960)))
}

// Check via sys-stat whether a path exists and resolves to a directory.
// !caps: (!fs-ro !try)
func xalDirP(p any) any {
	st := xalStatQuiet(p)
	return ((!(st == nil)) && (!(nth(3, st) == nil)))
}

// Compare needle bytes against haystack starting at byte offset pos.
func xalMatchAtLoop(hay any, pos any, needle any, j any, nlen any) any {
	if (j >= nlen) {
		return true
	} else if (alAt(hay, alWrap((pos + j))) == alAt(needle, j)) {
		return xalMatchAtLoop(hay, pos, needle, alWrap((j + 1)), nlen)
	} else {
		return nil
	}
}

// Scan NUL-delimited KEY=VAL entries in /proc/self/environ for an exact variable name match.
func xalProcEnvFindLoop(buf any, pos any, n any, name any, nlen any) any {
	if (pos >= n) {
		return nil
	} else {
		nul := bytesFindByte(buf, pos, 0)
		end := func() any { if (nul < 0) { return n }; return nul }()
		elen := alWrap((end - pos))
		if ((elen > nlen) &&
			(alAt(buf, alWrap((pos + nlen))) == 61) &&
			alTruthy(xalMatchAtLoop(buf, pos, name, 0, nlen))) {
			return alCons(true, alSub(buf, alWrap((pos + alWrap((nlen + 1)))), end))
		} else {
			return xalProcEnvFindLoop(buf, alWrap((end + 1)), n, name, nlen)
		}
	}
}

// Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
// !caps: (!fs-ro !exec !try)
func xalGetenv(name any) any {
	pr := xaTry(
		func() any {
			return readFile("/proc/self/environ")
		},
	)
	if alEq(alAt(pr, 0), alSym("ok")) {
		buf := alAt(pr, 1)
		hit := xalProcEnvFindLoop(buf, 0, alLen(buf), name, alLen(name))
		if (hit == nil) {
			return nil
		} else {
			return alTail(hit)
		}
	} else {
		shCmd := "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\""
		ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", name}, "")
		if (nth(0, ex) == 0) {
			return nth(1, ex)
		} else {
			return nil
		}
	}
}

// Read physical current working directory via sys-getcwd under xa-try, returning nil on failure.
// !caps: (!fs-ro !try)
func xalCurrentDir() any {
	r := xaTry(
		func() any {
			return sysGetcwd()
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && alTruthy(xalAbsPathP(alAt(r, 1)))) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Iteratively resolve path segments via sys-lstat and sys-readlink up to 40 symlink hops (matching readlink -f);
// a component that cannot be probed resolves to nil like a missing one.
// !caps: (!fs-ro !try)
func xalRealpathFLoop(cur any, segs any, hops any, wantDir any) any {
	if (hops > 40) {
		return nil
	} else if (segs == nil) {
		if (alTruthy(wantDir) &&
			alTruthy(func() any {
				st := xalLstatQuiet(cur)
				return ((st == nil) || (nth(3, st) == nil))
			}())) {
			return nil
		} else {
			return cur
		}
	} else {
		seg := alHead(segs)
		rem := alTail(segs)
		if (alEqual(seg, "") || alEqual(seg, ".")) {
			return xalRealpathFLoop(cur, rem, hops, wantDir)
		} else if alEqual(seg, "..") {
			cst := xalLstatQuiet(cur)
			if ((cst == nil) || (nth(3, cst) == nil)) {
				return nil
			} else {
				return xalRealpathFLoop(xalAbsParent(cur), rem, hops, wantDir)
			}
		} else {
			next := func() any { if alEqual(cur, "/") { return alCat("/", seg) }; return alCat(cur, "/", seg) }()
			st := xalLstatQuiet(next)
			if ((!(st == nil)) && ((nth(2, st) & 61440) == 40960)) {
				tgt := xalReadlinkQuiet(next)
				if ((tgt == nil) || (alLen(tgt) == 0) || alTruthy(xalHasBadCtrlP(tgt))) {
					return nil
				} else {
					ttrail := ((alLen(tgt) > 1) && (alAt(tgt, alWrap((alLen(tgt) - 1))) == 47))
					nwant := func() any { if (rem == nil) { return alOr(wantDir, func() any { return ttrail }) }; return wantDir }()
					tsegs := xalSplitSegs(tgt)
					base := func() any { if alTruthy(xalAbsPathP(tgt)) { return "/" }; return cur }()
					return xalRealpathFLoop(base, append(tsegs, rem), alWrap((hops + 1)), nwant)
				}
			} else if (rem == nil) {
				if (alTruthy(wantDir) && ((st == nil) || (nth(3, st) == nil))) {
					return nil
				} else {
					return next
				}
			} else if ((!(st == nil)) && (!(nth(3, st) == nil))) {
				return xalRealpathFLoop(next, rem, hops, wantDir)
			} else {
				return nil
			}
		}
	}
}

// Resolve canonical absolute path via native syscalls without forking, or return nil on failure.
// !caps: (!fs-ro !try)
func xalRealpathF(path any) any {
	if ((path == nil) || (alLen(path) == 0) || alTruthy(xalHasBadCtrlP(path))) {
		return nil
	} else {
		wantDir := ((alLen(path) > 1) && (alAt(path, alWrap((alLen(path) - 1))) == 47))
		absP := func() any {
			if alTruthy(xalAbsPathP(path)) {
				return path
			} else {
				cwd := xalCurrentDir()
				if (cwd == nil) {
					return nil
				} else {
					return xalPathJoin(cwd, path)
				}
			}
		}()
		if (absP == nil) {
			return nil
		} else {
			return xalRealpathFLoop("/", xalSplitSegs(absP), 0, wantDir)
		}
	}
}

// Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else physical CWD) or nil.
// !caps: (!fs-ro !exec !try)
func xalLogicalCwd() any {
	phys := xalCurrentDir()
	if (phys == nil) {
		return nil
	} else {
		pwdRaw := xalGetenv("PWD")
		if ((!(pwdRaw == nil)) && alTruthy(xalAbsPathP(pwdRaw)) && (!alTruthy(xalHasBadCtrlP(pwdRaw)))) {
			pwdClean := xalStripTrailSlashes(pwdRaw)
			if ((!alTruthy(xalHasDotSegP(xalSplitSegs(pwdClean)))) &&
				alTruthy(xalDirP(pwdClean)) &&
				alEqual(xalRealpathF(pwdClean), phys)) {
				return pwdClean
			} else {
				return phys
			}
		} else {
			return phys
		}
	}
}

// Only the protected Apple /tmp and /var aliases can be crossed by a writable cache path.
// local
// !caps: !exec
func xalOsLinkP(path string) bool {
	return ((alEqual(path, "/tmp") || alEqual(path, "/var")) &&
		(alHead(sysExec([]any{"/bin/sh", "-c", alCat(xalBsdHostScript(), "os_lnk \"$1\""), "_", path}, "")) == 0))
}

// Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
// !caps: (!fs-ro !exec !try)
func xalWalkAbsSymlinkStack(segs any, stk any) any {
	if (segs == nil) {
		return nil
	} else {
		seg := alHead(segs)
		rem := alTail(segs)
		if (alEqual(seg, "") || alEqual(seg, ".")) {
			return xalWalkAbsSymlinkStack(rem, stk)
		} else if alEqual(seg, "..") {
			return xalWalkAbsSymlinkStack(rem, func() any { if (stk == nil) { return nil }; return alTail(stk) }())
		} else {
			next := func() any { if (stk == nil) { return alCat("/", seg) }; return alCat(alHead(stk), "/", seg) }()
			if (!alTruthy(xalLstatSymlinkP(next))) {
				return xalWalkAbsSymlinkStack(rem, alCons(next, stk))
			} else if alTruthy(xalOsLinkP(next)) {
				return xalWalkAbsSymlinkStack(rem, []any{alCat("/private", next), "/private"})
			} else {
				return next
			}
		}
	}
}

// Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot bypass symlink checks.
// !caps: (!fs-ro !exec !try)
func xalCheckAbsSymlinkHit(absPath any) any {
	return xalWalkAbsSymlinkStack(xalSplitSegs(absPath), nil)
}

// Walk every prefix of a writable cache path (expanding logical $PWD for relative paths) and return the first symlink found.
// !caps: (!fs-ro !exec !try)
func xalPathSymlinkHit(path any) any {
	if ((path == nil) || (alLen(path) == 0)) {
		return nil
	} else if alTruthy(xalHasBadCtrlP(path)) {
		return path
	} else {
		p := xalStripTrailSlashes(path)
		if alTruthy(xalAbsPathP(p)) {
			return xalCheckAbsSymlinkHit(p)
		} else {
			lcwd := xalLogicalCwd()
			if (lcwd == nil) {
				return path
			} else {
				return xalCheckAbsSymlinkHit(xalPathJoin(lcwd, p))
			}
		}
	}
}

// Verify symlink-free prefixes, ancestor ownership/permissions, and 0700 private cache directory integrity, then reap stale temps and legacy cache files.
// !caps: (!fs-ro !exec !try)
func xalPrepareCacheDir(path any) any {
	if ((path == nil) ||
		(alLen(path) == 0) ||
		alTruthy(xalHasBadCtrlP(path)) ||
		(!(xalPathSymlinkHit(path) == nil))) {
		return nil
	} else {
		cpath := xalStripTrailSlashes(path)
		lst := xalLstatOrErr(cpath)
		if (alEq(lst, alSym("err")) || (alTruthy(lst) && ((nth(2, lst) & 61440) == 40960))) {
			return nil
		} else {
			needTmp, needOld := func() any { if (alTruthy(lst) && alTruthy(nth(3, lst))) { return xalCacheReapNeeds(cpath) }; return alValues(nil, nil) }()
			check := alCat("set -eu; umask 077; LC_ALL=C; export LC_ALL; ", xalBsdHostScript(), xalBsdStatScript(), xalBsdRealpathScript(), xalChkPfxScript(), "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$(_rp_m \"$1\"); chk_pfx \"$directory\"; ", xalShMeScript(), xalCheckAncestorsScript(), "[ -d \"$directory\" ] || _mkdir \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; ", "_ds=$(st '%u %a' \"$directory\"); set -- $_ds; [ \"$1\" = \"$me\" ]; { [ \"$2\" = 700 ] || [ \"$2\" = 2700 ]; }; ", xalCheckCacheEntriesScript(), func() any { if alTruthy(needTmp) { return xalReapStaleTmpsScript() }; return "" }(), func() any { if alTruthy(needOld) { return xalReapOldFormatScript() }; return "" }(), "printf %s \"$directory\"")
			res := sysExec([]any{"/bin/sh", "-c", check, "_", cpath}, "")
			if (alHead(res) == 0) {
				return alHead(alTail(res))
			} else {
				return nil
			}
		}
	}
}

// Strip trailing '/' bytes from a non-root path.
func xalStripTrailSlashesLoop(p any, hi any) any {
	if ((hi > 1) && (alAt(p, alWrap((hi - 1))) == 47)) {
		return xalStripTrailSlashesLoop(p, alWrap((hi - 1)))
	} else {
		return alSub(p, 0, hi)
	}
}

// Return path with redundant trailing '/' characters removed while preserving "/".
func xalStripTrailSlashes(p any) any {
	n := alLen(p)
	if (n <= 1) {
		return p
	} else {
		return xalStripTrailSlashesLoop(p, n)
	}
}

// Tail-recursively split a POSIX path string on '/' into non-empty segments.
func xalSplitSegsLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		return reverse(func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }())
	} else if (alAt(s, i) == 47) {
		acc2 := func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }()
		return xalSplitSegsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), acc2)
	} else {
		return xalSplitSegsLoop(s, alWrap((i + 1)), n, start, acc)
	}
}

// Split a POSIX path on '/' into non-empty components.
func xalSplitSegs(s any) any {
	return xalSplitSegsLoop(s, 0, alLen(s), 0, nil)
}

// Pop the last segment of an absolute canonical path, clamping at "/".
func xalAbsParent(cur any) any {
	n := alLen(cur)
	if (n <= 1) {
		return "/"
	} else {
		idx := xalRfindByte(cur, 47, alWrap((n - 1)))
		if (idx <= 0) {
			return "/"
		} else {
			return alSub(cur, 0, idx)
		}
	}
}

// Walk canonical path segments via sys-lstat and sys-readlink (up to 40 symlink hops), matching realpath -m; a
// component that cannot be probed (EACCES, ENOTDIR, ELOOP) yields nil, so callers take the /bin/sh fallback.
// !caps: (!fs-ro !try)
func xalRealpathMLoop(cur any, segs any, hops any) any {
	if (hops > 40) {
		return nil
	} else if (segs == nil) {
		return cur
	} else {
		seg := alHead(segs)
		rem := alTail(segs)
		if (alEqual(seg, "") || alEqual(seg, ".")) {
			return xalRealpathMLoop(cur, rem, hops)
		} else if alEqual(seg, "..") {
			return xalRealpathMLoop(xalAbsParent(cur), rem, hops)
		} else {
			nextP := func() any { if alEqual(cur, "/") { return alCat("/", seg) }; return alCat(cur, "/", seg) }()
			st := xalLstatOrErr(nextP)
			if alEq(st, alSym("err")) {
				return nil
			} else if ((!(st == nil)) && ((nth(2, st) & 61440) == 40960)) {
				target := xalReadlinkQuiet(nextP)
				if ((target == nil) || (alLen(target) == 0) || alTruthy(xalHasNulP(target, 0, alLen(target)))) {
					return nil
				} else {
					base := func() any { if (alAt(target, 0) == 47) { return "/" }; return cur }()
					return xalRealpathMLoop(base, append(xalSplitSegs(target), rem), alWrap((hops + 1)))
				}
			} else {
				return xalRealpathMLoop(nextP, rem, hops)
			}
		}
	}
}

// Canonicalize path using native syscalls without forking (matching realpath -m), returning nil on symlink loop, NUL,
// an unreadable working directory, or a component that cannot be probed.
// !caps: (!fs-ro !try)
func xalRealpathMissing(path any) any {
	if ((path == nil) || (alLen(path) == 0) || alTruthy(xalHasNulP(path, 0, alLen(path)))) {
		return nil
	} else {
		absP := func() any {
			if (alAt(path, 0) == 47) {
				return path
			} else {
				cwd := xalCurrentDir()
				if ((cwd == nil) || (alLen(cwd) == 0)) {
					return nil
				} else if alEqual(cwd, "/") {
					return alCat("/", path)
				} else {
					return alCat(cwd, "/", path)
				}
			}
		}()
		if (absP == nil) {
			return nil
		} else {
			return xalRealpathMLoop("/", xalSplitSegs(absP), 0)
		}
	}
}

// Natively compute (values out_r out_p out_d) matching xal-sh-resolve-out-script without forking.
// !caps: (!fs-ro !try)
func xalResolveOutNative(out any) (any, any, any) {
	if ((out == nil) || (alLen(out) == 0)) {
		return nil, nil, nil
	} else {
		outR := xalRealpathMissing(out)
		if (outR == nil) {
			return nil, nil, nil
		} else {
			tpath := xalStripTrailSlashes(out)
			tn := alLen(tpath)
			sl := xalRfindByte(tpath, 47, alWrap((tn - 1)))
			if alEqual(tpath, "/") {
				return outR, "/", "/"
			} else if (sl >= 0) {
				d := func() any { if (sl == 0) { return "/" }; return alSub(tpath, 0, sl) }()
				b := alSub(tpath, alWrap((sl + 1)), tn)
				outP := xalRealpathMissing(d)
				if (outP == nil) {
					return nil, nil, nil
				} else {
					outD := func() any {
						if ((alLen(b) == 0) || alEqual(b, ".")) {
							return outP
						} else if alEqual(b, "..") {
							return xalRealpathMissing(alCat(outP, "/.."))
						} else if alEqual(outP, "/") {
							return alCat("/", b)
						} else {
							return alCat(outP, "/", b)
						}
					}()
					if (outD == nil) {
						return nil, nil, nil
					} else {
						return outR, outP, outD
					}
				}
			} else if (alEqual(tpath, ".") || alEqual(tpath, "..")) {
				outP := xalRealpathMissing(".")
				if (outP == nil) {
					return nil, nil, nil
				} else {
					return outR, outP, outR
				}
			} else {
				outP := xalRealpathMissing(".")
				if (outP == nil) {
					return nil, nil, nil
				} else {
					return outR, outP, func() any { if alEqual(outP, "/") { return alCat("/", tpath) }; return alCat(outP, "/", tpath) }()
				}
			}
		}
	}
}

// Check whether canonical path a equals or lies inside canonical directory b.
func xalInDirP(a any, b any) any {
	la := alLen(a)
	lb := alLen(b)
	if alEqual(a, b) {
		return true
	} else if alEqual(b, "/") {
		return true
	} else if ((la > lb) && alTruthy(stringEqAt(a, 0, b)) && (alAt(a, lb) == 47)) {
		return true
	} else {
		return nil
	}
}

// Return true only if both stat records exist and match on size, mtime, mode, and is-dir (necessary condition for hardlink -ef).
func xalStatMayBeEfP(st1 any, st2 any) any {
	return ((!(st1 == nil)) &&
		(!(st2 == nil)) &&
		(alHead(st1) == alHead(st2)) &&
		(alHead(alTail(st1)) == alHead(alTail(st2))) &&
		(nth(2, st1) == nth(2, st2)) &&
		alEqual(nth(3, st1), nth(3, st2)))
}

// Read /proc/self/environ under xa-try, returning the raw NUL-delimited buffer or nil.
// !caps: (!fs-ro !try)
func xalReadProcEnv() any {
	r := xaTry(
		func() any {
			return readFile("/proc/self/environ")
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Scan a NUL-delimited /proc/self/environ buffer for 'KEY=' and return its value or nil.
func xalEnvGetLoop(buf any, pos any, n any, pfx any, plen any) any {
	if (pos >= n) {
		return nil
	} else {
		nul := bytesFindByte(buf, pos, 0)
		end := func() any { if (nul < 0) { return n }; return nul }()
		nxt := func() any { if (nul < 0) { return n }; return alWrap((nul + 1)) }()
		if ((alWrap((end - pos)) >= plen) && alTruthy(stringEqAt(buf, pos, pfx))) {
			return alSub(buf, alWrap((pos + plen)), end)
		} else {
			return xalEnvGetLoop(buf, nxt, n, pfx, plen)
		}
	}
}

// Look up an environment variable name in a /proc/self/environ buffer, returning nil if absent.
func xalEnvGet(envBuf any, name any) any {
	if (envBuf == nil) {
		return nil
	} else {
		pfx := alCat(name, "=")
		return xalEnvGetLoop(envBuf, 0, alLen(envBuf), pfx, alLen(pfx))
	}
}

// Derive (values key-file-path explicit-p) from /proc/self/environ matching xal-cache-secret-script.
func xalDefaultKeyFromEnv(envBuf any) (any, any) {
	akf := xalEnvGet(envBuf, "ALIEN_XAO_KEY_FILE")
	if (alTruthy(akf) && (alLen(akf) > 0)) {
		return akf, true
	} else {
		xdg := xalEnvGet(envBuf, "XDG_CONFIG_HOME")
		if (alTruthy(xdg) && (alLen(xdg) > 0)) {
			return alCat(xdg, "/alien/xao-cache.key"), nil
		} else {
			hm := xalEnvGet(envBuf, "HOME")
			if (alTruthy(hm) && (alLen(hm) > 0)) {
				return alCat(hm, "/.config/alien/xao-cache.key"), nil
			} else {
				return nil, nil
			}
		}
	}
}

// Strip trailing LF bytes from a key file read natively so it matches POSIX $(cat -- "$kf").
func xalTrimTrailLf(s any, hi any) any {
	if ((hi > 0) && (alAt(s, alWrap((hi - 1))) == 10)) {
		return xalTrimTrailLf(s, alWrap((hi - 1)))
	} else {
		return alSub(s, 0, hi)
	}
}

// Return the POSIX shell snippet canonicalizing --out-elf into target realpath (out_r), parent realpath (out_p), and symlink-preserving path (out_d).
func xalShResolveOutScript() string {
	return alCat(xalBsdHostScript(), xalBsdRealpathScript(), "[ -n \"$out\" ] || exit 2; ", "out_r=$(_rp_m \"$out\") || exit 2; t=$out; while [ \"${t%/}\" != \"$t\" ] && [ \"$t\" != \"/\" ]; do t=${t%/}; done; ", "case \"$t\" in /) out_p=/; out_d=/ ;; */*) d=${t%/*}; d=${d:-/}; b=${t##*/}; out_p=$(_rp_m \"$d\") || exit 2; ", "case \"$b\" in ''|.) out_d=$out_p ;; ..) out_d=$(_rp_m \"$out_p/..\") || exit 2 ;; *) out_d=${out_p%/}/$b ;; esac ;; ", ".|..) out_p=$(_rp_m .) || exit 2; out_d=$out_r ;; *) out_p=$(_rp_m .) || exit 2; out_d=${out_p%/}/$t ;; esac; ")
}

// Turn a tagged cache-alias probe result (key:/plan:/cache:/stage:) into a clear error message.
func xalFormatCacheAlias(raw string) string {
	if ((alLen(raw) >= 4) && alEqual(alSub(raw, 0, 4), "key:")) {
		return alCat("XAO output aliases the XAO cache key file: ", alSub(raw, 4, alLen(raw)))
	} else if ((alLen(raw) >= 5) && alEqual(alSub(raw, 0, 5), "plan:")) {
		return alCat("XAO output aliases the XAO cache plan file: ", alSub(raw, 5, alLen(raw)))
	} else if ((alLen(raw) >= 6) && alEqual(alSub(raw, 0, 6), "cache:")) {
		return alCat("XAO output aliases the XAO cache directory or a file inside it: ", alSub(raw, 6, alLen(raw)))
	} else if ((alLen(raw) >= 6) && alEqual(alSub(raw, 0, 6), "stage:")) {
		return alCat("XAO output aliases the XAO private staging directory: ", alSub(raw, 6, alLen(raw)))
	} else {
		return alCat("XAO output aliases an XAO cache path: ", raw)
	}
}

// Shell fallback for xal-output-cache-alias used only on symlink loops, missing /proc/self/environ, or hardlink stat collisions.
// !caps: !exec
func xalOutputCacheAliasSh(output any, cacheDir any, keyPath any, planPath any, stagingDir any) any {
	check := alCat("out=$1; cdir=$2; kf=$3; pf=$4; sdir=$5; ", xalShResolveOutScript(), "in_dir() { [ \"$1\" = \"$2\" ] && return 0; case \"$2\" in /) return 0;; *) case \"$1\" in \"$2\"/*) return 0;; esac;; esac; return 1; }; ", "same_p() { [ \"$out\" -ef \"$1\" ] && return 0; r=$(_rp_m \"$1\") || exit 2; [ \"$out_r\" = \"$r\" ] || [ \"$out_d\" = \"$r\" ]; }; ", "if [ -z \"$kf\" ]; then ", "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; ", "elif [ -n \"${XDG_CONFIG_HOME:-}\" ]; then kf=$XDG_CONFIG_HOME/alien/xao-cache.key; ", "elif [ -n \"${HOME:-}\" ]; then kf=$HOME/.config/alien/xao-cache.key; fi; fi; ", "if [ -n \"$kf\" ] && same_p \"$kf\"; then printf 'key:%s' \"$kf\" || exit 2; exit 0; fi; ", "if [ -n \"$pf\" ] && same_p \"$pf\"; then printf 'plan:%s' \"$pf\" || exit 2; exit 0; fi; ", "if [ -n \"$cdir\" ]; then cr=$(_rp_m \"$cdir\") || exit 2; ", "if [ \"$out\" -ef \"$cdir\" ] || in_dir \"$out_r\" \"$cr\" || in_dir \"$out_d\" \"$cr\" || in_dir \"$out_p\" \"$cr\"; then printf 'cache:%s' \"$cr\" || exit 2; exit 0; fi; fi; ", "if [ -n \"$sdir\" ]; then sr=$(_rp_m \"$sdir\") || exit 2; ", "if [ \"$out\" -ef \"$sdir\" ] || in_dir \"$out_r\" \"$sr\" || in_dir \"$out_d\" \"$sr\" || in_dir \"$out_p\" \"$sr\"; then printf 'stage:%s' \"$sr\" || exit 2; exit 0; fi; fi; ", "exit 1")
	res := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			check,
			"_",
			output,
			func() any { if (cacheDir == nil) { return "" }; return cacheDir }(),
			func() any { if (keyPath == nil) { return "" }; return keyPath }(),
			func() any { if (planPath == nil) { return "" }; return planPath }(),
			func() any { if (stagingDir == nil) { return "" }; return stagingDir }(),
		},
		"",
	)
	if (alHead(res) == 0) {
		return alValues(xalFormatCacheAlias(alHead(alTail(res))), nil)
	} else if (alHead(res) == 1) {
		return alValues(nil, nil)
	} else {
		return alValues(nil, "Cannot check XAO output against XAO cache paths")
	}
}

// Check whether a single target path aliases output natively (returns 'yes, 'no, or 'fallback for hardlink/symlink-loop).
// !caps: (!fs-ro !try)
func xalNativeSameP(outR any, outD any, outSt any, target any) any {
	tr := xalRealpathMissing(target)
	if (tr == nil) {
		return alSym("fallback")
	} else if (alEqual(outR, tr) || alEqual(outD, tr)) {
		return alSym("yes")
	} else if (alTruthy(outSt) && alTruthy(xalStatMayBeEfP(outSt, xalStatQuiet(target)))) {
		return alSym("fallback")
	} else {
		return alSym("no")
	}
}

// Check whether a directory target aliases or encloses output natively (returns (values 'yes|'no|'fallback canon-dir)).
// !caps: (!fs-ro !try)
func xalNativeInDirP(outR any, outP any, outD any, outSt any, dir any) any {
	dr := xalRealpathMissing(dir)
	if (dr == nil) {
		return alValues(alSym("fallback"), nil)
	} else if (alTruthy(xalInDirP(outR, dr)) ||
		alTruthy(xalInDirP(outD, dr)) ||
		alTruthy(xalInDirP(outP, dr))) {
		return alValues(alSym("yes"), dr)
	} else if (alTruthy(outSt) && alTruthy(xalStatMayBeEfP(outSt, xalStatQuiet(dir)))) {
		return alValues(alSym("fallback"), dr)
	} else {
		return alValues(alSym("no"), dr)
	}
}

// Refuse --out-elf aliasing the cache key file, plan file, cache dir (or any path inside it),
// or the private staging dir: natively with zero forks, falling back to /bin/sh only on symlink loops or hardlink stat collisions.
// !caps: (!fs-ro !exec !try)
func xalOutputCacheAlias(output any, cacheDir any, keyPath any, planPath any, stagingDir any) any {
	outR, outP, outD := xalResolveOutNative(output)
	if (outR == nil) {
		return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir)
	} else {
		envBuf := func() any { if ((keyPath == nil) || (alLen(keyPath) == 0)) { return xalReadProcEnv() }; return nil }()
		kf := func() any {
			if (alTruthy(keyPath) && (alLen(keyPath) > 0)) {
				return keyPath
			} else if (envBuf == nil) {
				return nil
			} else {
				dkf, _ := xalDefaultKeyFromEnv(envBuf)
				return alOr(dkf, func() any { return "" })
			}
		}()
		if (kf == nil) {
			return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir)
		} else {
			outSt := xalStatQuiet(output)
			kres := func() any { if (alLen(kf) > 0) { return xalNativeSameP(outR, outD, outSt, kf) }; return alSym("no") }()
			if alEq(kres, alSym("yes")) {
				return alValues(xalFormatCacheAlias(alCat("key:", kf)), nil)
			} else if alEq(kres, alSym("fallback")) {
				return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir)
			} else {
				pres := func() any { if (alTruthy(planPath) && (alLen(planPath) > 0)) { return xalNativeSameP(outR, outD, outSt, planPath) }; return alSym("no") }()
				if alEq(pres, alSym("yes")) {
					return alValues(xalFormatCacheAlias(alCat("plan:", planPath)), nil)
				} else if alEq(pres, alSym("fallback")) {
					return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir)
				} else {
					cres, cr := func() any { if (alTruthy(cacheDir) && (alLen(cacheDir) > 0)) { return xalNativeInDirP(outR, outP, outD, outSt, cacheDir) }; return alValues(alSym("no"), nil) }()
					if alEq(cres, alSym("yes")) {
						return alValues(xalFormatCacheAlias(alCat("cache:", cr)), nil)
					} else if alEq(cres, alSym("fallback")) {
						return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir)
					} else {
						sres, sr := func() any { if (alTruthy(stagingDir) && (alLen(stagingDir) > 0)) { return xalNativeInDirP(outR, outP, outD, outSt, stagingDir) }; return alValues(alSym("no"), nil) }()
						if alEq(sres, alSym("yes")) {
							return alValues(xalFormatCacheAlias(alCat("stage:", sr)), nil)
						} else if alEq(sres, alSym("fallback")) {
							return xalOutputCacheAliasSh(output, cacheDir, keyPath, planPath, stagingDir)
						} else {
							return alValues(nil, nil)
						}
					}
				}
			}
		}
	}
}

// Check in bounded argv batches (falling back to size 1 on E2BIG) whether --out-elf aliases any build input file.
// !caps: !exec
func xalOutputInputAliasLoop(output string, inputs XalStrlist, batchSize int64) (any, any) {
	if (inputs == nil) {
		return nil, nil
	} else {
		batch, remaining := xalSplitPrefix(inputs, batchSize, nil)
		check := alCat("out=$1; shift; ", xalShResolveOutScript(), func() any { if pairp(alTail(batch)) { return alCat("check_batch() { resolved=$(_rp_m \"$@\" && printf .) || return; ", "nl='\n'; alias=; for input do case $resolved in *\"$nl\"*) ;; *) return;; esac; ", "in_r=${resolved%%\"$nl\"*}; resolved=${resolved#*\"$nl\"}; ", "if [ -z \"$alias\" ] && { [ \"$out\" -ef \"$input\" ] || [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; }; then alias=$input; fi; ", "done; [ \"$resolved\" = . ] || return; [ -n \"$alias\" ] || exit 1; printf %s \"$alias\" || exit 2; exit 0; }; ", "check_batch \"$@\"; ") }; return "" }(), "for input do if [ \"$out\" -ef \"$input\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; ", "in_r=$(_rp_m \"$input\") || exit 2; if [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; done; exit 1")
		res := sysExec(alCons("/bin/sh", alCons("-c", alCons(check, alCons("_", alCons(output, batch))))), "")
		if (alHead(res) == 0) {
			return alHead(alTail(res)), nil
		} else if (alHead(res) == 1) {
			return xalOutputInputAliasLoop(output, remaining, batchSize)
		} else if pairp(alTail(batch)) {
			return xalOutputInputAliasLoop(output, inputs, 1)
		} else {
			return nil, "Cannot check XAO output against build inputs"
		}
	}
}

// Scan input paths natively against resolved output path, collecting only hardlink stat-collision candidates for shell -ef verification.
// !caps: (!fs-ro !try)
func xalOutputInputAliasNativeLoop(inputs any, outR any, outD any, outSt any, needEf any) (any, any, any) {
	if (inputs == nil) {
		return nil, reverse(needEf), nil
	} else {
		inp := alHead(inputs)
		inR := xalRealpathMissing(inp)
		if (inR == nil) {
			return nil, inputs, true
		} else if (alEqual(outR, inR) || alEqual(outD, inR)) {
			return inp, nil, nil
		} else if (alTruthy(outSt) && alTruthy(xalStatMayBeEfP(outSt, xalStatQuiet(inp)))) {
			return xalOutputInputAliasNativeLoop(alTail(inputs), outR, outD, outSt, alCons(inp, needEf))
		} else {
			return xalOutputInputAliasNativeLoop(alTail(inputs), outR, outD, outSt, needEf)
		}
	}
}

// Verify --out-elf does not alias the compiler binary, manifest, or any manifest source file (zero forks unless hardlink stat match or symlink loop).
// !caps: (!fs-ro !exec !try)
func xalOutputInputAlias(output any, inputs any) any {
	outR, _, outD := xalResolveOutNative(output)
	if (outR == nil) {
		return xalOutputInputAliasLoop(output, inputs, 16)
	} else {
		hit, needEf, fullFb := xalOutputInputAliasNativeLoop(inputs, outR, outD, xalStatQuiet(output), nil)
		if alTruthy(hit) {
			return alValues(hit, nil)
		} else if alTruthy(fullFb) {
			return xalOutputInputAliasLoop(output, inputs, 16)
		} else if (needEf == nil) {
			return alValues(nil, nil)
		} else {
			return xalOutputInputAliasLoop(output, inputs, 16)
		}
	}
}

// Normalize target triples (x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios,
// aarch64-apple-ios-sim, x86_64-pc-windows-msvc) or return nil on invalid targets.
func xalNormTarget(tgt string) any {
	if (alEqual(tgt, "x86_64-linux") || alEqual(tgt, "x86-64-linux")) {
		return "x86_64-linux"
	} else if (alEqual(tgt, "aarch64-linux") ||
		alEqual(tgt, "arm64-linux") ||
		alEqual(tgt, "aarch64") ||
		alEqual(tgt, "arm64")) {
		return "aarch64-linux"
	} else if (alEqual(tgt, "aarch64-apple-darwin") ||
		alEqual(tgt, "arm64-darwin") ||
		alEqual(tgt, "macos-arm64") ||
		alEqual(tgt, "arm64-apple-darwin")) {
		return "aarch64-apple-darwin"
	} else if (alEqual(tgt, "aarch64-apple-ios") ||
		alEqual(tgt, "arm64-ios") ||
		alEqual(tgt, "arm64-apple-ios")) {
		return "aarch64-apple-ios"
	} else if (alEqual(tgt, "aarch64-apple-ios-sim") ||
		alEqual(tgt, "arm64-ios-sim") ||
		alEqual(tgt, "arm64-apple-ios-sim")) {
		return "aarch64-apple-ios-sim"
	} else if (alEqual(tgt, "x86_64-pc-windows-msvc") ||
		alEqual(tgt, "x86-64-pc-windows-msvc") ||
		alEqual(tgt, "x86-64-windows") ||
		alEqual(tgt, "x86_64-windows") ||
		alEqual(tgt, "win64")) {
		return "x86_64-pc-windows-msvc"
	} else {
		return nil
	}
}

