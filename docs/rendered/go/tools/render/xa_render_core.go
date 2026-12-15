// [Alien pure view (go) | 202 fns, 0 structs | 7 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alApply(fn any, args any) any { _ = args; return fn }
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

// Hygienic 3-way language dispatch (evaluates lang once): py | js/ts | rust.
// macro
func xarLangCase(lang any, pyExpr any, jsExpr any, rsExpr any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("lang#"), alUnquote(lang))), alList(alSym("if"), alList(alSym("equal"), alSym("lang#"), "py"), alUnquote(pyExpr), alList(alSym("if"), alList(alSym("or"), alList(alSym("equal"), alSym("lang#"), "js"), alList(alSym("equal"), alSym("lang#"), "ts")), alUnquote(jsExpr), alUnquote(rsExpr)))))
}

// Discovered pure macro (via alien-fmt --discover-macros)
// Two-way string-equality shorthand used across dispatch checks to avoid repeating `equal`.
// macro
func xarStrEq2(x any, a any, b any) any {
	return alQuasiquote(alList(alSym("or"), alList(alSym("equal"), alUnquote(x), alUnquote(a)), alList(alSym("equal"), alUnquote(x), alUnquote(b))))
}

// Flush the pending source span [seg, i) of a byte-slicing scanner onto its reversed output list.
// macro
func xarCoreMFlush(s any, seg any, i any, acc any) any {
	return alQuasiquote(alList(alSym("if"), alList(alSym("fx>"), alUnquote(i), alUnquote(seg)), alList(alSym("cons"), alList(alSym("sub"), alUnquote(s), alUnquote(seg), alUnquote(i)), alUnquote(acc)), alUnquote(acc)))
}

// Hygienic multi-substring assertion helper (evaluates hay once).
// macro
func xarHasAllIn(h any, needles ...any) any {
	if (needles == nil) {
		return alQuasiquote(alList(alSym("not"), nil))
	} else if (alTail(needles) == nil) {
		return alQuasiquote(alList(alSym("xar-str-contains-p"), alUnquote(h), alUnquote(alHead(needles))))
	} else {
		return alQuasiquote(alList(alSym("and"), alList(alSym("xar-str-contains-p"), alUnquote(h), alUnquote(alHead(needles))), alList(alSym("xar-has-all-in"), alUnquote(h), alUnquoteSplice(alTail(needles)))))
	}
}

// Evaluate the haystack once and assert that every listed substring appears in it.
// macro
func xarHasAll(hay any, needles ...any) any {
	if (needles == nil) {
		return alQuasiquote(alList(alSym("progn"), alUnquote(hay), alList(alSym("not"), nil)))
	} else {
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("h#"), alUnquote(hay))), alList(alSym("xar-has-all-in"), alSym("h#"), alUnquoteSplice(needles))))
	}
}

// Self-test parse-and-report wrapper (single-eval, 0-body safe).
// macro
func xarWithParsed(label any, formsVar any, srcExpr any, body ...any) any {
	bforms := func() any { if (body == nil) { return []any{nil} }; return body }()
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("lbl#"), alUnquote(label)), alList(alSym("pres#"), alList(alSym("xar-parse-lisp"), alUnquote(srcExpr)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("pres#"))), alList(alSym("xar-st-report"), alSym("lbl#"), nil, alList(alSym("cdr"), alSym("pres#"))), alList(alSym("let"), alList(alList(alUnquote(formsVar), alList(alSym("cdr"), alSym("pres#")))), alUnquoteSplice(bforms)))))
}

// Write rendered py/js to temp dir, validate with python3/node, unlink, run body.
// macro
func xarWithPyJsCheck(td any, stem any, pyOut any, jsOut any, pyOk any, pyErr any, jsOk any, jsErr any, body ...any) any {
	bforms := func() any { if (body == nil) { return []any{nil} }; return body }()
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("td#"), alUnquote(td)), alList(alSym("stem#"), alUnquote(stem)), alList(alSym("pyo#"), alUnquote(pyOut)), alList(alSym("jso#"), alUnquote(jsOut)), alList(alSym("pyp#"), alList(alSym("xar-path-join"), alSym("td#"), alList(alSym("cat"), alSym("stem#"), ".py"))), alList(alSym("jsp#"), alList(alSym("xar-path-join"), alSym("td#"), alList(alSym("cat"), alSym("stem#"), ".js")))), alList(alSym("progn"), alList(alSym("write-file"), alSym("pyp#"), alSym("pyo#")), alList(alSym("write-file"), alSym("jsp#"), alSym("jso#")), alList(alSym("bind"), alList(alUnquote(pyOk), alUnquote(pyErr)), alList(alSym("xar-validate-py"), alSym("pyp#")), alList(alSym("bind"), alList(alUnquote(jsOk), alUnquote(jsErr)), alList(alSym("xar-validate-js"), alSym("jsp#")), alList(alSym("progn"), alList(alSym("xar-safe-unlink"), alSym("pyp#")), alList(alSym("xar-safe-unlink"), alSym("jsp#")), alUnquoteSplice(bforms)))))))
}

// Shared type aliases for common renderer containers and pure higher-order callbacks.
type XarStrList = []string

type XarStrSet = map[string]bool

type XarStrMap = map[string]string

type XarParseRes = struct{ Head bool; Tail any }

type XarMapFn[A any, B any] = func(A) B

type XarPred[A any] = func(A) bool

// Write rendered output bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
// !caps: !io
func xarWriteStdout(s string) any {
	if (alLen(s) == 0) {
		return nil
	} else {
		return writeStdout(s)
	}
}

// Write a diagnostic directly to stderr (fd 2), never falling back to stdout.
// !caps: !io
func xarWriteStderr(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alAt(s, -1) == 10) {
		return printErr(alSub(s, 0, alWrap((n - 1))))
	} else {
		return printErr(s)
	}
}

// Emit a prefixed `alien-render: error:` message to stderr and return CLI exit code 1.
// !caps: (!io !fs)
func xarErr(msg string) int64 {
	xarWriteStderr(alCat("alien-render: error: ", msg, "\n"))
	return 1
}

// Tail-recursive `rev-append` prepending reversed list elements onto an existing tail without stack
// growth.
func xarRevAppend[A any](rxs []A, tail any) any {
	if (rxs == nil) {
		return tail
	} else {
		return xarRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Tail-recursive list concatenation built on `xar-rev-append` for pure-by-default stack safety.
func xarAppendFast[A any](xs []A, ys []A) []A {
	return xarRevAppend(reverse(xs), ys)
}

// Tail-recursively apply a pure transform function to every element of a list.
func xarMapListLoop[A any, B any](xs []A, f XarMapFn[A, B], acc []B) []B {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarMapListLoop(alTail(xs), f, alCons(f(alHead(xs)), acc))
	}
}

// Map a pure checked function over a list preserving element order.
func xarMapList[A any, B any](xs []A, f XarMapFn[A, B]) []B {
	return xarMapListLoop(xs, f, nil)
}

// Check whether a pure predicate holds for every element of a list.
func xarAllP[A any](xs []A, pred XarPred[A]) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xarAllP(alTail(xs), pred)
	} else {
		return nil
	}
}

// Tail-recursive accumulator keeping only the list elements a pure predicate accepts.
func xarFilterLoop[A any](xs []A, pred XarPred[A], acc []A) []A {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarFilterLoop(
			alTail(xs),
			pred,
			func() any { if alTruthy(pred(alHead(xs))) { return alCons(alHead(xs), acc) }; return acc }(),
		)
	} else {
		return reverse(acc)
	}
}

// Keep the elements of a list a pure predicate accepts, preserving order and tolerating a dotted tail.
func xarFilter[A any](xs []A, pred XarPred[A]) []A {
	return xarFilterLoop(xs, pred, nil)
}

// Tail-recursive accumulator measuring a proper list's length, returning -1 if a dotted tail is
// encountered.
func xarProperListLenLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xarProperListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Return the length of a proper list, or -1 for improper/dotted lists.
func xarProperListLen(xs any) any {
	return xarProperListLenLoop(xs, 0)
}

// Predicate checking that a value is nil or a nil-terminated proper list.
func xarProperListP(xs any) any {
	return (xarProperListLen(xs) >= 0)
}

// Tail-recursively collect the proper-list prefix of a possibly dotted list.
// local
func xarProperPrefixLoop(xs any, acc any) any {
	if pairp(xs) {
		return xarProperPrefixLoop(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return reverse(acc)
	}
}

// Return the proper-list prefix of a possibly dotted list (preserving proper lists without allocation).
func xarProperPrefix(xs any) any {
	if alTruthy(xarProperListP(xs)) {
		return xs
	} else {
		return xarProperPrefixLoop(xs, nil)
	}
}

// Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// !caps: !io
func xarMsSince(t0 any) any {
	dt := (sysTimeNs() - t0)
	if (dt < 0) {
		return 0
	} else {
		return alDiv(dt, 1000000)
	}
}

// Format a nanosecond duration as rounded milliseconds with one decimal digit (e.g. `12.3`).
func xarFormatMs(dtNs any) any {
	safeDt := func() any { if (dtNs < 0) { return 0 }; return dtNs }()
	tenths := alDiv((safeDt + 50000), 100000)
	whole := alDiv(tenths, 10)
	frac := alMod(tenths, 10)
	return alCat(alStr(whole), ".", alStr(frac))
}

// Return true if a path exists on disk and is not a directory.
// !caps: !fs-ro
func xarRegularFileP(path any) any {
	st := sysStat(path)
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))))
}

// Return true if a path exists on disk and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
// !caps: (!fs-ro !try)
func xarTryRegularFileP(path string) bool {
	r := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	if (!(vecp(r) && alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		st := alAt(r, 1)
		return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && ((nth(2, st) & 61440) == 32768))
	}
}

// Unlink a temporary file only if the path is non-nil and refers to an existing regular file.
// !caps: !fs
func xarSafeUnlink(path any) any {
	if ((!(path == nil)) && alTruthy(xarRegularFileP(path))) {
		return sysUnlink(path)
	} else {
		return nil
	}
}

// Join a directory prefix and child path with `/`, avoiding duplicate slashes.
func xarPathJoin(dir string, name string) string {
	if (alLen(dir) == 0) {
		return name
	} else if (alAt(dir, alWrap((alLen(dir) - 1))) == 47) {
		return alCat(dir, name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Tail-recursively count newline bytes in a buffer using SSE2 `bytes-find-byte`.
func xarCountLinesLoop(s string, i int64, n int64, acc int64) int64 {
	hit := bytesFindByte(s, i, 10)
	if (hit < 0) {
		return acc
	} else {
		return xarCountLinesLoop(s, alWrap((hit + 1)), n, alWrap((acc + 1)))
	}
}

// Count logical lines in a rendered source string, counting a final unterminated line as one.
func xarCountLines(s string) int64 {
	n := alLen(s)
	if (n == 0) {
		return 0
	} else {
		nls := xarCountLinesLoop(s, 0, n, 0)
		if (alAt(s, alWrap((n - 1))) == 10) {
			return nls
		} else {
			return alWrap((nls + 1))
		}
	}
}

// Return true if a haystack byte string contains the given substring.
func xarStrContainsP(hay string, needle string) bool {
	if (alLen(needle) == 0) {
		return true
	} else {
		return (stringFind(hay, needle, 0) >= 0)
	}
}

// Build a run of spaces in 8-space chunks for deep indentation levels beyond the precomputed cache.
func xarSpacesLoop(n int64, acc XarStrList) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else if (n >= 8) {
		return xarSpacesLoop(alWrap((n - 8)), alCons("        ", acc))
	} else {
		return xarSpacesLoop(alWrap((n - 1)), alCons(" ", acc))
	}
}

// Return 4-space indentation for Python and Rust output, fast-pathing depths 0..6 and capping at 256 levels.
func xarIndent(lvl int64) string {
	clvl := func() any { if (lvl > 256) { return 256 }; return lvl }()
	__xar_case_k := clvl
	switch __xar_case_k {
	case 0:
		return ""
	case 1:
		return "    "
	case 2:
		return "        "
	case 3:
		return "            "
	case 4:
		return "                "
	case 5:
		return "                    "
	case 6:
		return "                        "
	default:
		return xarSpacesLoop(alWrap((clvl * 4)), nil)
	}
}

// Return 2-space indentation for JS/TS output, fast-pathing depths 0..6 and capping at 256 levels.
func xarIndent2(lvl int64) string {
	clvl := func() any { if (lvl > 256) { return 256 }; return lvl }()
	__xar_case_k := clvl
	switch __xar_case_k {
	case 0:
		return ""
	case 1:
		return "  "
	case 2:
		return "    "
	case 3:
		return "      "
	case 4:
		return "        "
	case 5:
		return "          "
	case 6:
		return "            "
	default:
		return xarSpacesLoop(alWrap((clvl * 2)), nil)
	}
}

// Select 2-space indentation for JS/TS and 4-space indentation for Python/Rust.
func xarLangIndent(lang string, lvl int64) string {
	if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return xarIndent2(lvl)
	} else {
		return xarIndent(lvl)
	}
}

// Return one indentation step string for any supported human target language.
func xarLangUnit(lang string) string {
	if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return "  "
	} else if alEqual(lang, "go") {
		return "\t"
	} else {
		return "    "
	}
}

// Tail-recursively prepend PAD after every non-trailing newline that is not followed by another newline.
func xarIndentContLoop(s string, i int64, n int64, pad string, seg int64, acc XarStrList) string {
	pos := stringFind(s, "\n", i)
	if (pos < 0) {
		return bytesConcat(reverse(xarCoreMFlush(s, seg, n, acc)))
	} else {
		nxt := alWrap((pos + 1))
		if ((nxt >= n) || (alAt(s, nxt) == 10)) {
			return xarIndentContLoop(s, nxt, n, pad, nxt, alCons(alSub(s, seg, nxt), acc))
		} else {
			return xarIndentContLoop(s, nxt, n, pad, nxt, alCons(pad, alCons(alSub(s, seg, nxt), acc)))
		}
	}
}

// Align continuation lines (lines 2..N) of a multi-line expression string S to indent prefix PAD.
func xarIndentCont(s string, pad string) string {
	if ((alLen(pad) == 0) || (stringFind(s, "\n", 0) < 0)) {
		return s
	} else {
		return xarIndentContLoop(s, 0, alLen(s), pad, 0, nil)
	}
}

// Tail-recursively prepend elements of REVS in reverse order onto TAIL.
func xarChainRevAppend(revs XarStrList, tail XarStrList) XarStrList {
	if (revs == nil) {
		return tail
	} else {
		return xarChainRevAppend(alTail(revs), alCons(alHead(revs), tail))
	}
}

// Return DEPTH copies of LANG's indent unit, capped at CAP units to prevent O(N^2) space DoS.
func xarChainPad(lang string, depth int64, cap_2 int64) string {
	d := func() any { if (depth > cap_2) { return cap_2 }; return depth }()
	if (d <= 0) {
		return ""
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return xarSpacesLoop(alWrap((d * 2)), nil)
	} else if alEqual(lang, "cpp") {
		return xarSpacesLoop(alWrap((d * 2)), nil)
	} else {
		return xarSpacesLoop(alWrap((d * 4)), nil)
	}
}

// Format one inline candidate for a chained `and`/`or`/conditional frame around ACC.
// local
func xarAndorFrameInline(kind any, a string, b string, acc string, lang string) string {
	if alEq(kind, alSym("bool")) {
		return alCat("(", a, " ", b, " ", acc, ")")
	} else if alEq(kind, alSym("or-fn")) {
		return alCat("al_or(", a, ", ", b, acc, ")")
	} else if alEq(kind, alSym("and")) {
		return xarLangCase(
			lang,
			alCat("(", acc, " if ", a, " else ", b, ")"),
			alCat("(", a, " ? ", acc, " : ", b, ")"),
			alCat("(if ", a, " { ", acc, " } else { ", b, " })"),
		)
	} else {
		return xarLangCase(
			lang,
			alCat("(", b, " if ", a, " else ", acc, ")"),
			alCat("(", a, " ? ", b, " : ", acc, ")"),
			alCat("(if ", a, " { ", b, " } else { ", acc, " })"),
		)
	}
}

// Build multiline prefix, suffix, and next indent depth for one outer `and`/`or`/conditional frame.
// local
func xarAndorFrameMl(kind any, a string, b string, lang string, depth int64) any {
	isJs := xarStrEq2(lang, "js", "ts")
	p0 := xarChainPad(lang, depth, 200)
	p1 := xarChainPad(lang, alWrap((depth + 1)), 200)
	p2 := xarChainPad(lang, alWrap((depth + 2)), 200)
	if alEq(kind, alSym("bool")) {
		return alValues(alCat("(\n", p1, xarIndentCont(a, p1), " ", b, "\n", p1), alCat("\n", p0, ")"), alWrap((depth + 1)))
	} else if alEq(kind, alSym("or-fn")) {
		return alValues(alCat("al_or(\n", p1, xarIndentCont(a, p1), ",\n", p1, b), alCat("\n", p0, ")"), alWrap((depth + 1)))
	} else if alEq(kind, alSym("and")) {
		return xarLangCase(
			lang,
			alValues(alCat("(\n", p1), alCat("\n", p1, "if ", xarIndentCont(a, p1), "\n", p1, "else ", xarIndentCont(b, p1), "\n", p0, ")"), alWrap((depth + 1))),
			alValues(alCat("(\n", p1, xarIndentCont(a, p1), "\n", p2, "? "), alCat("\n", p2, ": ", xarIndentCont(b, p2), "\n", p0, ")"), alWrap((depth + 2))),
			alValues(alCat("if ", xarIndentCont(a, p1), " {\n", p1), alCat("\n", p0, "} else {\n", p1, xarIndentCont(b, p1), "\n", p0, "}"), alWrap((depth + 1))),
		)
	} else {
		return xarLangCase(
			lang,
			alValues(alCat("(\n", p1, xarIndentCont(b, p1), "\n", p1, "if ", xarIndentCont(a, p1), "\n", p1, "else "), alCat("\n", p0, ")"), alWrap((depth + 1))),
			alValues(alCat("(\n", p1, xarIndentCont(a, p1), "\n", p2, "? ", xarIndentCont(b, p2), "\n", p2, ": "), alCat("\n", p0, ")"), alWrap((depth + 2))),
			alValues(alCat("if ", xarIndentCont(a, p1), " {\n", p1, xarIndentCont(b, p1), "\n", p0, "} else {\n", p1), alCat("\n", p0, "}"), func() any { if alTruthy(isJs) { return alWrap((depth + 2)) }; return alWrap((depth + 1)) }()),
		)
	}
}

// Assemble outer multiline `and`/`or`/conditional frames in O(N) with a single `bytes-concat`.
// local
func xarAndorChainMl(frames any, acc string, lang string, depth int64, revPfxs XarStrList, sfxs XarStrList) string {
	if (frames == nil) {
		mid := xarIndentCont(acc, xarChainPad(lang, depth, 200))
		return bytesConcat(xarChainRevAppend(revPfxs, alCons(mid, sfxs)))
	} else {
		fr := alHead(frames)
		pfx, sfx, nxtD := xarAndorFrameMl(alVecRef(fr, 0), alVecRef(fr, 1), alVecRef(fr, 2), lang, depth)
		return xarAndorChainMl(alTail(frames), acc, lang, nxtD, alCons(pfx, revPfxs), alCons(sfx, sfxs))
	}
}

// Fold inner `and`/`or`/conditional frames inline while <= 96 chars with no newline, then assemble outer frames in O(N).
func xarAndorChain(frames any, acc string, lang string) string {
	if (frames == nil) {
		return acc
	} else {
		fr := alHead(frames)
		canIn := ((alLen(acc) <= 96) && (stringFind(acc, "\n", 0) < 0))
		inline := func() any { if alTruthy(canIn) { return xarAndorFrameInline(alVecRef(fr, 0), alVecRef(fr, 1), alVecRef(fr, 2), acc, lang) }; return "" }()
		if (alTruthy(canIn) && (alLen(inline) <= 96) && (stringFind(inline, "\n", 0) < 0)) {
			return xarAndorChain(alTail(frames), inline, lang)
		} else {
			return xarAndorChainMl(reverse(frames), acc, lang, 0, nil, nil)
		}
	}
}

// Assemble outer multiline Python IIFE lambda frames in O(N) with a single `bytes-concat`, capping at 512 4-space units.
// local
func xarPyIifeChainMl(frames any, acc string, depth int64, revPfxs XarStrList, sfxs XarStrList) string {
	if (frames == nil) {
		mid := xarIndentCont(acc, xarChainPad("py", depth, 512))
		return bytesConcat(xarChainRevAppend(revPfxs, alCons(mid, sfxs)))
	} else {
		fr := alHead(frames)
		psS := alVecRef(fr, 0)
		argS := alVecRef(fr, 1)
		p0 := xarChainPad("py", depth, 512)
		p1 := xarChainPad("py", alWrap((depth + 1)), 512)
		p2 := xarChainPad("py", alWrap((depth + 2)), 512)
		pfx := alCat("(\n", p1, "lambda ", psS, ":\n", p2)
		sfx := alCat("\n", p0, ")(", xarIndentCont(argS, p1), ")")
		return xarPyIifeChainMl(
			alTail(frames),
			acc,
			alWrap((depth + 2)),
			alCons(pfx, revPfxs),
			alCons(sfx, sfxs),
		)
	}
}

// Fold Python expression-mode IIFE lambda frames inline while <= 96 chars with no newline, then assemble in O(N).
func xarPyIifeChain(frames any, acc string) string {
	if (frames == nil) {
		return acc
	} else {
		fr := alHead(frames)
		psS := alVecRef(fr, 0)
		argS := alVecRef(fr, 1)
		canIn := ((alLen(acc) <= 96) && (stringFind(acc, "\n", 0) < 0))
		inline := func() any { if alTruthy(canIn) { return alCat("(lambda ", psS, ": ", acc, ")(", argS, ")") }; return "" }()
		if (alTruthy(canIn) && (alLen(inline) <= 96) && (stringFind(inline, "\n", 0) < 0)) {
			return xarPyIifeChain(alTail(frames), inline)
		} else {
			return xarPyIifeChainMl(reverse(frames), acc, 0, nil, nil)
		}
	}
}

// Check whether a sequence of rendered items contains any newline or exceeds LIMIT columns on one line.
func xarListNeedsWrapP(items XarStrList, total int64, limit int64) bool {
	if (items == nil) {
		return (total > limit)
	} else {
		it := alHead(items)
		if (stringFind(it, "\n", 0) >= 0) {
			return true
		} else {
			nextTot := alWrap((total + alWrap((alLen(it) + func() any { if (alTail(items) == nil) { return 0 }; return 2 }()))))
			if (nextTot > limit) {
				return true
			} else {
				return xarListNeedsWrapP(alTail(items), nextTot, limit)
			}
		}
	}
}

// Render wrapped delimited items one per indented line, optionally omitting the trailing comma on the last item.
func xarFmtDelimItemsLoop(items XarStrList, unit string, trail bool, acc XarStrList) string {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := xarIndentCont(alHead(items), unit)
		rem := alTail(items)
		endS := func() any { if ((!(rem == nil)) || alTruthy(trail)) { return ",\n" }; return "\n" }()
		return xarFmtDelimItemsLoop(rem, unit, trail, alCons(alCat(unit, it, endS), acc))
	}
}

// Return true when any rendered item exceeds `cap` bytes (preventing O(D^3) repeated indentation on deep trees).
// local
func xarAnyItemOverP(items XarStrList, cap_2 int64) bool {
	if (items == nil) {
		return nil
	} else if (alLen(alHead(items)) > cap_2) {
		return true
	} else {
		return xarAnyItemOverP(alTail(items), cap_2)
	}
}

// Format OPEN + ITEMS + CLOSE inline when short and single-line, or wrapped across indented lines when long.
func xarFmtDelim(open string, close_2 string, items XarStrList, unit string, trail bool, limit int64) string {
	if (items == nil) {
		return alCat(open, close_2)
	} else if ((alTail(items) == nil) && (stringFind(alHead(items), "\n", 0) < 0)) {
		return alCat(open, alHead(items), close_2)
	} else if alTruthy(xarAnyItemOverP(items, 8192)) {
		return alCat(open, stringJoin(items, ", "), close_2)
	} else if alTruthy(xarListNeedsWrapP(items, alWrap((alLen(open) + alLen(close_2))), limit)) {
		return alCat(open, "\n", xarFmtDelimItemsLoop(items, unit, trail, nil), close_2)
	} else {
		return alCat(open, stringJoin(items, ", "), close_2)
	}
}

// Scan bytes of a rendered token to reject whitespace, commas, semicolons, and bracket delimiters.
// local
func xarSimpleScalarAtomLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		cc := alAt(s, i)
		if ((cc == 10) ||
			(cc == 13) ||
			(cc == 9) ||
			(cc == 32) ||
			(cc == 40) ||
			(cc == 41) ||
			(cc == 44) ||
			(cc == 59) ||
			(cc == 91) ||
			(cc == 93) ||
			(cc == 123) ||
			(cc == 125)) {
			return nil
		} else {
			return xarSimpleScalarAtomLoop(s, alWrap((i + 1)), n)
		}
	}
}

// True when S is a short (1..24 byte), single-line scalar token free of delimiters and whitespace.
func xarSimpleScalarAtomP(s string) bool {
	n := alLen(s)
	return ((n > 0) && (n <= 24) && alTruthy(xarSimpleScalarAtomLoop(s, 0, n)))
}

// True when every rendered item in ITEMS satisfies `xar-simple-scalar-atom-p`.
// local
func xarAllSimpleScalarAtomsP(items XarStrList) bool {
	if (items == nil) {
		return true
	} else if alTruthy(xarSimpleScalarAtomP(alHead(items))) {
		return xarAllSimpleScalarAtomsP(alTail(items))
	} else {
		return nil
	}
}

// Pack short scalar items onto indented lines up to PLIM columns per line, preserving commas and trailing-comma policy.
// local
func xarFmtDelimPackedLoop(items XarStrList, unit string, trail bool, plim int64, ulen int64, cur XarStrList, curLen int64, lines XarStrList) string {
	if (items == nil) {
		if (cur == nil) {
			return bytesConcat(reverse(lines))
		} else {
			lastLine := alCat(unit, stringJoin(reverse(cur), ", "), func() any { if alTruthy(trail) { return ",\n" }; return "\n" }())
			return bytesConcat(reverse(alCons(lastLine, lines)))
		}
	} else {
		it := alHead(items)
		rem := alTail(items)
		ilen := alLen(it)
		commaLen := func() any { if ((!(rem == nil)) || alTruthy(trail)) { return 1 }; return 0 }()
		if (cur == nil) {
			return xarFmtDelimPackedLoop(
				rem,
				unit,
				trail,
				plim,
				ulen,
				alCons(it, nil),
				alWrap((ulen + ilen)),
				lines,
			)
		} else {
			candLen := alWrap((curLen + alWrap((2 + ilen))))
			if (alWrap((candLen + commaLen)) <= plim) {
				return xarFmtDelimPackedLoop(rem, unit, trail, plim, ulen, alCons(it, cur), candLen, lines)
			} else {
				line := alCat(unit, stringJoin(reverse(cur), ", "), ",\n")
				return xarFmtDelimPackedLoop(
					rem,
					unit,
					trail,
					plim,
					ulen,
					alCons(it, nil),
					alWrap((ulen + ilen)),
					alCons(line, lines),
				)
			}
		}
	}
}

// Format OPEN + ITEMS + CLOSE like `xar-fmt-delim`, packing 4+ short scalar items onto compact wrapped lines.
func xarFmtDelimPacked(open string, close_2 string, items XarStrList, unit string, trail bool, limit int64) string {
	if (items == nil) {
		return alCat(open, close_2)
	} else if ((alTail(items) == nil) && (stringFind(alHead(items), "\n", 0) < 0)) {
		return alCat(open, alHead(items), close_2)
	} else if alTruthy(xarAnyItemOverP(items, 8192)) {
		return alCat(open, stringJoin(items, ", "), close_2)
	} else if (!(alTruthy(xarListNeedsWrapP(items, alWrap((alLen(open) + alLen(close_2))), limit)))) {
		return alCat(open, stringJoin(items, ", "), close_2)
	} else if ((xarProperListLen(items) >= 4) && alTruthy(xarAllSimpleScalarAtomsP(items))) {
		plim := func() any { if (limit > 80) { return 80 }; return limit }()
		return alCat(open, "\n", xarFmtDelimPackedLoop(items, unit, trail, plim, alLen(unit), nil, 0, nil), close_2)
	} else {
		return alCat(open, "\n", xarFmtDelimItemsLoop(items, unit, trail, nil), close_2)
	}
}

// Render wrapped binary-operator operands with trailing OP and no newline before `)` so Go ASI, JS/TS, Rust, Python, and Erlang all parse cleanly.
func xarFmtBinChainLoop(parts XarStrList, op string, unit string, first bool, acc XarStrList) string {
	if (parts == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := xarIndentCont(alHead(parts), unit)
		rem := alTail(parts)
		pfx := func() any { if alTruthy(first) { return "(" }; return unit }()
		endS := func() any { if (rem == nil) { return ")" }; return alCat(" ", op, "\n") }()
		return xarFmtBinChainLoop(rem, op, unit, nil, alCons(alCat(pfx, it, endS), acc))
	}
}

// Format an n-ary logical operator chain inline when short, or wrapped inside parens with trailing operators when long.
func xarFmtBinChain(parts XarStrList, op string, unit string, limit int64) string {
	sep := alCat(" ", op, " ")
	np := xarProperListLen(parts)
	gaps := func() any { if (np > 1) { return alWrap((np - 1)) }; return 0 }()
	if (!(alTruthy(xarListNeedsWrapP(parts, alWrap((2 + alWrap((alLen(op) * gaps)))), limit)))) {
		return alCat("(", stringJoin(parts, sep), ")")
	} else {
		return xarFmtBinChainLoop(parts, op, unit, true, nil)
	}
}

// Scan string S for any newline occurring at delimiter depth 0 outside quoted string literals.
func xarHasDepth0NlLoop(s string, i int64, n int64, depth int64, inStr int64, esc bool) bool {
	if (i >= n) {
		return nil
	} else {
		cc := alAt(s, i)
		if (!(inStr == 0)) {
			if alTruthy(esc) {
				return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, depth, inStr, nil)
			} else if (cc == 92) {
				return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, depth, inStr, true)
			} else if (cc == inStr) {
				return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, depth, 0, nil)
			} else {
				return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, depth, inStr, nil)
			}
		} else if ((cc == 34) || (cc == 39)) {
			return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, depth, cc, nil)
		} else if ((cc == 40) || (cc == 91) || (cc == 123)) {
			return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, alWrap((depth + 1)), 0, nil)
		} else if ((cc == 41) || (cc == 93) || (cc == 125)) {
			return xarHasDepth0NlLoop(
				s,
				alWrap((i + 1)),
				n,
				func() any { if (depth > 0) { return alWrap((depth - 1)) }; return 0 }(),
				0,
				nil,
			)
		} else if ((cc == 10) && (depth == 0)) {
			return true
		} else {
			return xarHasDepth0NlLoop(s, alWrap((i + 1)), n, depth, 0, nil)
		}
	}
}

// Parenthesize a multi-line Python condition whenever a newline occurs at delimiter depth 0 so `if`/`elif`/`case` headers stay syntax-valid.
func xarWrapPyCond(c string) string {
	if (stringFind(c, "\n", 0) < 0) {
		return c
	} else if alTruthy(xarHasDepth0NlLoop(c, 0, alLen(c), 0, 0, nil)) {
		return alCat("(\n    ", xarIndentCont(c, "    "), "\n)")
	} else {
		return c
	}
}

// Convert a 0..15 nibble into its lowercase ASCII hexadecimal byte.
func xarHexNibble(v int64) string {
	if (v < 10) {
		return bytesByte(alWrap((48 + v)))
	} else {
		return bytesByte(alWrap((87 + v)))
	}
}

// Escape quotes, backslashes, and ASCII control bytes for double-quoted target string literals.
func xarEscapeCtrl(cc int64) string {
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
		return alCat("\\x", xarHexNibble((alShr(cc, 4) & 15)), xarHexNibble((cc & 15)))
	}
}

// Tail-recursively slice and escape a byte string into a double-quoted host string literal.
func xarEscapeStrLoop(s string, i int64, n int64, seg int64, acc XarStrList) string {
	if (i >= n) {
		acc2 := xarCoreMFlush(s, seg, i, acc)
		return bytesConcat(alCons("\"", reverse(alCons("\"", acc2))))
	} else {
		cc := alAt(s, i)
		if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarEscapeStrLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xarEscapeCtrl(cc), acc2))
		} else {
			return xarEscapeStrLoop(s, alWrap((i + 1)), n, seg, acc)
		}
	}
}

// Render an Alien string as a double-quoted literal with standard escapes for quotes, backslashes,
// and control bytes.
func xarEscapeStr(s string) string {
	return xarEscapeStrLoop(s, 0, alLen(s), 0, nil)
}

// ---- non-UTF-8 string bytes -------------------------------------------------------------------------------------
// Alien strings are byte strings. Python/JS/TS/Rust source must be valid UTF-8, so every byte of the rendered text that
// is not part of a well-formed UTF-8 sequence is written as an escape: Python/JS/TS use the surrogateescape convention
// the views' al_* helpers already assume (byte 0xB -> U+DC<B>, `\udcXX`); Rust (str literals cannot hold raw bytes)
// uses U+FFFD (`\u{FFFD}`), a documented lossy view. Well-formed sequences pass through untouched.
// Verify that a byte at the given index is in bounds and within an inclusive UTF-8 byte range.
func xarContP(s any, i any, n any, lo any, hi any) any {
	return ((i < n) && (alAt(s, i) >= lo) && (alAt(s, i) <= hi))
}

// Return the valid UTF-8 sequence length (1..4) starting at the current offset, or 0 for
// ill-formed/surrogate/overlong bytes.
func xarUtf8SeqLen(s any, i any, n any) any {
	c := alAt(s, i)
	if (c < 128) {
		return 1
	} else if ((c >= 194) && (c <= 223)) {
		if alTruthy(xarContP(s, alWrap((i + 1)), n, 128, 191)) {
			return 2
		} else {
			return 0
		}
	} else if (c == 224) {
		if (alTruthy(xarContP(s, alWrap((i + 1)), n, 160, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if (c == 237) {
		if (alTruthy(xarContP(s, alWrap((i + 1)), n, 128, 159)) &&
			alTruthy(xarContP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if ((c >= 225) && (c <= 239)) {
		if (alTruthy(xarContP(s, alWrap((i + 1)), n, 128, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if (c == 240) {
		if (alTruthy(xarContP(s, alWrap((i + 1)), n, 144, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else if ((c >= 241) && (c <= 243)) {
		if (alTruthy(xarContP(s, alWrap((i + 1)), n, 128, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else if (c == 244) {
		if (alTruthy(xarContP(s, alWrap((i + 1)), n, 128, 143)) &&
			alTruthy(xarContP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xarContP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Format an isolated non-UTF-8 byte as `\udcXX` surrogateescape (Py/JS/TS) or `\u{FFFD}` (Rust).
func xarBadByteEsc(c any, lang any) any {
	if alEqual(lang, "rust") {
		return "\\u{FFFD}"
	} else {
		return alCat("\\udc", xarHexNibble((alShr(c, 4) & 15)), xarHexNibble((c & 15)))
	}
}

// Format a 2- or 3-byte UTF-8 bidi control sequence as a Rust `\u{XXXX}` or Py/JS/TS `\uXXXX` escape.
// local
func xarBidiEsc(s string, i int64, bk int64, lang string) string {
	c0 := alAt(s, i)
	c1 := alAt(s, alWrap((i + 1)))
	cp := func() any { if (bk == 2) { return (alWrap(alShl((c0 & 31), 6)) | (c1 & 63)) }; return ((alWrap(alShl((c0 & 15), 12)) | alWrap(alShl((c1 & 63), 6))) | (alAt(s, alWrap((i + 2))) & 63)) }()
	h := alCat(xarHexNibble((alShr(cp, 12) & 15)), xarHexNibble((alShr(cp, 8) & 15)), xarHexNibble((alShr(cp, 4) & 15)), xarHexNibble((cp & 15)))
	if alEqual(lang, "rust") {
		return alCat("\\u{", h, "}")
	} else {
		return alCat("\\u", h)
	}
}

// SWAR fast-path scanning 4 bytes at a time with `0x80808080` to skip pure-ASCII spans in string literals.
func xarAsciiScan4(s any, i any, lim any) any {
	if (i > lim) {
		return i
	} else if ((bytesU32At(s, i) & 2155905152) == 0) {
		return xarAsciiScan4(s, alWrap((i + 4)), lim)
	} else {
		return i
	}
}

// Find the first non-ASCII byte (>= 128) at or after `i` by combining 4-byte SWAR scanning with a scalar tail scan.
func xarFindNonAscii(s any, i any, n any) any {
	i0 := xarAsciiScan4(s, i, alWrap((n - 4)))
	return xarFindNonAsciiTail(s, i0, n)
}

// Finish scanning for a byte >= 128 one byte at a time after `xar-ascii-scan4` stops at a high bit or the final <4 bytes.
func xarFindNonAsciiTail(s any, i any, n any) any {
	if (i >= n) {
		return n
	} else if (alAt(s, i) >= 128) {
		return i
	} else {
		return xarFindNonAsciiTail(s, alWrap((i + 1)), n)
	}
}

// Find the next NUL once per span; n is the sentinel when no more remain.
// local
func xarFindNul(s string, i int64, n int64) int64 {
	p := bytesFindByte(s, i, 0)
	if (p < 0) {
		return n
	} else {
		return p
	}
}

// Preserve valid UTF-8, escaping malformed bytes and replacing raw NULs without rescanning the suffix.
// local
func xarFixBytesLoop(s string, i int64, n int64, seg int64, nul int64, lang string, acc XarStrList) string {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(xarCoreMFlush(s, seg, n, acc)))
		}
	} else {
		c := alAt(s, i)
		if (c == 0) {
			next := alWrap((i + 1))
			return xarFixBytesLoop(
				s,
				next,
				n,
				next,
				xarFindNul(s, next, n),
				lang,
				alCons("?", xarCoreMFlush(s, seg, i, acc)),
			)
		} else if (c < 128) {
			return xarFixBytesLoop(s, xarFindNonAscii(s, alWrap((i + 1)), nul), n, seg, nul, lang, acc)
		} else {
			bk := xarCppBidiLen(s, i, n)
			if (bk > 0) {
				return xarFixBytesLoop(
					s,
					alWrap((i + bk)),
					n,
					alWrap((i + bk)),
					nul,
					lang,
					alCons(xarBidiEsc(s, i, bk, lang), xarCoreMFlush(s, seg, i, acc)),
				)
			} else {
				k := xarUtf8SeqLen(s, i, n)
				if (k > 0) {
					return xarFixBytesLoop(s, alWrap((i + k)), n, seg, nul, lang, acc)
				} else {
					return xarFixBytesLoop(
						s,
						alWrap((i + 1)),
						n,
						alWrap((i + 1)),
						nul,
						lang,
						alCons(xarBadByteEsc(c, lang), xarCoreMFlush(s, seg, i, acc)),
					)
				}
			}
		}
	}
}

// Sanitize rendered target source so every non-UTF-8 byte becomes a valid host escape sequence and
// zero raw NUL bytes remain.
func xarFixBytes(s string, lang string) string {
	n := alLen(s)
	nul := xarFindNul(s, 0, n)
	p := xarFindNonAscii(s, 0, nul)
	if (p >= n) {
		return s
	} else {
		return xarFixBytesLoop(s, p, n, 0, nul, lang, nil)
	}
}

// Tail-recursively populate a unique map-backed membership set from a list of keys.
// !unique: m: (!map a bool), -> (!map a bool)
func xarListToSetLoop[A any](xs []A, m map[A]bool) map[A]bool {
	if (xs == nil) {
		return m
	} else {
		return xarListToSetLoop(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Convert a list of keys into an O(1)-lookup map set.
func xarListToSet[A any](xs []A) map[A]bool {
	return xarListToSetLoop(xs, map[any]any{})
}

// Tail-recursively copy vector elements from back to front into a cons list.
func xarVecToListLoop[A any](v []A, i int64, acc []A) []A {
	if (i < 0) {
		return acc
	} else {
		return xarVecToListLoop(v, alWrap((i - 1)), alCons(alAt(v, i), acc))
	}
}

// Convert a vector into a proper list preserving element order.
func xarVecToList[A any](v []A) []A {
	return xarVecToListLoop(v, alWrap((alLen(v) - 1)), nil)
}

// Detect the 3-byte UTF-8 U+2028/U+2029 line/paragraph separators (E2 80 A8/A9) that start at byte I.
// local
func xarCoreMLsPsP(s any, i any, n any, cc any) bool {
	return ((cc == 226) &&
		(alWrap((i + 2)) < n) &&
		(alAt(s, alWrap((i + 1))) == 128) &&
		((alAt(s, alWrap((i + 2))) == 168) || (alAt(s, alWrap((i + 2))) == 169)))
}

// Collapse whitespace (including UTF-8 U+2028/U+2029), replace NUL and ill-formed UTF-8 bytes, and
// truncate to 120 bytes for `--annotate` comments.
func xarCompactStrLoop(s any, i any, n any, seg any, acc any, lastWs any) any {
	if ((i >= n) || (i >= 120)) {
		acc2 := xarCoreMFlush(s, seg, i, acc)
		out := func() any { if ((acc == nil) && (seg == 0) && (i >= n)) { return s }; return bytesConcat(reverse(acc2)) }()
		if (i < n) {
			return alCat(out, "...")
		} else {
			return out
		}
	} else {
		cc := alAt(s, i)
		if (cc == 0) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarCompactStrLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons("?", acc2), nil)
		} else if alTruthy(xarCoreMLsPsP(s, i, n, cc)) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarCompactStrLoop(
				s,
				alWrap((i + 3)),
				n,
				alWrap((i + 3)),
				func() any { if alTruthy(lastWs) { return acc2 }; return alCons(" ", acc2) }(),
				true,
			)
		} else if ((cc == 10) || (cc == 13) || (cc == 9) || (cc == 32)) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarCompactStrLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				func() any { if alTruthy(lastWs) { return acc2 }; return alCons(" ", acc2) }(),
				true,
			)
		} else if (cc >= 128) {
			bk := xarCppBidiLen(s, i, n)
			if (bk > 0) {
				acc2 := xarCoreMFlush(s, seg, i, acc)
				return xarCompactStrLoop(s, alWrap((i + bk)), n, alWrap((i + bk)), alCons("?", acc2), nil)
			} else {
				k := xarUtf8SeqLen(s, i, n)
				if (k > 0) {
					return xarCompactStrLoop(s, alWrap((i + k)), n, seg, acc, nil)
				} else {
					acc2 := xarCoreMFlush(s, seg, i, acc)
					return xarCompactStrLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons("?", acc2), nil)
				}
			}
		} else {
			return xarCompactStrLoop(s, alWrap((i + 1)), n, seg, acc, nil)
		}
	}
}

// Strip line breaks (including U+2028/U+2029), NUL bytes, bidi control characters, and ill-formed UTF-8 bytes, and break `*/`
// and `/*` inside block comments so rendered comments stay syntactically safe across all targets (including Rust nested comments).
func xarSanitizeCommentLoop(s any, i any, n any, seg any, isBlock any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(xarCoreMFlush(s, seg, i, acc)))
		}
	} else {
		cc := alAt(s, i)
		if (cc == 0) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarSanitizeCommentLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), isBlock, alCons("?", acc2))
		} else if ((cc == 10) || (cc == 13)) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarSanitizeCommentLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), isBlock, alCons(" ", acc2))
		} else if alTruthy(xarCoreMLsPsP(s, i, n, cc)) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			return xarSanitizeCommentLoop(s, alWrap((i + 3)), n, alWrap((i + 3)), isBlock, alCons(" ", acc2))
		} else if (alTruthy(isBlock) &&
			(alWrap((i + 1)) < n) &&
			alTruthy(func() any {
				d := alAt(s, alWrap((i + 1)))
				return (((cc == 42) && (d == 47)) || ((cc == 47) && (d == 42)))
			}())) {
			acc2 := xarCoreMFlush(s, seg, alWrap((i + 1)), acc)
			return xarSanitizeCommentLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), isBlock, alCons(" ", acc2))
		} else if (cc >= 128) {
			bk := xarCppBidiLen(s, i, n)
			if (bk > 0) {
				acc2 := xarCoreMFlush(s, seg, i, acc)
				return xarSanitizeCommentLoop(s, alWrap((i + bk)), n, alWrap((i + bk)), isBlock, alCons("?", acc2))
			} else {
				k := xarUtf8SeqLen(s, i, n)
				if (k > 0) {
					return xarSanitizeCommentLoop(s, alWrap((i + k)), n, seg, isBlock, acc)
				} else {
					acc2 := xarCoreMFlush(s, seg, i, acc)
					return xarSanitizeCommentLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), isBlock, alCons("?", acc2))
				}
			}
		} else {
			return xarSanitizeCommentLoop(s, alWrap((i + 1)), n, seg, isBlock, acc)
		}
	}
}

// Make arbitrary text safe to embed inside a single-line or block comment in any target language.
func xarSanitizeComment(s any, isBlock any) any {
	return xarSanitizeCommentLoop(s, 0, alLen(s), 0, isBlock, nil)
}

// Format a single-line source annotation comment showing the original Alien S-expression for
// `--annotate`.
func xarAnnotateLine(form any, lang any) any {
	if alTruthy(xarT11SynthDefP(form)) {
		return ""
	} else {
		pfx := func() any {
			if alEqual(lang, "py") {
				return "# Alien: "
			} else if alEqual(lang, "erl") {
				return "% Alien: "
			} else if alEqual(lang, "compact") {
				return "; Alien: "
			} else {
				return "// Alien: "
			}
		}()
		raw := formatSexp(xarT11SrcView(form))
		cmp := xarCompactStrLoop(raw, 0, alLen(raw), 0, nil, nil)
		return alCat(pfx, cmp, "\n")
	}
}

// True for a shared default function the Wave-T11 desugaring synthesized (a `def-` whose name has the
// `-default-` stem), which `--annotate` must never present as user source.
func xarT11SynthDefP(form any) bool {
	return (pairp(form) &&
		symbolp(alHead(form)) &&
		alEqual(alStr(alHead(form)), "def-") &&
		pairp(alTail(form)) &&
		alTruthy(func() any {
			h := alHead(alTail(form))
			return (stringFind(
				stringDowncase(alStr(func() any { if pairp(h) { return alHead(h) }; return h }())),
				"-default-",
				0,
			) >= 0)
		}()))
}

// Source view of a prepared form for `--annotate`: drop internal markers and synthesized default
// stubs, and spell checked numeric helper calls back as the arithmetic they stand for.
func xarT11SrcView(form any) any {
	if (!pairp(form)) {
		return form
	} else if (alTruthy(xarProperListP(form)) &&
		alTruthy(xarImplFormP(form)) &&
		(!(xarImplDefaultStubLows(form) == nil))) {
		return xarT11SrcViewList(
			xarFilter(
				form,
				func(d any) any {
					return (!(alTruthy(xarT11MarkerP(d)) ||
						(pairp(d) && alTruthy(xarNpDefP(d)) && alTruthy(xarImplMemberStubP(form, d)))))
				},
			),
			nil,
		)
	} else if (symbolp(alHead(form)) && alTruthy(xarT11HelperOp(alStr(alHead(form))))) {
		op := xarT11HelperOp(alStr(alHead(form)))
		args := xarT11SrcViewList(alTail(form), nil)
		if (alEqual(op, "from") && pairp(args)) {
			return alHead(args)
		} else if (pairp(args) &&
			pairp(alHead(args)) &&
			symbolp(alHead(alHead(args))) &&
			alEqual(alStr(alHead(alHead(args))), op) &&
			alTruthy(xarStrInListP(op, []any{"+", "-", "*"}))) {
			return alCons(alHead(alHead(args)), xarAppendFast(alTail(alHead(args)), alTail(args)))
		} else {
			return alCons(alSym(op), args)
		}
	} else {
		return xarT11SrcViewList(form, nil)
	}
}

// Map `xar-t11-src-view` over a proper or dotted list while dropping internal Wave-T11 markers.
// local
func xarT11SrcViewList(xs any, acc any) any {
	if (!pairp(xs)) {
		return xarRevAppend(acc, xarT11SrcView(xs))
	} else if alTruthy(xarT11MarkerP(alHead(xs))) {
		return xarT11SrcViewList(alTail(xs), acc)
	} else {
		return xarT11SrcViewList(alTail(xs), alCons(xarT11SrcView(alHead(xs)), acc))
	}
}

// Source operator of a checked numeric helper name (`al-int-add` -> `+`), or `nil`.
// local
func xarT11HelperOp(nm string) any {
	if alTruthy(xarStrEq2(nm, "al-int-add", "al-num-add")) {
		return "+"
	} else if alTruthy(xarStrEq2(nm, "al-int-sub", "al-num-sub")) {
		return "-"
	} else if alTruthy(xarStrEq2(nm, "al-int-mul", "al-num-mul")) {
		return "*"
	} else if alEqual(nm, "al-num-from") {
		return "from"
	} else if alEqual(nm, "al-num-lt") {
		return "<"
	} else if alEqual(nm, "al-num-gt") {
		return ">"
	} else if alEqual(nm, "al-num-le") {
		return "<="
	} else if alEqual(nm, "al-num-ge") {
		return ">="
	} else {
		return nil
	}
}

// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
func xarSkipShebang(s any, n any) any {
	if ((n >= 2) && (alAt(s, 0) == 35) && (alAt(s, 1) == 33)) {
		nl := bytesFindByte(s, 2, 10)
		if (nl < 0) {
			return n
		} else {
			return alWrap((nl + 1))
		}
	} else {
		return 0
	}
}

// Advance past ASCII whitespace and `;`-to-newline comments during raw-source scanning.
func xarSkipWs(s any, idx any, n any) any {
	p := bytesSkipWs(s, idx)
	if (p >= n) {
		return n
	} else if (alAt(s, p) == 59) {
		nl := bytesFindByte(s, alWrap((p + 1)), 10)
		if (nl < 0) {
			return n
		} else {
			return xarSkipWs(s, alWrap((nl + 1)), n)
		}
	} else {
		return p
	}
}

// Locate the first backslash before a closing quote, or return -1 when the string needs no
// unescaping.
func xarFindBsBefore(s any, idx any, end any) any {
	if (idx >= end) {
		return -1
	} else if (alAt(s, idx) == 92) {
		return idx
	} else {
		return xarFindBsBefore(s, alWrap((idx + 1)), end)
	}
}

// |...| raw-text token scanner for the span-preserving rewriters below: at a token start `|` the token runs to the matching
// unescaped `|` (backslash escapes the next byte), exactly like the compiler's reader; elsewhere `|` is an ordinary atom byte.
func xarBarEnd(s any, i any, n any) any {
	if (i >= n) {
		return n
	} else {
		c := alAt(s, i)
		if (c == 92) {
			return xarBarEnd(s, alWrap((i + 2)), n)
		} else if (c == 124) {
			return alWrap((i + 1))
		} else {
			return xarBarEnd(s, alWrap((i + 1)), n)
		}
	}
}

// Return the end offset of an atom token, matching `|...|` escaped symbols identically to the
// compiler reader.
func xarAtomEnd(s any, i any, n any, from any) any {
	if (alAt(s, i) == 124) {
		return xarBarEnd(s, alWrap((i + 1)), n)
	} else {
		return bytesScanAtom(s, from)
	}
}

// Skip a balanced S-expression body (starting with `depth >= 1` inside `(`) using native scanners.
// local
func xarFastSkipSexpr(src string, idx int64, n int64, depth int64) int64 {
	p := bytesSkipWs(src, idx)
	if (p >= n) {
		return n
	} else {
		cc := alAt(src, p)
		if (cc == 41) {
			if (depth <= 1) {
				return alWrap((p + 1))
			} else {
				return xarFastSkipSexpr(src, alWrap((p + 1)), n, alWrap((depth - 1)))
			}
		} else if (cc == 40) {
			return xarFastSkipSexpr(src, alWrap((p + 1)), n, alWrap((depth + 1)))
		} else if (cc == 59) {
			nl := bytesFindByte(src, alWrap((p + 1)), 10)
			if (nl < 0) {
				return n
			} else {
				return xarFastSkipSexpr(src, alWrap((nl + 1)), n, depth)
			}
		} else if (cc == 34) {
			return xarFastSkipSexpr(src, xarCsSkipStr(src, alWrap((p + 1)), n), n, depth)
		} else if (cc == 124) {
			return xarFastSkipSexpr(src, xarBarEnd(src, alWrap((p + 1)), n), n, depth)
		} else if ((cc == 35) && (alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 40)) {
			return xarFastSkipSexpr(src, alWrap((p + 2)), n, alWrap((depth + 1)))
		} else if ((cc == 39) || (cc == 96)) {
			return xarFastSkipSexpr(src, alWrap((p + 1)), n, depth)
		} else if (cc == 44) {
			step := func() any { if ((alWrap((p + 1)) < n) && (alAt(src, alWrap((p + 1))) == 64)) { return 2 }; return 1 }()
			return xarFastSkipSexpr(src, alWrap((p + step)), n, depth)
		} else {
			end := bytesScanAtom(src, alWrap((p + 1)))
			return xarFastSkipSexpr(
				src,
				func() any { if (end <= p) { return alWrap((p + 1)) }; return end }(),
				n,
				depth,
			)
		}
	}
}

// Reader: the compiler's own builtin parse-lisp (authoritative). The only adaptation is the renderer's AST convention for
// vector literals: #(a b) is carried as (__xa_vec_lit a b).
// Tail-recursively rewrite vector literals inside a cons list (preserving dotted tails) into
// `(__xa_vec_lit ...)` forms.
func xarVlList(x any, acc any) any {
	if pairp(x) {
		return xarVlList(alTail(x), alCons(xarVl(alHead(x)), acc))
	} else {
		return xarRevAppend(acc, xarVl(x))
	}
}

// Rewrite a parsed vector literal into the renderer's `(__xa_vec_lit elem ...)` AST representation.
func xarVlVec(v any, i any, acc any) any {
	if (i < 0) {
		return alCons(alSym("__xa_vec_lit"), acc)
	} else {
		return xarVlVec(v, alWrap((i - 1)), alCons(xarVl(alAt(v, i)), acc))
	}
}

// Recursively adapt `parse-lisp` output by converting vector literals into `(__xa_vec_lit ...)` AST
// nodes.
func xarVl(x any) any {
	if pairp(x) {
		return xarVlList(x, nil)
	} else if vecp(x) {
		return xarVlVec(x, alWrap((alLen(x) - 1)), nil)
	} else {
		return x
	}
}

// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
func xarLcFirst(msg any) any {
	if (stringp(msg) && (alLen(msg) > 0)) {
		return alCat(stringDowncase(alSub(msg, 0, 1)), alSub(msg, 1, alLen(msg)))
	} else {
		return msg
	}
}

// Zero-allocation check: does parsed AST contain any vector literal #( ... )?
func xarHasVecLoop(x any) any {
	if pairp(x) {
		a := alHead(x)
		if (vecp(a) || (pairp(a) && alTruthy(xarHasVecLoop(a)))) {
			return true
		} else {
			return xarHasVecLoop(alTail(x))
		}
	} else if vecp(x) {
		return true
	} else {
		return nil
	}
}

// Push vector elements onto an explicit `#(expr call-depth total-depth)` worklist in O(1) stack.
// local
func xarAstDepthPushVec(v any, i int64, d int64, t1 int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		el := alAt(v, i)
		return xarAstDepthPushVec(
			v,
			alWrap((i - 1)),
			d,
			t1,
			func() any { if (pairp(el) || vecp(el)) { return alCons([]any{el, d, t1}, stk) }; return stk }(),
		)
	}
}

// Push compound child `x` onto worklist `stk` at `(d, tot)` if it is a list or vector.
// local
func xarAstDepthPush(x any, d int64, tot int64, stk any) any {
	if (pairp(x) || vecp(x)) {
		return alCons([]any{x, d, tot}, stk)
	} else {
		return stk
	}
}

// Push every `(cond ...)` clause onto worklist `stk`: tests increment call depth, clause bodies stay tail-flattened.
// local
func xarAstDepthPushCond(cs any, d int64, t1 int64, stk any) any {
	if (!pairp(cs)) {
		return xarAstDepthPush(cs, alWrap((d + 1)), t1, stk)
	} else {
		cl := alHead(cs)
		return xarAstDepthPushCond(
			alTail(cs),
			d,
			t1,
			func() any { if pairp(cl) { return xarAstDepthPush(alHead(cl), alWrap((d + 1)), t1, xarAstDepthPush(alTail(cl), d, t1, stk)) }; return xarAstDepthPush(cl, alWrap((d + 1)), t1, stk) }(),
		)
	}
}

// Return true when non-flattened AST call depth exceeds `cap` (2048) or total nesting exceeds `tot-cap` (8192) (O(1) stack).
// Tail-flattened `if`/`cond` bodies, `cons` tails, `quote` payloads, and `#(...)` vectors count against `tot-cap` only.
// local
func xarAstDepthExceedsP(stk any, cap_2 int64, totCap int64) bool {
	if (stk == nil) {
		return nil
	} else {
		item := alHead(stk)
		x := alAt(item, 0)
		d := alAt(item, 1)
		tot := alAt(item, 2)
		rest := alTail(stk)
		if ((d > cap_2) || (tot > totCap)) {
			return true
		} else if pairp(x) {
			a := alHead(x)
			b := alTail(x)
			if (alEq(a, alSym("if")) &&
				pairp(b) &&
				pairp(alTail(b)) &&
				((alTail(alTail(b)) == nil) || (pairp(alTail(alTail(b))) && (alTail(alTail(alTail(b))) == nil)))) {
				s1 := func() any { if pairp(alTail(alTail(b))) { return xarAstDepthPush(alHead(alTail(alTail(b))), d, alWrap((tot + 1)), rest) }; return rest }()
				s2 := xarAstDepthPush(alHead(alTail(b)), d, alWrap((tot + 1)), s1)
				s3 := xarAstDepthPush(alHead(b), alWrap((d + 1)), alWrap((tot + 1)), s2)
				return xarAstDepthExceedsP(s3, cap_2, totCap)
			} else if (alEq(a, alSym("cond")) && pairp(b)) {
				return xarAstDepthExceedsP(xarAstDepthPushCond(b, d, alWrap((tot + 1)), rest), cap_2, totCap)
			} else if (alEq(a, alSym("cons")) && pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
				s1 := xarAstDepthPush(alHead(alTail(b)), d, alWrap((tot + 1)), rest)
				s2 := xarAstDepthPush(alHead(b), alWrap((d + 1)), alWrap((tot + 1)), s1)
				return xarAstDepthExceedsP(s2, cap_2, totCap)
			} else if (alEq(a, alSym("quote")) && pairp(b) && (alTail(b) == nil)) {
				return xarAstDepthExceedsP(xarAstDepthPush(alHead(b), d, alWrap((tot + 1)), rest), cap_2, totCap)
			} else {
				s1 := xarAstDepthPush(b, d, tot, rest)
				s2 := xarAstDepthPush(a, alWrap((d + 1)), alWrap((tot + 1)), s1)
				return xarAstDepthExceedsP(s2, cap_2, totCap)
			}
		} else if vecp(x) {
			return xarAstDepthExceedsP(
				xarAstDepthPushVec(x, alWrap((alLen(x) - 1)), d, alWrap((tot + 1)), rest),
				cap_2,
				totCap,
			)
		} else {
			return xarAstDepthExceedsP(rest, cap_2, totCap)
		}
	}
}

// Parse Alien source via pure `try-parse-lisp`, enforcing AST nesting caps (2048 call / 8192 total), normalizing vector literals, and
// lower-casing error text.
func xarParseLisp(src string) XarParseRes {
	r := tryParseLisp(src)
	if alEq(alAt(r, 0), alSym("ok")) {
		ast := alAt(r, 1)
		if alTruthy(xarAstDepthExceedsP([]any{[]any{ast, 0, 0}}, 2048, 8192)) {
			return alCons(nil, "AST nesting depth exceeds maximum (2048)")
		} else {
			return alCons(true, func() any { if ((stringFind(src, "#(", 0) < 0) || (!alTruthy(xarHasVecLoop(ast)))) { return ast }; return xarVl(ast) }())
		}
	} else {
		return alCons(nil, xarLcFirst(alAt(r, 1)))
	}
}

// Reserved Python 3 keywords (including soft keywords `match`/`case`/`type`) that cannot be emitted
// as bare identifiers.
func xarKwPy() map[any]any {
	return xarListToSet(
		[]any{
			"False",
			"None",
			"True",
			"and",
			"as",
			"assert",
			"async",
			"await",
			"break",
			"class",
			"continue",
			"def",
			"del",
			"elif",
			"else",
			"except",
			"finally",
			"for",
			"from",
			"global",
			"if",
			"import",
			"in",
			"is",
			"lambda",
			"nonlocal",
			"not",
			"or",
			"pass",
			"raise",
			"return",
			"try",
			"while",
			"with",
			"yield",
			"match",
			"case",
			"type",
		},
	)
}

// Reserved JavaScript/TypeScript keywords and strict-mode forbidden identifiers.
func xarKwJs() map[any]any {
	return xarListToSet(
		[]any{
			"var",
			"let",
			"const",
			"function",
			"return",
			"class",
			"new",
			"delete",
			"in",
			"of",
			"default",
			"switch",
			"case",
			"break",
			"continue",
			"try",
			"catch",
			"finally",
			"throw",
			"typeof",
			"void",
			"this",
			"super",
			"import",
			"export",
			"null",
			"true",
			"false",
			"do",
			"while",
			"for",
			"if",
			"else",
			"with",
			"yield",
			"await",
			"async",
			"enum",
			"interface",
			"package",
			"private",
			"protected",
			"public",
			"static",
			"implements",
			"debugger",
			"arguments",
			"eval",
			"extends",
			"instanceof",
		},
	)
}

// Reserved Rust keywords (including strict and reserved-for-future keywords).
func xarKwRust() map[any]any {
	return xarListToSet(
		[]any{
			"fn",
			"let",
			"mut",
			"match",
			"if",
			"else",
			"loop",
			"while",
			"for",
			"in",
			"return",
			"struct",
			"enum",
			"impl",
			"trait",
			"pub",
			"use",
			"mod",
			"type",
			"const",
			"static",
			"ref",
			"move",
			"self",
			"Self",
			"super",
			"crate",
			"where",
			"as",
			"break",
			"continue",
			"true",
			"false",
			"async",
			"await",
			"dyn",
			"box",
			"extern",
			"unsafe",
			"abstract",
			"become",
			"do",
			"final",
			"macro",
			"override",
			"priv",
			"try",
			"typeof",
			"unsized",
			"virtual",
			"yield",
		},
	)
}

// Return the reserved-keyword map for the selected target language.
func xarKwMap(lang string) map[any]any {
	if alEqual(lang, "py") {
		return xarKwPy()
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return xarKwJs()
	} else {
		return xarKwRust()
	}
}

// Test whether an ASCII byte is alphanumeric or an underscore.
func xarIsAlnumOrUnder(cc any) any {
	return (((cc >= 97) && (cc <= 122)) ||
		((cc >= 65) && (cc <= 90)) ||
		((cc >= 48) && (cc <= 57)) ||
		(cc == 95))
}

// Uppercase an ASCII lowercase letter byte while leaving other bytes unchanged.
func xarCapCc(cc any) any {
	if ((cc >= 97) && (cc <= 122)) {
		return bytesByte(alWrap((cc - 32)))
	} else {
		return bytesByte(cc)
	}
}

// Return true for targets that use camelCase identifier sanitization (JS and TS).
func xarIsCamel(lang any) any {
	return xarStrEq2(lang, "js", "ts")
}

// Map Lisp punctuation (`?`, `!`, `+`, `*`, `/`, `<`, `>`, `=`, `.`, `:`) to valid snake_case or
// camelCase identifier tokens.
func xarSanSpecial(cc any, camel any, hasOut any) any {
	__xar_case_k := cc
	switch __xar_case_k {
	case 63:
		if alTruthy(camel) {
			return "P"
		} else {
			return "_p"
		}
	case 33:
		if alTruthy(camel) {
			return "Bang"
		} else {
			return "_bang"
		}
	case 43:
		if alTruthy(camel) {
			return "Plus"
		} else {
			return "_plus_"
		}
	case 42:
		if alTruthy(camel) {
			return "Star"
		} else {
			return "_star_"
		}
	case 47:
		if alTruthy(camel) {
			return "Div"
		} else {
			return "_div_"
		}
	case 60:
		if alTruthy(camel) {
			return "Lt"
		} else {
			return "_lt_"
		}
	case 62:
		if alTruthy(camel) {
			return "Gt"
		} else {
			return "_gt_"
		}
	case 61:
		if alTruthy(camel) {
			return "Eq"
		} else {
			return "_eq_"
		}
	case 46:
		if alTruthy(camel) {
			return "Dot"
		} else {
			return "_dot_"
		}
	case 58:
		return "_"
	default:
		if alTruthy(hasOut) {
			return "_"
		} else {
			return "_"
		}
	}
}

// Tail-recursively sanitize an Alien symbol into a valid snake_case or camelCase identifier, turning
// `->` into `to`/`_to_`.
func xarSanLoop(s any, i any, n any, seg any, camel any, capNext any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(xarCoreMFlush(s, seg, i, acc)))
		}
	} else {
		cc := alAt(s, i)
		if ((cc == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 62)) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			tok := func() any { if alTruthy(camel) { return func() any { if (acc2 == nil) { return "to" }; return "To" }() }; return "_to_" }()
			return xarSanLoop(s, alWrap((i + 2)), n, alWrap((i + 2)), camel, camel, alCons(tok, acc2))
		} else if (cc == 45) {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			if alTruthy(camel) {
				return xarSanLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					camel,
					(!(acc2 == nil)),
					func() any { if (acc2 == nil) { return alCons("_", acc2) }; return acc2 }(),
				)
			} else {
				return xarSanLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), camel, nil, alCons("_", acc2))
			}
		} else if alTruthy(xarIsAlnumOrUnder(cc)) {
			if (alTruthy(capNext) && (cc >= 97) && (cc <= 122)) {
				acc2 := xarCoreMFlush(s, seg, i, acc)
				return xarSanLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), camel, nil, alCons(xarCapCc(cc), acc2))
			} else {
				return xarSanLoop(s, alWrap((i + 1)), n, seg, camel, nil, acc)
			}
		} else {
			acc2 := xarCoreMFlush(s, seg, i, acc)
			tok := xarSanSpecial(cc, camel, (!(acc2 == nil)))
			return xarSanLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), camel, nil, alCons(tok, acc2))
		}
	}
}

// Ensure a sanitized identifier is non-empty, does not start with a digit, and does not collide with
// a target keyword.
func xarFixIdentHead(s any, kw any) any {
	s1 := func() any { if (alLen(s) == 0) { return "_" }; return s }()
	c0 := alAt(s1, 0)
	s2 := func() any { if ((c0 >= 48) && (c0 <= 57)) { return alCat("_", s1) }; return s1 }()
	if alHas(kw, s2) {
		return alCat(s2, "_")
	} else {
		return s2
	}
}

// Find the byte index of the last `/` in a symbol name, or -1 if none exists.
func xarLastSlashLoop(s any, i any, n any, last any) any {
	if (i >= n) {
		return last
	} else {
		return xarLastSlashLoop(
			s,
			alWrap((i + 1)),
			n,
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Return the `mod/member` split index of a symbol name (its last `/`), or -1 for slash-free names and
// the division operators `/`, `fx/` and `f64/`.
// local
func xarCoreMSymSlash(raw any, n any) any {
	if (alEqual(raw, "/") ||
		alEqual(raw, "fx/") ||
		alEqual(raw, "f64/") ||
		(bytesFindByte(raw, 0, 47) < 0)) {
		return -1
	} else {
		return xarLastSlashLoop(raw, 0, n, -1)
	}
}

// Split an optional `alias/` qualifier from head symbol HN, returning `(values prefix bare)` with `""` when unqualified.
func xarBareHead(hn string) (any, any) {
	n := alLen(hn)
	sl := xarCoreMSymSlash(hn, n)
	if ((sl > 0) && (alWrap((sl + 1)) < n)) {
		return alSub(hn, 0, sl), alSub(hn, alWrap((sl + 1)), n)
	} else {
		return "", hn
	}
}

// Split a dotted module path (e.g. `a.b.c`) into its component segment strings.
func xarSplitDotLoop(s string, i int64, n int64, start int64, acc XarStrList) XarStrList {
	if (i >= n) {
		return reverse(alCons(alSub(s, start, n), acc))
	} else if (alAt(s, i) == 46) {
		return xarSplitDotLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(alSub(s, start, i), acc))
	} else {
		return xarSplitDotLoop(s, alWrap((i + 1)), n, start, acc)
	}
}

// Sanitize each segment of a dotted module path into a target-valid identifier.
func xarFmtModSegs(segs XarStrList, lang string, kw map[any]any, acc XarStrList) XarStrList {
	if (acc == nil) {
		return xarMapList(
			segs,
			func(seg any) any {
				return xarSanitizeIdent(seg, lang, kw)
			},
		)
	} else {
		return xarAppendFast(
			reverse(acc),
			xarMapList(
				segs,
				func(seg any) any {
					return xarSanitizeIdent(seg, lang, kw)
				},
			),
		)
	}
}

// Render a dotted Alien module path using `::` in Rust and `.` in Python/JS/TS.
func xarFmtModPath(modraw string, lang string, kw map[any]any) string {
	sep := func() any { if alEqual(lang, "rust") { return "::" }; return "." }()
	segs := xarSplitDotLoop(modraw, 0, alLen(modraw), 0, nil)
	fsegs := xarFmtModSegs(segs, lang, kw, nil)
	return stringJoin(fsegs, sep)
}

// Infer the target language (`rust`, `py`, or `ts`) from sentinel keys present in a keyword map.
func xarKwLangFromMap(kw any) any {
	if alHas(kw, "mut") {
		return "rust"
	} else if alHas(kw, "elif") {
		return "py"
	} else {
		return "ts"
	}
}

// Sanitize a raw symbol using the precomputed injective mangling override (`mg:`) when available,
// preserving `_`.
func xarSanitizeIdent(raw any, lang any, kw any) any {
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
				return xarSanitizeIdentBase(raw, lang, kw)
			}
		}
	}
}

// `p/m` is a module-qualified reference only when p names a module or import alias declared by the program
// (the keyword map built by xar-build-mangle carries "qm: <lowercase name>") and the whole symbol is not itself
// a top-level declaration or one of its helpers ("tl: <lowercase name>", e.g. accessor `|m/s-x|` of struct `|m/s|`).
// Any other name containing `/` (a def, let or lambda binder such as `a/b`) is an ordinary symbol: `/` is sanitized
// like every other special char, never turned into `a.b` / `a::b`. Without a mangling table the legacy rule applies.
func xarQualPrefixOk(raw any, pfx any, kw any) any {
	return ((!(alTruthy(xarTopSlashSymP(raw, kw)))) &&
		((!(alHas(kw, "qm-on"))) || alHas(kw, alCat("qm: ", stringDowncase(pfx)))))
}

// Test whether a whole symbol was marked as a top-level slash-bearing declaration (or a derived
// helper of one), so splitting it at the slash would resolve it to the wrong entity.
func xarTopSlashSymP(raw any, kw any) any {
	return ((!(kw == nil)) && alHas(kw, alCat("tl: ", stringDowncase(raw))))
}

// Base non-injective identifier sanitizer that splits declared `mod/member` paths and sanitizes bare
// Lisp names.
func xarSanitizeIdentBase(raw any, lang any, kw any) any {
	if alEqual(raw, "_") {
		return "_"
	} else {
		n := alLen(raw)
		sl := xarCoreMSymSlash(raw, n)
		if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
			pfx := alSub(raw, 0, sl)
			mem := alSub(raw, alWrap((sl + 1)), n)
			sep := func() any { if alEqual(lang, "rust") { return "::" }; return "." }()
			return alCat(xarFmtModPath(pfx, lang, kw), sep, xarSanitizeIdent(mem, lang, kw))
		} else {
			camel := xarIsCamel(lang)
			base := xarSanLoop(raw, 0, n, 0, camel, nil, nil)
			fixed := xarFixIdentHead(base, kw)
			if (alEqual(lang, "rust") && alEqual(fixed, "_")) {
				return "_wild"
			} else {
				return fixed
			}
		}
	}
}

// Tail-recursively convert an Alien type or variant name into PascalCase, expanding `->` to `To`.
func xarPascalLoop(s any, i any, n any, capNext any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		cc := alAt(s, i)
		if ((cc == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 62)) {
			return xarPascalLoop(s, alWrap((i + 2)), n, true, alCons("To", acc))
		} else if ((cc == 45) || (cc == 95)) {
			return xarPascalLoop(s, alWrap((i + 1)), n, true, acc)
		} else if alTruthy(xarIsAlnumOrUnder(cc)) {
			ch := func() any { if alTruthy(capNext) { return xarCapCc(cc) }; return bytesByte(cc) }()
			return xarPascalLoop(s, alWrap((i + 1)), n, nil, alCons(ch, acc))
		} else {
			tok := xarSanSpecial(cc, true, (!(acc == nil)))
			return xarPascalLoop(s, alWrap((i + 1)), n, true, alCons(tok, acc))
		}
	}
}

// Sanitize a raw type or variant name into a keyword-safe PascalCase identifier.
func xarPascalIdent(raw any, kw any) any {
	base := xarPascalLoop(raw, 0, alLen(raw), true, nil)
	return xarFixIdentHead(base, kw)
}

// Sanitize dotted module segments and join them with `_` for flattened single-file Py/JS prefixes.
func xarModFlatSegsLoop(segs XarStrList, lang string, kw map[any]any, acc XarStrList) string {
	if (segs == nil) {
		return stringJoin(reverse(acc), "_")
	} else {
		return xarModFlatSegsLoop(
			alTail(segs),
			lang,
			kw,
			alCons(xarSanitizeIdent(alHead(segs), lang, kw), acc),
		)
	}
}

// Convert dotted module segments into concatenated PascalCase tokens for flattened Py/JS type
// prefixes.
func xarModPascalSegsLoop(segs XarStrList, kw map[any]any, acc XarStrList) string {
	if (segs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		p := xarPascalLoop(alHead(segs), 0, alLen(alHead(segs)), true, nil)
		return xarModPascalSegsLoop(alTail(segs), kw, alCons(xarFixIdentHead(p, kw), acc))
	}
}

// Build the flattened `mod_sub` value prefix used when lowering inline modules into top-level Py/JS
// code.
func xarModFlatPfx(mlow string, lang string, kw map[any]any) string {
	segs := xarSplitDotLoop(mlow, 0, alLen(mlow), 0, nil)
	return xarModFlatSegsLoop(segs, lang, kw, nil)
}

// Build the flattened PascalCase type prefix used when lowering inline module types into Py/JS.
func xarModPascalPfx(mlow string, kw map[any]any) string {
	segs := xarSplitDotLoop(mlow, 0, alLen(mlow), 0, nil)
	return xarModPascalSegsLoop(segs, kw, nil)
}

// Check whether a lowercased module name was declared inline in the current file's symbol table.
func xarInlineModP(mlow any, stbl any) any {
	return ((!(stbl == nil)) && (!(mlow == nil)) && alHas(stbl, alCat("__inline_mod_", mlow)))
}

// Check whether a lowercased alias name collides with the root namespace segment of any inline module.
func xarInlineModRootP(alow any, stbl any) any {
	return ((!(stbl == nil)) && (!(alow == nil)) && alHas(stbl, alCat("__inline_mod_root_", alow)))
}

// Resolve a TypeScript qualified `alias/member` reference to its effective prefix (`alias` rename for
// disambiguated external ES imports, or full `a.b` namespace path when an inline alias collides with
// an inline module root).
func xarTsResolveAliasPfx(raw any, env any, stbl any) (any, any) {
	if ((env == nil) || (stbl == nil)) {
		return nil, nil
	} else {
		n := alLen(raw)
		sl := xarCoreMSymSlash(raw, n)
		if ((sl > 0) && (alWrap((sl + 1)) < n) && (!(alTruthy(xarTopSlashSymP(raw, xarEnvKw(env)))))) {
			pfx := stringDowncase(alSub(raw, 0, sl))
			mem := alSub(raw, alWrap((sl + 1)), n)
			al := xarEnvAliases(env)
			tsAl := func() any { if (al == nil) { return nil }; return alGet(al, alCat("__ts_alias_", pfx)) }()
			if (!(tsAl == nil)) {
				return tsAl, mem
			} else {
				tm := func() any { if (al == nil) { return nil }; return alGet(al, pfx) }()
				if ((!(tm == nil)) && alTruthy(xarInlineModP(tm, stbl)) && alTruthy(xarInlineModRootP(pfx, stbl))) {
					return xarFmtModPath(tm, "ts", xarEnvKw(env)), mem
				} else {
					return nil, nil
				}
			}
		} else {
			return nil, nil
		}
	}
}

// Check whether an inline module defines a given value/function/accessor symbol.
func xarModHasDefP(mlow any, syml any, stbl any) any {
	return alAnd(
		(!(stbl == nil)),
		func() any {
			return alAnd(
				(!(mlow == nil)),
				func() any {
					return func() any {
						md := alGet(stbl, alCat("__mod_defs_", mlow))
						return ((!(md == nil)) && alHas(md, syml))
					}()
				},
			)
		},
	)
}

// Check whether an inline module declares a given struct, type alias, or algebraic data type/variant.
func xarModHasTypeP(mlow any, syml any, stbl any) any {
	return ((!(stbl == nil)) && (!(mlow == nil)) && alHas(stbl, alCat("__mod_type_", mlow, "/", syml)))
}

// Return true when a raw type/variant name was declared directly at top level (never a module member).
func xarTopTypeP(raw any, stbl any) any {
	return ((!(stbl == nil)) && alHas(stbl, alCat("__top_type_", stringDowncase(raw))))
}

// Resolve a qualified, module-local, or unqualified-imported symbol to its owning inline module and
// bare member name.
func xarResolveModSym(raw any, isType any, env any, stbl any) (any, any) {
	if (stbl == nil) {
		return nil, nil
	} else {
		low := stringDowncase(raw)
		cm := xarEnvCurmod(env)
		if (alTruthy(isType) && alTruthy(xarModHasTypeP(cm, low, stbl))) {
			return cm, raw
		} else {
			n := alLen(raw)
			sl := xarCoreMSymSlash(raw, n)
			if ((sl > 0) && (alWrap((sl + 1)) < n)) {
				pfx := stringDowncase(alSub(raw, 0, sl))
				mem := alSub(raw, alWrap((sl + 1)), n)
				al := xarEnvAliases(env)
				tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
				if (alTruthy(xarInlineModP(tm, stbl)) &&
					(!(alTruthy(xarTopSlashSymP(raw, xarEnvKw(env))))) &&
					(!(alTruthy(isType) &&
						(!(alTruthy(xarModHasTypeP(tm, stringDowncase(mem), stbl)))) &&
						alTruthy(xarTopTypeP(raw, stbl))))) {
					return tm, mem
				} else {
					return nil, nil
				}
			} else {
				hitCm := func() any { if alTruthy(isType) { return xarModHasTypeP(cm, low, stbl) }; return xarModHasDefP(cm, low, stbl) }()
				if alTruthy(hitCm) {
					return cm, raw
				} else {
					uq := xarEnvUnqual(env)
					tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
					if alTruthy(xarInlineModP(tm, stbl)) {
						return tm, raw
					} else {
						return nil, nil
					}
				}
			}
		}
	}
}

// Return the collision-resolved `__pascal_<key>` base recorded by the pre-scan, or NAME's plain
// PascalCase spelling when the symbol table has no entry.
// local
func xarCoreMPascalBase(stbl any, key any, name any) any {
	hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", key)) }()
	if (hit == nil) {
		return xarPascalLoop(name, 0, alLen(name), true, nil)
	} else {
		return hit
	}
}

// Look up the PascalCase base the enclosing inline module declared for a type name, or nil outside a
// module or when the module declares no such type.
// local
func xarCoreMCurmodPascal(raw any, env any, stbl any) any {
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	if ((!(cm == nil)) && (!(stbl == nil))) {
		return alGet(stbl, alCat("__pascal_", cm, "/", stringDowncase(raw)))
	} else {
		return nil
	}
}

// Resolve a type/variant name to its collision-free PascalCase identifier, prefixing inline-module
// types in Py/JS and honoring module-local declaration casing and colliding TS namespace aliases.
func xarLookupPascalIn(raw any, env any, stbl any, kw any, lang any) any {
	if alTruthy(xarStrEq2(lang, "py", "js")) {
		tmod, mem := xarResolveModSym(raw, true, env, stbl)
		if (!(tmod == nil)) {
			mbase := xarCoreMPascalBase(stbl, alCat(tmod, "/", stringDowncase(mem)), mem)
			return xarFixIdentHead(alCat(xarModPascalPfx(tmod, kw), "__", mbase), kw)
		} else {
			return xarLookupPascal(raw, stbl, kw)
		}
	} else if alEqual(lang, "ts") {
		hitCm := xarCoreMCurmodPascal(raw, env, stbl)
		if (!(hitCm == nil)) {
			return xarFixIdentHead(hitCm, kw)
		} else if alTruthy(xarTopTypeP(raw, stbl)) {
			return xarLookupPascal(raw, stbl, kw)
		} else {
			tpfx, mem := xarTsResolveAliasPfx(raw, env, stbl)
			if (!(tpfx == nil)) {
				al := xarEnvAliases(env)
				sl := xarLastSlashLoop(raw, 0, alLen(raw), -1)
				pfxLow := stringDowncase(alSub(raw, 0, sl))
				tm := func() any { if (al == nil) { return nil }; return alGet(al, pfxLow) }()
				qlow := func() any { if (tm == nil) { return stringDowncase(mem) }; return alCat(tm, "/", stringDowncase(mem)) }()
				mbase := xarCoreMPascalBase(stbl, qlow, mem)
				return alCat(tpfx, ".", xarFixIdentHead(mbase, kw))
			} else {
				return xarLookupPascal(raw, stbl, kw)
			}
		}
	} else {
		hitCm := xarCoreMCurmodPascal(raw, env, stbl)
		if (!(hitCm == nil)) {
			return xarFixIdentHead(hitCm, kw)
		} else {
			return xarLookupPascal(raw, stbl, kw)
		}
	}
}

// Look up a type or variant's collision-resolved PascalCase name in the symbol table, supporting
// `mod/Type` paths only when the prefix is a declared module/alias and the name is not a top-level bare type.
func xarLookupPascal(raw any, stbl any, kw any) any {
	n := alLen(raw)
	sl := xarCoreMSymSlash(raw, n)
	if ((sl > 0) &&
		(alWrap((sl + 1)) < n) &&
		alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw)) &&
		(!(alTruthy(xarTopTypeP(raw, stbl))))) {
		pfx := alSub(raw, 0, sl)
		mem := alSub(raw, alWrap((sl + 1)), n)
		lang := xarKwLangFromMap(kw)
		sep := func() any { if alEqual(lang, "rust") { return "::" }; return "." }()
		mbase := xarCoreMPascalBase(stbl, stringDowncase(raw), mem)
		return alCat(xarFmtModPath(pfx, lang, kw), sep, xarFixIdentHead(mbase, kw))
	} else {
		return xarFixIdentHead(xarCoreMPascalBase(stbl, stringDowncase(raw), raw), kw)
	}
}

// Scope env: (vec rmap used kw curmod aliases unqual)
// Create a fresh scope environment initialized with the target language's plain keyword map.
func xarEnvEmpty(lang any) any {
	return []any{map[any]any{}, map[any]any{}, xarKwMap(lang), nil, map[any]any{}, map[any]any{}}
}

// Create a fresh scope environment initialized with the program's injective-mangled keyword map from
// the symbol table.
func xarEnvEmptyS(lang any, stbl any) any {
	return []any{map[any]any{}, map[any]any{}, xarStblKw(stbl, lang), nil, map[any]any{}, map[any]any{}}
}

// Read the raw-symbol-to-rendered-identifier rename map from a scope environment vector.
func xarEnvRmap(env []any) any {
	return alAt(env, 0)
}

// Read the set of rendered identifiers already bound in the current lexical scope.
func xarEnvUsed(env []any) any {
	return alAt(env, 1)
}

// Read the keyword and injective-mangling table from a scope environment vector.
func xarEnvKw(env []any) any {
	return alAt(env, 2)
}

// Read the enclosing inline module name (or nil at top level) from a scope environment.
func xarEnvCurmod(env []any) any {
	return alVecGetOr(env, 3, nil)
}

// Read the import-alias map (`alias -> module`) from a scope environment.
func xarEnvAliases(env []any) any {
	return alVecGetOr(env, 4, nil)
}

// Read the unqualified-import map (`member -> module`) from a scope environment.
func xarEnvUnqual(env []any) any {
	return alVecGetOr(env, 5, nil)
}

// Return a copy of the scope environment updated with a new module context, import aliases, and
// unqualified imports.
func xarEnvWithMod(env []any, curmod any, aliases any, unqual any) []any {
	return []any{xarEnvRmap(env), xarEnvUsed(env), xarEnvKw(env), curmod, aliases, unqual}
}

// Return a copy of the scope environment with an updated set of used rendered names.
func xarEnvWithUsed(env []any, used any) []any {
	return []any{
		xarEnvRmap(env),
		used,
		xarEnvKw(env),
		xarEnvCurmod(env),
		xarEnvAliases(env),
		xarEnvUnqual(env),
	}
}

// Merge a list of rendered identifier names into a `used` set to prevent inner shadow collisions.
func xarMergeUsedLoop(ks XarStrList, dst XarStrSet) XarStrSet {
	if (ks == nil) {
		return dst
	} else {
		return xarMergeUsedLoop(alTail(ks), alPut(dst, alHead(ks), true))
	}
}

// Pick the lowest unused `base_N` suffix that collides with neither local bindings nor program-wide
// mangled names.
func xarEnvFreshLoop(base any, k any, used any, kw any) any {
	cand := alCat(base, "_", alStr(k))
	if (alHas(used, cand) || alHas(kw, alCat("out: ", cand))) {
		return xarEnvFreshLoop(base, alWrap((k + 1)), used, kw)
	} else {
		return cand
	}
}

// Allocate a lexical binder in the scope environment, deduplicating shadows and renaming away from
// renderer-internal names.
func xarEnvAlloc(rawSym any, env any, lang any, dedupAlways any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_v" }()
	kw := xarEnvKw(env)
	base := xarSanitizeIdent(raw, lang, kw)
	rmap := xarEnvRmap(env)
	used := xarEnvUsed(env)
	needFresh := alOr(
		alAnd(
			alOr(xarIsCamel(lang), func() any { return dedupAlways }),
			func() any {
				return alHas(used, base)
			},
		),
		func() any {
			return alOr(
				alAnd(dedupAlways, func() any { return alHas(used, base) }),
				func() any {
					return alHas(kw, alCat("int: ", base))
				},
			)
		},
	)
	chosen := func() any { if alTruthy(needFresh) { return xarEnvFreshLoop(base, 2, used, kw) }; return base }()
	nrmap := alPut(rmap, raw, chosen)
	nused := alPut(alPut(used, chosen, true), alCat("__xar_loc_", raw), true)
	return chosen, []any{nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
}

// Collect the `__xar_loc_*` shadow markers from a `used` map so a rebuilt body scope keeps knowing
// which raw names a binder masks.
func xarEnvLocMarksLoop(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else if ((alLen(alHead(ks)) >= 10) && alEqual(alSub(alHead(ks), 0, 10), "__xar_loc_")) {
		return xarEnvLocMarksLoop(alTail(ks), alCons(alHead(ks), acc))
	} else {
		return xarEnvLocMarksLoop(alTail(ks), acc)
	}
}

// Return the `__xar_loc_*` marker keys of a `used` map.
func xarEnvLocMarks(used any) any {
	if (used == nil) {
		return nil
	} else {
		return xarEnvLocMarksLoop(mapKeys(used), nil)
	}
}

// Allocate a binder like `xar-env-alloc`, keeping wildcard `_` unrenamed unless deduplication is
// forced.
func xarEnvAllocWild(rawSym any, env any, lang any, dedupAlways any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_" }()
	if (alEqual(raw, "_") && (!alTruthy(dedupAlways))) {
		return "_", env
	} else {
		return xarEnvAlloc(rawSym, env, lang, dedupAlways)
	}
}

// Resolve a symbol reference through lexical renames and module scoping, optionally qualifying a
// bare Rust trait method with an unambiguous bound in scope.
func xarEnvLookupInOpt(raw any, env any, stbl any, lang any, qualBound bool) any {
	hit := alGet(xarEnvRmap(env), raw)
	if (alTruthy(hit) && (!(alEqual(lang, "rust") && alEqual(hit, "_")))) {
		return hit
	} else if alTruthy(xarStrEq2(lang, "py", "js")) {
		tmod, mem := xarResolveModSym(raw, nil, env, stbl)
		if (!(tmod == nil)) {
			kw := xarEnvKw(env)
			return xarFixIdentHead(alCat(xarModFlatPfx(tmod, lang, kw), "__", xarSanitizeIdent(mem, lang, kw)), kw)
		} else {
			return xarSanitizeIdent(raw, lang, xarEnvKw(env))
		}
	} else if alEqual(lang, "ts") {
		tpfx, mem := xarTsResolveAliasPfx(raw, env, stbl)
		if (!(tpfx == nil)) {
			kw := xarEnvKw(env)
			return alCat(tpfx, ".", xarSanitizeIdent(mem, "ts", kw))
		} else {
			kw := xarEnvKw(env)
			low := stringDowncase(raw)
			cm := xarEnvCurmod(env)
			uq := xarEnvUnqual(env)
			hasTr := ((!(stbl == nil)) && alHas(stbl, "__has_traits"))
			tm := func() any { if ((uq == nil) || (!alTruthy(hasTr))) { return nil }; return alGet(uq, low) }()
			cmTkey := func() any { if (alTruthy(hasTr) && (!(cm == nil))) { return xarMethodTrait(alCat(cm, "/", low), stbl) }; return nil }()
			cmExtFwd := alAnd(
				(!(cmTkey == nil)),
				func() any {
					return func() any {
						recs := xarTraitImplRecs(cmTkey, stbl)
						return ((!(recs == nil)) && (!(alEqual(xarImplRecMod(xarListLast(recs)), cm))))
					}()
				},
			)
			if ((!(tm == nil)) && alTruthy(xarInlineModP(tm, stbl))) {
				return alCat(xarFmtModPath(tm, "ts", kw), ".", xarSanitizeIdent(raw, "ts", kw))
			} else if alTruthy(cmExtFwd) {
				return alCat(xarFmtModPath(cm, "ts", kw), ".", xarSanitizeIdent(raw, "ts", kw))
			} else {
				return xarSanitizeIdent(raw, lang, kw)
			}
		}
	} else if alEqual(lang, "rust") {
		kw := xarEnvKw(env)
		id := xarSanitizeIdent(raw, lang, kw)
		tv := func() any { if alTruthy(qualBound) { return xarCurBoundTvIn(raw, env, stbl) }; return nil }()
		cm := xarEnvCurmod(env)
		if (!(tv == nil)) {
			return alCat(tv, "::", xarSanitizeIdent(xarKeyBase(raw), lang, kw))
		} else if alEqual(id, "_") {
			return "_wild"
		} else if ((!(cm == nil)) &&
			(!(stbl == nil)) &&
			alHas(stbl, "__has_traits") &&
			(bytesFindByte(raw, 0, 47) < 0) &&
			(!(alTruthy(xarModHasDefP(cm, stringDowncase(raw), stbl)))) &&
			alTruthy(func() any {
				tl, mlow := xarMethodTraitIn(raw, env, stbl)
				return alAnd(
					(!(tl == nil)),
					func() any {
						return alAnd(
							(xarTraitKeyMod(tl, stbl) == nil),
							func() any {
								return xarTraitOwnsMethodP(tl, mlow, stbl)
							},
						)
					},
				)
			}())) {
			return alCat("crate::", id)
		} else {
			return id
		}
	} else {
		return xarSanitizeIdent(raw, lang, xarEnvKw(env))
	}
}

// Resolve a symbol reference through lexical renames first, then inline-module flattening (Py/JS) or
// colliding TS namespace alias expansion, then base sanitization.
func xarEnvLookupIn(raw any, env any, stbl any, lang any) any {
	return xarEnvLookupInOpt(raw, env, stbl, lang, true)
}

// Look up a symbol's rendered identifier in the current lexical environment without inline-module
// resolution.
func xarEnvLookup(sym any, env any, lang any) any {
	return xarEnvLookupIn(alStr(sym), env, nil, lang)
}

// Look up a raw symbol string's rendered identifier in the current lexical environment.
func xarEnvLookupStr(raw any, env any, lang any) any {
	return xarEnvLookupIn(raw, env, nil, lang)
}

// Exclude the reader's two distinguished constants from identifier mangling.
// local
func xarMangleSymbolP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
}

// Walk list spines directly, saving a continuation only for a compound child with remaining siblings.
// local
// !unique: seen: (!map any bool)
func xarCollectSyms(x any, stk []any, seen map[any]bool, acc XarStrList) XarStrList {
	if pairp(x) {
		head := alHead(x)
		tail := alTail(x)
		if (pairp(head) || vecp(head)) {
			return xarCollectSyms(
				head,
				func() any { if (tail == nil) { return stk }; return alCons(tail, stk) }(),
				seen,
				acc,
			)
		} else if (alTruthy(xarMangleSymbolP(head)) && (!(alHas(seen, head)))) {
			return xarCollectSyms(tail, stk, alPut(seen, head, true), alCons(alStr(head), acc))
		} else {
			return xarCollectSyms(tail, stk, seen, acc)
		}
	} else if vecp(x) {
		return xarCollectSyms(xarVecToList(x), stk, seen, acc)
	} else {
		found := alAnd(xarMangleSymbolP(x), func() any { return (!(alHas(seen, x))) })
		if (stk == nil) {
			return reverse(func() any { if alTruthy(found) { return alCons(alStr(x), acc) }; return acc }())
		} else if alTruthy(found) {
			return xarCollectSyms(alHead(stk), alTail(stk), alPut(seen, x, true), alCons(alStr(x), acc))
		} else {
			return xarCollectSyms(alHead(stk), alTail(stk), seen, acc)
		}
	}
}

// Find the lowest `base_N` candidate unused by both already-assigned names and every symbol's base
// form.
func xarMangleFresh(base string, k int64, taken map[any]any, bases XarStrSet) string {
	cand := alCat(base, "_", alStr(k))
	if (alHas(taken, cand) || alHas(bases, cand)) {
		return xarMangleFresh(base, alWrap((k + 1)), taken, bases)
	} else {
		return cand
	}
}

// Seed the taken-name table with all `al_*` runtime helper names so user identifiers never shadow
// emitted helpers.
func xarMangleReserved(lang string) map[any]any {
	return xarListToSet(xarHelperNames())
}

// Identifiers the renderer itself emits (quote/cons helpers, prelude names, host-language builtins it calls). A user
// name that sanitizes onto one of them is renamed (`sym` -> `sym_2`), so user code can never capture or forge a helper;
// the builtin that legitimately owns the name (not defined by the program) keeps it.
func xarInternalNames() XarStrSet {
	return xarListToSet(
		[]any{
			"sym",
			"cons",
			"head",
			"tail",
			"concat",
			"apply",
			"isStruct",
			"raise_err",
			"catch_return",
			"return_val",
			"string_to_symbol",
			"map_put",
			"map_del",
			"force",
			"par_let",
			"parLet",
			"print",
			"str",
			"int",
			"list",
			"sum",
			"max",
			"min",
			"abs",
			"len",
			"isinstance",
			"float",
			"bool",
			"range",
			"dict",
			"set",
			"tuple",
			"String",
			"Number",
			"BigInt",
			"Math",
			"Array",
			"Map",
			"Error",
			"Object",
			"TextEncoder",
			"TextDecoder",
			"Float32Array",
			"Float64Array",
			"Int32Array",
			"Uint8Array",
			"Infinity",
			"NaN",
			"undefined",
			"vec",
			"Vec",
			"Some",
			"None",
			"Ok",
			"Err",
			"Box",
			"Val",
			"Option",
			"Result",
			"String",
			"f64",
			"i64",
			"AlienTruthy",
			"is_alien_truthy",
			"alien_truthy_always",
		},
	)
}

// Record every final program-wide mangled identifier under `out: <name>` so local fresh-name
// allocation avoids them.
func xarMangleMarks(ks XarStrList, kw map[any]any) map[any]any {
	if (ks == nil) {
		return kw
	} else {
		return xarMangleMarks(alTail(ks), alPut(kw, alCat("out: ", alHead(ks)), true))
	}
}

// Names of top-level defs (raw), anywhere in the program including module bodies.
func xarUserDefsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		f := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarUserDefsLoop(rest, acc)
		} else if ((alEq(alHead(f), alSym("def")) ||
				alEq(alHead(f), alSym("defun")) ||
				alEq(alHead(f), alSym("def-")) ||
				alEq(alHead(f), alSym("defun-local"))) &&
			pairp(alTail(f)) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarUserDefsLoop(rest, alPut(acc, fraw, true))
		} else if (alEq(alHead(f), alSym("defmacro")) && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
			return xarUserDefsLoop(rest, alPut(acc, alStr(alHead(alTail(f))), true))
		} else if (alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xarUserDefsLoop(xarAppendFast(alTail(alTail(f)), rest), acc)
		} else {
			return xarUserDefsLoop(rest, acc)
		}
	}
}

// Declared module names and import aliases (lowercase), for the `p/m` qualification rule.
func xarQualModsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		f := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)) && symbolp(alHead(alTail(f))))) {
			return xarQualModsLoop(rest, acc)
		} else if alEq(alHead(f), alSym("module")) {
			return xarQualModsLoop(
				xarAppendFast(alTail(alTail(f)), rest),
				alPut(acc, alCat("qm: ", stringDowncase(alStr(alHead(alTail(f))))), true),
			)
		} else if alEq(alHead(f), alSym("import")) {
			hasAl, alias, _, _ := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
			a1 := alPut(acc, alCat("qm: ", stringDowncase(alStr(alHead(alTail(f))))), true)
			return xarQualModsLoop(
				rest,
				func() any { if (alTruthy(hasAl) && symbolp(alias)) { return alPut(a1, alCat("qm: ", stringDowncase(alStr(alias))), true) }; return a1 }(),
			)
		} else {
			return xarQualModsLoop(rest, acc)
		}
	}
}

// Insert a list of keys into a map under a shared string prefix (e.g. `int: ` for internal names).
func xarMangleMarksPfx(ks XarStrList, pfx string, kw map[any]any) map[any]any {
	if (ks == nil) {
		return kw
	} else {
		return xarMangleMarksPfx(alTail(ks), pfx, alPut(kw, alCat(pfx, alHead(ks)), true))
	}
}

// Precompute sanitized target-language base identifiers in one pass, returning both the occupied base set and raw-to-base map for collision avoidance.
func xarMangleBasesAndMap(names XarStrList, lang string, kw map[any]any, bases XarStrSet, bmap XarStrMap) (any, any) {
	if (names == nil) {
		return bases, bmap
	} else {
		raw := alHead(names)
		b := xarSanitizeIdentBase(raw, lang, kw)
		return xarMangleBasesAndMap(alTail(names), lang, kw, alPut(bases, b, true), alPut(bmap, raw, b))
	}
}

// Assign injective `mg:` renames across all program symbols while allowing non-redefined builtins to
// keep internal host names.
func xarMangleAssign2(names XarStrList, lang string, kw map[any]any, bases XarStrSet, bmap XarStrMap, taken map[any]any, ov XarStrMap, scache XarStrMap, udefs XarStrSet, inames XarStrSet) (any, any, any) {
	if (names == nil) {
		return taken, ov, scache
	} else {
		raw := alHead(names)
		b := alGet(bmap, raw)
		ownerOk := (alEqual(alGet(taken, b), alSym("internal")) && (alGet(udefs, raw) == nil))
		cacheable := (bytesFindByte(raw, 0, 47) < 0)
		if (alEqual(raw, "_") || (!(alHas(taken, b))) || alTruthy(ownerOk)) {
			return xarMangleAssign2(
				alTail(names),
				lang,
				kw,
				bases,
				bmap,
				alPut(taken, b, raw),
				ov,
				func() any { if alTruthy(cacheable) { return alPut(scache, raw, b) }; return scache }(),
				udefs,
				inames,
			)
		} else {
			cand := xarMangleFresh(b, 2, taken, bases)
			return xarMangleAssign2(
				alTail(names),
				lang,
				kw,
				bases,
				bmap,
				alPut(taken, cand, raw),
				alPut(ov, alCat("mg: ", raw), cand),
				func() any { if alTruthy(cacheable) { return alPut(scache, raw, cand) }; return scache }(),
				udefs,
				inames,
			)
		}
	}
}

// Tag renderer-internal and host-builtin names in the taken map so user defs colliding with them get
// renamed.
func xarMarkInternal(ks XarStrList, taken map[any]any) map[any]any {
	if (ks == nil) {
		return taken
	} else {
		return xarMarkInternal(alTail(ks), alPut(taken, alHead(ks), alSym("internal")))
	}
}

// Record one `tl:` mark for a slash-bearing top-level name, unless the module its prefix names
// defines that exact member itself, so genuine `module/member` references keep splitting.
func xarTopSlashMarkOne(nm any, stbl any, kw any) any {
	low := stringDowncase(nm)
	n := alLen(low)
	sl := xarLastSlashLoop(low, 0, n, -1)
	if ((sl > 0) &&
		(alWrap((sl + 1)) < n) &&
		(!(alTruthy(xarModHasDefP(alSub(low, 0, sl), alSub(low, alWrap((sl + 1)), n), stbl)))) &&
		(!(alTruthy(xarModHasTypeP(alSub(low, 0, sl), alSub(low, alWrap((sl + 1)), n), stbl))))) {
		return alPut(kw, alCat("tl: ", low), true)
	} else {
		return kw
	}
}

// Mark a top-level struct's field accessors and updaters (`X-field`, `X-with-field`) so they stay
// whole names when the struct's own name contains a slash.
func xarTopSlashFieldMarks(base any, fields any, stbl any, kw any) any {
	if (fields == nil) {
		return kw
	} else {
		f := stringDowncase(alStr(alHead(fields)))
		return xarTopSlashFieldMarks(
			base,
			alTail(fields),
			stbl,
			xarTopSlashMarkOne(
				alCat(base, "-with-", f),
				stbl,
				xarTopSlashMarkOne(alCat(base, "-", f), stbl, kw),
			),
		)
	}
}

// Walk the symbol table and mark every slash-bearing top-level declaration plus its derived
// `make-`/`-p`/field helpers, so `|m/s-x|` reads as an accessor of top-level `|m/s|`, not module `m`.
func xarTopSlashMarksLoop(ks any, stbl any, kw any) any {
	if (ks == nil) {
		return kw
	} else {
		k := alHead(ks)
		if ((alLen(k) > 11) &&
			alEqual(alSub(k, 0, 11), "__top_type_") &&
			(xarLastSlashLoop(k, 11, alLen(k), -1) > 0)) {
			base := alSub(k, 11, alLen(k))
			kw1 := xarTopSlashMarkOne(base, stbl, kw)
			kw2 := xarTopSlashMarkOne(alCat("make-", base), stbl, kw1)
			kw3 := xarTopSlashMarkOne(alCat(base, "-p"), stbl, kw2)
			return xarTopSlashMarksLoop(
				alTail(ks),
				stbl,
				xarTopSlashFieldMarks(base, alGet(stbl, base), stbl, kw3),
			)
		} else {
			return xarTopSlashMarksLoop(alTail(ks), stbl, kw)
		}
	}
}

// Seed a keyword table with the program's top-level slash-name marks before any identifier is
// sanitized, so mangling and rendering agree on which names are module-qualified.
func xarTopSlashMarks(stbl any, kw any) any {
	if (stbl == nil) {
		return kw
	} else {
		return xarTopSlashMarksLoop(mapKeys(stbl), stbl, kw)
	}
}

// Collect the raw `make-<struct>` constructor names the Rust backend synthesizes. They never appear as symbols in
// the source, so without them the mangling table is not injective over the names actually emitted: `(struct a-b ...)`
// beside `(struct a_b ...)`, or `(struct point ...)` beside a user `make_point` def, would collide on one `pub fn`.
func xarSynthCtorNames(stk any, seen any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		f := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarSynthCtorNames(rest, seen, acc)
		} else if (alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xarSynthCtorNames(xarAppendFast(alTail(alTail(f)), rest), seen, acc)
		} else if ((alEq(alHead(f), alSym("struct")) || alEq(alHead(f), alSym("defstruct"))) && pairp(alTail(f))) {
			_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
			nm := alCat("make-", sraw)
			if ((alLen(sraw) == 0) || alHas(seen, nm)) {
				return xarSynthCtorNames(rest, seen, acc)
			} else {
				return xarSynthCtorNames(rest, alPut(seen, nm, true), alCons(nm, acc))
			}
		} else {
			return xarSynthCtorNames(rest, seen, acc)
		}
	}
}

// Build the seen-set of already-collected program symbols so a synthesized constructor name is never mangled twice.
func xarNameSet(names XarStrList, acc XarStrSet) XarStrSet {
	if (names == nil) {
		return acc
	} else {
		return xarNameSet(alTail(names), alPut(acc, alHead(names), true))
	}
}

// Build the per-target keyword + injective-mangling table (`qm:`, `tl:`, `int:`, `mg:`, `out:`) for
// an entire parsed program.
func xarBuildMangle(forms any, lang string, stbl any) map[any]any {
	kw00 := alPut(xarKwMap(lang), "qm-on", true)
	kw0 := xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, map[any]any{})))
	names0 := xarCollectSyms(forms, nil, map[any]any{}, nil)
	names := func() any { if alEqual(lang, "rust") { return xarAppendFast(names0, xarSynthCtorNames(forms, xarNameSet(names0, map[any]any{}), nil)) }; return names0 }()
	udefs := xarUserDefsLoop(forms, map[any]any{})
	inames := xarInternalNames()
	taken0 := xarMarkInternal(mapKeys(inames), xarMangleReserved(lang))
	kw1 := xarMangleMarksPfx(mapKeys(inames), "int: ", kw0)
	bases, bmap := xarMangleBasesAndMap(names, lang, kw0, map[any]any{}, map[any]any{})
	taken, ov, scache := xarMangleAssign2(
	names,
	lang,
	kw0,
	bases,
	bmap,
	taken0,
	map[any]any{},
	map[any]any{},
	udefs,
	inames,
)
	return alNarrow[map[any]any](alPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw1, ov)), alSym("scache"), scache))
}

// Return a map containing all entries of the base map overlaid with entries from an extra map.
func xarMergeMap[K any, V any](m map[K]V, extra map[K]V) map[K]V {
	return xarMergeKeys(m, extra, mapKeys(extra))
}

// Tail-recursively copy a key list from an overlay map into a target map.
func xarMergeKeys[K any, V any](m map[K]V, extra map[K]V, ks []K) map[K]V {
	if (ks == nil) {
		return m
	} else {
		return xarMergeKeys(alPut(m, alHead(ks), extra[alHead(ks)]), extra, alTail(ks))
	}
}

// Keyword map for LANG that carries the program's mangling table (falls back to plain).
func xarStblKw(stbl any, lang string) map[any]any {
	k := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__kw_", lang)) }()
	if (k == nil) {
		return xarKwMap(lang)
	} else {
		return k
	}
}

// Type / variant names go through PascalCase, which is not injective either
// (`foo-bar` and `foo_bar` -> FooBar).  Disambiguate with a numeric suffix.
// Check whether a symbol-table key is a recorded PascalCase type or variant entry (`__pascal_*`).
func xarPascalKeyP(k string) bool {
	return ((alLen(k) > 9) && alEqual(alSub(k, 0, 9), "__pascal_"))
}

// Extract the unqualified lowercased type/variant name from a `__pascal_*` symbol-table key,
// preserving slashes inside top-level bare symbols while stripping inline module prefixes.
func xarPascalUlow(k string, stbl map[any]any) string {
	low := alSub(k, 9, alLen(k))
	if alHas(stbl, alCat("__top_type_", low)) {
		return low
	} else {
		sl := bytesFindByte(low, 0, 47)
		if ((sl > 0) &&
			(alWrap((sl + 1)) < alLen(low)) &&
			alTruthy(xarInlineModP(alSub(low, 0, sl), stbl))) {
			return alSub(low, alWrap((sl + 1)), alLen(low))
		} else {
			return low
		}
	}
}

// Collect unique unqualified PascalCase keys and their base rendered names to detect case-folding
// collisions.
func xarPascalCollect(ks XarStrList, stbl map[any]any, bases map[any]any, order XarStrList) (any, any) {
	if (ks == nil) {
		return bases, reverse(order)
	} else {
		k := alHead(ks)
		if (alTruthy(xarPascalKeyP(k)) && (!(alHas(bases, alCat("low: ", xarPascalUlow(k, stbl)))))) {
			ul := xarPascalUlow(k, stbl)
			return xarPascalCollect(
				alTail(ks),
				stbl,
				alPut(alPut(bases, alCat("low: ", ul), alGet(stbl, k)), alCat("all: ", alGet(stbl, k)), true),
				alCons(ul, order),
			)
		} else {
			return xarPascalCollect(alTail(ks), stbl, bases, order)
		}
	}
}

// Pick the first unused numeric suffix (`Name2`, `Name3`, ...) that avoids both assigned and base
// PascalCase names.
func xarPascalFresh(b string, k int64, taken XarStrSet, all map[any]any) string {
	cand := alCat(b, alStr(k))
	if (alHas(taken, cand) || alHas(all, alCat("all: ", cand))) {
		return xarPascalFresh(b, alWrap((k + 1)), taken, all)
	} else {
		return cand
	}
}

// Assign disambiguated PascalCase names for any distinct Alien types/variants that collapse to the
// same PascalCase spelling.
func xarPascalAssign(lows XarStrList, bases map[any]any, taken XarStrSet, final XarStrMap) XarStrMap {
	if (lows == nil) {
		return final
	} else {
		low := alHead(lows)
		b := alGet(bases, alCat("low: ", low))
		if alHas(taken, b) {
			cand := xarPascalFresh(b, 2, taken, bases)
			return xarPascalAssign(alTail(lows), bases, alPut(taken, cand, true), alPut(final, low, cand))
		} else {
			return xarPascalAssign(alTail(lows), bases, alPut(taken, b, true), final)
		}
	}
}

// Rewrite colliding `__pascal_*` entries in the symbol table with their disambiguated names.
func xarPascalApply(ks XarStrList, stbl map[any]any, final XarStrMap) map[any]any {
	if (ks == nil) {
		return stbl
	} else {
		k := alHead(ks)
		hit := func() any { if alTruthy(xarPascalKeyP(k)) { return alGet(final, xarPascalUlow(k, stbl)) }; return nil }()
		return xarPascalApply(
			alTail(ks),
			func() any { if (hit == nil) { return stbl }; return alPut(stbl, k, hit) }(),
			final,
		)
	}
}

// Make PascalCase type and variant rendering injective across the whole file so distinct types never
// share a class/enum name.
func xarFixPascalCollisions(stbl any) any {
	ks := mapKeys(stbl)
	bases, lows := xarPascalCollect(ks, stbl, map[any]any{}, nil)
	final := xarPascalAssign(lows, bases, map[any]any{}, map[any]any{})
	return xarPascalApply(ks, stbl, final)
}

// Strip a leading `!` uniqueness sigil from a type-name string, returning `(values had-bang
// base-name)`.
func xarStripBang(s any) any {
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		return alValues(true, alSub(s, 1, alLen(s)))
	} else if alTruthy(xarT18cBorHeadP(s)) {
		return alValues(nil, alSub(s, 1, alLen(s)))
	} else {
		return alValues(nil, s)
	}
}

// True for any `&`-prefixed borrow head (`&vec`, `&strbuf`, `&Buf`, ...), excluding `&rest` and `&open`.
func xarT18cBorHeadP(s any) bool {
	return (stringp(s) &&
		(alLen(s) > 1) &&
		(alAt(s, 0) == 38) &&
		(!(alEqual(s, "&rest"))) &&
		(!(alEqual(s, "&open"))))
}

// Scan `s[i..last)` tracking double-quoted strings and `(open, close)` nesting depth to verify `s[0]` matches `s[last]`.
func xarBalancedWrapLoop(s any, i int64, last int64, depth int64, open int64, close_2 int64, inStr any, esc any) bool {
	if (i >= last) {
		return (depth == 1)
	} else {
		c := alAt(s, i)
		if alTruthy(inStr) {
			if alTruthy(esc) {
				return xarBalancedWrapLoop(s, alWrap((i + 1)), last, depth, open, close_2, true, nil)
			} else if (c == 92) {
				return xarBalancedWrapLoop(s, alWrap((i + 1)), last, depth, open, close_2, true, true)
			} else if (c == 34) {
				return xarBalancedWrapLoop(s, alWrap((i + 1)), last, depth, open, close_2, nil, nil)
			} else {
				return xarBalancedWrapLoop(s, alWrap((i + 1)), last, depth, open, close_2, true, nil)
			}
		} else if (c == 34) {
			return xarBalancedWrapLoop(s, alWrap((i + 1)), last, depth, open, close_2, true, nil)
		} else if (c == open) {
			return xarBalancedWrapLoop(s, alWrap((i + 1)), last, alWrap((depth + 1)), open, close_2, nil, nil)
		} else if (c == close_2) {
			nd := alWrap((depth - 1))
			if (nd <= 0) {
				return nil
			} else {
				return xarBalancedWrapLoop(s, alWrap((i + 1)), last, nd, open, close_2, nil, nil)
			}
		} else {
			return xarBalancedWrapLoop(s, alWrap((i + 1)), last, depth, open, close_2, nil, nil)
		}
	}
}

// True only when `s` is wrapped in one balanced `(open, close)` delimiter pair spanning `s[0]` to `s[n-1]`.
func xarBalancedWrapP(s any, open int64, close_2 int64) bool {
	n := alLen(s)
	return ((n >= 2) &&
		(alAt(s, 0) == open) &&
		(alAt(s, alWrap((n - 1))) == close_2) &&
		alTruthy(xarBalancedWrapLoop(s, 1, alWrap((n - 1)), 1, open, close_2, nil, nil)))
}

// Split a quoted list into leading elements, improper-tail flag, and tail datum (stopping before `__xa_vec_lit`).
// local
func xarQuoteSplitList(xs any, acc any) any {
	if (xs == nil) {
		return alValues(reverse(acc), nil, nil)
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarQuoteSplitList(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return alValues(reverse(acc), true, xs)
	}
}

// Push `n` copies of `item` onto `ops` in O(n) tail-recursively.
// local
func xarPushRepeat(n int64, item any, ops any) any {
	if (n <= 0) {
		return ops
	} else {
		return xarPushRepeat(alWrap((n - 1)), item, alCons(item, ops))
	}
}

// Push comma-separated `('val . e)` stream ops onto `tail-ops` from reversed elements `relems`.
// local
func xarQuotePushSeq(relems any, sep string, tailOps any, first bool) any {
	if (relems == nil) {
		return tailOps
	} else {
		op1 := alCons(alSym("val"), alHead(relems))
		ops1 := func() any { if alTruthy(first) { return alCons(op1, tailOps) }; return alCons(op1, alCons(alCons(alSym("lit"), sep), tailOps)) }()
		return xarQuotePushSeq(alTail(relems), sep, ops1, nil)
	}
}

// Push nested `dot-open e dot-sep ... tail dot-close...` stream ops onto `tail-ops` from reversed elements `relems`.
// local
func xarQuotePushConsOps(relems any, dopen string, dsep string, tailOps any) any {
	if (relems == nil) {
		return tailOps
	} else {
		return xarQuotePushConsOps(
			alTail(relems),
			dopen,
			dsep,
			alCons(alCons(alSym("lit"), dopen), alCons(alCons(alSym("val"), alHead(relems)), alCons(alCons(alSym("lit"), dsep), tailOps))),
		)
	}
}

// Flat O(N) explicit-stack quote fragment streamer used beyond nesting depth 16 to avoid O(D^3) indentation blowup.
// cfg = #(open close vopen vclose empty-list dot-mode dot-open dot-sep dot-close)
// local
func xarQuoteStreamLoop(ops any, atomFn any, cfg any, revFrags XarStrList) string {
	if (ops == nil) {
		return bytesConcat(reverse(revFrags))
	} else {
		op := alHead(ops)
		rem := alTail(ops)
		tag := alHead(op)
		val := alTail(op)
		if alEq(tag, alSym("lit")) {
			return xarQuoteStreamLoop(rem, atomFn, cfg, alCons(val, revFrags))
		} else if vecp(val) {
			return xarQuoteStreamLoop(
				alCons(alCons(alSym("lst"), alCons(true, xarVecToList(val))), rem),
				atomFn,
				cfg,
				revFrags,
			)
		} else if (alEq(tag, alSym("val")) && pairp(val)) {
			isVec := (symbolp(alHead(val)) && alEq(alHead(val), alSym("__xa_vec_lit")))
			return xarQuoteStreamLoop(
				alCons(alCons(alSym("lst"), alCons(isVec, func() any { if alTruthy(isVec) { return alTail(val) }; return val }())), rem),
				atomFn,
				cfg,
				revFrags,
			)
		} else if alEq(tag, alSym("val")) {
			return xarQuoteStreamLoop(rem, atomFn, cfg, alCons(atomFn(val), revFrags))
		} else {
			isVec := alHead(val)
			xs := alTail(val)
			elems, imp, tail := xarQuoteSplitList(xs, nil)
			if ((!alTruthy(imp)) && (elems == nil)) {
				s := func() any { if alTruthy(isVec) { return alCat(alAt(cfg, 2), alAt(cfg, 3)) }; return alAt(cfg, 4) }()
				return xarQuoteStreamLoop(rem, atomFn, cfg, alCons(s, revFrags))
			} else if (!alTruthy(imp)) {
				opn := func() any { if alTruthy(isVec) { return alAt(cfg, 2) }; return alAt(cfg, 0) }()
				cls := func() any { if alTruthy(isVec) { return alAt(cfg, 3) }; return alAt(cfg, 1) }()
				ops1 := xarQuotePushSeq(reverse(elems), ", ", alCons(alCons(alSym("lit"), cls), rem), true)
				return xarQuoteStreamLoop(alCons(alCons(alSym("lit"), opn), ops1), atomFn, cfg, revFrags)
			} else if alEq(alAt(cfg, 5), alSym("erl-bar")) {
				ops0 := func() any { if alTruthy(isVec) { return alCons(alCons(alSym("lit"), "}"), rem) }; return rem }()
				ops1 := alCons(alCons(alSym("lit"), alAt(cfg, 8)), ops0)
				ops2 := alCons(alCons(alSym("lit"), alAt(cfg, 7)), alCons(alCons(alSym("val"), tail), ops1))
				ops3 := xarQuotePushSeq(reverse(elems), ", ", ops2, true)
				ops4 := alCons(alCons(alSym("lit"), alAt(cfg, 6)), ops3)
				ops5 := func() any { if alTruthy(isVec) { return alCons(alCons(alSym("lit"), "{al_vec, "), ops4) }; return ops4 }()
				return xarQuoteStreamLoop(ops5, atomFn, cfg, revFrags)
			} else {
				n := xarProperListLen(elems)
				ops1 := xarPushRepeat(n, alCons(alSym("lit"), alAt(cfg, 8)), rem)
				ops2 := alCons(alCons(alSym("val"), tail), ops1)
				ops3 := xarQuotePushConsOps(reverse(elems), alAt(cfg, 6), alAt(cfg, 7), ops2)
				return xarQuoteStreamLoop(ops3, atomFn, cfg, revFrags)
			}
		}
	}
}

// Fold reversed leading elements of a dotted quoted list onto `tail-s` according to `cfg`.
// local
func xarQuoteFoldDot(cfg any, isVec bool, racc XarStrList, tailS string) string {
	if alEq(alAt(cfg, 5), alSym("erl-bar")) {
		inner := alCat(alAt(cfg, 6), stringJoin(reverse(racc), ", "), alAt(cfg, 7), tailS, alAt(cfg, 8))
		if alTruthy(isVec) {
			return alCat("{al_vec, ", inner, "}")
		} else {
			return inner
		}
	} else {
		return xarWrapConsChain(alAt(cfg, 6), alAt(cfg, 7), alAt(cfg, 8), reverse(racc), tailS)
	}
}

// Explicit-stack iterative quote renderer: preserves exact `fmt-list-fn` formatting for depth < 16 and switches to O(N) streaming at depth >= 16.
// local
func xarRenderQuoteLoop(mode AlSym, cur any, stk any, depth int64, atomFn any, fmtListFn any, cfg any) string {
	if alEq(mode, alSym("enter")) {
		if (depth >= 16) {
			return xarRenderQuoteLoop(
				alSym("ret"),
				xarQuoteStreamLoop([]any{alCons(alSym("val"), cur)}, atomFn, cfg, nil),
				stk,
				depth,
				atomFn,
				fmtListFn,
				cfg,
			)
		} else if vecp(cur) {
			elems := xarVecToList(cur)
			if (elems == nil) {
				return xarRenderQuoteLoop(alSym("ret"), fmtListFn(nil, true), stk, depth, atomFn, fmtListFn, cfg)
			} else {
				return xarRenderQuoteLoop(
					alSym("enter"),
					alHead(elems),
					alCons([]any{alSym("qlist"), true, nil, alTail(elems), nil, nil}, stk),
					alWrap((depth + 1)),
					atomFn,
					fmtListFn,
					cfg,
				)
			}
		} else if pairp(cur) {
			isVec := (symbolp(alHead(cur)) && alEq(alHead(cur), alSym("__xa_vec_lit")))
			xs := func() any { if alTruthy(isVec) { return alTail(cur) }; return cur }()
			elems, imp, tail := xarQuoteSplitList(xs, nil)
			if ((!alTruthy(imp)) && (elems == nil)) {
				return xarRenderQuoteLoop(alSym("ret"), fmtListFn(nil, isVec), stk, depth, atomFn, fmtListFn, cfg)
			} else if (elems == nil) {
				return xarRenderQuoteLoop(alSym("enter"), tail, stk, depth, atomFn, fmtListFn, cfg)
			} else {
				return xarRenderQuoteLoop(
					alSym("enter"),
					alHead(elems),
					alCons([]any{alSym("qlist"), isVec, imp, alTail(elems), tail, nil}, stk),
					alWrap((depth + 1)),
					atomFn,
					fmtListFn,
					cfg,
				)
			}
		} else {
			return xarRenderQuoteLoop(alSym("ret"), atomFn(cur), stk, depth, atomFn, fmtListFn, cfg)
		}
	} else if (stk == nil) {
		return cur
	} else {
		fr := alHead(stk)
		rest := alTail(stk)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("qtail")) {
			return xarRenderQuoteLoop(
				alSym("ret"),
				xarQuoteFoldDot(cfg, alAt(fr, 1), alAt(fr, 2), cur),
				rest,
				alWrap((depth - 1)),
				atomFn,
				fmtListFn,
				cfg,
			)
		} else {
			isVec := alAt(fr, 1)
			imp := alAt(fr, 2)
			rem := alAt(fr, 3)
			tail := alAt(fr, 4)
			nacc := alCons(cur, alAt(fr, 5))
			if (!(rem == nil)) {
				return xarRenderQuoteLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("qlist"), isVec, imp, alTail(rem), tail, nacc}, rest),
					depth,
					atomFn,
					fmtListFn,
					cfg,
				)
			} else if alTruthy(imp) {
				return xarRenderQuoteLoop(
					alSym("enter"),
					tail,
					alCons([]any{alSym("qtail"), isVec, nacc}, rest),
					depth,
					atomFn,
					fmtListFn,
					cfg,
				)
			} else {
				return xarRenderQuoteLoop(
					alSym("ret"),
					fmtListFn(reverse(nacc), isVec),
					rest,
					alWrap((depth - 1)),
					atomFn,
					fmtListFn,
					cfg,
				)
			}
		}
	}
}

// Entry point for O(N) stack-safe quoted-datum rendering across all target languages.
func xarRenderQuoteIter(q any, atomFn any, fmtListFn any, cfg any) string {
	return xarRenderQuoteLoop(alSym("enter"), q, nil, 0, atomFn, fmtListFn, cfg)
}

// Peel nested 1-element `#(...)` / `(__xa_vec_lit x)` wrappers iteratively in O(1) stack.
func xarPeelSingletonVec(expr any, count int64) any {
	if (vecp(expr) && (alLen(expr) == 1)) {
		return xarPeelSingletonVec(alVecRef(expr, 0), alWrap((count + 1)))
	} else if (pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEq(alHead(expr), alSym("__xa_vec_lit")) &&
		pairp(alTail(expr)) &&
		(alTail(alTail(expr)) == nil)) {
		return xarPeelSingletonVec(alHead(alTail(expr)), alWrap((count + 1)))
	} else {
		return alValues(count, expr)
	}
}

// Wrap `inner` with `count` nested copies of `open` and `close` in one O(N) `bytes-concat`.
func xarRepeatWrap(open string, close_2 string, count int64, inner string) string {
	sfxs := xarPushRepeat(count, close_2, nil)
	parts := xarPushRepeat(count, open, alCons(inner, sfxs))
	return bytesConcat(parts)
}

// Peel a right-nested unshadowed `(cons h1 (cons h2 ... tail))` chain iteratively in O(1) stack.
func xarPeelConsChain(expr any, env any, headsRev any, count int64) (any, any, any) {
	if (pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "cons") &&
		(alGet(xarEnvRmap(env), "cons") == nil) &&
		(xarProperListLen(alTail(expr)) == 2)) {
		return xarPeelConsChain(
			alHead(alTail(alTail(expr))),
			env,
			alCons(alHead(alTail(expr)), headsRev),
			alWrap((count + 1)),
		)
	} else {
		return count, reverse(headsRev), expr
	}
}

// Assemble `open h1 sep open h2 sep ... tail-s close...` in O(N) with a single `bytes-concat`.
// local
func xarWrapConsLoop(open string, sep string, close_2 string, hs XarStrList, revPfxs XarStrList, sfxs XarStrList, tailS string) string {
	if (hs == nil) {
		return bytesConcat(xarChainRevAppend(revPfxs, alCons(tailS, sfxs)))
	} else {
		return xarWrapConsLoop(
			open,
			sep,
			close_2,
			alTail(hs),
			alCons(sep, alCons(alHead(hs), alCons(open, revPfxs))),
			alCons(close_2, sfxs),
			tailS,
		)
	}
}

// Render a peeled right-nested `cons` chain as one O(N) `bytes-concat`.
func xarWrapConsChain(open string, sep string, close_2 string, heads XarStrList, tailS string) string {
	return xarWrapConsLoop(open, sep, close_2, heads, nil, nil, tailS)
}

// Check whether an unshadowed `and`/`or` expression nests the same head `limit` or more levels deep.
// local
func xarAndorDeepLoop(hn string, xs any, limit int64) bool {
	if (limit <= 0) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		lastE := xarListLast(xs)
		firstE := alHead(xs)
		if (pairp(lastE) &&
			symbolp(alHead(lastE)) &&
			alEqual(alStr(alHead(lastE)), hn) &&
			pairp(alTail(lastE))) {
			return xarAndorDeepLoop(hn, alTail(lastE), alWrap((limit - 1)))
		} else if (pairp(firstE) &&
			symbolp(alHead(firstE)) &&
			alEqual(alStr(alHead(firstE)), hn) &&
			pairp(alTail(firstE))) {
			return xarAndorDeepLoop(hn, alTail(firstE), alWrap((limit - 1)))
		} else {
			return nil
		}
	}
}

// Iteratively flatten associative nested `(hn ...)` operands via an explicit worklist in O(N) time and O(1) stack.
// local
func xarFlattenAndorWl(hn string, wl any, acc any) any {
	if (wl == nil) {
		return reverse(acc)
	} else {
		cur := alHead(wl)
		rem := alTail(wl)
		if (pairp(cur) &&
			symbolp(alHead(cur)) &&
			alEqual(alStr(alHead(cur)), hn) &&
			pairp(alTail(cur)) &&
			alTruthy(xarProperListP(alTail(cur)))) {
			return xarFlattenAndorWl(hn, xarAppendFast(alTail(cur), rem), acc)
		} else {
			return xarFlattenAndorWl(hn, rem, alCons(cur, acc))
		}
	}
}

// Flatten deeply nested unshadowed `(and ...)` / `(or ...)` trees (depth >= 8) to prevent O(D^3) indentation DoS.
func xarFlattenAndorArgs(hn string, args any, env any) any {
	if ((alGet(xarEnvRmap(env), hn) == nil) && alTruthy(xarAndorDeepLoop(hn, args, 8))) {
		return xarFlattenAndorWl(hn, args, nil)
	} else {
		return args
	}
}

