// [Alien pure view (go) | 148 fns, 0 structs | 60 effectful]
// effects: sys-exec=13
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Build the compiler CLI input flags for either --aln-manifest or --aln-file-arg.
func xacInputFlags(opts XacOpts) XacStrlist {
	man := alGet(opts, "manifest")
	if (!(man == nil)) {
		return []any{"--aln-manifest", man}
	} else {
		return []any{"--aln-file-arg", alGet(opts, "file")}
	}
}

// Print the human-readable build summary line using a precomputed byte size when >= 0 to avoid re-statting output.
// local
// !caps: (!io !fs-ro !try)
func xacBuildSummarySized(opts XacOpts, binPath string, backend string, t0 int64, knownSz int64) any {
	t1 := sysTimeNs()
	sz := func() any { if (knownSz >= 0) { return knownSz }; return xacFileSize(binPath) }()
	ms := xacFormatMs((t1 - t0))
	desc := func() any { if alTruthy(xacNonX64TargetP(opts)) { return alCat("target=", alGet(opts, "target")) }; return alCat("backend=", backend) }()
	return print(alCat("Built ", binPath, " (", alStr(sz), " B, ", desc, ") in ", ms, " ms"))
}

// Print the human-readable build summary line with output size, backend/target, and elapsed ms.
// !caps: (!io !fs-ro !try)
func xacBuildSummary(opts XacOpts, binPath string, backend string, t0 int64) any {
	return xacBuildSummarySized(opts, binPath, backend, t0, -1)
}

// Emit compile-stage success output as single-line JSON or stderr diagnostics plus build summary, reusing known-sz when >= 0.
// local
// !caps: (!io !fs !try)
func xacEmitBuildOkSized(opts XacOpts, binPath string, backend string, err string, t0 int64, knownSz int64) any {
	if alTruthy(alGet(opts, "json")) {
		t1 := sysTimeNs()
		sz := func() any { if (knownSz >= 0) { return knownSz }; return xacFileSize(binPath) }()
		ms := xacFormatMs((t1 - t0))
		tgtJson := func() any { if alTruthy(xacNonX64TargetP(opts)) { return alCat(",\"target\":", xacJsonStr(alGet(opts, "target"))) }; return "" }()
		wjson := alGet(opts, "warn-json")
		warnFld := func() any { if stringp(wjson) { return alCat(",\"warnings\":", wjson) }; return "" }()
		return print(
			bytesConcat(
				[]any{
					"{\"ok\":true,\"stage\":\"compile\",\"bin\":",
					xacJsonStr(binPath),
					",\"bytes\":",
					alStr(sz),
					",\"backend\":",
					xacJsonStr(backend),
					tgtJson,
					warnFld,
					",\"ms\":",
					ms,
					"}",
				},
			),
		)
	} else {
		xacWriteStderr(err)
		return xacBuildSummarySized(opts, binPath, backend, t0, knownSz)
	}
}

// Emit compile-stage success output as single-line JSON or stderr diagnostics plus a build summary.
// !caps: (!io !fs !try)
func xacEmitBuildOk(opts XacOpts, binPath string, backend string, err string, t0 int64) any {
	return xacEmitBuildOkSized(opts, binPath, backend, err, t0, -1)
}

// Build next to the destination so publication is a same-filesystem rename.
// !caps: (!fs-ro !exec !try)
func xacBuildStagingDir(destination any) XacResult[string] {
	if (destination == nil) {
		return xacMktempDir("xa_cli_bin")
	} else {
		template := xacPathJoin(xacDirname(destination), ".alien-build.XXXXXX")
		ex := sysExec([]any{"mktemp", "-d", "--", template}, "")
		out := alHead(alTail(ex))
		if ((alHead(ex) == 0) && (alLen(out) > 1)) {
			return alCons(true, alSub(out, 0, alWrap((alLen(out) - 1))))
		} else {
			return alCons(nil, "failed to create private staging directory next to output")
		}
	}
}

// Atomically rename a staged binary into the requested --bin destination and emit build success output with known byte size.
// local
// !caps: (!io !fs !try)
func xacFinishBuildSized(opts XacOpts, staged string, backend string, err string, t0 int64, emitOk bool, knownSz int64) int64 {
	destination := alGet(opts, "bin")
	if (alTruthy(destination) && (!(alTruthy(sysRename(staged, destination))))) {
		return xacErrOpts(opts, "compile", alCat("could not publish output: ", destination), 1, t0)
	} else {
		if alTruthy(emitOk) {
			xacEmitBuildOkSized(
				opts,
				alOr(destination, func() any { return staged }),
				backend,
				err,
				t0,
				knownSz,
			)
		}
		return 0
	}
}

// Atomically rename a staged binary into the requested --bin destination and emit build success output.
// !caps: (!io !fs !try)
func xacFinishBuild(opts XacOpts, staged string, backend string, err string, t0 int64, emitOk bool) int64 {
	return xacFinishBuildSized(opts, staged, backend, err, t0, emitOk, -1)
}

// True when rich diagnostic snippets/carets are disabled via `--diag-format=plain` or `ALIEN_DIAG_PLAIN=1`.
// local
// !caps: (!fs-ro !exec !try)
func xacDiagPlainP(opts XacOpts) bool {
	return (alEqual(alGet(opts, "diag-format"), "plain") || alEqual(xacGetenv("ALIEN_DIAG_PLAIN"), "1"))
}

// Tail-recursive helper repeating single-char string `ch` `n` times.
// local
func xacDiagRepLoop(ch string, n int64, acc XacStrlist) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return xacDiagRepLoop(ch, alWrap((n - 1)), alCons(ch, acc))
	}
}

// Repeat a single-char string `ch` `n` times (clamped to `0..256`).
// local
func xacDiagRep(ch string, n int64) string {
	c := func() any {
		if (n < 0) {
			return 0
		} else if (n > 256) {
			return 256
		} else {
			return n
		}
	}()
	return xacDiagRepLoop(ch, c, nil)
}

// True for ASCII bytes that belong to a Lisp symbol token.
// local
func xacDiagSymChP(c int64) bool {
	return ((c > 32) &&
		(c < 127) &&
		(!(c == 40)) &&
		(!(c == 41)) &&
		(!(c == 91)) &&
		(!(c == 93)) &&
		(!(c == 34)) &&
		(!(c == 39)) &&
		(!(c == 59)) &&
		(!(c == 44)) &&
		(!(c == 96)))
}

// Extract 1-based line `target` from `text` (stripping trailing `\r`), or nil when out of range.
// local
func xacDiagLineLoop(text string, i int64, n int64, cur int64, target int64) any {
	if (i > n) {
		return nil
	} else {
		nl := stringFind(text, "\n", i)
		end := func() any { if (nl < 0) { return n }; return nl }()
		if (cur == target) {
			e2 := func() any { if ((end > i) && (alAt(text, alWrap((end - 1))) == 13)) { return alWrap((end - 1)) }; return end }()
			return alSub(text, i, e2)
		} else if (nl < 0) {
			return nil
		} else {
			return xacDiagLineLoop(text, alWrap((nl + 1)), n, alWrap((cur + 1)), target)
		}
	}
}

// First non-space/tab byte offset in `s` (or `len(s)` if blank).
// local
func xacDiagFirstNonws(s string, i int64, n int64) int64 {
	if ((i >= n) || ((!(alAt(s, i) == 32)) && (!(alAt(s, i) == 9)))) {
		return i
	} else {
		return xacDiagFirstNonws(s, alWrap((i + 1)), n)
	}
}

// Format a source-line snippet and caret underline block for `<file>:<lineno>[:<col>]`.
// local
func xacDiagRenderSpan(file string, lineno int64, col int64, tlen int64, lineText string) string {
	lnum := alStr(lineno)
	pad := xacDiagRep(" ", alLen(lnum))
	ln := alLen(lineText)
	c0 := func() any { if (col > 0) { return alWrap((col - 1)) }; return xacDiagFirstNonws(lineText, 0, ln) }()
	c1 := func() any { if (c0 > ln) { return ln }; return c0 }()
	w0 := func() any { if (tlen > 0) { return tlen }; return alWrap((ln - c1)) }()
	w := func() any {
		if (w0 < 1) {
			return 1
		} else if (w0 > 64) {
			return 64
		} else {
			return w0
		}
	}()
	loc := func() any { if (col > 0) { return alCat(file, ":", lnum, ":", alStr(col)) }; return alCat(file, ":", lnum) }()
	return alCat("  --> ", loc, "\n", "  ", lnum, " | ", lineText, "\n", "  ", pad, " | ", xacDiagRep(" ", c1), xacDiagRep("^", w), "\n")
}

// Walk backwards from `i` to find the start of a file path token in an error message.
// local
func xacDiagPathStart(s string, i int64) int64 {
	if (i <= 0) {
		return 0
	} else {
		c := alAt(s, alWrap((i - 1)))
		if ((c <= 32) || (c == 34) || (c == 39) || (c == 40) || (c == 41) || (c == 91)) {
			return i
		} else {
			return xacDiagPathStart(s, alWrap((i - 1)))
		}
	}
}

// Scan decimal digits starting at `i` in `s`, returning `(cons value next-idx)` or `nil`.
// local
func xacDiagScanDigits(s string, i int64, n int64, acc int64, cnt int64) any {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57) && (cnt < 9)) {
		return xacDiagScanDigits(
			s,
			alWrap((i + 1)),
			n,
			alWrap((alWrap((acc * 10)) + alWrap((alAt(s, i) - 48)))),
			alWrap((cnt + 1)),
		)
	} else if (cnt > 0) {
		return alCons(acc, i)
	} else {
		return nil
	}
}

// Parse the first `<path>.aln:<line>[:<col>]` span from `err`, returning `(vec path line col)` or `nil`.
// local
func xacDiagParseSpan(err string, from int64) any {
	hit := stringFind(err, ".aln:", from)
	if (hit < 0) {
		return nil
	} else {
		n := alLen(err)
		d1 := xacDiagScanDigits(err, alWrap((hit + 5)), n, 0, 0)
		if (d1 == nil) {
			return xacDiagParseSpan(err, alWrap((hit + 5)))
		} else {
			ps := xacDiagPathStart(err, hit)
			path := alSub(err, ps, alWrap((hit + 4)))
			line := alHead(d1)
			p2 := alTail(d1)
			d2 := func() any { if ((p2 < n) && (alAt(err, p2) == 58)) { return xacDiagScanDigits(err, alWrap((p2 + 1)), n, 0, 0) }; return nil }()
			col := func() any { if (d2 == nil) { return 0 }; return alHead(d2) }()
			if (line > 0) {
				return []any{path, line, col}
			} else {
				return xacDiagParseSpan(err, alWrap((hit + 5)))
			}
		}
	}
}

// Skip a string literal starting at `i` (just after opening `"`) and return `(cons next-i next-line)`.
// local
func xacDiagSkipStr(s string, i int64, n int64, ln int64) any {
	if (i >= n) {
		return alCons(i, ln)
	} else if (alAt(s, i) == 92) {
		nl := func() any { if ((alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 10)) { return alWrap((ln + 1)) }; return ln }()
		return xacDiagSkipStr(s, alWrap((i + 2)), n, nl)
	} else if (alAt(s, i) == 34) {
		return alCons(alWrap((i + 1)), ln)
	} else if (alAt(s, i) == 10) {
		return xacDiagSkipStr(s, alWrap((i + 1)), n, alWrap((ln + 1)))
	} else {
		return xacDiagSkipStr(s, alWrap((i + 1)), n, ln)
	}
}

// Find the end of a symbol token starting at `i` in `s`.
// local
func xacDiagSymEnd(s string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xacDiagSymChP(alAt(s, i)))) {
		return xacDiagSymEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Find the first occurrence of standalone symbol `sym` in `text` (skipping comments/strings; optionally only after `(`).
// local
func xacDiagFindTok(text string, i int64, n int64, ln int64, lstart int64, sym string, callOnly bool, prevLp bool) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(text, i)
		if (c == 10) {
			return xacDiagFindTok(text, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)), sym, callOnly, nil)
		} else if (c == 59) {
			nl := stringFind(text, "\n", i)
			if (nl < 0) {
				return nil
			} else {
				return xacDiagFindTok(
					text,
					alWrap((nl + 1)),
					n,
					alWrap((ln + 1)),
					alWrap((nl + 1)),
					sym,
					callOnly,
					nil,
				)
			}
		} else if (c == 34) {
			sr := xacDiagSkipStr(text, alWrap((i + 1)), n, ln)
			return xacDiagFindTok(
				text,
				alHead(sr),
				n,
				alTail(sr),
				func() any { if (alTail(sr) == ln) { return lstart }; return alHead(sr) }(),
				sym,
				callOnly,
				nil,
			)
		} else if (c == 40) {
			return xacDiagFindTok(text, alWrap((i + 1)), n, ln, lstart, sym, callOnly, true)
		} else if alTruthy(xacDiagSymChP(c)) {
			e := xacDiagSymEnd(text, i, n)
			tok := alSub(text, i, e)
			if (alEqual(tok, sym) && ((!alTruthy(callOnly)) || alTruthy(prevLp))) {
				return []any{ln, alWrap((alWrap((i - lstart)) + 1)), alLen(sym)}
			} else {
				return xacDiagFindTok(text, e, n, ln, lstart, sym, callOnly, nil)
			}
		} else if ((c == 32) || (c == 9) || (c == 13)) {
			return xacDiagFindTok(text, alWrap((i + 1)), n, ln, lstart, sym, callOnly, prevLp)
		} else {
			return xacDiagFindTok(text, alWrap((i + 1)), n, ln, lstart, sym, callOnly, nil)
		}
	}
}

// Advance `(i, j)` past matching bytes of `a` and `b` for CLI bounded edit distance.
// local
func xacDiagSkipEq(a string, i int64, na int64, b string, j int64, nb int64) any {
	if ((i < na) && (j < nb) && (alAt(a, i) == alAt(b, j))) {
		return xacDiagSkipEq(a, alWrap((i + 1)), na, b, alWrap((j + 1)), nb)
	} else {
		return alCons(i, j)
	}
}

// Tail-recursive bounded Damerau-Levenshtein distance (`<= lim`, `lim <= 2`) for CLI typo hints.
// local
func xacDiagEd2Loop(stk any, a string, na int64, b string, nb int64, lim int64, best int64) int64 {
	if ((stk == nil) || (best == 0)) {
		return best
	} else {
		it := alHead(stk)
		rest := alTail(stk)
		used := alAt(it, 2)
		if (used >= best) {
			return xacDiagEd2Loop(rest, a, na, b, nb, lim, best)
		} else {
			ij := xacDiagSkipEq(a, alAt(it, 0), na, b, alAt(it, 1), nb)
			i := alHead(ij)
			j := alTail(ij)
			if ((i == na) && (j == nb)) {
				return xacDiagEd2Loop(
					rest,
					a,
					na,
					b,
					nb,
					lim,
					func() any { if (used < best) { return used }; return best }(),
				)
			} else if (alWrap((used + 1)) >= best) {
				return xacDiagEd2Loop(rest, a, na, b, nb, lim, best)
			} else {
				u1 := alWrap((used + 1))
				s1 := func() any { if ((i < na) && (j < nb)) { return alCons([]any{alWrap((i + 1)), alWrap((j + 1)), u1}, rest) }; return rest }()
				s2 := func() any { if (i < na) { return alCons([]any{alWrap((i + 1)), j, u1}, s1) }; return s1 }()
				s3 := func() any { if (j < nb) { return alCons([]any{i, alWrap((j + 1)), u1}, s2) }; return s2 }()
				s4 := func() any {
					if ((alWrap((i + 1)) < na) &&
						(alWrap((j + 1)) < nb) &&
						(alAt(a, i) == alAt(b, alWrap((j + 1)))) &&
						(alAt(a, alWrap((i + 1))) == alAt(b, j))) {
						return alCons([]any{alWrap((i + 2)), alWrap((j + 2)), u1}, s3)
					} else {
						return s3
					}
				}()
				return xacDiagEd2Loop(s4, a, na, b, nb, lim, best)
			}
		}
	}
}

// Lexicographical byte comparison `a < b` for deterministic CLI suggestion tie-breaking.
// local
func xacDiagStrLt(a string, b string, i int64, na int64, nb int64) bool {
	if ((i >= na) && (i >= nb)) {
		return nil
	} else if (i >= na) {
		return true
	} else if (i >= nb) {
		return nil
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xacDiagStrLt(a, b, alWrap((i + 1)), na, nb)
	}
}

// True when `s` is an internal compiler-generated symbol that should never be suggested.
// local
func xacDiagInternalSymP(s string) bool {
	return ((alLen(s) == 0) ||
		((alLen(s) >= 5) && alTruthy(stringEqAt(s, 0, "__xa_"))) ||
		((alLen(s) >= 6) && alTruthy(stringEqAt(s, 0, "__xam_"))) ||
		((alLen(s) >= 5) && alTruthy(stringEqAt(s, 0, "__mg_"))))
}

// Scan `text` for the closest distinct symbol to `sym` within edit distance `<= lim`, returning `(cons best-d best-s)`.
// local
func xacDiagSuggestInSrc(text string, i int64, n int64, sym string, lim int64, bestD int64, bestS any) any {
	if (i >= n) {
		return alCons(bestD, bestS)
	} else {
		c := alAt(text, i)
		if (c == 59) {
			nl := stringFind(text, "\n", i)
			if (nl < 0) {
				return alCons(bestD, bestS)
			} else {
				return xacDiagSuggestInSrc(text, alWrap((nl + 1)), n, sym, lim, bestD, bestS)
			}
		} else if (c == 34) {
			sr := xacDiagSkipStr(text, alWrap((i + 1)), n, 1)
			return xacDiagSuggestInSrc(text, alHead(sr), n, sym, lim, bestD, bestS)
		} else if alTruthy(xacDiagSymChP(c)) {
			e := xacDiagSymEnd(text, i, n)
			tok := alSub(text, i, e)
			na := alLen(sym)
			nb := alLen(tok)
			df := func() any { if (na >= nb) { return alWrap((na - nb)) }; return alWrap((nb - na)) }()
			if (alEqual(tok, sym) ||
				(df > lim) ||
				alTruthy(xacDiagInternalSymP(tok)) ||
				((nb >= 1) && (alAt(tok, 0) >= 48) && (alAt(tok, 0) <= 57))) {
				return xacDiagSuggestInSrc(text, e, n, sym, lim, bestD, bestS)
			} else {
				d := xacDiagEd2Loop([]any{[]any{0, 0, 0}}, sym, na, tok, nb, lim, alWrap((lim + 1)))
				if ((d <= lim) &&
					((d < bestD) ||
						((d == bestD) && ((bestS == nil) || alTruthy(xacDiagStrLt(tok, bestS, 0, nb, alLen(bestS))))))) {
					return xacDiagSuggestInSrc(text, e, n, sym, lim, d, tok)
				} else {
					return xacDiagSuggestInSrc(text, e, n, sym, lim, bestD, bestS)
				}
			}
		} else {
			return xacDiagSuggestInSrc(text, alWrap((i + 1)), n, sym, lim, bestD, bestS)
		}
	}
}

// Scan a candidate list for the closest distinct symbol to `sym` within edit distance `<= lim`.
// local
func xacDiagBestInList(sym string, cands XacStrlist, lim int64, bestD int64, bestS any) any {
	if (cands == nil) {
		return alCons(bestD, bestS)
	} else {
		c := alHead(cands)
		na := alLen(sym)
		nb := alLen(c)
		df := func() any { if (na >= nb) { return alWrap((na - nb)) }; return alWrap((nb - na)) }()
		if (alEqual(c, sym) || (df > lim) || alTruthy(xacDiagInternalSymP(c))) {
			return xacDiagBestInList(sym, alTail(cands), lim, bestD, bestS)
		} else {
			d := xacDiagEd2Loop([]any{[]any{0, 0, 0}}, sym, na, c, nb, lim, alWrap((lim + 1)))
			if ((d <= lim) &&
				((d < bestD) ||
					((d == bestD) && ((bestS == nil) || alTruthy(xacDiagStrLt(c, bestS, 0, nb, alLen(bestS))))))) {
				return xacDiagBestInList(sym, alTail(cands), lim, d, c)
			} else {
				return xacDiagBestInList(sym, alTail(cands), lim, bestD, bestS)
			}
		}
	}
}

// Collect `<sname>-<field>` accessor names from a `struct`/`defstruct` field list.
// local
func xacDiagStructFields(sname string, fields any, acc XacStrlist) XacStrlist {
	if (!pairp(fields)) {
		return acc
	} else {
		f := alHead(fields)
		fn := func() any {
			if (symbolp(f) && (!(f == nil))) {
				return stringDowncase(alStr(f))
			} else if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
				return stringDowncase(alStr(alHead(f)))
			} else {
				return nil
			}
		}()
		return xacDiagStructFields(
			sname,
			alTail(fields),
			func() any { if alTruthy(fn) { return alCons(alCat(sname, "-", fn), acc) }; return acc }(),
		)
	}
}

// Collect generated `make-<S>`, `<S>?`, and `<S>-<field>` names from top-level `struct`/`defstruct` forms.
// local
func xacDiagStructCandsLoop(forms any, acc XacStrlist) XacStrlist {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		h := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if ((alEqual(h, "struct") || alEqual(h, "defstruct")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			(!(alHead(alTail(f)) == nil))) {
			sn := stringDowncase(alStr(alHead(alTail(f))))
			__th_1 := alCons(alCat("make-", sn), alCons(alCat(sn, "?"), acc))
			__th_2 := xacDiagStructFields(sn, alTail(alTail(f)), __th_1)
			return xacDiagStructCandsLoop(alTail(forms), __th_2)
		} else {
			return xacDiagStructCandsLoop(alTail(forms), acc)
		}
	}
}

// Best-effort parse of `src` to collect generated struct accessor candidates (returns nil on parse errors).
// local
// !caps: !try
func xacDiagStructCands(src string) XacStrlist {
	tr := xaTry(
		func() any {
			return parseLisp(src)
		},
	)
	if alEq(alAt(tr, 0), alSym("ok")) {
		return xacDiagStructCandsLoop(alAt(tr, 1), nil)
	} else {
		panic("non-exhaustive")
	}
}

// Choose the closest "did you mean" candidate for `sym`: prefer user-defined / in-file symbols and struct
// accessors over builtins, require edit distance `<= 1` for length `<= 3`, and skip short builtin false positives.
// local
// !caps: !try
func xacDiagSuggest(src string, sym string) any {
	n := alLen(sym)
	lim := func() any { if (n <= 3) { return 1 }; return 2 }()
	r1 := xacDiagSuggestInSrc(src, 0, alLen(src), sym, lim, 3, nil)
	r2 := xacDiagBestInList(sym, xacDiagStructCands(src), lim, alHead(r1), alTail(r1))
	if (!(alTail(r2) == nil)) {
		return alTail(r2)
	} else if (n < 3) {
		return nil
	} else {
		return alTail(xacDiagBestInList(
			sym,
			[]any{
				"let",
				"let*",
				"cond",
				"case",
				"progn",
				"lambda",
				"list",
				"vec",
				"map",
				"cat",
				"str",
				"len",
				"put",
				"get",
				"has",
				"del",
				"sub",
				"car",
				"cdr",
				"cons",
				"null",
				"not",
				"and",
				"equal",
				"print",
				"println",
				"error",
				"append",
				"reverse",
				"nth",
				"vec-len",
				"vec-ref",
				"map-get",
				"map-put",
				"string-append",
				"string-find",
			},
			lim,
			3,
			nil,
		))
	}
}

// Extract the symbol token immediately following `needle` in `err`, or nil when absent.
// local
func xacDiagIdentAfter(err string, needle string) any {
	p := stringFind(err, needle, 0)
	if (p < 0) {
		return nil
	} else {
		s0 := alWrap((p + alLen(needle)))
		e := xacDiagSymEnd(err, s0, alLen(err))
		if (e > s0) {
			return alSub(err, s0, e)
		} else {
			return nil
		}
	}
}

// Stat first and safely read a small regular source file (<= 2 MiB) for diagnostic snippet rendering, or nil.
// local
// !caps: (!fs-ro !try)
func xacDiagReadSrc(path any) any {
	if ((path == nil) || (!stringp(path))) {
		return nil
	} else {
		st := xacTryStat(path)
		if ((st == nil) ||
			alTruthy(nth(3, st)) ||
			(!((nth(2, st) & 61440) == 32768)) ||
			(alHead(st) < 0) ||
			(alHead(st) > 2097152)) {
			return nil
		} else {
			tr := xaTry(
				func() any {
					return readFile(path)
				},
			)
			if (alEq(alAt(tr, 0), alSym("ok")) && stringp(alAt(tr, 1)) && (alLen(alAt(tr, 1)) <= 2097152)) {
				return alAt(tr, 1)
			} else {
				return nil
			}
		}
	}
}

// True when `p` looks like an internal CLI temp/staged/bundled/macro-expanded source file.
// local
func xacDiagTempPathP(p string) bool {
	return ((stringFind(p, "/.alien-build.", 0) >= 0) ||
		(stringFind(p, "/xa_mac_", 0) >= 0) ||
		(stringFind(p, "/xa_bundle_", 0) >= 0) ||
		(stringFind(p, "/xa_src_", 0) >= 0))
}

// True when span path `sp-path` refers to the user's original source file (never a synthetic temp file).
// local
// !caps: (!fs-ro !exec !try)
func xacDiagSpanUserP(spPath string, userFp any) bool {
	if alTruthy(xacDiagTempPathP(spPath)) {
		return nil
	} else if ((userFp == nil) || (!stringp(userFp))) {
		return true
	} else if alEqual(spPath, userFp) {
		return true
	} else {
		r1 := xacRealpath(spPath)
		r2 := xacRealpath(userFp)
		return (stringp(r1) && stringp(r2) && alEqual(r1, r2))
	}
}

// Render caret snippet and optional "did you mean" hint by searching the user's original source file `fp`.
// local
// !caps: (!fs-ro !try)
func xacEnrichDiagFromUser(fp any, base string, err string) string {
	src := xacDiagReadSrc(fp)
	if ((src == nil) || (!stringp(fp)) || alTruthy(xacDiagTempPathP(fp))) {
		return err
	} else {
		ub := xacDiagIdentAfter(err, "Unbound variable: ")
		ar := func() any { if alTruthy(ub) { return nil }; return xacDiagIdentAfter(err, "Arity mismatch: ") }()
		te := func() any { if (alTruthy(ub) || alTruthy(ar)) { return nil }; return xacDiagIdentAfter(err, "Type error in ") }()
		te2 := func() any { if (alTruthy(te) && (alLen(te) > 0) && (alAt(te, alWrap((alLen(te) - 1))) == 58)) { return alSub(te, 0, alWrap((alLen(te) - 1))) }; return te }()
		tok := alOr(ub, func() any { return alOr(ar, func() any { return te2 }) })
		loc := func() any { if alTruthy(tok) { return xacDiagFindTok(src, 0, alLen(src), 1, 0, tok, (!(ar == nil)), nil) }; return nil }()
		ltxt := func() any { if alTruthy(loc) { return xacDiagLineLoop(src, 0, alLen(src), 1, alAt(loc, 0)) }; return nil }()
		snip := func() any { if alTruthy(ltxt) { return xacDiagRenderSpan(fp, alAt(loc, 0), alAt(loc, 1), alAt(loc, 2), ltxt) }; return "" }()
		cand := func() any { if (alTruthy(ub) && (stringFind(err, "did you mean", 0) < 0)) { return xacDiagSuggest(src, ub) }; return nil }()
		hint := func() any { if alTruthy(cand) { return alCat("  hint: did you mean '", cand, "'?\n") }; return "" }()
		if ((alLen(snip) == 0) && (alLen(hint) == 0)) {
			return err
		} else {
			return alCat(base, snip, hint)
		}
	}
}

// Append a source-line caret snippet and optional "did you mean" hint to `err` while preserving `err` intact.
// Always uses the original user `--file` path (`orig-file`) and never renders internal temp/expanded files.
// local
// !caps: (!fs-ro !exec !try)
func xacEnrichDiag(opts XacOpts, err string) string {
	if (alTruthy(xacDiagPlainP(opts)) || (alLen(err) == 0)) {
		return err
	} else {
		base := func() any { if (alAt(err, alWrap((alLen(err) - 1))) == 10) { return err }; return alCat(err, "\n") }()
		userFp := xacOrigLabel(opts, "file")
		sp := xacDiagParseSpan(err, 0)
		if ((!(sp == nil)) && alTruthy(xacDiagSpanUserP(alAt(sp, 0), userFp))) {
			disp := func() any { if (stringp(userFp) && (!alTruthy(xacDiagTempPathP(userFp)))) { return userFp }; return alAt(sp, 0) }()
			src := xacDiagReadSrc(disp)
			ltxt := func() any { if alTruthy(src) { return xacDiagLineLoop(src, 0, alLen(src), 1, alAt(sp, 1)) }; return nil }()
			if alTruthy(ltxt) {
				return alCat(base, xacDiagRenderSpan(disp, alAt(sp, 1), alAt(sp, 2), 0, ltxt))
			} else {
				return err
			}
		} else {
			return xacEnrichDiagFromUser(userFp, base, err)
		}
	}
}

// Report a compile-stage failure via structured JSON or forwarded child stdout/stderr (with rich carets/hints).
// !caps: (!io !fs !exec !try)
func xacEmitBuildFail(opts XacOpts, out string, err string, rc int64, fallback string, t0 int64) int64 {
	nrc := xacNormRc(rc)
	if alTruthy(alGet(opts, "json")) {
		return xacEmitJsonErr("compile", xacPickErrMsg(out, err, fallback), nrc, t0)
	} else {
		xacForwardIo(out, xacEnrichDiag(opts, err))
		return nrc
	}
}

// Push repeatable `--debug-prefix-map <val>` flags onto a reversed argv list.
// local
func xacPushDebugPrefixMaps(maps XacStrlist, rev XacStrlist) XacStrlist {
	if (maps == nil) {
		return rev
	} else {
		return xacPushDebugPrefixMaps(alTail(maps), alCons(alHead(maps), alCons("--debug-prefix-map", rev)))
	}
}

// Compile and link via the incremental XAO linker (alien-link), generating a temp manifest for single/bundled files.
// !caps: (!io !fs !exec !try)
func xacBuildXao(opts XacOpts, compiler string, selfDir string, binPath string, t0 int64, emitOk bool) int64 {
	secErr := xacUnsupportedXaoFlagsErr(opts, "--xao-cache")
	xaoDir := alGet(opts, "xao-cache")
	badXao := alAnd(
		(!(xaoDir == nil)),
		func() any {
			return alOr((alLen(xaoDir) == 0), func() any { return xacHasBadPathCtrlP(xaoDir) })
		},
	)
	xaoHit := func() any { if ((!(secErr == nil)) || (xaoDir == nil) || alTruthy(badXao)) { return nil }; return xacPathSymlinkHit(xaoDir) }()
	if (!(secErr == nil)) {
		return xacErrOpts(opts, "compile", secErr, 1, t0)
	} else if alTruthy(badXao) {
		return xacErrOpts(opts, "compile", "invalid --xao-cache path", 1, t0)
	} else if (!(xaoHit == nil)) {
		return xacErrOpts(
			opts,
			"compile",
			alCat("Security error: refusing symlinked --xao-cache path: ", xaoHit),
			1,
			t0,
		)
	} else {
		return xacLetOkWith(
			e(xacErrOpts(opts, "compile", e, 1, t0)),
			(linker(xacResolveXaoLinker(opts, selfDir)))(),
			func() any {
				if alTruthy(xacOutputAliasP(binPath, linker)) {
					return xacErrOpts(opts, "compile", "output aliases the XAO linker", 1, t0)
				} else {
					manOpt := alGet(opts, "manifest")
					mtxt := func() any {
						if (manOpt == nil) {
							xfiles := alGet(opts, "xao-files")
							if (xfiles == nil) {
								return alCat(alGet(opts, "file"), "\n")
							} else {
								return alCat(stringJoin(xfiles, "\n"), "\n")
							}
						} else {
							return nil
						}
					}()
					return xacLetOkWith(
						e(xacErrOpts(opts, "compile", e, 1, t0)),
						(manStage(func() any { if (manOpt == nil) { return xacStageSource(mtxt) }; return alCons(true, nil) }()))(),
						func() any {
							manPath := func() any { if (manOpt == nil) { return alTail(manStage) }; return manOpt }()
							workersS := alGet(opts, "workers")
							r0 := reverse(
								[]any{
									linker,
									"--manifest",
									manPath,
									"--out-elf",
									binPath,
									"--compiler",
									compiler,
									"--cache-dir",
									xaoDir,
								},
							)
							r1 := func() any { if alTruthy(xacPosUintStr(workersS)) { return xacPushOptKv(r0, "--workers", workersS) }; return r0 }()
							xtgt := xacXaoLinkTarget(opts)
							r2 := func() any { if (stringp(xtgt) && (!(alEqual(xtgt, "x86_64-linux")))) { return xacPushOptKv(r1, "--target", xtgt) }; return r1 }()
							r3 := xacPushOptFlag(r2, "--verify-ir", alGet(opts, "verify-ir"))
							r4 := xacPushOptFlag(r3, "--strict-types", alGet(opts, "strict-types"))
							r5 := xacPushOptFlag(r4, "--no-typecheck", alGet(opts, "no-typecheck"))
							r6 := xacPushOptFlag(r5, "-O2", alGet(opts, "o2"))
							r7 := func() any {
								if alTruthy(alGet(opts, "acr-coop")) {
									return alCons("--acr-coop", r6)
								} else if alTruthy(alGet(opts, "acr")) {
									return alCons("--acr", r6)
								} else {
									return r6
								}
							}()
							fpc := alGet(opts, "fp-contract")
							r8 := func() any { if (fpc == nil) { return r7 }; return alCons(alCat("--fp-contract=", fpc), r7) }()
							lseF := func() any { if alTruthy(xacAnyA64TargetP(opts)) { return xacA64LseFlag(opts) }; return nil }()
							dpF := func() any { if alTruthy(xacAnyA64TargetP(opts)) { return xacA64DotprodFlag(opts) }; return nil }()
							r9 := func() any { if (lseF == nil) { return r8 }; return alCons(lseF, r8) }()
							r9b := func() any { if (dpF == nil) { return r9 }; return alCons(dpF, r9) }()
							r10 := xacPushOptFlag(r9b, "-g", alGet(opts, "debug-info"))
							r11 := xacPushDebugPrefixMaps(reverse(alGet(opts, "debug-prefix-map-rev")), r10)
							cmd := reverse(r11)
							ex := sysExec(cmd, "")
							rc := nth(0, ex)
							out := nth(1, ex)
							err := nth(2, ex)
							xacCleanupSourceStage(manStage)
							if ((!(rc == 0)) &&
								alTruthy(xacElfExeTargetP(opts)) &&
								alTruthy(alGet(opts, "xao-nan-fallback")) &&
								(manOpt == nil) &&
								alTruthy(func() any {
									comb := alCat(out, err)
									return ((stringFind(comb, "Cannot serialize f64 NaN as Alien source", 0) >= 0) ||
										(stringFind(comb, "defined in a separately compiled unit", 0) >= 0))
								}())) {
								return -2
							} else if (!(rc == 0)) {
								return xacEmitBuildFail(opts, out, err, rc, "xao linker failed", t0)
							} else if (!alTruthy(xacRegularFileP(binPath))) {
								if alTruthy(alGet(opts, "json")) {
									return xacEmitJsonErr(
										"compile",
										xacPickErrMsg(out, err, alCat("xao linker produced no output: ", binPath)),
										1,
										t0,
									)
								} else {
									xacForwardIo(out, err)
									return xacErr(alCat("xao linker produced no output: ", binPath))
								}
							} else {
								gcszS := alGet(opts, "gc-size")
								gcmhS := alGet(opts, "gc-max-heap")
								pr0 := func() any { if (alTruthy(xacElfExeTargetP(opts)) && alTruthy(xacPosUintStr(gcszS))) { return xacPatchElfGcSize(binPath, gcszS) }; return alCons(true, "") }()
								pr := func() any { if (alTruthy(alHead(pr0)) && alTruthy(xacElfExeTargetP(opts)) && alTruthy(xacPosUintStr(gcmhS))) { return xacPatchElfMaxHeap(binPath, gcmhS) }; return pr0 }()
								if (alHead(pr) == nil) {
									return xacErrOpts(opts, "compile", alTail(pr), 1, t0)
								} else {
									if alTruthy(emitOk) {
										xacEmitBuildOk(opts, binPath, "xao", err, t0)
									}
									return 0
								}
							}
						}(),
					)
				}
			}(),
		)
	}
}

// Return the effective optimization flag (`-O0`, `-O1`, `-O2`, or `-Os`) from CLI options `opts`.
// local
func xacOptFlag(opts XacOpts) string {
	if alTruthy(alGet(opts, "o0")) {
		return "-O0"
	} else if alTruthy(alGet(opts, "opt-size")) {
		return "-Os"
	} else if alTruthy(alGet(opts, "o2")) {
		return "-O2"
	} else {
		return "-O1"
	}
}

// Return the S-expression encoding of the optimization level (`size`, `t`, or `nil`) for compiler `--args`.
// local
func xacO2Sexp(opts XacOpts) string {
	if alTruthy(alGet(opts, "opt-size")) {
		return "size"
	} else if alTruthy(alGet(opts, "o2")) {
		return "t"
	} else {
		return "nil"
	}
}

// Build the argument S-expression for the x86-64 and AArch64 `*-full-prof` entrypoints: caps, shake unless
// `--no-shake` (matching their packed defaults), profile, packed, O2, contract checks, trace target.
func xacAirFullProfArgs(opts XacOpts) string {
	traceRaw := alGet(opts, "trace")
	traceEnc := func() any { if (traceRaw == nil) { return "nil" }; return xacLispStr(traceRaw) }()
	return alCat("(", xacLispStr(alMapGetOr(opts, "caps", "all")), " ", func() any { if alTruthy(alGet(opts, "no-shake")) { return "nil " }; return "t " }(), func() any { if alTruthy(alGet(opts, "profile")) { return "t " }; return "nil " }(), "t ", xacO2Sexp(opts), " ", func() any { if alTruthy(alGet(opts, "check-contracts")) { return "t " }; return "nil " }(), traceEnc, ")")
}

// Return `"--a64-lse"`, `"--no-a64-lse"`, or `nil` for the effective AArch64 LSE override in `opts`.
// local
func xacA64LseFlag(opts XacOpts) any {
	v := alGet(opts, "a64-lse")
	if alEqual(v, "on") {
		return "--a64-lse"
	} else if alEqual(v, "off") {
		return "--no-a64-lse"
	} else {
		return nil
	}
}

// Return `"--a64-dotprod"`, `"--no-a64-dotprod"`, or `nil` for the effective AArch64 dotprod override in `opts`.
// local
func xacA64DotprodFlag(opts XacOpts) any {
	v := alGet(opts, "a64-dotprod")
	if alEqual(v, "on") {
		return "--a64-dotprod"
	} else if alEqual(v, "off") {
		return "--no-a64-dotprod"
	} else {
		return nil
	}
}

// Argument S-expression of `xa-compile-air-m4b-elf-dbg` (`-g`): the `*-full-prof` arguments followed by the
// `xac-debug-spec` source description.
func xacAirDbgArgs(opts XacOpts, spec string) string {
	full := xacAirFullProfArgs(opts)
	return alCat(alSub(full, 0, alWrap((alLen(full) - 1))), " ", spec, ")")
}

// True when `-g` is linking a Mach-O executable or shared library on an Apple target (needs `dsymutil` before `.o` removal).
// local
func xacAppleDebugLinkP(opts XacOpts) bool {
	return ((!(alGet(opts, "debug-info") == nil)) &&
		alTruthy(xacAppleTargetP(opts)) &&
		((!(alGet(opts, "link-exe") == nil)) ||
			(!(alGet(opts, "link-shared") == nil)) ||
			(!(alGet(opts, "darwin-tmp-link") == nil))))
}

// True when Apple Mach-O linking can run on this host (native macOS, or explicit `ALIEN_APPLE_DSYM_TEST=1`
// test hook with both `$CC` and `$DSYMUTIL` set). Arbitrary `CC=gcc` on Linux is NOT treated as an Apple host.
// local
// !caps: (!fs-ro !exec !try)
func xacAppleLinkHostOkP() bool {
	return (alTruthy(xacHostDarwinP()) ||
		(alEqual(xacGetenv("ALIEN_APPLE_DSYM_TEST"), "1") &&
			alTruthy(func() any {
				cc := xacGetenv("CC")
				ds := xacGetenv("DSYMUTIL")
				return (stringp(cc) && (alLen(cc) > 0) && stringp(ds) && (alLen(ds) > 0))
			}())))
}

// Why `-g` cannot serve these build options (x86-64/AArch64 Linux static ELF/objects, Apple Silicon Mach-O
// objects/archives/linked binaries on macOS, and Windows x64 COFF `--out-obj` / `--link-staticlib`), or nil when it
// can or was not given. A `--debug-prefix-map` needs `-g` and the form OLD=NEW with a non-empty OLD.
// !caps: (!fs-ro !exec !try)
func xacDebugInfoErr(opts XacOpts) any {
	badMap := xacDebugBadMap(alGet(opts, "debug-prefix-map-rev"))
	if ((!(alGet(opts, "debug-prefix-map-rev") == nil)) && (alGet(opts, "debug-info") == nil)) {
		return "--debug-prefix-map requires -g"
	} else if (!(badMap == nil)) {
		return alCat("--debug-prefix-map expects OLD=NEW with a non-empty OLD, got: ", badMap)
	} else if (alGet(opts, "debug-info") == nil) {
		return nil
	} else if (alTruthy(xacNonX64TargetP(opts)) &&
		(!alTruthy(xacA64TargetP(opts))) &&
		(!alTruthy(xacAppleTargetP(opts))) &&
		(!alTruthy(xacAndroidTargetP(opts))) &&
		(!alTruthy(xacWindowsTargetP(opts))) &&
		(!alTruthy(xacWasmTargetP(opts)))) {
		return alCat("-g is not supported for --target ", alGet(opts, "target"), " yet (x86-64/AArch64 Linux & Android, Apple Silicon Mach-O, Windows x64 COFF, and wasm32 only, see docs/DEBUG-INFO.md)")
	} else if (alTruthy(xacAppleDebugLinkP(opts)) && (!alTruthy(xacAppleLinkHostOkP()))) {
		return alCat("-g with ", func() any {
			if (!(alGet(opts, "link-shared") == nil)) {
				return "--link-shared"
			} else if (!(alGet(opts, "link-exe") == nil)) {
				return "--link-exe"
			} else {
				return "temporary linking"
			}
		}(), " on Apple targets requires a macOS host with Apple clang and dsymutil (on Linux cross-compilation, use --out-obj <path.o> -g or --link-staticlib <path.a> -g)")
	} else if (alTruthy(xacWindowsTargetP(opts)) &&
		((!(alGet(opts, "link-exe") == nil)) || (!(alGet(opts, "link-shared") == nil)))) {
		return alCat("-g is not supported with ", func() any { if (!(alGet(opts, "link-shared") == nil)) { return "--link-shared" }; return "--link-exe" }(), " on Windows targets (use --out-obj <path.obj> -g and link with lld-link /debug:dwarf, or --link-staticlib <path.lib> -g)")
	} else if ((alTruthy(alGet(opts, "xao-cache")) || alTruthy(alGet(opts, "auto-xao"))) &&
		(!alTruthy(xacXaoTargetP(opts)))) {
		return "-g with --xao-cache or --auto-xao is supported on Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets"
	} else {
		return nil
	}
}

// The first `--debug-prefix-map` value without an `=` after a non-empty OLD, or nil.
func xacDebugBadMap(vals any) any {
	if (vals == nil) {
		return nil
	} else if (stringFind(alHead(vals), "=", 0) <= 0) {
		return alHead(vals)
	} else {
		return xacDebugBadMap(alTail(vals))
	}
}

// Reject `-O0` combinations that would otherwise silently fall back to `-O1` or `-O2`.
func xacO0ConflictErr(opts XacOpts) any {
	if (alGet(opts, "o0") == nil) {
		return nil
	} else {
		bad := func() any {
			if alTruthy(alGet(opts, "acr")) {
				return "--acr"
			} else if alTruthy(alGet(opts, "verify-ir")) {
				return "--verify-ir"
			} else if alTruthy(alGet(opts, "debug-info")) {
				return "-g"
			} else if (!(alGet(opts, "debug-prefix-map-rev") == nil)) {
				return "--debug-prefix-map"
			} else if alTruthy(alGet(opts, "xao-cache")) {
				return "--xao-cache"
			} else if alTruthy(alGet(opts, "auto-xao")) {
				return "--auto-xao"
			} else if alTruthy(alGet(opts, "fast")) {
				return "--fast"
			} else if alTruthy(alGet(opts, "profile")) {
				return "--profile"
			} else if (!(alGet(opts, "trace") == nil)) {
				return "--trace"
			} else if (!(alGet(opts, "check-contracts") == nil)) {
				return "--check-contracts"
			} else if (!(alGet(opts, "caps") == nil)) {
				return "--caps"
			} else if alTruthy(alGet(opts, "no-shake")) {
				return "--no-shake"
			} else if alTruthy(alGet(opts, "freestanding")) {
				return "--freestanding"
			} else if alTruthy(xacFreestandingTargetP(opts)) {
				return "--target freestanding"
			} else {
				return nil
			}
		}()
		if (bad == nil) {
			return nil
		} else {
			return alCat("-O0 cannot be combined with ", bad, " (use -O1 or -O2)")
		}
	}
}

// Reject `-O0` when paired with a non-compile CLI mode (eval, JIT, verify, fmt, render, lean, daemons)
// or any unsupported `-O0` build flag.
func xacO0ModeErr(opts XacOpts) any {
	if (alGet(opts, "o0") == nil) {
		return nil
	} else {
		nc := xacActiveNonCompileFlag(opts)
		ce := xacO0ConflictErr(opts)
		if (!(nc == nil)) {
			return alCons("cli", alCat("-O0 cannot be combined with ", nc, " (-O0 applies only to AOT builds)"))
		} else if (!(ce == nil)) {
			return alCons("cli", ce)
		} else {
			return nil
		}
	}
}

// `(mode . message)` when `-g` or `--debug-prefix-map` reaches a mode that builds no binary or object (render, lean,
// verify, the JIT, the daemons, fmt, emit-air ...), which would otherwise drop it silently; nil when none applies.
func xacDebugInfoModeErr(opts XacOpts) any {
	nc := xacActiveNonCompileFlag(opts)
	if ((!(nc == nil)) &&
		(alTruthy(alGet(opts, "debug-info")) || (!(alGet(opts, "debug-prefix-map-rev") == nil)))) {
		return alCons("cli", alCat(func() any { if alTruthy(alGet(opts, "debug-info")) { return "-g" }; return "--debug-prefix-map" }(), " cannot be combined with ", nc, " (debug info is only produced by builds)"))
	} else {
		return nil
	}
}

// `(old . new)` pairs of the `--debug-prefix-map OLD=NEW` values in command-line order, OLD kept as given: the
// compiler resolves it against the compilation directory, while an OLD made absolute here could gain an `=` from
// that directory and match nothing once the object path re-splits `--debug-map OLD=NEW` at its first `=`.
func xacDebugMaps(rev any, acc any) any {
	if (rev == nil) {
		return acc
	} else {
		v := alHead(rev)
		e := stringFind(v, "=", 0)
		return xacDebugMaps(
			alTail(rev),
			alCons(alCons(alSub(v, 0, e), alSub(v, alWrap((e + 1)), alLen(v))), acc),
		)
	}
}

// Absolute forms of `paths` against `cwd`.
func xacAbsPaths(cwd string, paths XacStrlist, acc XacStrlist) XacStrlist {
	if (paths == nil) {
		return reverse(acc)
	} else {
		return xacAbsPaths(cwd, alTail(paths), alCons(xacCallerPath(cwd, alHead(paths)), acc))
	}
}

// Paths of the modules an entry file imports (after the entry itself, without duplicates), or nil when it has none.
// !caps: (!fs !exec !try)
func xacDebugImportPaths(opts XacOpts, cwd string, entry string) XacStrlist {
	r := xaTry(
		func() any {
			return xacResolveEntryDepsEx(opts, entry, true)
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1)) && alEq(alHead(alAt(r, 1)), alSym("mods"))) {
		return xacDebugPairPaths(cwd, alTail(alAt(r, 1)), entry, nil)
	} else {
		panic("non-exhaustive")
	}
}

// Absolute paths of `(path . source)` pairs, skipping `entry`.
func xacDebugPairPaths(cwd string, pairs any, entry string, acc XacStrlist) XacStrlist {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := xacCallerPath(cwd, alHead(alHead(pairs)))
		return xacDebugPairPaths(
			cwd,
			alTail(pairs),
			entry,
			func() any { if alEqual(p, entry) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Insert string `s` into the ascending list `xs`.
func xacStrInsert(s string, xs XacStrlist) XacStrlist {
	if (xs == nil) {
		return []any{s}
	} else if alTruthy(xacStrLtP(s, alHead(xs), 0)) {
		return alCons(s, xs)
	} else {
		return alCons(alHead(xs), xacStrInsert(s, alTail(xs)))
	}
}

// Byte-wise lexicographic `a < b` from index `i`.
func xacStrLtP(a string, b string, i int64) bool {
	if (i >= alLen(b)) {
		return nil
	} else if (i >= alLen(a)) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xacStrLtP(a, b, alWrap((i + 1)))
	}
}

// Runtime source files among directory entries `names` (sorted): `xa_air_rt*.aln` except the generated template
// shards, plus `xa_comp_mod.aln`, its `xa_comp_mod_*.aln` shards (trampolines, init program, runtime data labels),
// and `xa_stdlib_embed.aln` (the embedded standard library functions); with `acr-p` (`--acr`) also the ACR runtime
// sources `xa_acr_*.aln` except the routine-free `xa_acr_pass.aln`.
func xacDebugRtNames(names any, acrP bool, acc XacStrlist) XacStrlist {
	if (names == nil) {
		return acc
	} else {
		n := alHead(names)
		return xacDebugRtNames(
			alTail(names),
			acrP,
			func() any {
				if (stringp(n) &&
					alTruthy(xacStrEndsWithP(n, ".aln")) &&
					(alEqual(n, "xa_comp_mod.aln") ||
						alTruthy(xacStartsWithP(n, "xa_comp_mod_")) ||
						alEqual(n, "xa_stdlib_embed.aln") ||
						(alTruthy(acrP) && alTruthy(xacStartsWithP(n, "xa_acr_")) && (!(alEqual(n, "xa_acr_pass.aln")))) ||
						(alTruthy(xacStartsWithP(n, "xa_air_rt")) && (stringFind(n, "_tmpl", 0) < 0)))) {
					return xacStrInsert(n, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Runtime sources for `-g` line info as `(checkout-root . paths)`: those of `<checkout>/src` when the compiler is
// `<checkout>/build/...`, else `(nil)` (runtime routines are then lined to a pseudo file).
// !caps: (!fs-ro !try)
func xacDebugRtSources(cwd string, compiler string, acrP bool) any {
	root := xacDirname(xacDirname(xacCallerPath(cwd, compiler)))
	src := xacPathJoin(root, "src")
	r := xaTry(
		func() any {
			return sysReaddir(src)
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
		return alCons(root, xacAbsPaths(src, xacDebugRtNames(alAt(r, 1), acrP, nil), nil))
	} else {
		return []any{nil}
	}
}

// Alien list literal of strings.
func xacLispStrList(xs XacStrlist, acc XacStrlist) string {
	if (xs == nil) {
		return alCat("(", bytesConcat(reverse(acc)), ")")
	} else {
		return xacLispStrList(
			alTail(xs),
			alCons(alCat(func() any { if (acc == nil) { return "" }; return " " }(), xacLispStr(alHead(xs))), acc),
		)
	}
}

// `-g` source description `(comp-dir program-sources runtime-sources prefix-maps runtime-root)`: the original entry
// file (not its bundle or macro-expanded copy) and its imports, or the manifest's files, then the runtime sources,
// the `--debug-prefix-map` pairs and the checkout root the runtime sources are named relative to.
// !caps: (!fs !exec !try)
func xacDebugParts(opts XacOpts, compiler string) []any {
	cwd := alOr(xacCurrentDir(), func() any { return "/" })
	man := alGet(opts, "manifest")
	entry := xacCallerPath(
		cwd,
		alOr(xacOrigLabel(opts, "file"), func() any { return alOr(man, func() any { return "" }) }),
	)
	prog := func() any {
		if alTruthy(man) {
			mr := xacTryReadFile(man)
			if alTruthy(alHead(mr)) {
				return xacAbsPaths(cwd, xacManifestDupPaths(alTail(mr), 0, xacDirname(man), nil), nil)
			} else {
				return nil
			}
		} else {
			return alCons(entry, xacDebugImportPaths(opts, cwd, entry))
		}
	}()
	rt := xacDebugRtSources(cwd, compiler, (!(alGet(opts, "acr") == nil)))
	return []any{cwd, prog, alTail(rt), xacDebugMaps(alGet(opts, "debug-prefix-map-rev"), nil), alHead(rt)}
}

// Alien list literal of `(old . new)` string pairs.
func xacLispPairList(ps any, acc XacStrlist) string {
	if (ps == nil) {
		return alCat("(", bytesConcat(reverse(acc)), ")")
	} else {
		return xacLispPairList(
			alTail(ps),
			alCons(alCat(func() any { if (acc == nil) { return "" }; return " " }(), "(", xacLispStr(alHead(alHead(ps))), " . ", xacLispStr(alTail(alHead(ps))), ")"), acc),
		)
	}
}

// The `-g` source description as the Alien source text `xa-compile-air-m4b-elf-dbg` takes.
// !caps: (!fs !exec !try)
func xacDebugSpec(opts XacOpts, compiler string) string {
	p := xacDebugParts(opts, compiler)
	return alCat("(", xacLispStr(nth(0, p)), " ", xacLispStrList(nth(1, p), nil), " ", xacLispStrList(nth(2, p), nil), " ", xacLispPairList(nth(3, p), nil), " ", func() any { if (nth(4, p) == nil) { return "nil" }; return xacLispStr(nth(4, p)) }(), ")")
}

// Push the `-g` source description as `xa-compile-air-obj-cli` flags onto the reversed argv `acc` (unchanged for
// nil): `--debug-comp-dir`, `--debug-src`, `--debug-rt` and `--debug-map` per entry, and `--debug-rt-root`.
func xacDebugObjFlags(parts any, acc XacStrlist) XacStrlist {
	if (parts == nil) {
		return acc
	} else {
		a1 := xacDebugPushEach(
			"--debug-rt",
			nth(2, parts),
			xacDebugPushEach(
				"--debug-src",
				nth(1, parts),
				alCons(nth(0, parts), alCons("--debug-comp-dir", acc)),
			),
		)
		return xacPushOptKv(
			xacDebugPushEach("--debug-map", xacDebugMapStrs(nth(3, parts), nil), a1),
			"--debug-rt-root",
			nth(4, parts),
		)
	}
}

// `OLD=NEW` strings of `(old . new)` pairs, in order.
func xacDebugMapStrs(ps any, acc XacStrlist) XacStrlist {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xacDebugMapStrs(alTail(ps), alCons(alCat(alHead(alHead(ps)), "=", alTail(alHead(ps))), acc))
	}
}

// Push `flag path` for every path onto the reversed argv `acc`.
func xacDebugPushEach(flag string, paths XacStrlist, acc XacStrlist) XacStrlist {
	if (paths == nil) {
		return acc
	} else {
		return xacDebugPushEach(flag, alTail(paths), alCons(alHead(paths), alCons(flag, acc)))
	}
}

// True when an `--acr` ELF build needs the ACR options entry (`xa-acr-compile-elf-opts` / `-a64-elf-opts`): a `--caps`
// other than `all`, `--check-contracts`, or `-g`; any other build keeps its byte-identical packed ACR entry.
func xacAcrOptsEntryP(opts XacOpts) bool {
	caps := alGet(opts, "caps")
	return (((!(caps == nil)) && (!(alEqual(caps, "all")))) ||
		(!(alGet(opts, "check-contracts") == nil)) ||
		(!(alGet(opts, "debug-spec") == nil)) ||
		(!(alGet(opts, "opt-size") == nil)))
}

// Argument S-expression of the ACR options entry: `(o2 preempt rt-qos caps contracts dbg)`, dbg being the
// `xac-debug-spec` source description or nil.
func xacAcrOptsArgs(opts XacOpts) string {
	spec := alGet(opts, "debug-spec")
	return alCat("(", xacO2Sexp(opts), " ", func() any { if alTruthy(alGet(opts, "acr-coop")) { return "nil " }; return "t " }(), func() any { if alTruthy(alGet(opts, "acr-rt-qos")) { return "t " }; return "nil " }(), xacLispStr(alMapGetOr(opts, "caps", "all")), " ", func() any { if alTruthy(alGet(opts, "check-contracts")) { return "t " }; return "nil " }(), func() any { if (spec == nil) { return "nil" }; return spec }(), ")")
}

// Add the ISA and optional DWARF spec to the arguments of the verified-only ELF entry.
// local
func xacAirVerifiedArgs(opts XacOpts, isA64 bool) string {
	full := xacAirFullProfArgs(opts)
	return alCat(alSub(full, 0, alWrap((alLen(full) - 1))), func() any { if alTruthy(isA64) { return " t " }; return " nil " }(), alOr(alGet(opts, "debug-spec"), func() any { return "nil" }), ")")
}

// Dispatch ELF compilation to the native backend, requiring a verified-only entry for --verify-ir.
// !caps: !exec
func xacRunElfCompile(opts XacOpts, compiler string, binPath string) []any {
	if (alTruthy(xacHasBadCtrlP(alGet(opts, "caps"))) ||
		alTruthy(xacHasBadCtrlP(alGet(opts, "trace")))) {
		return []any{1, "", "unsafe control character in compiler option"}
	} else {
		isA64 := xacA64TargetP(opts)
		useFull := alOr(
			alGet(opts, "profile"),
			func() any {
				return alOr(
					(!(alGet(opts, "caps") == nil)),
					func() any {
						return alOr(
							(!(alGet(opts, "check-contracts") == nil)),
							func() any {
								return alOr(
									(!(alGet(opts, "trace") == nil)),
									func() any {
										return alOr((!(alGet(opts, "opt-size") == nil)), func() any { return alGet(opts, "no-shake") })
									},
								)
							},
						)
					},
				)
			},
		)
		inFlags := xacInputFlags(opts)
		tail0 := []any{"--out-elf", binPath}
		tail1 := func() any {
			if alTruthy(alGet(opts, "no-typecheck")) {
				return append(tail0, []any{"--no-typecheck"})
			} else if alTruthy(alGet(opts, "strict-types")) {
				return append(tail0, []any{"--strict-types"})
			} else {
				return tail0
			}
		}()
		lseF := func() any { if alTruthy(isA64) { return xacA64LseFlag(opts) }; return nil }()
		dpF := func() any { if alTruthy(isA64) { return xacA64DotprodFlag(opts) }; return nil }()
		verifyIr := alGet(opts, "verify-ir")
		fpc := alGet(opts, "fp-contract")
		extra := append(
			func() any { if alTruthy(verifyIr) { return []any{"--verify-ir"} }; return nil }(),
			func() any { if alTruthy(lseF) { return []any{lseF} }; return nil }(),
			func() any { if alTruthy(dpF) { return []any{dpF} }; return nil }(),
			func() any { if (fpc == nil) { return nil }; return []any{alCat("--fp-contract=", fpc)} }(),
		)
		tail := func() any { if alTruthy(extra) { return append(tail1, alCons("--", extra)) }; return tail1 }()
		cmd := func() any {
			if (alTruthy(alGet(opts, "acr")) && (alGet(opts, "acr-fastpath") == nil)) {
				coop := alGet(opts, "acr-coop")
				o2 := alGet(opts, "o2")
				base := func() any {
					if (alTruthy(isA64) && alTruthy(coop)) {
						return "xa-acr-compile-a64-elf-coop-packed"
					} else if (alTruthy(isA64) && alTruthy(o2)) {
						return "xa-acr-compile-a64-elf-o2-packed"
					} else if alTruthy(isA64) {
						return "xa-acr-compile-a64-elf-packed"
					} else if alTruthy(coop) {
						return "xa-acr-compile-elf-coop-packed"
					} else if alTruthy(o2) {
						return "xa-acr-compile-elf-o2-packed"
					} else {
						return "xa-acr-compile-elf-packed"
					}
				}()
				entry := func() any { if alTruthy(alGet(opts, "acr-rt-qos")) { return xacAcrRtQosEntry(base) }; return base }()
				if alTruthy(xacAcrOptsEntryP(opts)) {
					return append(
						[]any{
							compiler,
							"--call",
							func() any { if alTruthy(isA64) { return "xa-acr-compile-a64-elf-opts" }; return "xa-acr-compile-elf-opts" }(),
						},
						inFlags,
						[]any{"--args", xacAcrOptsArgs(opts)},
						tail,
					)
				} else {
					return append([]any{compiler, "--call", entry}, inFlags, tail)
				}
			} else if alTruthy(verifyIr) {
				return append(
					[]any{compiler, "--call", "xa-compile-air-elf-verified"},
					inFlags,
					[]any{"--args", xacAirVerifiedArgs(opts, isA64)},
					tail,
				)
			} else if alTruthy(alGet(opts, "debug-spec")) {
				return append(
					[]any{
						compiler,
						"--call",
						func() any { if alTruthy(isA64) { return "xa-compile-air-a64-elf-dbg" }; return "xa-compile-air-m4b-elf-dbg" }(),
					},
					inFlags,
					[]any{"--args", xacAirDbgArgs(opts, alGet(opts, "debug-spec"))},
					tail,
				)
			} else if alTruthy(useFull) {
				return append(
					[]any{
						compiler,
						"--call",
						func() any { if alTruthy(isA64) { return "xa-compile-air-a64-to-elf-full-prof" }; return "xa-compile-air-m4b-elf-full-prof" }(),
					},
					inFlags,
					[]any{"--args", xacAirFullProfArgs(opts)},
					tail,
				)
			} else if alTruthy(alGet(opts, "o0")) {
				return append(
					[]any{
						compiler,
						"--call",
						func() any { if alTruthy(isA64) { return "xa-compile-air-a64-to-elf-o0" }; return "xa-compile-air-m4b-elf-o0" }(),
					},
					inFlags,
					tail,
				)
			} else if alTruthy(alGet(opts, "o2")) {
				return append(
					[]any{
						compiler,
						"--call",
						func() any { if alTruthy(isA64) { return "xa-compile-air-a64-to-elf-o2" }; return "xa-compile-air-m4b-elf-o2" }(),
					},
					inFlags,
					tail,
				)
			} else {
				return append(
					[]any{
						compiler,
						"--call",
						func() any { if alTruthy(isA64) { return "xa-compile-air-a64-to-elf-packed" }; return "xa-compile-air-m4b-elf-packed" }(),
					},
					inFlags,
					tail,
				)
			}
		}()
		return sysExec(cmd, "")
	}
}

// Read a little-endian unsigned 16-bit integer from byte string `s` at `off`.
// local
func xacElfU16(s string, off int64) int64 {
	return (alAt(s, off) | alWrap(alShl(alAt(s, alWrap((off + 1))), 8)))
}

// Read a little-endian unsigned 32-bit integer from byte string `s` at `off`.
// local
func xacElfU32(s string, off int64) int64 {
	return ((alAt(s, off) | alWrap(alShl(alAt(s, alWrap((off + 1))), 8))) | (alWrap(alShl(alAt(s, alWrap((off + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((off + 3))), 24))))
}

// Read a little-endian 64-bit integer from byte string `s` at `off` (valid for file offsets, sizes, and user vaddrs).
// local
func xacElfU64Lo(s string, off int64) int64 {
	return (xacElfU32(s, off) + (xacElfU32(s, alWrap((off + 4))) * 4294967296))
}

// Return true when `rem` consecutive bytes of `s` starting at `off` are all zero.
// local
func xacElfZerosP(s string, off int64, rem int64) bool {
	if (rem <= 0) {
		return true
	} else if (!(alAt(s, off) == 0)) {
		return nil
	} else {
		return xacElfZerosP(s, alWrap((off + 1)), alWrap((rem - 1)))
	}
}

// Match the 416-byte runtime global scalar layout around `rt_semi_size` (`33554432`) in RW PT_LOAD: 80 zero bytes, the
// slot, zero `rt_multicore_active`/`rt_weak_swept`/`rt_node_id`, `rt_next_local_id` = 2, then 296 zero bytes (the
// split-`.bss` scalars of a direct link, or the inline `rt_actor_buckets` zeros of an XAO link).
// local
func xacElfSemiMatchP(seg string, pos int64) bool {
	return ((pos >= 80) &&
		(alWrap((pos + 336)) <= alLen(seg)) &&
		(xacElfU32(seg, pos) == 33554432) &&
		(xacElfU32(seg, alWrap((pos + 4))) == 0) &&
		(xacElfU32(seg, alWrap((pos + 32))) == 2) &&
		(xacElfU32(seg, alWrap((pos + 36))) == 0) &&
		alTruthy(xacElfZerosP(seg, alWrap((pos - 80)), 80)) &&
		alTruthy(xacElfZerosP(seg, alWrap((pos + 8)), 24)) &&
		alTruthy(xacElfZerosP(seg, alWrap((pos + 40)), 296)))
}

// Scan 8-byte aligned offsets in RW PT_LOAD for a unique `rt_semi_size` structural match; returns offset or -1.
// local
func xacElfFindSemiLoop(seg string, pos int64, lim int64, found int64) int64 {
	if (pos > lim) {
		return found
	} else if alTruthy(xacElfSemiMatchP(seg, pos)) {
		if (found >= 0) {
			return -1
		} else {
			return xacElfFindSemiLoop(seg, alWrap((pos + 8)), lim, pos)
		}
	} else {
		return xacElfFindSemiLoop(seg, alWrap((pos + 8)), lim, found)
	}
}

// Locate `rt_semi_size` in RW PT_LOAD bytes `seg` (fast path at the canonical direct-link offset, else unique scan).
// local
func xacElfFindSemi(seg string, isA64 bool) int64 {
	fast := func() any { if alTruthy(isA64) { return 1040 }; return 456 }()
	if alTruthy(xacElfSemiMatchP(seg, fast)) {
		return fast
	} else {
		return xacElfFindSemiLoop(seg, 80, alWrap((alLen(seg) - 336)), -1)
	}
}

// Read the RW PT_LOAD bytes to search: the first page when the canonical slot matches there, else the whole
// file-backed segment (XAO links place about 68 KiB of unit data ahead of the x86-64 runtime globals), up to 256 MiB.
// local
// !caps: !fs
func xacElfSemiSeg(fd int64, rwOff int64, rwSz int64, isA64 bool) string {
	head := fdPread(fd, func() any { if (rwSz > 4096) { return 4096 }; return rwSz }(), rwOff)
	if ((rwSz <= 4096) ||
		alTruthy(xacElfSemiMatchP(head, func() any { if alTruthy(isA64) { return 1040 }; return 456 }()))) {
		return head
	} else {
		return fdPread(fd, func() any { if (rwSz > 268435456) { return 268435456 }; return rwSz }(), rwOff)
	}
}

// Locate AArch64 `_start`'s default `movz x21, #64, lsl #16` (0xd2a00815) followed by x23=0, x22=1, cmp x22, x19.
// local
func xacElfFindA64Movz(chunk string, pos int64) int64 {
	if (alWrap((pos + 16)) > alLen(chunk)) {
		return -1
	} else if ((xacElfU32(chunk, pos) == 3533703189) &&
		(xacElfU32(chunk, alWrap((pos + 4))) == 3531603991) &&
		(xacElfU32(chunk, alWrap((pos + 8))) == 3531604022) &&
		(xacElfU32(chunk, alWrap((pos + 12))) == 3943891679)) {
		return pos
	} else {
		return xacElfFindA64Movz(chunk, alWrap((pos + 4)))
	}
}

// Scan ELF64 program headers to find the RX PT_LOAD `(p_offset . p_vaddr)` and RW PT_LOAD `(p_offset . p_filesz)`.
// local
func xacElfScanPhdrs(ph string, idx int64, phnum int64, phent int64, rx any, rw any) struct{ Head any; Tail any } {
	if (idx >= phnum) {
		return struct{ Head any; Tail any }{Head: rx, Tail: rw}
	} else {
		off := alWrap((idx * phent))
		ptype := xacElfU32(ph, off)
		pflags := xacElfU32(ph, alWrap((off + 4)))
		poff := xacElfU64Lo(ph, alWrap((off + 8)))
		pvaddr := xacElfU64Lo(ph, alWrap((off + 16)))
		pfsz := xacElfU64Lo(ph, alWrap((off + 32)))
		rx1 := func() any { if ((rx == nil) && (ptype == 1) && (!((pflags & 1) == 0))) { return alCons(poff, pvaddr) }; return rx }()
		rw1 := func() any { if ((rw == nil) && (ptype == 1) && (!((pflags & 2) == 0))) { return alCons(poff, pfsz) }; return rw }()
		return xacElfScanPhdrs(ph, alWrap((idx + 1)), phnum, phent, rx1, rw1)
	}
}

// Clamp and align compile-time `--gc-size` into `[65536, 1073741824]` (4 KiB on x86-64, 64 KiB on AArch64).
// local
func xacClampElfGcSize(raw string, isA64 bool) int64 {
	v0 := xacParseUint(raw)
	v1 := func() any {
		if (v0 == nil) {
			return 65536
		} else if (v0 < 65536) {
			return 65536
		} else if (v0 > 1073741824) {
			return 1073741824
		} else {
			return v0
		}
	}()
	v2 := func() any { if alTruthy(isA64) { return (alWrap((v1 + 65535)) & -65536) }; return (alWrap((v1 + 4095)) & -4096) }()
	if (v2 > 1073741824) {
		return 1073741824
	} else {
		return v2
	}
}

// Patch an open ELF64 executable fd in place with compile-time `--gc-size` (x86-64 `rt_semi_size`, AArch64 `rt_semi_size` + `_start` x21).
// local
// !caps: !fs
func xacPatchElfGcSizeFd(fd int64, gcszS string) XacResult[string] {
	hdr := fdPread(fd, 64, 0)
	if ((alLen(hdr) < 64) ||
		(!(alAt(hdr, 0) == 127)) ||
		(!(alAt(hdr, 1) == 69)) ||
		(!(alAt(hdr, 2) == 76)) ||
		(!(alAt(hdr, 3) == 70)) ||
		(!(alAt(hdr, 4) == 2))) {
		return alCons(nil, "cannot apply --gc-size: output is not an ELF64 executable")
	} else {
		mach := xacElfU16(hdr, 18)
		isA64 := (mach == 183)
		eEntry := xacElfU64Lo(hdr, 24)
		phoff := xacElfU64Lo(hdr, 32)
		phent := xacElfU16(hdr, 54)
		phnum := xacElfU16(hdr, 56)
		if (((!(mach == 62)) && (!alTruthy(isA64))) || (phent < 56) || (phnum <= 0) || (phnum > 64)) {
			return alCons(nil, "cannot apply --gc-size: unsupported ELF64 header layout")
		} else {
			ph := fdPread(fd, alWrap((phent * phnum)), phoff)
			segs := func() any { if (alLen(ph) < alWrap((phent * phnum))) { return alCons(nil, nil) }; return xacElfScanPhdrs(ph, 0, phnum, phent, nil, nil) }()
			rx := alHead(segs)
			rw := alTail(segs)
			if ((rx == nil) || (rw == nil)) {
				return alCons(nil, "cannot apply --gc-size: missing ELF64 PT_LOAD segments")
			} else {
				rwOff := alHead(rw)
				rwSz := alTail(rw)
				semiRel := xacElfFindSemi(xacElfSemiSeg(fd, rwOff, rwSz, isA64), isA64)
				if (semiRel < 0) {
					return alCons(nil, "cannot apply --gc-size: rt_semi_size slot not found in ELF64 image")
				} else {
					sz := xacClampElfGcSize(gcszS, isA64)
					szBytes := bytesConcat([]any{bytesU32((sz & 4294967295)), bytesU32(0)})
					w1 := fdPwrite(fd, szBytes, alWrap((rwOff + semiRel)))
					if (!(w1 == 8)) {
						return alCons(nil, "cannot apply --gc-size: failed writing rt_semi_size")
					} else if (!alTruthy(isA64)) {
						return alCons(true, "")
					} else {
						entryOff := alWrap((alHead(rx) + alWrap((eEntry - alTail(rx)))))
						chunk := fdPread(fd, 256, entryOff)
						mrel := func() any { if (xacElfFindA64Movz(chunk, 56) == 56) { return 56 }; return xacElfFindA64Movz(chunk, 0) }()
						if (mrel < 0) {
							return alCons(nil, "cannot apply --gc-size: AArch64 _start nursery immediate not found")
						} else {
							k := alShr(sz, 16)
							insn := (3533701141 | alWrap(alShl((k & 65535), 5)))
							w2 := fdPwrite(fd, bytesU32(insn), alWrap((entryOff + mrel)))
							if (w2 == 4) {
								return alCons(true, "")
							} else {
								return alCons(nil, "cannot apply --gc-size: failed writing AArch64 _start nursery immediate")
							}
						}
					}
				}
			}
		}
	}
}

// Propagate compile-time `--gc-size` into a staged ELF64 executable without altering file permissions.
// Uses portable `fd-open` flags 66 = O_RDWR (2) | O_NOFOLLOW (64) (`O_CREAT` is bit 4 in `rt_w1f_flags`).
// !caps: (!fs !try)
func xacPatchElfGcSize(binPath string, gcszS string) XacResult[string] {
	fd := fdOpen(binPath, 66, 0)
	if (fd < 0) {
		return alCons(nil, alCat("cannot open staged ELF for --gc-size propagation: ", binPath))
	} else {
		tr := xaTry(
			func() XacResult[string] {
				return xacPatchElfGcSizeFd(fd, gcszS)
			},
		)
		_cl := fdClose(fd)
		if alEq(alAt(tr, 0), alSym("ok")) {
			return alAt(tr, 1)
		} else {
			return alCons(nil, alCat("failed applying --gc-size to ELF64 output: ", alStr(alAt(tr, 1))))
		}
	}
}

// Clamp and align compile-time `--gc-max-heap` into `[65536, 4294967296]` and return 4 KiB units `16..1048576`.
// local
func xacClampElfMaxHeap4k(raw string, isA64 bool) int64 {
	v0 := xacParseUint(raw)
	v1 := func() any {
		if (v0 == nil) {
			return 65536
		} else if (v0 < 65536) {
			return 65536
		} else if (v0 > 4294967296) {
			return 4294967296
		} else {
			return v0
		}
	}()
	v2 := func() any { if alTruthy(isA64) { return (alWrap((v1 + 16383)) & -16384) }; return (alWrap((v1 + 4095)) & -4096) }()
	v3 := func() any { if (v2 > 4294967296) { return 4294967296 }; return v2 }()
	return alShr(v3, 12)
}

// Scan ELF64 program headers for the first executable PT_LOAD segment `(p_offset . p_filesz)`, or nil.
// local
func xacElfFindRxSpan(ph string, idx int64, phnum int64, phent int64) any {
	if (idx >= phnum) {
		return nil
	} else {
		off := alWrap((idx * phent))
		ptype := xacElfU32(ph, off)
		pflags := xacElfU32(ph, alWrap((off + 4)))
		if ((ptype == 1) && (!((pflags & 1) == 0))) {
			return alCons(xacElfU64Lo(ph, alWrap((off + 8))), xacElfU64Lo(ph, alWrap((off + 32))))
		} else {
			return xacElfFindRxSpan(ph, alWrap((idx + 1)), phnum, phent)
		}
	}
}

// Find a unique paired `rt_w1s_baked_max_heap` constant pair (`n1` followed by `n2` within `[min-gap, max-gap]`) in `seg`.
// Returns offset (>= 0), -1 if dead-stripped (zero matches), or -2 if ambiguous (multiple matches).
// local
func xacElfFindMhLoop(seg string, n1 string, n2 string, minGap int64, maxGap int64, align4 bool, pos int64, found int64) int64 {
	p := stringFind(seg, n1, pos)
	if (p < 0) {
		return found
	} else {
		hi := alWrap((p + maxGap))
		hiC := func() any { if (hi > alLen(seg)) { return alLen(seg) }; return hi }()
		lo := alWrap((p + minGap))
		ok := (((!alTruthy(align4)) || ((p & 3) == 0)) &&
			(lo < hiC) &&
			(stringFind(seg, n2, lo) >= lo) &&
			(stringFind(seg, n2, lo) <= alWrap((hiC - alLen(n2)))))
		if (alTruthy(ok) && (found >= 0)) {
			return -2
		} else if alTruthy(ok) {
			return xacElfFindMhLoop(seg, n1, n2, minGap, maxGap, align4, alWrap((p + 1)), p)
		} else {
			return xacElfFindMhLoop(seg, n1, n2, minGap, maxGap, align4, alWrap((p + 1)), found)
		}
	}
}

// Patch an open ELF64 executable fd in place with compile-time `--gc-max-heap` in `rt_w1s_baked_max_heap`.
// local
// !caps: !fs
func xacPatchElfMaxHeapFd(fd int64, gcmhS string) XacResult[string] {
	hdr := fdPread(fd, 64, 0)
	if ((alLen(hdr) < 64) ||
		(!(alAt(hdr, 0) == 127)) ||
		(!(alAt(hdr, 1) == 69)) ||
		(!(alAt(hdr, 2) == 76)) ||
		(!(alAt(hdr, 3) == 70)) ||
		(!(alAt(hdr, 4) == 2))) {
		return alCons(nil, "cannot apply --gc-max-heap: output is not an ELF64 executable")
	} else {
		mach := xacElfU16(hdr, 18)
		isA64 := (mach == 183)
		phoff := xacElfU64Lo(hdr, 32)
		phent := xacElfU16(hdr, 54)
		phnum := xacElfU16(hdr, 56)
		if (((!(mach == 62)) && (!alTruthy(isA64))) || (phent < 56) || (phnum <= 0) || (phnum > 64)) {
			return alCons(nil, "cannot apply --gc-max-heap: unsupported ELF64 header layout")
		} else {
			ph := fdPread(fd, alWrap((phent * phnum)), phoff)
			rx := func() any { if (alLen(ph) < alWrap((phent * phnum))) { return nil }; return xacElfFindRxSpan(ph, 0, phnum, phent) }()
			if (rx == nil) {
				return alCons(nil, "cannot apply --gc-max-heap: missing executable PT_LOAD segment")
			} else {
				rxOff := alHead(rx)
				rxSz := func() any { if (alTail(rx) > 134217728) { return 134217728 }; return alTail(rx) }()
				seg := fdPread(fd, rxSz, rxOff)
				raw4k := xacClampElfMaxHeap4k(gcmhS, isA64)
				n1 := func() any { if alTruthy(isA64) { return bytesConcat([]any{bytesU32(3531604000), bytesU32(4071271072), bytesU32(4073302272), bytesU32(4074850912)}) }; return bytesConcat([]any{bytesByte(72), bytesByte(184), bytesU32(1431633921), bytesU32(173231432)}) }()
				n2 := func() any { if alTruthy(isA64) { return bytesConcat([]any{bytesU32(3531604032), bytesU32(4071271072), bytesU32(4073302272), bytesU32(4074850912)}) }; return bytesConcat([]any{bytesByte(72), bytesByte(184), bytesU32(1431633922), bytesU32(173231432)}) }()
				pos := xacElfFindMhLoop(
					seg,
					n1,
					n2,
					func() any { if alTruthy(isA64) { return 16 }; return 10 }(),
					func() any { if alTruthy(isA64) { return 44 }; return 36 }(),
					isA64,
					0,
					-1,
				)
				if (pos == -1) {
					return alCons(true, "")
				} else if (pos < 0) {
					return alCons(nil, "cannot apply --gc-max-heap: ambiguous rt_w1s_baked_max_heap site")
				} else if alTruthy(isA64) {
					i0 := (3531603968 | alWrap(alShl((raw4k & 65535), 5)))
					i1 := (4070572032 | alWrap(alShl((alShr(raw4k, 16) & 65535), 5)))
					w := fdPwrite(fd, bytesConcat([]any{bytesU32(i0), bytesU32(i1)}), alWrap((rxOff + pos)))
					if (w == 8) {
						return alCons(true, "")
					} else {
						return alCons(nil, "cannot apply --gc-max-heap: failed patching AArch64 cap")
					}
				} else {
					w := fdPwrite(fd, bytesU32(raw4k), alWrap((rxOff + alWrap((pos + 2)))))
					if (w == 4) {
						return alCons(true, "")
					} else {
						return alCons(nil, "cannot apply --gc-max-heap: failed patching x86-64 cap")
					}
				}
			}
		}
	}
}

// Propagate compile-time `--gc-max-heap` into a staged ELF64 executable without altering file permissions.
// !caps: (!fs !try)
func xacPatchElfMaxHeap(binPath string, gcmhS string) XacResult[string] {
	fd := fdOpen(binPath, 66, 0)
	if (fd < 0) {
		return alCons(nil, alCat("cannot open staged ELF for --gc-max-heap propagation: ", binPath))
	} else {
		tr := xaTry(
			func() XacResult[string] {
				return xacPatchElfMaxHeapFd(fd, gcmhS)
			},
		)
		_cl := fdClose(fd)
		if alEq(alAt(tr, 0), alSym("ok")) {
			return alAt(tr, 1)
		} else {
			return alCons(nil, alCat("failed applying --gc-max-heap to ELF64 output: ", alStr(alAt(tr, 1))))
		}
	}
}

// Invoke ELF compilation, verify the non-empty staged regular output file via lstat, and publish it with known byte size.
// !caps: (!io !fs !exec !try)
func xacBuildElfAs(opts XacOpts, compiler string, binPath string, bname string, t0 int64, emitOk bool) int64 {
	ex := xacRunElfCompile(
		func() any { if alTruthy(alGet(opts, "debug-info")) { return alPut(opts, "debug-spec", xacDebugSpec(opts, compiler)) }; return opts }(),
		compiler,
		binPath,
	)
	rc := nth(0, ex)
	out := nth(1, ex)
	err := nth(2, ex)
	if (!(rc == 0)) {
		return xacEmitBuildFail(opts, out, err, rc, "compiler failed", t0)
	} else {
		st := xacTryLstat(binPath)
		if ((st == nil) || alTruthy(nth(3, st)) || (!((nth(2, st) & 61440) == 32768)) || (nth(0, st) <= 0)) {
			if alTruthy(alGet(opts, "json")) {
				return xacEmitJsonErr("compile", xacPickErrMsg(out, err, "compiler produced no output"), 1, t0)
			} else {
				xacForwardIo(out, err)
				return xacErr("compiler produced no output")
			}
		} else {
			gcszS := alGet(opts, "gc-size")
			gcmhS := alGet(opts, "gc-max-heap")
			pr0 := func() any { if alTruthy(xacPosUintStr(gcszS)) { return xacPatchElfGcSize(binPath, gcszS) }; return alCons(true, "") }()
			pr := func() any { if (alTruthy(alHead(pr0)) && alTruthy(xacPosUintStr(gcmhS))) { return xacPatchElfMaxHeap(binPath, gcmhS) }; return pr0 }()
			if (alHead(pr) == nil) {
				return xacErrOpts(opts, "compile", alTail(pr), 1, t0)
			} else {
				return xacFinishBuildSized(opts, binPath, bname, err, t0, emitOk, nth(0, st))
			}
		}
	}
}

// Compile an Alien source or manifest to an x86-64 ELF64 binary under the `x86-64` backend label.
// !caps: (!io !fs !exec !try)
func xacBuildElf(opts XacOpts, compiler string, binPath string, t0 int64, emitOk bool) int64 {
	return xacBuildElfAs(opts, compiler, binPath, "x86-64", t0, emitOk)
}

// Check whether the requested build options are eligible for the warm AF_UNIX background compile daemon
// (x86-64-linux ELF, without --out-obj/--link-*, XAO, `--gc-size`, `--gc-max-heap`, or profiling).
func xacFastEligibleP(opts XacOpts) bool {
	return ((!(alGet(opts, "fast") == nil)) &&
		(!alTruthy(xacNonX64TargetP(opts))) &&
		(!alTruthy(xacObjModeP(opts))) &&
		(alGet(opts, "emit-air") == nil) &&
		(alGet(opts, "emit-air-l") == nil) &&
		(alGet(opts, "xao-cache") == nil) &&
		(alGet(opts, "gc-size") == nil) &&
		(alGet(opts, "gc-max-heap") == nil) &&
		(alGet(opts, "verify-ir") == nil) &&
		(alGet(opts, "opt-size") == nil) &&
		(!(alEqual(alGet(opts, "fp-contract"), "fast"))) &&
		(alGet(opts, "profile") == nil) &&
		(alGet(opts, "debug-info") == nil))
}

// Resolve the caller's physical working directory via getcwd(2) under xa-try, returning nil on failure.
// !caps: (!fs-ro !try)
func xacCurrentDir() any {
	r := xaTry(
		func() any {
			return sysGetcwd()
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && alTruthy(xacAbsPathP(alAt(r, 1)))) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Absolutize a relative path against the caller's working directory for daemon IPC requests.
func xacCallerPath(cwd any, path string) string {
	if alTruthy(xacAbsPathP(path)) {
		return path
	} else {
		return xacPathJoin(cwd, path)
	}
}

// Attempt a warm AF_UNIX compile-v2 RPC against a fingerprint-verified daemon, returning nil to fall back to cold compile.
// Requests carry the explicit `--no-typecheck` slot (14 elements) and shake unless `--no-shake`, mirroring the cold
// `xa-compile-air-m4b-*` entries.
// !caps: (!fs !exec !try)
func xacTryBuildFast(opts XacOpts, compiler string, binPath string) bool {
	man := alGet(opts, "manifest")
	src := alOr(man, func() any { return alGet(opts, "file") })
	cwd := xacCurrentDir()
	caps := alMapGetOr(opts, "caps", "all")
	trace := alGet(opts, "trace")
	if ((cwd == nil) ||
		alTruthy(xacHasBadCtrlP(src)) ||
		alTruthy(xacHasBadCtrlP(cwd)) ||
		alTruthy(xacHasBadCtrlP(binPath)) ||
		alTruthy(xacHasBadCtrlP(caps)) ||
		alTruthy(xacHasBadCtrlP(trace))) {
		return nil
	} else {
		endpoint := xacDaemonClientEndpoint(opts, compiler)
		if (alHead(endpoint) == nil) {
			return nil
		} else {
			sock := alHead(alTail(endpoint))
			fingerprint := alTail(alTail(endpoint))
			if (!(alTruthy(xacDaemonMatchesP(sock, fingerprint)))) {
				return nil
			} else {
				noTcPart := func() any {
					if alTruthy(alGet(opts, "no-typecheck")) {
						return " t"
					} else if alTruthy(alGet(opts, "strict-types")) {
						return " strict"
					} else {
						return " nil"
					}
				}()
				shk := (alGet(opts, "no-shake") == nil)
				req := bytesConcat(
					[]any{
						"(compile-v2 ",
						xacLispStr(xacCallerPath(cwd, src)),
						" ",
						xacLispStr(xacCallerPath(cwd, binPath)),
						" ",
						xacLispStr(caps),
						" ",
						func() any { if alTruthy(shk) { return "t" }; return "nil" }(),
						" t ",
						func() any { if alTruthy(alGet(opts, "o2")) { return "t" }; return "nil" }(),
						" ",
						func() any { if alTruthy(alGet(opts, "check-contracts")) { return "t" }; return "nil" }(),
						" ",
						func() any { if alTruthy(trace) { return xacLispStr(trace) }; return "nil" }(),
						" ",
						func() any { if alTruthy(man) { return "t" }; return "nil" }(),
						" nil ",
						xacLispStr(fingerprint),
						" ",
						xacLispStr(cwd),
						noTcPart,
						")",
					},
				)
				res := xacUxRpc(sock, req, "30s", "30000")
				return (alTruthy(alHead(res)) &&
					alTruthy(xacStartsWithP(alTail(res), "OK ")) &&
					alTruthy(xacRegularFileP(binPath)))
			}
		}
	}
}

// Locate an external host tool (qemu) in standard system bin dirs or an owner-, mode- and ancestor-verified
// ~/.local/bin (`xac-sh-trust-fns`); the bare name when neither has it.
// !caps: !exec
func xacResolveExtBin(name string) string {
	shCmd := alCat(xacShTrustFns(), "; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; for d in /usr/bin /bin /usr/local/bin; do p=\"$d/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; exit 0; fi; done; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\" && chk_hit \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac")
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", name}, "")
	p := func() any { if (alHead(ex) == 0) { return alHead(alTail(ex)) }; return "" }()
	if (alLen(p) > 0) {
		return p
	} else {
		return name
	}
}

// Execute the built binary's --run/--call entrypoint (or direct standalone execution for --acr without --bin),
// applying optional ALIEN_ACR_WORKERS and qemu-aarch64 emulation, and cleaning up temporary executables afterward.
// !caps: (!io !fs !exec !try)
func xacRunBuilt(opts XacOpts, binPath string, tmpBin bool, usedBackend string, t0 int64) int64 {
	runFn := alGet(opts, "run")
	acrAutoRun := alAnd(
		alGet(opts, "acr"),
		func() any {
			return alAnd(tmpBin, func() any { return (runFn == nil) })
		},
	)
	if ((runFn == nil) && (!alTruthy(acrAutoRun))) {
		if alTruthy(tmpBin) {
			xacSafeUnlink(binPath)
		}
		return 0
	} else {
		needQemu := alAnd(
			alGet(opts, "acr"),
			func() any {
				return alAnd(xacA64TargetP(opts), func() any { return (!alTruthy(xacJitHostA64P())) })
			},
		)
		qbin := func() any { if alTruthy(needQemu) { return xacJitFindQemu() }; return nil }()
		if (alTruthy(needQemu) && (qbin == nil)) {
			if alTruthy(tmpBin) {
				xacSafeUnlink(binPath)
			}
			return xacErrOpts(
				opts,
				"run",
				"--acr --target aarch64-linux execution requires qemu-aarch64 (not found)",
				1,
				t0,
			)
		} else {
			exePath := func() any { if alTruthy(needQemu) { return xacJitAbsComp(binPath) }; return xacExplicitPath(binPath) }()
			baseCmd := func() any { if (runFn == nil) { return []any{exePath} }; return []any{exePath, "--call", runFn} }()
			cmd0 := xacAppendRunFlags(baseCmd, opts)
			cmd1 := func() any { if alTruthy(needQemu) { return alCons(qbin, cmd0) }; return cmd0 }()
			acrW := alGet(opts, "acr-workers")
			cmd := func() any { if (!(acrW == nil)) { return alCons("/bin/sh", alCons("-c", alCons("ALIEN_ACR_WORKERS=\"$1\"; shift; export ALIEN_ACR_WORKERS; exec \"$@\"", alCons("alien-acr", alCons(acrW, cmd1))))) }; return cmd1 }()
			ex := sysExec(cmd, "")
			rc := nth(0, ex)
			out := nth(1, ex)
			err := nth(2, ex)
			nrc := xacNormRc(rc)
			if alTruthy(alGet(opts, "json")) {
				if (rc == 0) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"run\",\"bin\":",
								xacJsonStr(func() any { if alTruthy(tmpBin) { return "" }; return binPath }()),
								",\"backend\":",
								xacJsonStr(usedBackend),
								",\"stdout\":",
								xacJsonStr(out),
								",\"stderr\":",
								xacJsonStr(err),
								",\"rc\":0,\"ms\":",
								xacFormatMs((sysTimeNs() - t0)),
								"}",
							},
						),
					)
				} else {
					xacEmitJsonErr("run", xacPickErrMsg(out, err, "program exited with non-zero status"), nrc, t0)
				}
			} else {
				xacForwardIo(out, err)
			}
			if alTruthy(tmpBin) {
				xacSafeUnlink(binPath)
			}
			return nrc
		}
	}
}

// Check whether --acr builds an object: Apple Mach-O, Android ELF64, or an x86-64-linux / aarch64-linux ELF64 object.
func xacAcrObjTargetP(opts XacOpts) bool {
	return (alTruthy(xacAppleTargetP(opts)) ||
		alTruthy(xacAndroidTargetP(opts)) ||
		((alTruthy(xacEffectiveLibP(opts)) || alTruthy(xacObjModeP(opts))) &&
			(alEqual(xacTargetName(opts), "x86-64-linux") || alTruthy(xacA64TargetP(opts)))))
}

// Object format named in --acr object diagnostics ("a Mach-O" on Apple, "an ELF64" on Android).
func xacAcrObjKind(opts XacOpts) string {
	if alTruthy(xacAppleTargetP(opts)) {
		return "a Mach-O"
	} else {
		return "an ELF64"
	}
}

// Compiler argv for an Apple or Android --acr object: the AArch64 ACR object compiler (Mach-O with the kqueue reactor on
// Apple, ELF64 with the Linux epoll reactor and Bionic pthreads on aarch64-linux-android) or the tc-r15 x86-64 ACR
// object compiler (x86-64-linux-android). iOS targets always build a library, like the stock object path.
func xacAppleAcrObjArgv(opts XacOpts, compiler string, objPath string) XacStrlist {
	entry := func() any {
		if (alEqual(xacTargetName(opts), "x86-64-linux-android") ||
			alEqual(xacTargetName(opts), "x86-64-linux")) {
			return "xa-acr-compile-x64-obj-cli"
		} else {
			return "xa-acr-compile-a64-obj-cli"
		}
	}()
	rBase := reverse([]any{compiler, "--call", entry})
	rTc := xacPushOptFlag(rBase, "--strict-types", alGet(opts, "strict-types"))
	r0 := append([]any{objPath, "--out-obj", xacTargetName(opts), "--target", "--"}, rTc)
	r1 := xacPushOptFlag(r0, "--lib", xacEffectiveLibP(opts))
	r1f := xacPushOptFlag(r1, "--freestanding", alGet(opts, "freestanding"))
	r2 := xacPushOptKv(r1f, "--lib-prefix", alGet(opts, "lib-prefix"))
	r2a := xacPushOptKv(r2, "--gc-size", alGet(opts, "gc-size"))
	r2b := xacPushOptKv(r2a, "--emit-header", alGet(opts, "emit-header"))
	r2c := xacPushOptKv(r2b, "--emit-modulemap", alGet(opts, "emit-modulemap"))
	r2s := xacPushOptFlag(r2c, "--strict-c-abi", alGet(opts, "strict-c-abi"))
	lseF := func() any { if alTruthy(xacAnyA64TargetP(opts)) { return xacA64LseFlag(opts) }; return nil }()
	dpF := func() any { if alTruthy(xacAnyA64TargetP(opts)) { return xacA64DotprodFlag(opts) }; return nil }()
	r2d0 := func() any { if (!(lseF == nil)) { return alCons(lseF, r2s) }; return r2s }()
	r2d := func() any { if (!(dpF == nil)) { return alCons(dpF, r2d0) }; return r2d0 }()
	fpc := alGet(opts, "fp-contract")
	r2e := func() any { if (fpc == nil) { return r2d }; return alCons(alCat("--fp-contract=", fpc), r2d) }()
	r3 := alCons(xacOptFlag(opts), r2e)
	r4 := xacPushOptKv(r3, "--file", alGet(opts, "file"))
	return reverse(r4)
}

// Build deterministic compiler argv for --out-obj compilation (and --link-* temp object emission).
func xacObjCompileArgv(opts XacOpts, compiler string, objPath string) XacStrlist {
	if (alTruthy(alGet(opts, "acr")) && alTruthy(xacAcrObjTargetP(opts))) {
		return xacAppleAcrObjArgv(opts, compiler, objPath)
	} else {
		return xacStockObjCompileArgv(opts, compiler, objPath)
	}
}

// Build the stock-runtime compiler argv for --out-obj compilation.
func xacStockObjCompileArgv(opts XacOpts, compiler string, objPath string) XacStrlist {
	r0 := reverse(
		[]any{
			compiler,
			"--call",
			"xa-compile-air-obj-cli",
			"--",
			"--target",
			xacTargetName(opts),
			"--out-obj",
			objPath,
		},
	)
	r1 := xacPushOptFlag(r0, "--lib", xacEffectiveLibP(opts))
	r1f := xacPushOptFlag(r1, "--freestanding", alGet(opts, "freestanding"))
	r1t := xacPushOptKv(r1f, "--lib-tc", alGet(opts, "lib-tc"))
	r2 := xacPushOptKv(r1t, "--lib-prefix", alGet(opts, "lib-prefix"))
	r3a := xacPushOptKv(r2, "--emit-header", alGet(opts, "emit-header"))
	r3 := xacPushOptKv(r3a, "--emit-modulemap", alGet(opts, "emit-modulemap"))
	r4 := xacPushOptKv(r3, "--minos", alGet(opts, "minos"))
	r5 := xacPushOptKv(r4, "--sdk-version", alGet(opts, "sdk-version"))
	r5a := xacPushOptKv(r5, "--gc-size", alGet(opts, "gc-size"))
	r6 := alCons(xacOptFlag(opts), r5a)
	r7 := xacPushOptKv(r6, "--caps", alGet(opts, "caps"))
	r8 := func() any {
		if alTruthy(alGet(opts, "no-typecheck")) {
			return alCons("--no-typecheck", r7)
		} else if alTruthy(alGet(opts, "strict-types")) {
			return alCons("--strict-types", r7)
		} else {
			return r7
		}
	}()
	r9 := alCons(func() any { if alTruthy(alGet(opts, "no-shake")) { return "--no-shake" }; return "--shake" }(), r8)
	r10 := xacPushOptFlag(
		xacPushOptFlag(
			xacPushOptFlag(
				xacPushOptFlag(r9, "--strict-c-abi", alGet(opts, "strict-c-abi")),
				"--win64-leaf-tier2",
				alGet(opts, "win64-leaf-tier2"),
			),
			"--check-contracts",
			alGet(opts, "check-contracts"),
		),
		"--verify-ir",
		alGet(opts, "verify-ir"),
	)
	lseF := xacA64LseFlag(opts)
	dpF := xacA64DotprodFlag(opts)
	r10l := func() any { if (!(lseF == nil)) { return alCons(lseF, r10) }; return r10 }()
	r10a := xacPushWasmFlags(
		opts,
		func() any { if (!(dpF == nil)) { return alCons(dpF, r10l) }; return r10l }(),
	)
	fpc := alGet(opts, "fp-contract")
	r10b := func() any { if (fpc == nil) { return r10a }; return alCons(alCat("--fp-contract=", fpc), r10a) }()
	man := alGet(opts, "manifest")
	r10c := xacPushOptKv(
		xacPushOptKv(r10b, "--mod-cache", alGet(opts, "_mc-dir")),
		"--mod-cache-comp-fp",
		alGet(opts, "_mc-comp-fp"),
	)
	r11 := func() any { if (!(man == nil)) { return xacPushOptKv(r10c, "--aln-manifest", man) }; return xacPushOptKv(r10c, "--file", alGet(opts, "file")) }()
	return reverse(xacDebugObjFlags(alGet(opts, "debug-parts"), r11))
}

// Prefix each item in a reversed list with pfx in original CLI order (e.g. "-L" or "-l").
func xacPrefixLinkArgsLoop(items XacStrlist, pfx string, acc XacStrlist) XacStrlist {
	if (items == nil) {
		return acc
	} else {
		return xacPrefixLinkArgsLoop(alTail(items), pfx, alCons(alCat(pfx, alHead(items)), acc))
	}
}

// Locate a host linking tool (cc or ar) in vetted system/user directories, returning its path or nil.
// !caps: (!fs-ro !exec !try)
func xacFindHostBin(name string) any {
	return xacJitFindQemuOne(name)
}

// Return the Android NDK clang driver name for the selected target and --android-api (e.g. aarch64-linux-android26-clang).
func xacAndroidClangName(opts XacOpts) string {
	arch := func() any { if alEqual(alGet(opts, "target"), "x86-64-linux-android") { return "x86_64" }; return "aarch64" }()
	return alCat(arch, "-linux-android", xacAndroidApi(opts), "-clang")
}

// Probe one NDK root env var for toolchains/llvm/prebuilt/linux-x86_64/bin/<name>, returning a vetted path or nil.
// !caps: (!fs-ro !exec !try)
func xacNdkEnvProbe(var_ string, name string) any {
	root := xacGetenv(var_)
	if ((root == nil) || (alLen(root) == 0) || (!alTruthy(xacAbsPathP(root)))) {
		return nil
	} else {
		p := xacPathJoin(root, alCat("toolchains/llvm/prebuilt/linux-x86_64/bin/", name))
		if (alTruthy(xacRegularFileP(p)) && alTruthy(xacExecutableP(p))) {
			return p
		} else {
			return nil
		}
	}
}

// Locate the Android NDK clang driver via ANDROID_NDK_HOME/ANDROID_NDK_ROOT/ANDROID_NDK or vetted PATH dirs.
// !caps: (!fs-ro !exec !try)
func xacFindAndroidClang(opts XacOpts) any {
	name := xacAndroidClangName(opts)
	p1 := xacNdkEnvProbe("ANDROID_NDK_HOME", name)
	p2 := func() any { if (p1 == nil) { return xacNdkEnvProbe("ANDROID_NDK_ROOT", name) }; return p1 }()
	p3 := func() any { if (p2 == nil) { return xacNdkEnvProbe("ANDROID_NDK", name) }; return p2 }()
	if (p3 == nil) {
		return xacFindHostBin(name)
	} else {
		return p3
	}
}

// Locate a Windows COFF linker (lld-link preferred, then link.exe), returning its path or nil.
// !caps: (!fs-ro !exec !try)
func xacFindWinLinker() any {
	l1 := xacFindHostBin("lld-link")
	if (l1 == nil) {
		return xacFindHostBin("link.exe")
	} else {
		return l1
	}
}

// Return t when an archiver path names llvm-ar (so Apple archives get `--format=darwin` and a symbol table).
func xacLlvmArPathP(p string) bool {
	return (stringFind(p, "llvm-ar", 0) >= 0)
}

// Locate an archiver that writes a Darwin-format symbol table for Apple --link-staticlib: $LLVM_AR (absolute llvm-ar),
// llvm-ar in vetted dirs, else the host BSD ar only on a macOS host; nil when none qualifies (GNU ar cannot index Mach-O).
// !caps: (!fs-ro !exec !try)
func xacFindAppleAr() any {
	ev := xacGetenv("LLVM_AR")
	p1 := func() any {
		if (stringp(ev) &&
			alTruthy(xacAbsPathP(ev)) &&
			alTruthy(xacLlvmArPathP(ev)) &&
			alTruthy(xacRegularFileP(ev)) &&
			alTruthy(xacExecutableP(ev))) {
			return ev
		} else {
			return nil
		}
	}()
	p2 := func() any { if (p1 == nil) { return xacFindHostBin("llvm-ar") }; return p1 }()
	if ((p2 == nil) && alTruthy(xacHostDarwinP())) {
		return xacFindHostBin("ar")
	} else {
		return p2
	}
}

// Return the active link mode label (link-staticlib, link-shared, link-exe) or nil.
func xacLinkMode(opts XacOpts) any {
	if (!(alGet(opts, "link-staticlib") == nil)) {
		return "link-staticlib"
	} else if (!(alGet(opts, "link-shared") == nil)) {
		return "link-shared"
	} else if (!(alGet(opts, "link-exe") == nil)) {
		return "link-exe"
	} else {
		return nil
	}
}

// Shell-quote each argv entry in order for a copy-pasteable diagnostic command line.
func xacArgvQuoteLoop(argv XacStrlist, acc XacStrlist) XacStrlist {
	if (argv == nil) {
		return reverse(acc)
	} else {
		return xacArgvQuoteLoop(alTail(argv), alCons(xacShQuote(alHead(argv)), acc))
	}
}

// Render an argv list as a single shell-quoted command line for diagnostics.
func xacArgvToCmdline(argv XacStrlist) string {
	return stringJoin(xacArgvQuoteLoop(argv, nil), " ")
}

// Check that the host or cross linker/archiver required by --link-exe/--link-shared/--link-staticlib exists.
// Android needs the NDK clang driver and Windows needs lld-link/link.exe; missing tools fail with the exact command.
// !caps: (!fs-ro !exec !try)
func xacPreflightLinkTool(opts XacOpts) XacResult[any] {
	mode := xacLinkMode(opts)
	tgt := xacTargetName(opts)
	dest := alOr(
		alGet(opts, "link-exe"),
		func() any {
			return alOr(alGet(opts, "link-shared"), func() any { return alGet(opts, "link-staticlib") })
		},
	)
	if (mode == nil) {
		return alCons(true, nil)
	} else if (alEqual(mode, "link-staticlib") && alTruthy(xacAppleTargetP(opts))) {
		ar := xacFindAppleAr()
		if (ar == nil) {
			return alCons(nil, alCat("--link-staticlib for ", tgt, " requires llvm-ar (Darwin-format archive symbol table; GNU ar cannot index Mach-O):", " set LLVM_AR=/abs/path/llvm-ar or install llvm-ar on PATH; exact command: ", xacArgvToCmdline(xacBuildHostLinkArgv(opts, "llvm-ar", "<staged>/out.o", dest))))
		} else {
			return alCons(true, ar)
		}
	} else if alEqual(mode, "link-staticlib") {
		ar := xacFindHostBin("ar")
		if (ar == nil) {
			return alCons(nil, "--link-staticlib requires host archiver 'ar' (not found on PATH)")
		} else {
			return alCons(true, ar)
		}
	} else if alTruthy(xacAndroidTargetP(opts)) {
		name := xacAndroidClangName(opts)
		cl := xacFindAndroidClang(opts)
		if (cl == nil) {
			return alCons(nil, alCat("--", mode, " for ", tgt, " requires Android NDK clang '", name, "' (not found on PATH or under $ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin);", " exact command: ", xacArgvToCmdline(xacBuildHostLinkArgv(opts, name, "<staged>/out.o", dest))))
		} else {
			return alCons(true, cl)
		}
	} else if alTruthy(xacWindowsTargetP(opts)) {
		ln := xacFindWinLinker()
		if (ln == nil) {
			return alCons(nil, alCat("--", mode, " for ", tgt, " requires lld-link or link.exe (not found on PATH);", " exact command: ", xacArgvToCmdline(xacBuildHostLinkArgv(opts, "lld-link", "<staged>/out.obj", dest))))
		} else {
			return alCons(true, ln)
		}
	} else {
		cc := func() any { if alTruthy(xacAppleTargetP(opts)) { return xacFindAppleCc() }; return xacFindHostBin("cc") }()
		if (cc == nil) {
			return alCons(nil, alCat("--", mode, " requires host C compiler 'cc' (not found on PATH)"))
		} else {
			return alCons(true, cc)
		}
	}
}

// Host C driver for Apple links: $CC when it names a vetted absolute executable or a bare tool name found by
// `xac-find-host-bin` (as `cc` is), else `cc` (Apple clang on macOS; SDKROOT reaches it through the environment).
// local
// !caps: (!fs-ro !exec !try)
func xacFindAppleCc() any {
	ev := xacGetenv("CC")
	hit := func() any {
		if ((ev == nil) || (alLen(ev) == 0) || alTruthy(xacHasBadPathCtrlP(ev))) {
			return nil
		} else if alTruthy(xacAbsPathP(ev)) {
			if alTruthy(xacJitSafeExecP(ev)) {
				return ev
			} else {
				return nil
			}
		} else if (stringFind(ev, "/", 0) >= 0) {
			return nil
		} else {
			return xacFindHostBin(ev)
		}
	}()
	if (hit == nil) {
		return xacFindHostBin("cc")
	} else {
		return hit
	}
}

// Prefix each item in a reversed list with pfx and append sfx in original CLI order (Windows /libpath: and .lib).
func xacWrapLinkArgsLoop(items XacStrlist, pfx string, sfx string, acc XacStrlist) XacStrlist {
	if (items == nil) {
		return acc
	} else {
		return xacWrapLinkArgsLoop(alTail(items), pfx, sfx, alCons(alCat(pfx, alHead(items), sfx), acc))
	}
}

// Build Windows lld-link/link.exe argv for a DLL (/dll /noentry) or console EXE against the staged COFF object.
func xacBuildWinLinkArgv(opts XacOpts, tool string, objPath string, outPath string) XacStrlist {
	dirArgs := xacWrapLinkArgsLoop(alMapGetOr(opts, "link-dirs-rev", nil), "/libpath:", "", nil)
	libArgs := xacWrapLinkArgsLoop(alMapGetOr(opts, "link-libs-rev", nil), "", ".lib", nil)
	sysLibs := []any{"kernel32.lib", "ws2_32.lib", "bcrypt.lib"}
	head := func() any { if (!(alGet(opts, "link-shared") == nil)) { return []any{tool, "/nologo", "/dll", "/noentry", alCat("/out:", outPath), objPath} }; return []any{tool, "/nologo", "/subsystem:console", alCat("/out:", outPath), objPath} }()
	return append(
		head,
		dirArgs,
		libArgs,
		sysLibs,
		func() any { if (!(alGet(opts, "link-shared") == nil)) { return nil }; return []any{"libcmt.lib"} }(),
	)
}

// Build linker argv for --link-exe, --link-shared, or --link-staticlib against a staged object file
// (host cc on Linux/Apple, NDK clang on Android, lld-link/link.exe on Windows, ar for static archives).
func xacBuildHostLinkArgv(opts XacOpts, tool string, objPath string, outPath string) XacStrlist {
	dirArgs := xacPrefixLinkArgsLoop(alMapGetOr(opts, "link-dirs-rev", nil), "-L", nil)
	libArgs := xacPrefixLinkArgsLoop(alMapGetOr(opts, "link-libs-rev", nil), "-l", nil)
	apple := xacAppleTargetP(opts)
	android := xacAndroidTargetP(opts)
	if ((!(alGet(opts, "link-staticlib") == nil)) && alTruthy(apple) && alTruthy(xacLlvmArPathP(tool))) {
		return []any{tool, "rcsD", "--format=darwin", outPath, objPath}
	} else if (!(alGet(opts, "link-staticlib") == nil)) {
		return []any{tool, "rcs", outPath, objPath}
	} else if alTruthy(xacWindowsTargetP(opts)) {
		return xacBuildWinLinkArgv(opts, tool, objPath, outPath)
	} else if (!(alGet(opts, "link-shared") == nil)) {
		head := func() any {
			if alTruthy(apple) {
				return append([]any{tool, "-dynamiclib"}, xacDarwinLinkArchArgs(opts), []any{objPath})
			} else if alTruthy(android) {
				return append([]any{tool, "-shared", objPath}, xacAndroidSharedArgs(opts))
			} else {
				return append([]any{tool, "-shared", objPath, "-pthread"}, xacSonameArgs(opts))
			}
		}()
		return append(
			head,
			dirArgs,
			libArgs,
			func() any { if alTruthy(android) { return []any{"-llog", "-o", outPath} }; return []any{"-o", outPath} }(),
		)
	} else {
		head := func() any {
			if alTruthy(apple) {
				return append([]any{tool}, xacDarwinLinkArchArgs(opts), []any{objPath})
			} else if alTruthy(android) {
				return []any{tool, objPath}
			} else {
				return []any{tool, objPath, "-pthread"}
			}
		}()
		return append(
			head,
			dirArgs,
			libArgs,
			[]any{"-o", outPath},
			func() any { if alTruthy(xacDarwinTargetP(opts)) { return []any{"-lpthread", "-lm"} }; return nil }(),
		)
	}
}

// Return the final path component of a POSIX path (the whole path when it has no slash).
// local
func xacPathBasename(path string) string {
	return alSub(path, alWrap((xacLastSlash(path, alWrap((alLen(path) - 1))) + 1)), alLen(path))
}

// Return t when every byte from i on is in the portable DT_SONAME set [A-Za-z0-9._+-] (no '/', ',', blanks or controls).
// local
func xacSonameCharsOkP(s string, i int64) bool {
	if (i >= alLen(s)) {
		return true
	} else {
		c := alAt(s, i)
		if (((c >= 48) && (c <= 57)) ||
			((c >= 65) && (c <= 90)) ||
			((c >= 97) && (c <= 122)) ||
			(c == 46) ||
			(c == 95) ||
			(c == 43) ||
			(c == 45)) {
			return xacSonameCharsOkP(s, alWrap((i + 1)))
		} else {
			panic("non-exhaustive")
		}
	}
}

// DT_SONAME of an ELF --link-shared output: --soname when given, else the --link-shared basename on Android
// (Bionic's loader and Gradle jniLibs resolve libraries by soname); nil when the link sets no soname.
func xacLinkSoname(opts XacOpts) any {
	explicit := alGet(opts, "soname")
	dest := alGet(opts, "link-shared")
	if (!(explicit == nil)) {
		return explicit
	} else if ((!(dest == nil)) && alTruthy(xacAndroidTargetP(opts))) {
		return xacPathBasename(dest)
	} else {
		return nil
	}
}

// Diagnostic for an unusable --soname (or derived Android soname), or nil: it needs an ELF --link-shared output
// and 1..255 portable bytes other than "." and "..".
func xacSonameErr(opts XacOpts) any {
	so := xacLinkSoname(opts)
	explicit := (!(alGet(opts, "soname") == nil))
	if (alTruthy(explicit) && (alGet(opts, "link-shared") == nil)) {
		return "--soname requires --link-shared"
	} else if (alTruthy(explicit) &&
		(alTruthy(xacAppleTargetP(opts)) ||
			alTruthy(xacWindowsTargetP(opts)) ||
			alTruthy(xacWasmTargetP(opts)))) {
		return "--soname applies only to ELF (Linux / Android) --link-shared outputs"
	} else if (so == nil) {
		return nil
	} else if ((alLen(so) == 0) ||
		(alLen(so) > 255) ||
		alEqual(so, ".") ||
		alEqual(so, "..") ||
		(!(alTruthy(xacSonameCharsOkP(so, 0))))) {
		return alCat("invalid ", func() any { if alTruthy(explicit) { return "--soname" }; return "Android soname derived from the --link-shared file name" }(), " value: '", so, "' (expected 1..255 bytes of [A-Za-z0-9._+-]", func() any { if alTruthy(explicit) { return ")" }; return "; pass --soname <name>)" }())
	} else {
		return nil
	}
}

// `-Xlinker -soname -Xlinker <name>` (the -Wl, form would split a name on commas), or nil without a soname.
// local
func xacSonameArgs(opts XacOpts) XacStrlist {
	so := xacLinkSoname(opts)
	if (so == nil) {
		return nil
	} else {
		return []any{"-Xlinker", "-soname", "-Xlinker", so}
	}
}

// Android .so hardening flags: DT_SONAME, a non-executable PT_GNU_STACK and a hard link error on any text
// relocation (DF_TEXTREL), which Android 6.0+ refuses to load for 64-bit libraries.
// local
func xacAndroidSharedArgs(opts XacOpts) XacStrlist {
	return append(xacSonameArgs(opts), []any{"-Wl,-z,noexecstack", "-Wl,-z,text"})
}

// clang driver flags pinning a macOS link to arm64 and to the object's LC_BUILD_VERSION minos (--minos, else 14.0), so
// ld64 never warns that the object targets a newer macOS than the link; iOS links keep the toolchain defaults.
// local
func xacDarwinLinkArchArgs(opts XacOpts) XacStrlist {
	if alTruthy(xacDarwinTargetP(opts)) {
		return []any{"-arch", "arm64", alCat("-mmacosx-version-min=", alMapGetOr(opts, "minos", "14.0"))}
	} else {
		panic("non-exhaustive")
	}
}

// Return the staged object filename matching the target's object format (out.o, out.obj, or out.wasm).
func xacStagedObjName(opts XacOpts) string {
	if alTruthy(xacWindowsTargetP(opts)) {
		return "out.obj"
	} else if alTruthy(xacWasmTargetP(opts)) {
		return "out.wasm"
	} else {
		return "out.o"
	}
}

// Print the exact Android NDK / Windows cross-link command line to stderr before running it (skipped under --json).
// !caps: (!io !fs)
func xacEchoCrossLinkCmd(opts XacOpts, argv XacStrlist) any {
	if ((alGet(opts, "json") == nil) &&
		(alGet(opts, "link-staticlib") == nil) &&
		(alTruthy(xacAndroidTargetP(opts)) || alTruthy(xacWindowsTargetP(opts)))) {
		return xacWriteStderr(alCat("xa_cli: link: ", xacArgvToCmdline(argv), "\n"))
	} else {
		return nil
	}
}

// Compile to a staged .o file and either publish --out-obj or invoke host cc/ar for --link-exe/--link-shared/--link-staticlib.
// A native macOS `darwin-tmp-link` build links into a private temporary directory that is removed afterwards.
// !caps: (!io !fs !exec !try)
func xacDoCompileObj(opts XacOpts, compiler string, t0 int64) int64 {
	if alTruthy(alGet(opts, "darwin-tmp-link")) {
		return xacLetOkWith(
			e(xacErrOpts(opts, "compile", e, 1, t0)),
			dir(xacMktempDir("xa_cli_bin"))(),
			func() any {
				rc := xacDoCompileObjAt(alPut(opts, "link-exe", xacPathJoin(dir, "a.out")), compiler, t0)
				xacRmTempDir(dir)
				return rc
			}(),
		)
	} else {
		return xacDoCompileObjAt(opts, compiler, t0)
	}
}

// Host dsymutil tool for Apple `-g` links: `$DSYMUTIL` when vetted, else `dsymutil` on PATH.
// local
// !caps: (!fs-ro !exec !try)
func xacFindAppleDsymutil() any {
	ev := xacGetenv("DSYMUTIL")
	hit := func() any {
		if ((ev == nil) || (alLen(ev) == 0) || alTruthy(xacHasBadPathCtrlP(ev))) {
			return nil
		} else if alTruthy(xacAbsPathP(ev)) {
			if alTruthy(xacJitSafeExecP(ev)) {
				return ev
			} else {
				return nil
			}
		} else if (stringFind(ev, "/", 0) >= 0) {
			return nil
		} else {
			return xacFindHostBin(ev)
		}
	}()
	if (hit == nil) {
		return xacFindHostBin("dsymutil")
	} else {
		return hit
	}
}

// Preflight `dsymutil` when Apple `-g` linking needs `.dSYM` bundle generation before deleting the temp `.o`.
// local
// !caps: (!fs-ro !exec !try)
func xacPreflightAppleDsymutil(opts XacOpts) XacResult[any] {
	if (!alTruthy(xacAppleDebugLinkP(opts))) {
		return alCons(true, nil)
	} else {
		ds := xacFindAppleDsymutil()
		if (ds == nil) {
			return alCons(nil, alCat("-g with --", alOr(xacLinkMode(opts), func() any { return "link-exe" }), " on Apple targets requires 'dsymutil' to generate <out>.dSYM", " (not found on PATH; install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)"))
		} else {
			return alCons(true, ds)
		}
	}
}

// True when `path` exists as a symbolic link (via `lstat`, S_IFLNK = 0120000 = 40960).
// local
// !caps: (!fs-ro !try)
func xacAppleSymlinkP(path string) bool {
	lst := xacTryLstat(path)
	return ((!(lst == nil)) && ((nth(2, lst) & 61440) == 40960))
}

// Run `dsymutil` into private `tmp-dir` while `staged-obj` exists, guard leading-`-` paths and symlinks, and publish atomically.
// local
// !caps: (!io !fs !exec !try)
func xacFinishAppleDsym(opts XacOpts, dsymutil string, dest string, stagedObj string, tmpDir string, emitOk bool, willRun bool, tmpLink bool, bname string, lerr string, t0 int64) int64 {
	dsymOut := alCat(dest, ".dSYM")
	stagedDsym := xacPathJoin(tmpDir, "out.dSYM")
	destArg := func() any { if ((alLen(dest) > 0) && (alAt(dest, 0) == 45)) { return alCat("./", dest) }; return dest }()
	if alTruthy(xacAppleSymlinkP(dsymOut)) {
		xacSafeUnlink(stagedObj)
		xacRmTempDir(tmpDir)
		xacSafeUnlink(dest)
		return xacErrOpts(opts, "compile", alCat("refusing symlinked dSYM output: ", dsymOut), 1, t0)
	} else {
		dex := sysExec([]any{dsymutil, destArg, "-o", stagedDsym}, "")
		drc := nth(0, dex)
		dout := nth(1, dex)
		derr := nth(2, dex)
		xacSafeUnlink(stagedObj)
		if (!(drc == 0)) {
			xacRmTempDir(tmpDir)
			xacSafeUnlink(dest)
			return xacEmitBuildFail(opts, dout, derr, drc, "dsymutil failed", t0)
		} else if (xacTryStat(stagedDsym) == nil) {
			xacRmTempDir(tmpDir)
			xacSafeUnlink(dest)
			return xacErrOpts(opts, "compile", alCat("dsymutil did not produce expected bundle: ", dsymOut), 1, t0)
		} else if alTruthy(xacAppleSymlinkP(dsymOut)) {
			xacRmTempDir(tmpDir)
			xacSafeUnlink(dest)
			return xacErrOpts(opts, "compile", alCat("refusing symlinked dSYM output: ", dsymOut), 1, t0)
		} else {
			if (!(xacTryLstat(dsymOut) == nil)) {
				xacRmTempDir(dsymOut)
			}
			pubOk := sysRename(stagedDsym, dsymOut)
			xacRmTempDir(tmpDir)
			if (!alTruthy(pubOk)) {
				xacSafeUnlink(dest)
				return xacErrOpts(opts, "compile", alCat("could not publish dSYM bundle: ", dsymOut), 1, t0)
			} else {
				if alTruthy(emitOk) {
					xacEmitBuildOk(opts, dest, bname, lerr, t0)
				}
				if alTruthy(willRun) {
					return xacRunBuilt(opts, dest, tmpLink, bname, t0)
				} else {
					return 0
				}
			}
		}
	}
}

// `xac-do-compile-obj` for a resolved destination: a temporary macOS link runs only under --run or --acr (like the
// Linux temporary ELF), prints no build line, and its executable is unlinked after the run.
// local
// !caps: (!io !fs !exec !try)
func xacDoCompileObjAt(opts XacOpts, compiler string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "compile", e, 1, t0)),
		linkTool(xacPreflightLinkTool(opts))(dsymutilTool(xacPreflightAppleDsymutil(opts))),
		func() any {
			outObj := alGet(opts, "out-obj")
			linkExe := alGet(opts, "link-exe")
			linkShared := alGet(opts, "link-shared")
			linkStatic := alGet(opts, "link-staticlib")
			dest := alOr(
				outObj,
				func() any {
					return alOr(linkExe, func() any { return alOr(linkShared, func() any { return linkStatic }) })
				},
			)
			tmpLink := (!(alGet(opts, "darwin-tmp-link") == nil))
			willRun := alAnd(
				(!(linkExe == nil)),
				func() any {
					return alOr(
						(!(alGet(opts, "run") == nil)),
						func() any {
							return alAnd(tmpLink, func() any { return (!(alGet(opts, "acr") == nil)) })
						},
					)
				},
			)
			emitOk := func() any {
				if alTruthy(alGet(opts, "json")) {
					return (!alTruthy(willRun))
				} else if alTruthy(tmpLink) {
					return nil
				} else {
					return true
				}
			}()
			return xacLetOkWith(
				e(xacErrOpts(opts, "compile", e, 1, t0)),
				tmpDir(xacBuildStagingDir(dest))(),
				func() any {
					stagedObj := xacPathJoin(tmpDir, xacStagedObjName(opts))
					cmd := xacObjCompileArgv(
						func() any { if alTruthy(alGet(opts, "debug-info")) { return alPut(opts, "debug-parts", xacDebugParts(opts, compiler)) }; return opts }(),
						compiler,
						stagedObj,
					)
					ex := sysExec(cmd, "")
					rc := nth(0, ex)
					out := nth(1, ex)
					err := nth(2, ex)
					if (!(rc == 0)) {
						xacRmTempDir(tmpDir)
						return xacEmitBuildFail(opts, out, err, rc, "compiler failed", t0)
					} else if (!alTruthy(xacRegularFileP(stagedObj))) {
						xacRmTempDir(tmpDir)
						if alTruthy(alGet(opts, "json")) {
							return xacEmitJsonErr("compile", xacPickErrMsg(out, err, "compiler produced no object output"), 1, t0)
						} else {
							xacForwardIo(out, err)
							return xacErr("compiler produced no object output")
						}
					} else if (!(outObj == nil)) {
						pubOk := sysRename(stagedObj, outObj)
						xacRmTempDir(tmpDir)
						if (!alTruthy(pubOk)) {
							return xacErrOpts(opts, "compile", alCat("could not publish output: ", outObj), 1, t0)
						} else {
							if alTruthy(emitOk) {
								xacEmitBuildOk(opts, outObj, "obj", err, t0)
							}
							return 0
						}
					} else {
						stagedLink := xacPathJoin(tmpDir, "out_linked")
						lcmd := xacBuildHostLinkArgv(opts, linkTool, stagedObj, stagedLink)
						_echo := xacEchoCrossLinkCmd(opts, lcmd)
						lex := sysExec(lcmd, "")
						lrc := nth(0, lex)
						lout := nth(1, lex)
						lerr := nth(2, lex)
						bname := func() any {
							if (!(linkStatic == nil)) {
								return "link-staticlib"
							} else if (!(linkShared == nil)) {
								return "link-shared"
							} else {
								return "link-exe"
							}
						}()
						needDsym := (!(dsymutilTool == nil))
						if (!alTruthy(needDsym)) {
							xacSafeUnlink(stagedObj)
						}
						if (!(lrc == 0)) {
							if alTruthy(needDsym) {
								xacSafeUnlink(stagedObj)
							}
							xacRmTempDir(tmpDir)
							return xacEmitBuildFail(opts, lout, lerr, lrc, alCat(bname, " failed"), t0)
						} else if (!alTruthy(xacRegularFileP(stagedLink))) {
							if alTruthy(needDsym) {
								xacSafeUnlink(stagedObj)
							}
							xacRmTempDir(tmpDir)
							if alTruthy(alGet(opts, "json")) {
								return xacEmitJsonErr("compile", xacPickErrMsg(lout, lerr, alCat(bname, " produced no output")), 1, t0)
							} else {
								xacForwardIo(lout, lerr)
								return xacErr(alCat(bname, " produced no output"))
							}
						} else if (!(alTruthy(sysRename(stagedLink, dest)))) {
							if alTruthy(needDsym) {
								xacSafeUnlink(stagedObj)
							}
							xacRmTempDir(tmpDir)
							return xacErrOpts(opts, "compile", alCat("could not publish output: ", dest), 1, t0)
						} else if alTruthy(needDsym) {
							return xacFinishAppleDsym(
								opts,
								dsymutilTool,
								dest,
								stagedObj,
								tmpDir,
								emitOk,
								willRun,
								tmpLink,
								bname,
								lerr,
								t0,
							)
						} else {
							xacRmTempDir(tmpDir)
							if alTruthy(emitOk) {
								xacEmitBuildOk(opts, dest, bname, lerr, t0)
							}
							if alTruthy(willRun) {
								return xacRunBuilt(opts, dest, tmpLink, bname, t0)
							} else {
								return 0
							}
						}
					}
				}(),
			)
		}(),
	)
}

// Allocate staging for a build: returns (cons t (vec tmp-dir staged-file)) or (cons nil err).
// local
// !caps: (!fs !exec !try)
func xacAllocBuildStage(opts XacOpts, destination any, xaoDestination any) XacResult[any] {
	if alTruthy(xaoDestination) {
		return alCons(true, []any{nil, nil})
	} else if ((!(destination == nil)) &&
		(alGet(opts, "xao-cache") == nil) &&
		(!alTruthy(xacFastEligibleP(opts)))) {
		stageDir := xacDirname(destination)
		sf := xacAllocStagingFile(stageDir, "")
		if (pairp(sf) && alEq(alHead(sf), alSym("file"))) {
			return alCons(true, []any{nil, alTail(sf)})
		} else {
			dr := xacBuildStagingDir(destination)
			if alTruthy(alHead(dr)) {
				return alCons(true, []any{alTail(dr), nil})
			} else {
				return dr
			}
		}
	} else {
		dr := xacBuildStagingDir(destination)
		if alTruthy(alHead(dr)) {
			return alCons(true, []any{alTail(dr), nil})
		} else {
			return dr
		}
	}
}

// Stage and execute the selected build (freestanding, object/link, ACR, XAO, AArch64, fast daemon, or cold x86-64) and optionally run it.
// !caps: (!io !fs !net !exec !try)
func xacDoCompileWith(opts XacOpts, compiler string, selfDir string, t0 int64) int64 {
	if alTruthy(xacFreestandingTargetP(opts)) {
		return xacDispatchFreestanding(opts, selfDir, t0)
	} else if alTruthy(xacObjModeP(opts)) {
		return xacDoCompileObj(opts, compiler, t0)
	} else {
		destination := alGet(opts, "bin")
		xaoDestination := alAnd(alGet(opts, "xao-cache"), func() any { return destination })
		return xacLetOkWith(
			e(xacErrOpts(opts, "compile", e, 1, t0)),
			(stage(xacAllocBuildStage(opts, destination, xaoDestination)))(),
			func() any {
				tmpDir := alAt(stage, 0)
				stagedFile := alAt(stage, 1)
				staged := alOr(
					xaoDestination,
					func() any {
						return alOr(stagedFile, func() any { return xacPathJoin(tmpDir, "out_bin") })
					},
				)
				fastStaged := func() any { if alTruthy(tmpDir) { return xacPathJoin(tmpDir, "out_fast") }; return nil }()
				willRun := alOr(
					(!(alGet(opts, "run") == nil)),
					func() any {
						return alAnd(alGet(opts, "acr"), func() any { return (destination == nil) })
					},
				)
				emitOk := func() any {
					if alTruthy(alGet(opts, "check-only")) {
						return nil
					} else if alTruthy(alGet(opts, "json")) {
						return (!alTruthy(willRun))
					} else if (alTruthy(alGet(opts, "acr")) && (destination == nil)) {
						return nil
					} else {
						return true
					}
				}()
				res := func() any {
					if alTruthy(alGet(opts, "xao-cache")) {
						return alCons(xacBuildXao(opts, compiler, selfDir, staged, t0, emitOk), "xao")
					} else if (alTruthy(alGet(opts, "acr")) && (alGet(opts, "acr-fastpath") == nil)) {
						bname := func() any { if alTruthy(xacA64TargetP(opts)) { return "acr-a64" }; return "acr" }()
						return alCons(xacBuildElfAs(opts, compiler, staged, bname, t0, emitOk), bname)
					} else if alTruthy(xacA64TargetP(opts)) {
						return alCons(xacBuildElfAs(opts, compiler, staged, "aarch64", t0, emitOk), "aarch64")
					} else if (alTruthy(xacFastEligibleP(opts)) && alTruthy(xacTryBuildFast(opts, compiler, fastStaged))) {
						return alCons(xacFinishBuild(opts, fastStaged, "daemon", "", t0, emitOk), "daemon")
					} else {
						return alCons(xacBuildElf(opts, compiler, staged, t0, emitOk), "x86-64")
					}
				}()
				brc := alHead(res)
				usedBackend := alTail(res)
				if (brc == -2) {
					xfiles := alGet(opts, "xao-files")
					multiX := (pairp(xfiles) && pairp(alTail(xfiles)))
					fbFile := func() any { if (pairp(xfiles) && (!alTruthy(multiX))) { return alHead(xfiles) }; return alGet(opts, "file") }()
					fbOpts := alPut(alDel(alDel(alDel(alDel(opts, "xao-cache"), "auto-xao"), "xao-files"), "xao-nan-fallback"), "file", fbFile)
					if (!(tmpDir == nil)) {
						xacRmTempDir(tmpDir)
					} else if (!(stagedFile == nil)) {
						_ = xaTry(
							func() any {
								return sysUnlink(stagedFile)
							},
						)
						_ = nil
					} else {
						_ = nil
					}
					if alTruthy(multiX) {
						return xacDoCompileFile(fbOpts, fbFile, compiler, selfDir, t0)
					} else {
						return xacDoCompileWith(fbOpts, compiler, selfDir, t0)
					}
				} else {
					runPath := alOr(
						destination,
						func() any {
							return func() any { if alEqual(usedBackend, "daemon") { return fastStaged }; return staged }()
						},
					)
					rc := func() any { if (brc == 0) { return xacRunBuilt(opts, runPath, (destination == nil), usedBackend, t0) }; return brc }()
					if (!(tmpDir == nil)) {
						xacRmTempDir(tmpDir)
					} else if ((!(stagedFile == nil)) && (!(brc == 0))) {
						_ = xaTry(
							func() any {
								return sysUnlink(stagedFile)
							},
						)
						_ = nil
					} else {
						_ = nil
					}
					if ((rc == 0) && alTruthy(alGet(opts, "check-only"))) {
						return xacEmitCheckOk(opts, t0)
					} else {
						return rc
					}
				}
			}(),
		)
	}
}

// Report a successful --check-only compile (every front-end and back-end check passed; no artifact kept).
// local
// !caps: !io
func xacEmitCheckOk(opts XacOpts, t0 int64) int64 {
	src := alOr(
		alGet(opts, "orig-file"),
		func() any {
			return alOr(
				alGet(opts, "file"),
				func() any {
					return alOr(alGet(opts, "manifest"), func() any { return "" })
				},
			)
		},
	)
	ms := xacFormatMs((sysTimeNs() - t0))
	if alTruthy(alGet(opts, "json")) {
		print(alCat("{\"ok\":true,\"stage\":\"check\",\"file\":", xacJsonStr(src), ",\"ms\":", ms, "}"))
	} else {
		print(alCat("Checked ", src, " (no errors, no artifact) in ", ms, " ms"))
	}
	return 0
}

// Remove the temporary optimized source file and temp directory produced by alien-opt.
// !caps: (!fs !exec !try)
func xacCleanupOptPair(optPair any) any {
	if (!(optPair == nil)) {
		xacSafeUnlink(alTail(optPair))
		return xacRmTempDir(alHead(optPair))
	} else {
		return nil
	}
}

// Run the proof-carrying E-Graph optimizer (alien-opt) into a private temp file before compilation or extraction.
// !caps: (!io !fs !exec !try)
func xacRunEgraphOpt(opts XacOpts, selfDir string, srcPath string) XacResult[any] {
	return xacLetOk(
		(optBin(xacResolveOptBin(opts, selfDir)))(tmpDir(xacMktempDir("xa_cli_opt"))),
		func() any {
			tmpOpt := xacPathJoin(tmpDir, "opt.aln")
			lawsP := alGet(opts, "opt-laws")
			wantStats := alGet(opts, "opt-stats")
			r0 := reverse([]any{optBin, "--file", srcPath, "--out", tmpOpt})
			r1 := func() any { if (wantStats == nil) { return r0 }; return xacPushOptFlag(r0, "--stats", true) }()
			r2 := func() any { if (lawsP == nil) { return r1 }; return xacPushOptKv(r1, "--laws", lawsP) }()
			cmd := reverse(r2)
			ex := sysExec(cmd, "")
			rc := nth(0, ex)
			out := nth(1, ex)
			err := nth(2, ex)
			if (!(rc == 0)) {
				xacRmTempDir(tmpDir)
				if (alGet(opts, "json") == nil) {
					xacForwardIo(out, err)
				}
				return alCons(nil, func() any { if alTruthy(alGet(opts, "json")) { return xacPickErrMsg(out, err, "alien-opt failed") }; return "alien-opt failed" }())
			} else {
				if (alGet(opts, "json") == nil) {
					if alTruthy(wantStats) {
						xacWriteStdout(out)
					}
					xacWriteStderr(err)
				}
				return alCons(true, alCons(tmpDir, tmpOpt))
			}
		}(),
	)
}

// Invoke alien-lean on a prepared source file with optional --out, --module, and --stats flags.
// !caps: (!io !fs !exec !try)
func xacRunLeanOn(opts XacOpts, selfDir string, srcPath string, origPath string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "lean", e, 1, t0)),
		(leanBin(xacResolveLeanBin(opts, selfDir)))(),
		func() any {
			outP := alGet(opts, "lean-out")
			modP := alGet(opts, "lean-module")
			statsP := alGet(opts, "stats")
			r0 := reverse([]any{leanBin, "--file", srcPath})
			r1 := func() any { if (outP == nil) { return r0 }; return xacPushOptKv(r0, "--out", outP) }()
			r2 := func() any { if (modP == nil) { return r1 }; return xacPushOptKv(r1, "--module", modP) }()
			r3 := func() any { if (statsP == nil) { return r2 }; return xacPushOptFlag(r2, "--stats", true) }()
			cmd := reverse(r3)
			ex := sysExec(cmd, "")
			rc := nth(0, ex)
			out := nth(1, ex)
			err := nth(2, ex)
			nrc := xacNormRc(rc)
			if alTruthy(alGet(opts, "json")) {
				if (rc == 0) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"lean\",\"file\":",
								xacJsonStr(origPath),
								",\"stdout\":",
								xacJsonStr(out),
								",\"stderr\":",
								xacJsonStr(err),
								",\"rc\":0,\"ms\":",
								xacFormatMs((sysTimeNs() - t0)),
								"}",
							},
						),
					)
					return 0
				} else {
					return xacEmitJsonErr("lean", xacPickErrMsg(out, err, "alien-lean failed"), nrc, t0)
				}
			} else {
				xacForwardIo(out, err)
				return nrc
			}
		}(),
	)
}

// Handle --lean mode: bypass hosted bundling under --alien-s, or bundle imports, expand macros, opt, and extract to Lean 4.
// !caps: (!io !fs !exec !try)
func xacDoLean(opts XacOpts, selfDir string, t0 int64) int64 {
	fileP := alGet(opts, "file")
	if alTruthy(alGet(opts, "alien-s")) {
		return xacDoLeanAlienS(opts, selfDir, t0)
	} else if alTruthy(alGet(opts, "no-typecheck")) {
		return xacErrOpts(
			opts,
			"lean",
			"--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)",
			1,
			t0,
		)
	} else if alTruthy(xacNonX64TargetP(opts)) {
		return xacErrOpts(
			opts,
			"lean",
			alCat("--lean does not support --target ", alGet(opts, "target")),
			1,
			t0,
		)
	} else if (fileP == nil) {
		return xacErrOpts(opts, "lean", "--lean requires --file <path>", 1, t0)
	} else if (!alTruthy(xacRegularFileP(fileP))) {
		return xacErrOpts(opts, "lean", alCat("input file not found: ", fileP), 1, t0)
	} else if (!(xacValidateExpandOut(opts, alGet(opts, "lean-out"), "") == nil)) {
		return xacErrOpts(opts, "lean", xacValidateExpandOut(opts, alGet(opts, "lean-out"), ""), 1, t0)
	} else {
		return xacLetTagged(
			e(xacErrOpts(opts, "lean", e, 1, t0)),
			alSym("bundled"),
			workPath0,
			bpair,
			xacPrepareBundledFile(opts, fileP, selfDir),
			xacLetTagged(
				e(
					func() any {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, "lean", e, 1, t0)
					}(),
				),
				alSym("expanded"),
				workPath,
				mpair,
				xacMaybeExpandMacros(opts, selfDir, workPath0, bpair),
				func() any {
					if alTruthy(alGet(opts, "opt")) {
						return xacLetOkWith(
							e(
								func() any {
									xacCleanupMac(mpair)
									xacCleanupBundle(bpair)
									return xacErrOpts(opts, "opt", e, 1, t0)
								}(),
							),
							(optPair(xacRunEgraphOpt(opts, selfDir, workPath)))(),
							func() any {
								rc := xacRunLeanOn(opts, selfDir, alTail(optPair), fileP, t0)
								xacCleanupOptPair(optPair)
								xacCleanupMac(mpair)
								xacCleanupBundle(bpair)
								return rc
							}(),
						)
					} else {
						rc := xacRunLeanOn(opts, selfDir, workPath, fileP, t0)
						xacCleanupMac(mpair)
						xacCleanupBundle(bpair)
						return rc
					}
				}(),
			),
		)
	}
}

// Invoke alien-render on a prepared source file to translate Alien into py, js, ts, rust, go, erl, cpp, or compact syntax.
// !caps: (!io !fs !exec !try)
func xacRunRenderOn(opts XacOpts, selfDir string, srcPath string, origPath string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "render", e, 1, t0)),
		(renderBin(xacResolveRenderBin(opts, selfDir)))(),
		func() any {
			langP := alGet(opts, "render")
			outP := alGet(opts, "lean-out")
			annP := alGet(opts, "annotate")
			statsP := alGet(opts, "stats")
			r0 := reverse([]any{renderBin, "--file", srcPath, "--lang", langP})
			r1 := func() any { if (outP == nil) { return r0 }; return xacPushOptKv(r0, "--out", outP) }()
			r2 := func() any { if (annP == nil) { return r1 }; return xacPushOptFlag(r1, "--annotate", true) }()
			r3 := func() any { if (statsP == nil) { return r2 }; return xacPushOptFlag(r2, "--stats", true) }()
			cmd := reverse(r3)
			ex := sysExec(cmd, "")
			rc := nth(0, ex)
			out := nth(1, ex)
			err := nth(2, ex)
			nrc := xacNormRc(rc)
			if alTruthy(alGet(opts, "json")) {
				if (rc == 0) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"render\",\"file\":",
								xacJsonStr(origPath),
								",\"lang\":",
								xacJsonStr(langP),
								",\"stdout\":",
								xacJsonStr(out),
								",\"stderr\":",
								xacJsonStr(err),
								",\"rc\":0,\"ms\":",
								xacFormatMs((sysTimeNs() - t0)),
								"}",
							},
						),
					)
					return 0
				} else {
					return xacEmitJsonErr("render", xacPickErrMsg(out, err, "alien-render failed"), nrc, t0)
				}
			} else {
				xacForwardIo(out, err)
				return nrc
			}
		}(),
	)
}

// Handle --render mode: bundle imports, expand macros, optionally run alien-opt, and render to the target syntax.
// !caps: (!io !fs !exec !try)
func xacDoRender(opts XacOpts, selfDir string, t0 int64) int64 {
	fileP := alGet(opts, "file")
	if alTruthy(xacNonX64TargetP(opts)) {
		return xacErrOpts(
			opts,
			"render",
			alCat("--render does not support --target ", alGet(opts, "target")),
			1,
			t0,
		)
	} else if (fileP == nil) {
		return xacErrOpts(opts, "render", "--render requires --file <path>", 1, t0)
	} else if (!alTruthy(xacRegularFileP(fileP))) {
		return xacErrOpts(opts, "render", alCat("input file not found: ", fileP), 1, t0)
	} else if (!(xacValidateExpandOut(opts, alGet(opts, "lean-out"), "") == nil)) {
		return xacErrOpts(opts, "render", xacValidateExpandOut(opts, alGet(opts, "lean-out"), ""), 1, t0)
	} else {
		return xacLetTagged(
			e(xacErrOpts(opts, "render", e, 1, t0)),
			alSym("bundled"),
			workPath0,
			bpair,
			xacPrepareBundledFile(opts, fileP, selfDir),
			xacLetTagged(
				e(
					func() any {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, "render", e, 1, t0)
					}(),
				),
				alSym("expanded"),
				workPath,
				mpair,
				xacMaybeExpandMacros(opts, selfDir, workPath0, bpair),
				func() any {
					if alTruthy(alGet(opts, "opt")) {
						return xacLetOkWith(
							e(
								func() any {
									xacCleanupMac(mpair)
									xacCleanupBundle(bpair)
									return xacErrOpts(opts, "opt", e, 1, t0)
								}(),
							),
							(optPair(xacRunEgraphOpt(opts, selfDir, workPath)))(),
							func() any {
								rc := xacRunRenderOn(opts, selfDir, alTail(optPair), fileP, t0)
								xacCleanupOptPair(optPair)
								xacCleanupMac(mpair)
								xacCleanupBundle(bpair)
								return rc
							}(),
						)
					} else {
						rc := xacRunRenderOn(opts, selfDir, workPath, fileP, t0)
						xacCleanupMac(mpair)
						xacCleanupBundle(bpair)
						return rc
					}
				}(),
			),
		)
	}
}

// Return true if a path is a symlink or not a regular file via sys-lstat (guards --fmt-in-place without forking).
// !caps: (!fs-ro !try)
func xacPathNotRegularP(path any) bool {
	return ((path == nil) ||
		(alLen(path) == 0) ||
		alTruthy(xacHasBadCtrlP(path)) ||
		(!alTruthy(xacLstatRegularP(path))))
}

// Tail-recursively replace every occurrence of needle in text with repl.
func xacReplaceAllLoop(text string, needle string, repl string, pos int64, acc XacStrlist) string {
	hit := stringFind(text, needle, pos)
	if (hit < 0) {
		return bytesConcat(reverse(alCons(alSub(text, pos, alLen(text)), acc)))
	} else {
		return xacReplaceAllLoop(
			text,
			needle,
			repl,
			alWrap((hit + alLen(needle))),
			alCons(repl, alCons(alSub(text, pos, hit), acc)),
		)
	}
}

// Rewrite temporary snapshot paths back to the user's original filename in formatter diagnostics.
func xacReplaceAll(text string, needle string, repl string) string {
	if ((alLen(needle) == 0) || alEqual(needle, repl)) {
		return text
	} else {
		return xacReplaceAllLoop(text, needle, repl, 0, nil)
	}
}

// Handle --fmt / --fmt-in-place / --fmt-check: validate safety constraints and invoke alien-fmt with requested pass toggles.
// !caps: (!io !fs !exec !try)
func xacDoFmt(opts XacOpts, selfDir string, t0 int64) int64 {
	fileP := alGet(opts, "file")
	origP := xacOrigLabel(opts, "file")
	inPlace := alGet(opts, "fmt-in-place")
	checkOnly := alGet(opts, "fmt-check")
	if (fileP == nil) {
		return xacErrOpts(opts, "fmt", "--fmt requires --file <path>", 1, t0)
	} else if (alTruthy(inPlace) && alTruthy(checkOnly)) {
		return xacErrOpts(opts, "fmt", "--fmt-in-place and --fmt-check are mutually exclusive", 1, t0)
	} else if (alTruthy(inPlace) && (!(alGet(opts, "orig-file") == nil))) {
		return xacErrOpts(
			opts,
			"fmt",
			"--fmt-in-place requires a regular file path (not a pipe/fd stream)",
			1,
			t0,
		)
	} else if (alTruthy(inPlace) && alTruthy(xacPathNotRegularP(fileP))) {
		return xacErrOpts(
			opts,
			"fmt",
			alCat("--fmt-in-place refuses to overwrite symlink or non-regular file: ", origP),
			1,
			t0,
		)
	} else if (!alTruthy(xacRegularFileP(fileP))) {
		return xacErrOpts(opts, "fmt", alCat("input file not found: ", origP), 1, t0)
	} else {
		fres := xacResolveFmtBin(opts, selfDir)
		if (alHead(fres) == nil) {
			return xacErrOpts(opts, "fmt", alTail(fres), 1, t0)
		} else {
			fmtBin := alTail(fres)
			r0 := []any{fmtBin}
			r1 := func() any { if alTruthy(inPlace) { return alCons("-i", r0) }; return r0 }()
			r2 := func() any { if alTruthy(checkOnly) { return alCons("--check", r1) }; return r1 }()
			r3 := func() any { if alTruthy(alGet(opts, "no-letstar")) { return alCons("--no-letstar", r2) }; return r2 }()
			r4 := func() any { if alTruthy(alGet(opts, "no-thread")) { return alCons("--no-thread", r3) }; return r3 }()
			r5 := func() any { if alTruthy(alGet(opts, "no-cond")) { return alCons("--no-cond", r4) }; return r4 }()
			r6 := func() any { if alTruthy(alGet(opts, "no-and")) { return alCons("--no-and", r5) }; return r5 }()
			cmd := reverse(alCons(fileP, alCons("--", r6)))
			ex := sysExec(cmd, "")
			rc := nth(0, ex)
			out := xacReplaceAll(nth(1, ex), fileP, origP)
			err := xacReplaceAll(nth(2, ex), fileP, origP)
			nrc := xacNormRc(rc)
			if alTruthy(alGet(opts, "json")) {
				if (rc == 0) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"fmt\",\"file\":",
								xacJsonStr(origP),
								",\"in_place\":",
								func() any { if alTruthy(inPlace) { return "true" }; return "false" }(),
								",\"check\":",
								func() any { if alTruthy(checkOnly) { return "true" }; return "false" }(),
								",\"stdout\":",
								xacJsonStr(out),
								",\"stderr\":",
								xacJsonStr(err),
								",\"rc\":0,\"ms\":",
								xacFormatMs((sysTimeNs() - t0)),
								"}",
							},
						),
					)
					return 0
				} else {
					return xacEmitJsonErr("fmt", xacPickErrMsg(out, err, "alien-fmt failed"), nrc, t0)
				}
			} else {
				xacForwardIo(out, err)
				return nrc
			}
		}
	}
}

// Validate ownership/permissions along --xao-cache ancestors and atomically cache a SHA-256-keyed multi-file bundle; pgdecide/pgsafe stay byte-identical to the linker's self-contained xal-pgsafe-defs-script (Phase 22 runs them without the st prelude; no /usr/bin/getent, e.g. macOS, rejects).
// !caps: (!fs-ro !exec !try)
func xacEnsureBundleCached(xaoDir any, bundleSrc string) XacResult[string] {
	if ((xaoDir == nil) || (alLen(xaoDir) == 0) || alTruthy(xacHasBadPathCtrlP(xaoDir))) {
		return alCons(nil, "invalid --xao-cache path")
	} else {
		shit := xacPathSymlinkHit(xaoDir)
		if (!(shit == nil)) {
			return alCons(nil, alCat("Security error: refusing symlinked --xao-cache path: ", shit))
		} else {
			script := alCat("set -eu; PATH=/usr/bin:/bin; umask 077; ", xacShPortableFns(), "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; ", "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; ", "cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; ", "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; ", "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; ", "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ", "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$2; case $directory in /*) ;; *) exit 1;; esac; chk_pfx \"$directory\"; me=$(id -u); ", "pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; ", "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; ", "parent=$directory; while :; do ", "if [ -e \"$parent\" ]; then ", "owner=$(st %u -- \"$parent\"); [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; ", "mode=$(st %a -- \"$parent\"); ", "[ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pgsafe \"$parent\" \"$mode\"; fi; ", "[ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; ", "mkdir -p -- \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; _ua=$(st %u:%a -- \"$directory\"); { [ \"$_ua\" = \"$me:700\" ] || [ \"$_ua\" = \"$me:2700\" ]; }; ", "t=$(mktemp -- \"$directory/.bundle.XXXXXXXX\"); trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; ", "digest=$(sha256_ < \"$t\"); f=$directory/_bundle_${digest%% *}.aln; ", "if [ ! -L \"$f\" ] && [ -f \"$f\" ] && [ \"$(st %u:%a:%h -- \"$f\")\" = \"$me:600:1\" ] && cmp -s -- \"$t\" \"$f\"; then :; ", "else mv_t \"$t\" \"$f\"; fi; printf %s \"$f\"")
			phys := xacRealpathMissing(xaoDir)
			ex := func() any { if stringp(phys) { return sysExec([]any{"/bin/sh", "-c", script, "_", xaoDir, phys}, bundleSrc) }; return []any{1, "", ""} }()
			if (alHead(ex) == 0) {
				return alCons(true, alHead(alTail(ex)))
			} else {
				return alCons(nil, alCat("Cannot prepare source bundle in private XAO cache: ", xaoDir))
			}
		}
	}
}

