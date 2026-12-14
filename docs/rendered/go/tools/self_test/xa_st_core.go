// [Alien pure view (go) | 171 fns, 0 structs | 38 effectful]
// effects: sys-exec=9, io=2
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
		return n
	default:
		return 0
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
func alValues(xs ...any) []any { return xs }
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// Discovered pure test-assertion macros (via alien-fmt --discover-macros)
// Invoke a compiled binary's `--call` entrypoint and assert exact trimmed stdout.
// macro
func xatCallOk(bin any, fn any, exp any, msg any) any {
	return alQuasiquote(alList(alSym("xat-expect-ok-exact"), alList(alSym("list"), alUnquote(bin), "--call", alUnquote(fn)), alUnquote(exp), alUnquote(msg)))
}

// Invoke a command with two leading flags plus `--call` and assert exact trimmed stdout.
// macro
func xatCmdCallOk(bin any, arg1 any, arg2 any, fn any, exp any, msg any) any {
	return alQuasiquote(alList(alSym("xat-expect-ok-exact"), alList(alSym("list"), alUnquote(bin), alUnquote(arg1), alUnquote(arg2), "--call", alUnquote(fn)), alUnquote(exp), alUnquote(msg)))
}

// Expand a table of subprocess assertions into one eager `xat-first-err` chain: `(:ok argv toks label)`, `(:fail ...)`,
// `(:fail-out ...)` and `(:exact argv exp label)` rows splice into `(list ...)`, `(:lean ref row)` skips row without
// lean (logged under the row label), and any other form passes through unchanged.
// macro
func xatChecks(rows ...any) any {
	call := func(fn any, r any, toks any) any {
		return []any{fn, alCons(alSym("list"), nth(1, r)), toks, nth(3, r)}
	}
	toks := func(r any) any {
		if (nth(2, r) == nil) {
			return nil
		} else {
			return alCons(alSym("list"), nth(2, r))
		}
	}
	conv := func(r any) any {
		k := func() any { if pairp(r) { return alHead(r) }; return nil }()
		if alEq(k, alSym(":ok")) {
			return call(alSym("xat-expect-ok-tokens"), r, toks(r))
		} else if alEq(k, alSym(":fail")) {
			return call(alSym("xat-expect-fail-tokens"), r, toks(r))
		} else if alEq(k, alSym(":fail-out")) {
			return call(alSym("xat-expect-fail-stdout-tokens"), r, toks(r))
		} else if alEq(k, alSym(":exact")) {
			return call(alSym("xat-expect-ok-exact"), r, nth(2, r))
		} else {
			return r
		}
	}
	lean := func(r any) any {
		if (pairp(r) && alEq(alHead(r), alSym(":lean"))) {
			return []any{
				alSym("if"),
				[]any{alSym("xat-lean-skip"), nth(3, nth(2, r)), nth(1, r)},
				nil,
				conv(nth(2, r)),
			}
		} else {
			return conv(r)
		}
	}
	go_ := func(self any, xs any, acc any) any {
		if (xs == nil) {
			return reverse(acc)
		} else {
			return self(self, alTail(xs), alCons(lean(alHead(xs)), acc))
		}
	}
	return []any{alSym("xat-first-err"), alCons(alSym("list"), go_(go_, rows, nil))}
}

// Bind a `(values ok out ...)` check result and short-circuit to the `out` diagnostic unless `ok`, else evaluate body.
// macro
func xatBindOk(vars any, call any, body any) any {
	return alQuasiquote(alList(alSym("bind"), alUnquote(vars), alUnquote(call), alList(alSym("if"), alList(alSym("null"), alUnquote(alHead(vars))), alUnquote(alHead(alTail(vars))), alUnquote(body))))
}

// Bind a `(values err ...)` result and short-circuit to `err` when it is non-nil, else evaluate body.
// macro
func xatBindErr(vars any, call any, body any) any {
	return alQuasiquote(alList(alSym("bind"), alUnquote(vars), alUnquote(call), alList(alSym("if"), alList(alSym("not"), alList(alSym("null"), alUnquote(alHead(vars)))), alUnquote(alHead(vars)), alUnquote(body))))
}

// Print a phase `[PASS]` banner with the milliseconds elapsed since `t0` and return nil to end an error chain.
// !caps: !io
func xatPass(t0 any, name any, msg any) any {
	print(alCat("  [PASS] ", name, " (", alStr(xatMsSince(t0)), " ms): ", msg))
	return nil
}

// Write fixture text to a file under a scratch directory and return its path, so one binding names and populates it.
// !caps: !fs
func xatPutFile(dir any, name any, text any) any {
	p := xatPathJoin(dir, name)
	writeFile(p, text)
	return p
}

// Test whether a substring appears anywhere inside a target string.
func xatContains(hay any, needle any) any {
	return (stringFind(hay, needle, 0) >= 0)
}

// Test whether a string begins with a given prefix.
func xatStartswith(s any, pfx any) any {
	return stringEqAt(s, 0, pfx)
}

// Test whether a string ends with a given suffix.
func xatEndswith(s any, sfx any) any {
	ls := alLen(s)
	lf := alLen(sfx)
	if (ls < lf) {
		return nil
	} else {
		return stringEqAt(s, alWrap((ls - lf)), sfx)
	}
}

// Classify ASCII whitespace byte codes (space, tab, LF, CR).
func xatIsWsCc(cc any) any {
	return ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13))
}

// Scan backward past trailing LF/CR bytes to normalize subprocess output.
func xatRstripNlLoop(s any, end any) any {
	if (end <= 0) {
		return ""
	} else {
		cc := alAt(s, alWrap((end - 1)))
		if ((cc == 10) || (cc == 13)) {
			return xatRstripNlLoop(s, alWrap((end - 1)))
		} else {
			return alSub(s, 0, end)
		}
	}
}

// Strip trailing newline and carriage-return characters from command output.
func xatRstripNl(s any) any {
	return xatRstripNlLoop(s, alLen(s))
}

// Advance past leading ASCII whitespace to find the first non-blank byte offset.
func xatTrimLeft(s any, idx any, n any) any {
	if (idx >= n) {
		return n
	} else if alTruthy(xatIsWsCc(alAt(s, idx))) {
		return xatTrimLeft(s, alWrap((idx + 1)), n)
	} else {
		return idx
	}
}

// Retreat past trailing ASCII whitespace to find the end of trimmed text.
func xatTrimRight(s any, end any, lo any) any {
	if (end <= lo) {
		return lo
	} else if alTruthy(xatIsWsCc(alAt(s, alWrap((end - 1))))) {
		return xatTrimRight(s, alWrap((end - 1)), lo)
	} else {
		return end
	}
}

// Remove leading and trailing ASCII whitespace for exact output comparisons.
func xatTrim(s any) any {
	n := alLen(s)
	lo := xatTrimLeft(s, 0, n)
	hi := xatTrimRight(s, n, lo)
	if (lo >= hi) {
		return ""
	} else {
		return alSub(s, lo, hi)
	}
}

// Scan backward for the final `/` separator in a filesystem path.
func xatLastSlashLoop(s any, idx any) any {
	if (idx < 0) {
		return -1
	} else if (alAt(s, idx) == 47) {
		return idx
	} else {
		return xatLastSlashLoop(s, alWrap((idx - 1)))
	}
}

// Drop redundant trailing `/` characters from a non-root directory path.
func xatStripTrailingSlash(s any, end any) any {
	if ((end > 1) && (alAt(s, alWrap((end - 1))) == 47)) {
		return xatStripTrailingSlash(s, alWrap((end - 1)))
	} else {
		return end
	}
}

// Compute a path's parent directory (returning `..` when relative without a slash).
func xatDirname(path any) any {
	end := xatStripTrailingSlash(path, alLen(path))
	idx := xatLastSlashLoop(path, alWrap((end - 1)))
	if (idx < 0) {
		return ".."
	} else if (idx == 0) {
		return "/"
	} else {
		return alSub(path, 0, idx)
	}
}

// Join a directory prefix and child name with a single `/` separator.
func xatPathJoin(dir any, name any) any {
	n := alLen(dir)
	if (n == 0) {
		return name
	} else if (alAt(dir, alWrap((n - 1))) == 47) {
		return alCat(dir, name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Advance past contiguous ASCII decimal digits when parsing telemetry counters.
func xatScanDigitsEnd(s any, idx any, n any) any {
	if (idx >= n) {
		return idx
	} else {
		cc := alAt(s, idx)
		if ((cc >= 48) && (cc <= 57)) {
			return xatScanDigitsEnd(s, alWrap((idx + 1)), n)
		} else {
			return idx
		}
	}
}

// Extract the non-negative decimal integer immediately following a marker (e.g., `GC_COLLECTIONS=`), or -1.
func xatExtractIntAfter(s any, marker any) any {
	pos := stringFind(s, marker, 0)
	if (pos < 0) {
		return -1
	} else {
		st := alWrap((pos + alLen(marker)))
		en := xatScanDigitsEnd(s, st, alLen(s))
		if (en <= st) {
			return -1
		} else {
			return alInt(alSub(s, st, en))
		}
	}
}

// Scan backward from the end of trimmed text to locate the start of its last line.
func xatLastLineLoop(s any, idx any) any {
	if (idx < 0) {
		return 0
	} else if (alAt(s, idx) == 10) {
		return alWrap((idx + 1))
	} else {
		return xatLastLineLoop(s, alWrap((idx - 1)))
	}
}

// Extract the final non-empty trimmed line of CLI stdout for result assertions.
func xatLastNonemptyLine(s any) any {
	tr := xatTrim(s)
	n := alLen(tr)
	if (n == 0) {
		return ""
	} else {
		st := xatLastLineLoop(tr, alWrap((n - 1)))
		return xatTrim(alSub(tr, st, n))
	}
}

// Tail-recursive list length counter avoiding stack overflow and improper-list crashes on large form lists.
func xatListLenLoop(xs any, acc any) any {
	if pairp(xs) {
		return xatListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return acc
	}
}

// Compute proper list length for arity and count checks.
func xatListLen(xs any) any {
	return xatListLenLoop(xs, 0)
}

// Prepend reversed elements onto a tail list in O(n) time.
func xatRevPrepend(xs any, tail any) any {
	if (xs == nil) {
		return tail
	} else {
		return xatRevPrepend(alTail(xs), alCons(alHead(xs), tail))
	}
}

// Concatenate two lists tail-recursively without deep call stacks.
func xatAppendList(a any, b any) any {
	return xatRevPrepend(reverse(a), b)
}

// Compute non-negative elapsed milliseconds since a `sys-time-ns` timestamp.
// !caps: !io
func xatMsSince(t0 any) any {
	dt := (sysTimeNs() - t0)
	if (dt < 0) {
		return 0
	} else {
		return alDiv(dt, 1000000)
	}
}

// Truncate long diagnostic strings so failure messages stay concise.
func xatTrunc(s any, maxn any) any {
	if (alLen(s) <= maxn) {
		return s
	} else {
		return alSub(s, 0, maxn)
	}
}

// Generate space-separated `pfx0 pfx1 ...` parameter names for stress tests (e.g., 130-arg calls).
func xatGenPrefixedLoop(pfx any, cur any, lim any, acc any) any {
	if (cur >= lim) {
		return stringJoin(reverse(acc), " ")
	} else {
		return xatGenPrefixedLoop(pfx, alWrap((cur + 1)), lim, alCons(alCat(pfx, alStr(cur)), acc))
	}
}

// Generate space-separated integer literals `cur..lim` for generated call sites.
func xatGenRangeLoop(cur any, lim any, acc any) any {
	if (cur > lim) {
		return stringJoin(reverse(acc), " ")
	} else {
		return xatGenRangeLoop(alWrap((cur + 1)), lim, alCons(alStr(cur), acc))
	}
}

// Verify every required substring appears in output, returning a diagnostic for the first missing token.
func xatCheckAllTokens(s any, toks any) any {
	if (toks == nil) {
		return nil
	} else if alTruthy(xatContains(s, alHead(toks))) {
		return xatCheckAllTokens(s, alTail(toks))
	} else {
		return alCat("missing token: ", alHead(toks))
	}
}

// Insert a list of string keys into a HAMT map as a membership set.
func xatMapPutList(m any, xs any) any {
	if (xs == nil) {
		return m
	} else {
		return xatMapPutList(alPut(m, alHead(xs), true), alTail(xs))
	}
}

// Check whether a filesystem path exists via `sys-stat`.
// !caps: !fs-ro
func xatStatExists(path any) any {
	return (!(sysStat(path) == nil))
}

// Probe standard system directories for an executable regular file matching a bare tool name.
// !caps: !fs-ro
func xatWhichLoop(name any, dirs any) any {
	if (dirs == nil) {
		return ""
	} else {
		p := alCat(alHead(dirs), "/", name)
		st := sysStat(p)
		if ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && (!((nth(2, st) & 73) == 0))) {
			return p
		} else {
			return xatWhichLoop(name, alTail(dirs))
		}
	}
}

// Safely probe `$HOME/.local/bin` for an optional tool only when owned by uid and not group/world-writable.
// !caps: !exec
func xatWhichLocal(name any) any {
	shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", name}, "")
	if (alHead(ex) == 0) {
		return alHead(alTail(ex))
	} else {
		return ""
	}
}

// Resolve an optional host tool's absolute path in system dirs or safe `$HOME/.local/bin`, else `""`.
// !caps: (!fs-ro !exec)
func xatWhich(name any) any {
	p := xatWhichLoop(name, []any{"/usr/bin", "/bin", "/usr/local/bin"})
	if alEqual(p, "") {
		return xatWhichLocal(name)
	} else {
		return p
	}
}

// Recover the active `xa_self_test.*` scratch root from any temporary file path for skip logging.
func xatTdOf(path any) any {
	pos := stringFind(path, "xa_self_test.", 0)
	if (pos < 0) {
		return ""
	} else {
		sl := stringFind(path, "/", pos)
		if (sl < 0) {
			return path
		} else {
			nxt := alWrap((sl + 1))
			if alTruthy(stringEqAt(path, nxt, "c_")) {
				sl2 := stringFind(path, "/", nxt)
				if (sl2 < 0) {
					return path
				} else {
					return alSub(path, 0, sl2)
				}
			} else {
				return alSub(path, 0, sl)
			}
		}
	}
}

// Print a `[SKIP]` notice for a missing optional tool and record it in `skips.log` so it is never counted as PASS.
// !caps: (!io !fs)
func xatSkip(tool any, label any, refPath any) any {
	td := xatTdOf(refPath)
	print(alCat("  [SKIP] ", label, func() any { if alEqual(tool, "=") { return "" }; return alCat(": ", tool, " not found") }()))
	if alEqual(td, "") {
		_ = nil
	} else {
		lp := alCat(td, "/skips.log")
		old := func() any { if alTruthy(xatStatExists(lp)) { return readFile(lp) }; return "" }()
		writeFile(lp, alCat(old, tool, "|", label, "\n"))
	}
	return nil
}

// Read the accumulated `skips.log` entries from a phase's temp directory.
// !caps: !fs
func xatReadSkips(td any) any {
	lp := alCat(td, "/skips.log")
	if alTruthy(xatStatExists(lp)) {
		return readFile(lp)
	} else {
		return ""
	}
}

// Count newline-delimited entries in a string (used to tally logged skips).
func xatCountLinesLoop(s any, idx any, n any, acc any) any {
	if (idx >= n) {
		return acc
	} else {
		return xatCountLinesLoop(
			s,
			alWrap((idx + 1)),
			n,
			func() any { if (alAt(s, idx) == 10) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Locate an executable `lean` binary in safe user install directories or PATH for `--verify` checks.
// !caps: !exec
func xatLeanPath() any {
	shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd}, "")
	return xatTrim(alHead(alTail(ex)))
}

// Returns t (after printing/logging a [SKIP]) when lean is missing, nil when present.
// !caps: (!io !fs !exec)
func xatLeanSkip(label any, refPath any) any {
	if alTruthy(xatHasLeanP()) {
		return nil
	} else {
		xatSkip("lean", label, refPath)
		return true
	}
}

// Print the resolved path or `MISSING` status for one optional host dependency.
// !caps: (!io !fs-ro !exec)
func xatPreflightLine(name any) any {
	p := xatWhich(name)
	return print(alCat("  ", name, ": ", func() any { if alEqual(p, "") { return "MISSING (dependent checks will [SKIP])" }; return p }()))
}

// Iterate over the optional host toolchain list and print each preflight line.
// !caps: (!io !fs-ro !exec)
func xatPreflightLoop(names any) any {
	if (names == nil) {
		return nil
	} else {
		xatPreflightLine(alHead(names))
		return xatPreflightLoop(alTail(names))
	}
}

// Run the startup dependency preflight banner reporting which optional host tools are present.
// !caps: (!io !fs-ro !exec)
func xatPreflight() any {
	print("--- dependency preflight (kernel-only core; these tools are optional) ---")
	xatPreflightLoop([]any{"as", "ld", "objdump", "ldd", "python3", "node", "gcc"})
	{
		lp := xatLeanPath()
		print(alCat("  lean: ", func() any { if alEqual(lp, "") { return "MISSING (dependent checks will [SKIP])" }; return lp }()))
	}
	return print("--- end preflight ---")
}

// Execute a subprocess and return `(t stdout stderr)` on rc=0 or `(nil diagnostic stdout)` on failure.
// !caps: !exec
func xatExecCheck(argv any, stdinStr any, label any) (any, any, any) {
	res := sysExec(argv, stdinStr)
	rc := alHead(res)
	out := alHead(alTail(res))
	err := nth(2, res)
	if (rc == 0) {
		return true, out, err
	} else {
		return nil, alCat(label, " exited rc=", alStr(rc), " stdout=", xatTrunc(out, 200), " stderr=", xatTrunc(err, 200)), out
	}
}

// Assert via `ldd` (or `[SKIP]` if absent) that an emitted ELF binary is fully static with zero libc links.
// !caps: (!io !fs !exec)
func xatCheckLddStatic(bin any, label any) any {
	ldd := xatWhich("ldd")
	if alEqual(ldd, "") {
		return xatSkip("ldd", alCat(label, " ldd static check"), bin)
	} else {
		res := sysExec([]any{ldd, bin}, "")
		comb := stringDowncase(alCat(alHead(alTail(res)), nth(2, res)))
		if alTruthy(xatContains(comb, "not a dynamic executable")) {
			return nil
		} else {
			return alCat(label, " ldd not static: ", xatTrunc(comb, 200))
		}
	}
}

// objdump output sanity: a present-but-silent/garbage objdump is a FAILURE, never a pass.
// Instruction lines look like "  401000:\t48 89 e5 \tmov ..."; require >= xat-min-objdump-insns of them.
// Minimum disassembled instruction lines required to reject silent or broken `objdump` stubs.
func xatMinObjdumpInsns() any {
	return 4
}

// Count `objdump` instruction lines (marked by `:\t`) to confirm real disassembly occurred.
func xatCountInsnLinesLoop(s any, pos any, acc any) any {
	i := stringFind(s, ":\t", pos)
	if (i < 0) {
		return acc
	} else {
		return xatCountInsnLinesLoop(s, alWrap((i + 2)), alWrap((acc + 1)))
	}
}

// "" when the disassembly looks sane, else the failure reason.
func xatObjdumpVerdict(out any, label any) any {
	if alTruthy(xatContains(out, "(bad)")) {
		return alCat(label, " objdump found (bad) opcode")
	} else if (xatCountInsnLinesLoop(out, 0, 0) < xatMinObjdumpInsns()) {
		return alCat(label, " objdump produced no usable disassembly (", alStr(xatCountInsnLinesLoop(out, 0, 0)), " instruction lines, expected >= ", alStr(xatMinObjdumpInsns()), "); tool present but unusable")
	} else {
		return ""
	}
}

// Phase 0 self-check of the verdict logic (stands in for a silent/garbage stub objdump).
func xatObjdumpSelfcheck() any {
	good := "x:\n  401000:\t48 89 e5\tmov %rsp,%rbp\n  401003:\t90\tnop\n  401004:\t90\tnop\n  401005:\tc3\tret\n"
	if alEqual(xatObjdumpVerdict("", "stub"), "") {
		return "objdump verdict accepted EMPTY output"
	} else if alEqual(xatObjdumpVerdict("Disassembly of section .text:\n", "stub"), "") {
		return "objdump verdict accepted header-only output"
	} else if alEqual(xatObjdumpVerdict(alCat(good, "  401006:\t(bad)\n"), "stub"), "") {
		return "objdump verdict accepted (bad) opcode"
	} else if (!(alEqual(xatObjdumpVerdict(good, "stub"), ""))) {
		return "objdump verdict rejected plausible disassembly"
	} else {
		return nil
	}
}

// Honest PASS-line text: "objdump=0 bad" only when objdump actually ran.
// !caps: (!fs-ro !exec)
func xatObjdumpNote() any {
	if alEqual(xatWhich("objdump"), "") {
		return "objdump=SKIPPED"
	} else {
		return "objdump=0 bad"
	}
}

// Disassemble a GAS-built binary with `objdump -d` and verify zero `(bad)` opcodes (or `[SKIP]` if missing).
// !caps: (!io !fs !exec)
func xatCheckObjdumpGas(bin any, label any) any {
	od := xatWhich("objdump")
	if alEqual(od, "") {
		return xatSkip("objdump", alCat(label, " objdump -d"), bin)
	} else {
		ok, out, _ := xatExecCheck([]any{od, "-d", bin}, "", alCat(label, " objdump -d"))
		v := xatObjdumpVerdict(out, alCat(label, " -d"))
		if (ok == nil) {
			return out
		} else if alEqual(v, "") {
			return nil
		} else {
			return v
		}
	}
}

// Disassemble a direct-emitted ELF binary via `objdump` if installed, else log `[SKIP]`.
// !caps: (!io !fs !exec)
func xatCheckObjdumpElf(bin any, label any) any {
	od := xatWhich("objdump")
	if alEqual(od, "") {
		return xatSkip("objdump", alCat(label, " objdump ELF disassembly"), bin)
	} else {
		return xatCheckObjdumpElfRun(od, bin, label)
	}
}

// Read `p_filesz` from the ELF header and disassemble its `.text` slice as raw x86-64 Intel code.
// !caps: (!fs-ro !exec)
func xatCheckObjdumpElfRun(od any, bin any, label any) any {
	raw := readFile(bin)
	n := alLen(raw)
	if (n < 176) {
		return alCat(label, " ELF too small: ", alStr(n))
	} else {
		pFilesz := bytesU64At(raw, 96)
		stopArg := alCat("--stop-address=", alStr(pFilesz))
		ok, out, _ := xatExecCheck(
	[]any{
		od,
		"-D",
		"-b",
		"binary",
		"-m",
		"i386:x86-64",
		"-M",
		"intel",
		"--start-address=176",
		stopArg,
		bin,
	},
	"",
	alCat(label, " objdump binary"),
)
		v := xatObjdumpVerdict(out, label)
		if (ok == nil) {
			return out
		} else if alEqual(v, "") {
			return nil
		} else {
			return v
		}
	}
}

// Invoke the native Alien compiler to compile a `.aln` source file into a standalone ELF64 binary.
// !caps: !exec
func xatCompileElf(comp any, entry any, srcPath any, outBin any, label any) any {
	ok, out, _ := xatExecCheck(
	[]any{comp, "--call", entry, "--aln-file-arg", srcPath, "--out-elf", outBin},
	"",
	label,
)
	if alTruthy(ok) {
		return nil
	} else {
		return out
	}
}

// Verify every byte of a daemon socket path is >= 0x20 so control characters cannot corrupt shell or RPC framing.
func xatDmPathSafeLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (alAt(s, i) < 32) {
		return nil
	} else {
		return xatDmPathSafeLoop(s, alWrap((i + 1)), n)
	}
}

// Check that a socket path is a non-empty string free of ASCII control bytes before launching a compiler daemon.
func xatDmPathSafeP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) > 0), func() any { return xatDmPathSafeLoop(s, 0, alLen(s)) })
		},
	)
}

// Escape `"` and `\` bytes in a string in linear slices for S-expression daemon RPC requests.
func xatDmEscapeLoop(s any, i any, n any, seg any, acc any) any {
	if (i >= n) {
		acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		c := alAt(s, i)
		if ((c == 34) || (c == 92)) {
			acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			return xatDmEscapeLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				alCons(func() any { if (c == 34) { return "\\\"" }; return "\\\\" }(), acc2),
			)
		} else {
			return xatDmEscapeLoop(s, alWrap((i + 1)), n, seg, acc)
		}
	}
}

// Escape quotes and backslashes in a path or argument for transmission over the compiler daemon line protocol.
func xatDmEscape(s any) any {
	return xatDmEscapeLoop(s, 0, alLen(s), 0, nil)
}

// Resolve a potentially relative path against the daemon's recorded working directory `cwd`.
func xatDmAbs(p any, cwd any) any {
	if ((alLen(p) > 0) && (alAt(p, 0) == 47)) {
		return p
	} else {
		return xatPathJoin(cwd, p)
	}
}

// Send one bounded RPC request over a Unix domain socket and read back a single response line within `timeout-ms`.
// !caps: !net
func xatDmRpc(sock any, req any, timeoutMs any) any {
	fd := unixConnect(sock)
	if (fd == nil) {
		return nil
	} else {
		wok := unixWriteBounded(fd, req, 5000)
		line := func() any { if alTruthy(wok) { return unixReadLineBounded(fd, 65535, timeoutMs) }; return nil }()
		_cl := unixClose(fd)
		return line
	}
}

// Gracefully terminate a compiler daemon process (`SIGTERM`, wait up to 500ms, then `SIGKILL`) and unlink its socket and PID files.
// !caps: (!fs !exec)
func xatDmKillPid(pid any, sock any, pidf any) any {
	if (stringp(pid) && (alLen(pid) > 0)) {
		sysExec(
			[]any{
				"/bin/sh",
				"-c",
				"kill -TERM \"$1\" 2>/dev/null || true; i=0; while kill -0 \"$1\" 2>/dev/null && [ \"$i\" -lt 25 ]; do sleep 0.02; i=$((i+1)); done; kill -0 \"$1\" 2>/dev/null && kill -KILL \"$1\" 2>/dev/null || true",
				"_",
				pid,
			},
			"",
		)
	}
	if (stringp(sock) && (alLen(sock) > 0) && alTruthy(xatStatExists(sock))) {
		sysUnlink(sock)
	}
	if (stringp(pidf) && (alLen(pidf) > 0) && alTruthy(xatStatExists(pidf))) {
		sysUnlink(pidf)
	}
	return nil
}

// Spawn a persistent `xa-unix-daemon-serve-air` compiler daemon in `td`, wait for its Unix socket, verify `(ping)` -> `PONG`, and return its handle vector.
// !caps: (!fs !net !exec)
func xatDmStart(comp any, td any, tag any) any {
	sock := xatPathJoin(td, alCat("dm_", tag, ".sock"))
	pidf := xatPathJoin(td, alCat("dm_", tag, ".pid"))
	if ((alLen(sock) > 100) || (!alTruthy(xatDmPathSafeP(sock)))) {
		return nil
	} else {
		shCmd := "set -eu; c=$(readlink -f -- \"$1\" 2>/dev/null || printf '%s' \"$1\"); fp=$(stat -Lc '%d:%i:%s:%Y' -- \"$c\" 2>/dev/null); cwd=$(pwd -P); \"$c\" --call xa-unix-daemon-serve-air --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; printf '%s\\n' \"$pid\" > \"$3\"; i=0; while [ ! -S \"$2\" ] && [ \"$i\" -lt 200 ]; do kill -0 \"$pid\" 2>/dev/null || { rm -f -- \"$3\"; exit 1; }; sleep 0.01; i=$((i+1)); done; if [ ! -S \"$2\" ]; then kill -TERM \"$pid\" 2>/dev/null || true; sleep 0.05; kill -KILL \"$pid\" 2>/dev/null || true; rm -f -- \"$2\" \"$3\"; exit 1; fi; printf '%s\\n%s\\n%s\\n' \"$pid\" \"$fp\" \"$cwd\""
		ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", comp, sock, pidf}, "")
		if (!(alHead(ex) == 0)) {
			return nil
		} else {
			lines := xatSplitLinesLoop(alHead(alTail(ex)), 0, alLen(alHead(alTail(ex))), nil)
			pid := func() any { if pairp(lines) { return xatTrim(nth(0, lines)) }; return "" }()
			fp := func() any { if (pairp(lines) && pairp(alTail(lines))) { return xatTrim(nth(1, lines)) }; return "" }()
			cwd := func() any { if (pairp(lines) && pairp(alTail(lines)) && pairp(alTail(alTail(lines)))) { return xatTrim(nth(2, lines)) }; return "" }()
			if (alEqual(pid, "") || alEqual(fp, "") || alEqual(cwd, "")) {
				xatDmKillPid(pid, sock, pidf)
				return nil
			} else {
				pong := xatDmRpc(sock, "(ping)\n", 5000)
				if (stringp(pong) && alEqual(xatTrim(pong), "PONG")) {
					return []any{sock, pid, fp, cwd, pidf}
				} else {
					xatDmKillPid(pid, sock, pidf)
					return nil
				}
			}
		}
	}
}

// Shut down a compiler daemon cleanly via `(quit)` and remove its socket/PID files, falling back to `xat-dm-kill-pid` on failure.
// !caps: (!fs !net !exec)
func xatDmStop(dm any) any {
	if (dm == nil) {
		return nil
	} else {
		sock := alAt(dm, 0)
		pid := alAt(dm, 1)
		pidf := alAt(dm, 4)
		bye := xatDmRpc(sock, "(quit)\n", 2000)
		if (stringp(bye) && alEqual(xatTrim(bye), "BYE")) {
			if alTruthy(xatStatExists(sock)) {
				sysUnlink(sock)
			}
			if alTruthy(xatStatExists(pidf)) {
				sysUnlink(pidf)
			}
			return nil
		} else {
			return xatDmKillPid(pid, sock, pidf)
		}
	}
}

// Sweep and kill any orphaned compiler daemon PIDs recorded in `dm_*.pid` files under `td` during suite teardown.
// !caps: !exec
func xatDmKillLeftovers(td any) any {
	sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"pids=''; for f in \"$1\"/dm_*.pid \"$1\"/c_*/dm_*.pid; do [ -f \"$f\" ] || continue; p=$(cat -- \"$f\" 2>/dev/null || true); case \"$p\" in ''|*[!0-9]*) ;; *) kill -TERM \"$p\" 2>/dev/null || true; pids=\"$pids $p\" ;; esac; rm -f -- \"$f\"; done; if [ -n \"$pids\" ]; then i=0; while [ \"$i\" -lt 25 ]; do alive=0; for p in $pids; do kill -0 \"$p\" 2>/dev/null && alive=1; done; [ \"$alive\" = 0 ] && break; sleep 0.02; i=$((i+1)); done; for p in $pids; do kill -0 \"$p\" 2>/dev/null && kill -KILL \"$p\" 2>/dev/null || true; done; fi",
			"_",
			td,
		},
		"",
	)
	return nil
}

// Invoke a standalone cold compiler subprocess (`-O1` packed or `-O2`) to compile `lp` to ELF `bp`, returning `(values ok combined-output)`.
// !caps: !exec
func xatDmColdCompile(comp any, lp any, bp any, o2 any) (any, any) {
	entry := func() any { if alTruthy(o2) { return "xa-compile-air-m4b-elf-o2" }; return "xa-compile-air-m4b-elf-packed" }()
	r := sysExec([]any{comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp}, "")
	return (alHead(r) == 0), alCat(alHead(alTail(r)), nth(2, r))
}

// Compile via warm daemon if live; returns (values ok msg dm-still-healthy).
// On transport failure / 60s timeout, immediately stops the wedged daemon and returns dm-healthy=nil
// so callers drop it and avoid cascading 60s stalls.
// !caps: (!fs !net !exec)
func xatDmCompileEx(dm any, comp any, lp any, bp any, o2 any) (any, any, any) {
	if (dm == nil) {
		ok, msg := xatDmColdCompile(comp, lp, bp, o2)
		return ok, msg, nil
	} else {
		sock := alAt(dm, 0)
		fp := alAt(dm, 2)
		cwd := alAt(dm, 3)
		alp := xatDmAbs(lp, cwd)
		abp := xatDmAbs(bp, cwd)
		if (!(alTruthy(xatDmPathSafeP(alp)) &&
			alTruthy(xatDmPathSafeP(abp)) &&
			alTruthy(xatDmPathSafeP(cwd)))) {
			ok, msg := xatDmColdCompile(comp, lp, bp, o2)
			return ok, msg, true
		} else {
			req := alCat("(compile-v2 \"", xatDmEscape(alp), "\" \"", xatDmEscape(abp), "\" nil t t ", func() any { if alTruthy(o2) { return "t" }; return "nil" }(), " nil nil nil nil \"", fp, "\" \"", xatDmEscape(cwd), "\")\n")
			reply := xatDmRpc(sock, req, 60000)
			if (stringp(reply) && alTruthy(xatStartswith(reply, "OK "))) {
				return true, alSub(reply, 3, alLen(reply)), true
			} else if (stringp(reply) && alTruthy(xatStartswith(reply, "ERR "))) {
				return nil, alSub(reply, 4, alLen(reply)), true
			} else {
				xatDmStop(dm)
				ok, msg := xatDmColdCompile(comp, lp, bp, o2)
				return ok, msg, nil
			}
		}
	}
}

// Compile `lp` to ELF `bp` through the daemon when available (falling back to cold compile) and return `(values ok message)`.
// !caps: (!fs !net !exec)
func xatDmCompile(dm any, comp any, lp any, bp any, o2 any) (any, any) {
	ok, msg, _ := xatDmCompileEx(dm, comp, lp, bp, o2)
	return ok, msg
}

// Compile `lp` to ELF `bp` and return `nil` on success or a labeled truncated error string on failure.
// !caps: (!fs !net !exec)
func xatDmCompileElf(dm any, comp any, lp any, bp any, o2 any, label any) any {
	ok, out := xatDmCompile(dm, comp, lp, bp, o2)
	if alTruthy(ok) {
		return nil
	} else {
		return alCat(label, " failed: ", xatTrunc(out, 240))
	}
}

// Assert that compiling `lp` fails with all expected error substrings, re-verifying against a cold compile if daemon error formatting stripped a prefix.
// !caps: (!fs !net !exec)
func xatDmExpectFailTokens(dm any, comp any, lp any, bp any, o2 any, toks any, label any) any {
	ok, comb, _ := xatDmCompileEx(dm, comp, lp, bp, o2)
	if alTruthy(ok) {
		return alCat(label, " expected non-zero rc, got 0 (out=", xatTrunc(comb, 180), ")")
	} else {
		miss := xatCheckAllTokens(comb, toks)
		if (miss == nil) {
			return nil
		} else if (dm == nil) {
			return alCat(label, " ", miss, " in: ", xatTrunc(comb, 200))
		} else {
			ok2, comb2 := xatDmColdCompile(comp, lp, bp, o2)
			if alTruthy(ok2) {
				return alCat(label, " expected non-zero rc, got 0 (out=", xatTrunc(comb2, 180), ")")
			} else {
				miss2 := xatCheckAllTokens(comb2, toks)
				if (miss2 == nil) {
					return nil
				} else {
					return alCat(label, " ", miss2, " in: ", xatTrunc(comb2, 200))
				}
			}
		}
	}
}

// Unlink a non-empty file path only if it currently exists on disk.
// !caps: !fs
func xatSafeUnlink(path any) any {
	if (stringp(path) && (alLen(path) > 0) && alTruthy(xatStatExists(path))) {
		return sysUnlink(path)
	} else {
		return nil
	}
}

// Check whether both optional GNU `as` and `ld` tools are installed for GAS-backend parity checks.
// !caps: (!fs-ro !exec)
func xatGasAvailable() any {
	return ((!(alEqual(xatWhich("as"), ""))) && (!(alEqual(xatWhich("ld"), ""))))
}

// Cross-check compiled output against the reference `alien-eval` interpreter when present.
// !caps: (!fs-ro !exec)
func xatOracleCheck(evalBin any, srcPath any, fn any, argsStr any, got any, label any) any {
	if (alEqual(evalBin, "") || (xatStatExists(evalBin) == nil)) {
		return nil
	} else {
		argv := func() any { if alEqual(argsStr, "") { return []any{evalBin, "--eval-file", srcPath, "--call", fn} }; return []any{evalBin, "--eval-file", srcPath, "--call", fn, "--args", argsStr} }()
		res := sysExec(argv, "")
		rc := alHead(res)
		out := xatRstripNl(alHead(alTail(res)))
		err := nth(2, res)
		if (!(rc == 0)) {
			return alCat(label, " eval-oracle rc=", alStr(rc), " err=", xatTrunc(err, 200))
		} else if alEqual(out, got) {
			return nil
		} else {
			return alCat(label, " eval-oracle mismatch got=", xatTrunc(got, 160), " oracle=", xatTrunc(out, 160))
		}
	}
}

// Return the first non-nil error string from a list of check outcomes, or nil if all passed.
func xatFirstErr(errs any) any {
	if (errs == nil) {
		return nil
	} else if (alHead(errs) == nil) {
		return xatFirstErr(alTail(errs))
	} else {
		return alHead(errs)
	}
}

// Return the canonical compiler module concatenation order for assembling `src/xa_compiler_all.aln`.
func xatCompilerModules() any {
	return []any{
		"xa_ir_asm",
		"xa_ir_asm_enc",
		"xa_obj_elf",
		"xa_obj_macho",
		"xa_obj_coff",
		"xa_obj_wasm",
		"xa_stdlib",
		"xa_stdlib_embed",
		"xa_air",
		"xa_air_fmt",
		"xa_air_verify",
		"xa_air_verify_term",
		"xa_air_selftest",
		"xa_air_lower",
		"xa_air_lower_plan",
		"xa_air_lower_expr",
		"xa_air_lower_mod",
		"xa_air_lower_dual",
		"xa_air_lower_h2l",
		"xa_air_lower_h2l_ops",
		"xa_air_lower_h2l_flow",
		"xa_air_lower_tvec",
		"xa_ffi_abi",
		"xa_air_rt",
		"xa_air_rt_expand",
		"xa_air_rt_core",
		"xa_air_rt_core_str",
		"xa_air_rt_link",
		"xa_air_rt_link_b",
		"xa_air_rt_pal",
		"xa_air_rt_pal_ffi",
		"xa_air_rt_pal_lib",
		"xa_air_rt_pal_win",
		"xa_air_rt_w1_num",
		"xa_air_rt_w1_num_big",
		"xa_air_rt_w1_data",
		"xa_air_rt_w1_data_hamt_a",
		"xa_air_rt_w1_data_hamt_b",
		"xa_air_rt_w1_data_str",
		"xa_air_rt_w1_data_pvec",
		"xa_air_rt_w1_data_bytes",
		"xa_air_rt_w1_data_poly",
		"xa_air_rt_w1_data_aead",
		"xa_air_rt_w1_data_blake2b",
		"xa_air_rt_w1_data_sha1",
		"xa_air_rt_w1_data_hmac",
		"xa_air_rt_w1_data_modexp",
		"xa_air_rt_w1_data_siv",
		"xa_air_rt_w1_sys",
		"xa_air_rt_w1_sys_gc",
		"xa_air_rt_w1_sys_gc_b",
		"xa_air_rt_w1_sys_io",
		"xa_air_rt_w1_fd",
		"xa_air_rt_w1_r5",
		"xa_air_rt_w1_uring",
		"xa_air_rt_w2_sb",
		"xa_air_rt_w2_sb_iso",
		"xa_air_rt_w2_par",
		"xa_air_rt_w2_par_lock",
		"xa_air_rt_w2_par_pool",
		"xa_air_rt_w2_par_tcp",
		"xa_air_rt_x64_tmpl",
		"xa_air_rt_x64_tmpl_core",
		"xa_air_rt_x64_tmpl_num",
		"xa_air_rt_x64_tmpl_data",
		"xa_air_rt_x64_tmpl_sys",
		"xa_air_rt_x64_tmpl_sb",
		"xa_air_rt_x64_tmpl_par",
		"xa_air_rt_x64_tmpl_pal",
		"xa_air_opt",
		"xa_air_opt_b",
		"xa_air_opt_airh",
		"xa_air_opt_sroa",
		"xa_air_opt_ipa",
		"xa_air_opt_ipa_ret",
		"xa_air_opt_airl_a",
		"xa_air_opt_airl_a2",
		"xa_air_opt_licm",
		"xa_air_opt_loop",
		"xa_air_opt_loop_vec",
		"xa_air_opt_loop_vec_u8",
		"xa_air_opt_loop_slp",
		"xa_air_opt_loop_bw",
		"xa_air_opt_kb",
		"xa_air_opt_airl_c",
		"xa_air_opt_airl_b",
		"xa_air_opt_pwf",
		"xa_air_opt_selftest",
		"xa_air_ra",
		"xa_air_ra_live",
		"xa_air_ra_alloc",
		"xa_air_ra_emit",
		"xa_be_x64",
		"xa_be_x64_isel_a",
		"xa_be_x64_isel_a2",
		"xa_be_x64_isel_b",
		"xa_be_x64_isel_c",
		"xa_be_x64_term",
		"xa_be_x64_peep",
		"xa_be_x64_peep_b",
		"xa_be_x64_opts_a",
		"xa_be_x64_opts_a2",
		"xa_be_x64_opts_b",
		"xa_be_x64_api",
		"xa_be_x64_api_b",
		"xa_be_x64_selftest_a",
		"xa_be_x64_selftest_b",
		"xa_be_x64_leaf",
		"xa_be_leaf_iv",
		"xa_be_leaf_rw",
		"xa_be_leaf_rw2",
		"xa_be_leaf_rw3",
		"xa_be_leaf_unify",
		"xa_be_leaf_splice",
		"xa_be_leaf_fixtures",
		"xa_be_leaf_tests",
		"xa_be_leaf_frame",
		"xa_be_leaf_mir",
		"xa_be_leaf_a64",
		"xa_be_leaf_unwind",
		"xa_be_leaf_meta",
		"xa_be_leaf_tests_b",
		"xa_be_leaf_tests_c",
		"xa_be_x64_media_leaf",
		"xa_be_x64_r5_leaf",
		"xa_be_a64",
		"xa_be_a64_asm_a",
		"xa_be_a64_asm_b",
		"xa_be_a64_elf",
		"xa_be_a64_abi",
		"xa_be_a64_isel_a",
		"xa_be_a64_isel_b",
		"xa_be_a64_term",
		"xa_be_a64_api_a",
		"xa_be_a64_api_b",
		"xa_be_a64_peep",
		"xa_be_a64_prog_a",
		"xa_be_a64_prog_b",
		"xa_be_a64_media_leaf",
		"xa_be_a64_r5_leaf",
		"xa_be_a64_selftest_a",
		"xa_be_a64_selftest_b",
		"xa_be_wasm",
		"xa_be_wasm_isel",
		"xa_be_wasm_isel_b",
		"xa_be_wasm_vec",
		"xa_be_wasm_vec_b",
		"xa_be_wasm_diet",
		"xa_be_wasm_cfg",
		"xa_be_wasm_media_leaf",
		"xa_be_wasm_r5_leaf",
		"xa_comp_mac",
		"xa_comp_mac_struct",
		"xa_comp_newtype",
		"xa_comp_mac_match",
		"xa_comp_mpat",
		"xa_comp_mac_expand",
		"xa_comp_mac_expand_b",
		"xa_comp_mac_hygiene",
		"xa_comp_mac_module",
		"xa_comp_traits",
		"xa_comp_traits_mono",
		"xa_comp_traits_prepass",
		"xa_comp_traits_mp",
		"xa_comp_traits_at",
		"xa_comp_traits_xu",
		"xa_comp_tref",
		"xa_comp_trdyn",
		"xa_comp_types",
		"xa_comp_types_unify",
		"xa_comp_types_join",
		"xa_comp_types_bipoly",
		"xa_comp_types_apply",
		"xa_comp_types_chk",
		"xa_comp_types_strict",
		"xa_comp_nt_erase",
		"xa_comp_o2",
		"xa_comp_o2_rewrite",
		"xa_comp_o2_fbip",
		"xa_air_opt_r2",
		"xa_air_opt_r3",
		"xa_air_opt_r4",
		"xa_air_opt_lsr",
		"xa_air_opt_r5",
		"xa_air_opt_r6",
		"xa_air_opt_r7",
		"xa_air_opt_r8",
		"xa_comp_o2_noalloc",
		"xa_comp_caps",
		"xa_comp_caps_check",
		"xa_comp_borrow",
		"xa_comp_effclaim",
		"xa_comp_sym",
		"xa_comp_vecn",
		"xa_comp_vecn_lin",
		"xa_comp_vecn_unify",
		"xa_comp_refine",
		"xa_comp_refine_ctr",
		"xa_comp_rec",
		"xa_comp_rec_ty",
		"xa_comp_mty",
		"xa_comp_mod",
		"xa_comp_mod_b",
		"xa_comp_mod_xao",
		"xa_comp_mod_iface",
		"xa_comp_mod_macro",
		"xa_comp_mod_mprelude",
		"xa_comp_mod_mir",
		"xa_comp_mod_tramp",
		"xa_comp_mod_m4b",
		"xa_comp_mod_m4b_b",
		"xa_comp_mod_obj",
		"xa_comp_mod_freestanding",
		"xa_comp_modscope",
		"xa_comp_word",
		"xa_comp_aead_x64",
		"xa_comp_aead_simd_x64",
		"xa_comp_aead_a64",
		"xa_dwarf_cfi",
		"xa_dwarf",
		"xa_dwarf_obj",
		"xa_dwarf_stmt",
		"xa_dwarf_a64",
		"xa_dwarf_loc",
		"xa_acr_driver",
		"xa_acr_x64_switch",
		"xa_acr_a64_switch",
		"xa_acr_links",
		"xa_acr_runtime",
		"xa_acr_runtime_core",
		"xa_acr_runtime_sched",
		"xa_acr_dirty_io",
		"xa_acr_dirty_io_pool",
		"xa_acr_reactor",
		"xa_acr_reactor_uring",
		"xa_acr_reactor_core",
		"xa_acr_reactor_net",
		"xa_acr_reactor_node",
		"xa_acr_reactor_tcp",
		"xa_acr_uring_pbuf",
		"xa_acr_par",
		"xa_acr_pass",
		"xa_acr_compile",
		"xa_acr_compile_a64",
	}
}

// Concatenate all compiler module `.aln` sources in order to verify parity with `xa_compiler_all.aln`.
// !caps: !fs-ro
func xatReadModsLoop(dir any, mods any, acc any) any {
	if (mods == nil) {
		joined := stringJoin(reverse(acc), "\n")
		n := alLen(joined)
		if ((n > 0) && (alAt(joined, alWrap((n - 1))) == 10)) {
			return joined
		} else {
			return alCat(joined, "\n")
		}
	} else {
		p := xatPathJoin(dir, alCat(alHead(mods), ".aln"))
		return xatReadModsLoop(dir, alTail(mods), alCons(readFile(p), acc))
	}
}

// Names the compiler source may call that tools/bootstrap/stage0_vm.c MUST provide: the cold Stage-0 VM evaluates
// the compiler source, so a name missing from the VM only fails ~minutes into `make bootstrap`.
// build/alien-runner (stage0-map-vs-vm) checks every name in this list is a key of the VM primitives table.
func xatStage0VmNames() any {
	return []any{
		"cons",
		"car",
		"cdr",
		"cadr",
		"cddr",
		"caar",
		"cdar",
		"list",
		"null",
		"not",
		"pairp",
		"symbolp",
		"stringp",
		"numberp",
		"functionp",
		"eq",
		"equal",
		"append",
		"reverse",
		"length",
		"nth",
		"elt",
		"assoc",
		"member",
		"+",
		"-",
		"*",
		"/",
		"mod",
		"<",
		">",
		"<=",
		">=",
		"=",
		"string-length",
		"string-ref",
		"substring",
		"string-append",
		"string-downcase",
		"char-code",
		"string-to-symbol",
		"symbol-to-string",
		"string-to-number",
		"number-to-string",
		"funcall",
		"apply",
		"read-file",
		"write-file",
		"read-line",
		"cli-args",
		"format-sexp",
		"format-program",
		"print",
		"print-err",
		"error",
		"vec",
		"vec-ref",
		"vec-set",
		"vec-len",
		"vecp",
		"make-map",
		"map-get",
		"map-put",
		"map-has",
		"map-del",
		"map-len",
		"map-keys",
		"map-merge",
		"map-fold",
		"mapp",
		"fx+",
		"fx-",
		"fx*",
		"fx/",
		"fxmod",
		"fx<",
		"fx>",
		"fx<=",
		"fx>=",
		"fx=",
		"fxand",
		"fxor",
		"fxxor",
		"fxshl",
		"fxshr",
		"char-code-at",
		"string-eq-at",
		"string-find",
		"string-join",
		"bytes-byte",
		"bytes-u32",
		"bytes-u64",
		"bytes-concat",
		"len",
		"at",
		"put",
		"str",
		"sym",
		"int",
		"cat",
		"sub",
		"byte",
		"get",
		"has",
		"del",
		"map",
		"i64-vec-make",
		"i64-vec-from-list",
		"i64-vec-len",
		"i64-vec-ref",
		"i64-vec-set",
		"i64-vec-sum",
		"i64-vecp",
		"f64-vec-len",
		"f64-vec-ref",
		"f64-vec-add",
		"f64-vec-mul",
		"f64-vec-scale",
		"f64-vec-sum",
		"f64-vec-axpy",
		"f64-vec-set",
		"f64",
		"f64->int",
		"f64->str",
		"f64p",
		"f64+",
		"f64-",
		"f64*",
		"f64/",
		"f64sqrt",
		"f64<",
		"f64>",
		"f64=",
		"mmap-file",
		"xa-try",
		"xa-jit-sandbox",
		"xa-jit-sandbox-stats",
		"bytes-byte",
		"bytes-u32",
		"bytes-u64",
		"bytes-concat",
		"pmap",
		"pmap-vec",
		"pfold",
		"force",
		"futurep",
	}
}

// Natively provided, never evaluated by the Stage-0 VM (daemon / JIT / sockets / fs / binary XAO7); must NOT be in the VM list.
func xatStage0NativeOnlyNames() any {
	return []any{
		"xa-jit-sandbox-isolated",
		"xa-write-elf-raw",
		"unix-listen",
		"unix-accept",
		"unix-connect",
		"unix-read-line",
		"unix-read-line-bounded",
		"unix-write",
		"unix-write-bounded",
		"unix-close",
		"sys-argv",
		"sys-stat",
		"sys-lstat",
		"sys-readlink",
		"sys-getcwd",
		"sys-rename",
		"sys-unlink",
		"sys-exec",
		"sys-random-bytes",
		"proc-spawn",
		"proc-write",
		"proc-read-line",
		"proc-wait",
		"append-file",
		"write-stdout",
	}
}

// Build the combined lookup set of Stage-0 VM primitives and native-only compiler builtins.
func xatStage0BuiltinsMap() any {
	return xatMapPutList(xatMapPutList(map[any]any{}, xatStage0VmNames()), xatStage0NativeOnlyNames())
}

// Build the lookup set of special forms recognized by the Phase 0 static auditor.
func xatSpecialsMap() any {
	return xatMapPutList(
		map[any]any{},
		[]any{
			"quote",
			"quasiquote",
			"unquote",
			"unquote-splicing",
			"if",
			"let",
			"let*",
			"and",
			"or",
			"cond",
			"case",
			"lambda",
			"progn",
			"catch-return",
			"return-val",
			"values",
			"mv-let",
			"bind",
			"par-let",
			"future",
			"->>",
		},
	)
}

// Match top-level function definition heads (`defun`, `defun-local`, `def`, `def-`).
func xatIsDefunHead(hd any) any {
	return (alEq(hd, alSym("defun")) ||
		alEq(hd, alSym("defun-local")) ||
		alEq(hd, alSym("def")) ||
		alEq(hd, alSym("def-")))
}

// Match the two definition heads a `(trait ...)` body may use for a default method. The private `def-` and
// `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in `src/xa_comp_traits.aln` is the
// compiler's own answer), so a trait entry written with one is never audited here as a default method.
func xatIsTraitDefHead(hd any) any {
	return (alEq(hd, alSym("defun")) || alEq(hd, alSym("def")))
}

// Match `struct` / `defstruct` definition heads during arity collection.
func xatIsStructHead(hd any) any {
	return (alEq(hd, alSym("defstruct")) || alEq(hd, alSym("struct")))
}

// Match top-level `type` alias declaration heads.
func xatIsTypeHead(hd any) any {
	return alEq(hd, alSym("type"))
}

// Validate that a `!`-prefixed effect parameter has a non-empty suffix not colliding with builtin caps or unique bases.
func xatEffParamValidP(nm any) any {
	if ((alLen(nm) <= 1) || (!(alAt(nm, 0) == 33))) {
		return nil
	} else {
		suf := alSub(nm, 1, alLen(nm))
		return (!(alEqual(suf, "io") ||
			alEqual(suf, "fs") ||
			alEqual(suf, "fs-ro") ||
			alEqual(suf, "fs-rw") ||
			alEqual(suf, "net") ||
			alEqual(suf, "exec") ||
			alEqual(suf, "actors") ||
			alEqual(suf, "jit") ||
			alEqual(suf, "try") ||
			alEqual(suf, "dyn") ||
			alEqual(suf, "pure") ||
			alEqual(suf, "vec") ||
			alEqual(suf, "map") ||
			alEqual(suf, "i64-vec") ||
			alEqual(suf, "f64-vec") ||
			alEqual(suf, "f32-vec") ||
			alEqual(suf, "i32-vec") ||
			alEqual(suf, "u8-vec")))
	}
}

// Validate that a generic header tail is a proper list of distinct non-reserved type (and optionally effect) parameters.
// Validate a generic header's type-parameter list: plain names, `!eff` variables when enabled, and Wave-T9C
// `(a Trait ...)` trait-constraint entries when `allow-con` is set (never on struct/data/type headers).
func xatTparamsValidP(tps any, seen any, allowEff any, allowCon any) any {
	if (tps == nil) {
		return true
	} else if (pairp(tps) && pairp(alHead(tps)) && alTruthy(allowCon)) {
		ent := alHead(tps)
		if ((xatProperListP(ent) == nil) || (pairp(alTail(ent)) == nil) || (xatSymsNonemptyP(ent) == nil)) {
			return nil
		} else {
			nm := stringDowncase(alStr(alHead(ent)))
			if (alEqual(nm, "t") || alHas(seen, nm) || (alAt(nm, 0) == 33)) {
				return nil
			} else {
				return xatTparamsValidP(alTail(tps), alPut(seen, nm, true), allowEff, allowCon)
			}
		}
	} else if (pairp(tps) && (!(alHead(tps) == nil)) && symbolp(alHead(tps))) {
		nm := stringDowncase(alStr(alHead(tps)))
		if (alEqual(nm, "t") || alHas(seen, nm)) {
			return nil
		} else if ((alLen(nm) > 0) && (alAt(nm, 0) == 33)) {
			if (alTruthy(allowEff) && alTruthy(xatEffParamValidP(nm))) {
				return xatTparamsValidP(alTail(tps), alPut(seen, nm, true), allowEff, allowCon)
			} else {
				return nil
			}
		} else {
			return xatTparamsValidP(alTail(tps), alPut(seen, nm, true), allowEff, allowCon)
		}
	} else {
		return nil
	}
}

// Check that every element of a list is a non-nil symbol (a trait-constraint entry carries only names).
func xatSymsNonemptyP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && (!(alHead(xs) == nil)) && symbolp(alHead(xs))) {
		return xatSymsNonemptyP(alTail(xs))
	} else {
		return nil
	}
}

// Extract the defined symbol from a plain `name` or generic `(name tp1 ...)` header, allowing `!eff` vars and
// trait constraints when enabled.
func xatHdrSym(hdr any, allowEff any, allowCon any) any {
	if ((!(hdr == nil)) && symbolp(hdr) && (!(alEqual(stringDowncase(alStr(hdr)), "t")))) {
		return hdr
	} else if (pairp(hdr) &&
		(!(alHead(hdr) == nil)) &&
		symbolp(alHead(hdr)) &&
		(!(alEqual(stringDowncase(alStr(alHead(hdr))), "t"))) &&
		pairp(alTail(hdr)) &&
		alTruthy(xatTparamsValidP(alTail(hdr), map[any]any{}, allowEff, allowCon))) {
		return alHead(hdr)
	} else {
		return nil
	}
}

// Extract the defined symbol from a `def`/`defun` header, allowing valid `!`-prefixed effect parameters and
// Wave-T9C `(a Trait ...)` constrained type parameters.
func xatDefHdrSym(hdr any) any {
	return xatHdrSym(hdr, true, true)
}

// Extract the defined symbol from a `type`/`struct`/`data`/`trait` header, allowing Wave-T9B `!e` effect parameters
// (concrete capability and uniqueness sigils stay rejected by xat-eff-param-valid-p; constraints are def-only).
func xatTypeHdrSym(hdr any) any {
	return xatHdrSym(hdr, true, nil)
}

// Collect type-parameter names from a generic `(name tp1 ...)` header into a lookup map for struct-field disambiguation.
func xatHdrTparamsMapLoop(tps any, acc any) any {
	if (pairp(tps) == nil) {
		return acc
	} else {
		return xatHdrTparamsMapLoop(
			alTail(tps),
			func() any {
				if ((!(alHead(tps) == nil)) && symbolp(alHead(tps))) {
					return alPut(acc, stringDowncase(alStr(alHead(tps))), true)
				} else if (pairp(alHead(tps)) && (!(alHead(alHead(tps)) == nil)) && symbolp(alHead(alHead(tps)))) {
					return alPut(acc, stringDowncase(alStr(alHead(alHead(tps)))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Build a lookup map of generic type parameters declared on a struct header, or an empty map for plain headers.
func xatHdrTparamsMap(hdr any) any {
	if pairp(hdr) {
		return xatHdrTparamsMapLoop(alTail(hdr), map[any]any{})
	} else {
		return map[any]any{}
	}
}

// Recognize type annotations (builtins, generic params, declared aliases/structs, or compound forms) in struct field specs.
func xatIsTypeSpec(t0 any, tpset any, tdecls any) any {
	if pairp(t0) {
		return true
	} else if symbolp(t0) {
		s := stringDowncase(alStr(t0))
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "integer") ||
			alEqual(s, "fixnum") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			alEqual(s, "f64") ||
			alEqual(s, "float") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "sym") ||
			alEqual(s, "symbol") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "any") ||
			alEqual(s, "list") ||
			alEqual(s, "pair") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector") ||
			alEqual(s, "pvec") ||
			alEqual(s, "!vec") ||
			alEqual(s, "map") ||
			alEqual(s, "!map") ||
			alEqual(s, "slice") ||
			alEqual(s, "f64-vec") ||
			alEqual(s, "i64-vec") ||
			alEqual(s, "f32-vec") ||
			alEqual(s, "i32-vec") ||
			alEqual(s, "u8-vec") ||
			alEqual(s, "pid") ||
			alEqual(s, "bytes") ||
			alEqual(s, "fn") ||
			alEqual(s, "function") ||
			alEqual(s, "?") ||
			alEqual(s, "tuple") ||
			alEqual(s, "future") ||
			alEqual(s, "values") ||
			alHas(tpset, s) ||
			alHas(tdecls, s))
	} else {
		return nil
	}
}

// Normalize both parenthesized and flat `struct`/`defstruct` field declarations into a field list.
func xatStructFields(f any, tpset any, tdecls any) any {
	r2 := alTail(alTail(f))
	if (r2 == nil) {
		return nil
	} else if (alTail(r2) == nil) {
		f0 := alHead(r2)
		if (f0 == nil) {
			return nil
		} else if pairp(f0) {
			if (symbolp(alHead(f0)) &&
				pairp(alTail(f0)) &&
				(alTail(alTail(f0)) == nil) &&
				alTruthy(xatIsTypeSpec(nth(1, f0), tpset, tdecls))) {
				return r2
			} else {
				return f0
			}
		} else {
			return r2
		}
	} else {
		return r2
	}
}

// Register generated `struct-field` (arity 1) and `struct-with-field` (arity 2) helpers in the arity table.
func xatAddStructFieldArities(nstr any, fields any, arities any, names any) (any, any) {
	if (fields == nil) {
		return arities, names
	} else {
		sp := alHead(fields)
		fsym := func() any { if pairp(sp) { return alHead(sp) }; return sp }()
		if symbolp(fsym) {
			fnm := stringDowncase(alStr(fsym))
			accNm := alCat(nstr, "-", fnm)
			updNm := alCat(nstr, "-with-", fnm)
			a1 := alPut(alPut(arities, accNm, 1), updNm, 2)
			return xatAddStructFieldArities(nstr, alTail(fields), a1, alCons(updNm, alCons(accNm, names)))
		} else {
			return xatAddStructFieldArities(nstr, alTail(fields), arities, names)
		}
	}
}

// Recognize the `&rest` marker introducing a function's rest parameter (never a bound variable, never counted in arity).
func xatRestMarkerP(p any) any {
	return ((!(p == nil)) && symbolp(p) && alEqual(stringDowncase(alStr(p)), "&rest"))
}

// Count a parameter list's declared arity, skipping the `&rest` marker so `(a &rest (xs (list T)))` stays arity 2.
func xatParamsArity(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else {
		return xatParamsArity(
			alTail(ps),
			func() any { if alTruthy(xatRestMarkerP(alHead(ps))) { return acc }; return alWrap((acc + 1)) }(),
		)
	}
}

// Count only the fixed leading parameters, stopping at `&rest`, and report whether the list declares
// a variadic tail, so `(a &rest (xs (list T)))` is 1 fixed parameter plus any number of rest arguments.
func xatParamsFixedArity(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return alValues(acc, nil)
	} else if alTruthy(xatRestMarkerP(alHead(ps))) {
		return alValues(acc, true)
	} else {
		return xatParamsFixedArity(alTail(ps), alWrap((acc + 1)))
	}
}

// Symbol-table key marking a collected function as variadic, kept out of the function namespace by
// the embedded space (every auditable definition is a single `xa-` prefixed token).
func xatVarfnKey(nm any) any {
	return alCat("&rest ", nm)
}

// Check a call's argument count against the collected arity table: a variadic `&rest` callee accepts
// its fixed leading parameters plus any number of rest arguments, a fixed callee an exact match.
func xatArityCallOkP(nm any, got any, arities any) any {
	exp := alGet(arities, nm)
	if alHas(arities, xatVarfnKey(nm)) {
		return (got >= exp)
	} else {
		return (got == exp)
	}
}

// Extract the parameter symbol from either a bare parameter or typed `(name Type [pred])` form, or nil if invalid.
func xatParamSym(p any) any {
	if ((!(p == nil)) && symbolp(p)) {
		return p
	} else if (pairp(p) &&
		(!(alHead(p) == nil)) &&
		symbolp(alHead(p)) &&
		pairp(alTail(p)) &&
		((alTail(alTail(p)) == nil) || (pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil)))) {
		return alHead(p)
	} else {
		return nil
	}
}

// Extract the bound variable symbol from a bare `x` or typed `(x Type)` let/let* binding LHS, or nil if invalid.
func xatLetBindSym(lhs any) any {
	if ((!(lhs == nil)) && symbolp(lhs)) {
		return lhs
	} else if (pairp(lhs) &&
		(!(alHead(lhs) == nil)) &&
		symbolp(alHead(lhs)) &&
		pairp(alTail(lhs)) &&
		(alTail(alTail(lhs)) == nil)) {
		return alHead(lhs)
	} else {
		return nil
	}
}

// Check whether a type annotation carries a `!` uniqueness prefix (symbol, string, or parameterized `(!vec T)`).
func xatTypeIsUniqueP(typ any) any {
	if symbolp(typ) {
		s := alStr(typ)
		return ((alLen(s) > 0) && (alAt(s, 0) == 33))
	} else if stringp(typ) {
		return ((alLen(typ) > 0) && (alAt(typ, 0) == 33))
	} else if pairp(typ) {
		hd := alHead(typ)
		if symbolp(hd) {
			s := alStr(hd)
			return ((alLen(s) > 0) && (alAt(s, 0) == 33))
		} else if stringp(hd) {
			return ((alLen(hd) > 0) && (alAt(hd, 0) == 33))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extract the bound variable symbol from a bare `x` or typed `(x Type)` lambda/bind spec, rejecting `!` unique types.
func xatLamBindSym(spec any) any {
	if ((!(spec == nil)) && symbolp(spec)) {
		return spec
	} else if (pairp(spec) &&
		(!(alHead(spec) == nil)) &&
		symbolp(alHead(spec)) &&
		pairp(alTail(spec)) &&
		(alTail(alTail(spec)) == nil) &&
		(!alTruthy(xatTypeIsUniqueP(alHead(alTail(spec)))))) {
		return alHead(spec)
	} else {
		return nil
	}
}

// Strip an optional `-> ReturnType` annotation from a `lambda` body form list.
func xatLambdaBody(rest any) any {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		return alTail(alTail(rest))
	} else {
		return rest
	}
}

// Strip leading `requires`/`ensures`/`decreases` clauses before auditing a function body.
func xatStripContracts(rest any) any {
	if (pairp(rest) && pairp(alTail(rest))) {
		f0 := alHead(rest)
		if (pairp(f0) &&
			symbolp(alHead(f0)) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(alHead(f0)))
				return (alEqual(hn, "requires") || alEqual(hn, "ensures") || alEqual(hn, "decreases"))
			}())) {
			return xatStripContracts(alTail(rest))
		} else {
			return rest
		}
	} else {
		return rest
	}
}

// Verify every element of a parenthesized capability clause is a `!`-prefixed symbol in a proper list.
func xatEffListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) &&
		symbolp(alHead(xs)) &&
		alTruthy(func() any {
			s := alStr(alHead(xs))
			return ((alLen(s) > 0) && (alAt(s, 0) == 33))
		}())) {
		return xatEffListP(alTail(xs))
	} else {
		return nil
	}
}

// Strip an optional `!cap` or `(!cap ...)` annotation before auditing a function body.
func xatStripCap(rest any) any {
	if (pairp(rest) && pairp(alTail(rest))) {
		c0 := alHead(rest)
		if (symbolp(c0) &&
			alTruthy(func() any {
				s := alStr(c0)
				return ((alLen(s) > 0) && (alAt(s, 0) == 33))
			}())) {
			return alTail(rest)
		} else if (pairp(c0) && alTruthy(xatEffListP(c0))) {
			return alTail(rest)
		} else {
			return rest
		}
	} else {
		return rest
	}
}

// Extract the executable body forms of a `def`/`defun` after optional `-> Type`, capabilities, and contracts.
func xatDefunBody(f any) any {
	rest := alTail(alTail(alTail(f)))
	body0 := func() any {
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			alEqual(alStr(alHead(rest)), "->") &&
			pairp(alTail(rest)) &&
			pairp(alTail(alTail(rest)))) {
			return alTail(alTail(rest))
		} else {
			return rest
		}
	}()
	return xatStripContracts(xatStripCap(body0))
}

// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
func xatSuperKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Trait body entries with every `:super <spec>` pair dropped, so method collection and shape checks never read
// a supertrait specification as a method signature.
func xatTraitMembers(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else if alTruthy(xatSuperKwP(alHead(ms))) {
		return xatTraitMembers(
			func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
			acc,
		)
	} else {
		return xatTraitMembers(alTail(ms), alCons(alHead(ms), acc))
	}
}

// The `(Trait Type)` header of an `(impl ...)` form, skipping a Wave-T11 leading constraint list
// `((a Ord))` whose first entry is itself a pair, or nil when the form carries no header.
func xatImplHdr(f any) any {
	if ((pairp(f) && pairp(alTail(f)) && pairp(alHead(alTail(f)))) == nil) {
		return nil
	} else if pairp(alHead(alHead(alTail(f)))) {
		if pairp(alTail(alTail(f))) {
			return nth(2, f)
		} else {
			return nil
		}
	} else {
		return alHead(alTail(f))
	}
}

// The method clauses of an `(impl ...)` form, skipping its header and any Wave-T11 leading constraint list.
func xatImplClausesOf(f any) any {
	if ((pairp(f) && pairp(alTail(f)) && pairp(alHead(alTail(f)))) == nil) {
		return nil
	} else if pairp(alHead(alHead(alTail(f)))) {
		if pairp(alTail(alTail(f))) {
			return alTail(alTail(alTail(f)))
		} else {
			return nil
		}
	} else {
		return alTail(alTail(f))
	}
}

// Register each Wave-T9C trait method signature `(m ((x a) ...) -> T)` as a callable name with its arity, so
// calls that dispatch through the trait are neither unbound nor mis-arity in the static audit. A Wave-T11
// default method `(def lt ((x a) ...) -> T body)` registers under its own name, never under `def`.
func xatAddTraitMethods(sigs any, arities any, names any) any {
	return xatAddTraitMethodsLoop(xatTraitMembers(sigs, nil), arities, names)
}

// Fold trait body entries (already `:super`-filtered) into the arity and name tables.
func xatAddTraitMethodsLoop(sigs any, arities any, names any) (any, any) {
	if (pairp(sigs) == nil) {
		return arities, names
	} else {
		sg0 := alHead(sigs)
		defp := alAnd(
			pairp(sg0),
			func() any {
				return alAnd(
					symbolp(alHead(sg0)),
					func() any {
						return alAnd(
							(!(alHead(sg0) == nil)),
							func() any {
								return alAnd(xatIsDefunHead(alHead(sg0)), func() any { return pairp(alTail(sg0)) })
							},
						)
					},
				)
			},
		)
		nm := func() any {
			if alTruthy(defp) {
				return xatDefHdrSym(alHead(alTail(sg0)))
			} else if pairp(sg0) {
				return alHead(sg0)
			} else {
				return nil
			}
		}()
		ps := func() any {
			if alTruthy(defp) {
				if pairp(alTail(alTail(sg0))) {
					return nth(2, sg0)
				} else {
					return nil
				}
			} else if pairp(alTail(sg0)) {
				return alHead(alTail(sg0))
			} else {
				return nil
			}
		}()
		if ((!(nm == nil)) && symbolp(nm) && (!(ps == nil))) {
			ar, _ := xatParamsFixedArity(ps, 0)
			return xatAddTraitMethodsLoop(alTail(sigs), alPut(arities, alStr(nm), ar), alCons(alStr(nm), names))
		} else {
			return xatAddTraitMethodsLoop(alTail(sigs), arities, names)
		}
	}
}

// Collect declared arities and symbol names for all top-level functions and structs in the compiler source.
func xatCollectAritiesLoop(forms any, arities any, names any, tdecls any) (any, any) {
	if (pairp(forms) == nil) {
		return arities, reverse(names)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			if (alTruthy(xatIsDefunHead(alHead(f))) && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				hsym := xatDefHdrSym(alHead(alTail(f)))
				if (!(hsym == nil)) {
					ar, isVar := xatParamsFixedArity(nth(2, f), 0)
					nm := alStr(hsym)
					a1 := alPut(arities, nm, ar)
					a2 := func() any { if alTruthy(isVar) { return alPut(a1, xatVarfnKey(nm), true) }; return a1 }()
					return xatCollectAritiesLoop(alTail(forms), a2, alCons(nm, names), tdecls)
				} else {
					return xatCollectAritiesLoop(alTail(forms), arities, names, tdecls)
				}
			} else if (alEq(alHead(f), alSym("trait")) &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				(!(xatTypeHdrSym(alHead(alTail(f))) == nil))) {
				a1, n1 := xatAddTraitMethods(alTail(alTail(f)), arities, names)
				return xatCollectAritiesLoop(alTail(forms), a1, n1, tdecls)
			} else if (alTruthy(xatIsStructHead(alHead(f))) && pairp(alTail(f))) {
				hsym := xatTypeHdrSym(alHead(alTail(f)))
				if (!(hsym == nil)) {
					nstr := stringDowncase(alStr(hsym))
					tpset := xatHdrTparamsMap(alHead(alTail(f)))
					fields := xatStructFields(f, tpset, tdecls)
					mkNm := alCat("make-", nstr)
					prNm := alCat(nstr, "-p")
					a0 := alPut(alPut(arities, mkNm, xatListLen(fields)), prNm, 1)
					n0 := alCons(prNm, alCons(mkNm, names))
					a1, n1 := xatAddStructFieldArities(nstr, fields, a0, n0)
					return xatCollectAritiesLoop(alTail(forms), a1, n1, tdecls)
				} else {
					return xatCollectAritiesLoop(alTail(forms), arities, names, tdecls)
				}
			} else {
				return xatCollectAritiesLoop(alTail(forms), arities, names, tdecls)
			}
		} else {
			return xatCollectAritiesLoop(alTail(forms), arities, names, tdecls)
		}
	}
}

// Collect top-level `type` and `struct`/`defstruct` declared type names for namespace, uniqueness, and field-type checks.
func xatCollectTypeNamesLoop(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			if (alTruthy(xatIsTypeHead(alHead(f))) &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				(alTail(alTail(alTail(f))) == nil)) {
				hsym := xatTypeHdrSym(alHead(alTail(f)))
				if (!(hsym == nil)) {
					return xatCollectTypeNamesLoop(alTail(forms), alCons(stringDowncase(alStr(hsym)), acc))
				} else {
					return xatCollectTypeNamesLoop(alTail(forms), acc)
				}
			} else if (alTruthy(xatIsStructHead(alHead(f))) && pairp(alTail(f))) {
				hsym := xatTypeHdrSym(alHead(alTail(f)))
				if (!(hsym == nil)) {
					return xatCollectTypeNamesLoop(alTail(forms), alCons(stringDowncase(alStr(hsym)), acc))
				} else {
					return xatCollectTypeNamesLoop(alTail(forms), acc)
				}
			} else if (alEq(alHead(f), alSym("trait")) && pairp(alTail(f))) {
				hsym := xatTypeHdrSym(alHead(alTail(f)))
				if (!(hsym == nil)) {
					return xatCollectTypeNamesLoop(alTail(forms), alCons(stringDowncase(alStr(hsym)), acc))
				} else {
					return xatCollectTypeNamesLoop(alTail(forms), acc)
				}
			} else {
				return xatCollectTypeNamesLoop(alTail(forms), acc)
			}
		} else {
			return xatCollectTypeNamesLoop(alTail(forms), acc)
		}
	}
}

// Collect duplicate names within a top-level definition list so Phase 0 catches accidental redefinitions.
func xatFindDupNamesLoop(names any, seen any, bad any) any {
	if (pairp(names) == nil) {
		return reverse(bad)
	} else {
		nm := alHead(names)
		if alHas(seen, nm) {
			return xatFindDupNamesLoop(alTail(names), seen, alCons(nm, bad))
		} else {
			return xatFindDupNamesLoop(alTail(names), alPut(seen, nm, true), bad)
		}
	}
}

// Validate bare or typed parameter specs and bind their runtime variable names in the lexical scope map.
func xatAuditParams(params any, bmap any, fn any, issues any) any {
	if (params == nil) {
		return alValues(bmap, issues)
	} else if (pairp(params) == nil) {
		return alValues(bmap, alCons(alCat(fn, ":bad_params"), issues))
	} else if alTruthy(xatRestMarkerP(alHead(params))) {
		return xatAuditParams(alTail(params), bmap, fn, issues)
	} else {
		ps := xatParamSym(alHead(params))
		if (ps == nil) {
			return xatAuditParams(alTail(params), bmap, fn, alCons(alCat(fn, ":bad_param"), issues))
		} else {
			return xatAuditParams(alTail(params), alPut(bmap, alStr(ps), true), fn, issues)
		}
	}
}

// Push multiple sub-expressions paired with the same lexical bound map onto the static-audit work stack.
func xatPushSameBound(exprs any, bmap any, stk any) any {
	if (pairp(exprs) == nil) {
		return stk
	} else {
		return xatPushSameBound(alTail(exprs), bmap, alCons(alCons(alHead(exprs), bmap), stk))
	}
}

// Validate parallel `let` binding pairs (bare or typed), scheduling RHSs under the outer scope while building the body scope.
func xatAuditLetBinds(bnds any, oldb any, newb any, fn any, stk any, issues any) any {
	if (bnds == nil) {
		return alValues(newb, stk, issues)
	} else if (pairp(bnds) == nil) {
		return alValues(newb, stk, alCons(alCat(fn, ":bad_let"), issues))
	} else {
		b := alHead(bnds)
		vsym := func() any { if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) { return xatLetBindSym(alHead(b)) }; return nil }()
		if (vsym == nil) {
			return xatAuditLetBinds(alTail(bnds), oldb, newb, fn, stk, alCons(alCat(fn, ":bad_let"), issues))
		} else {
			vnm := alStr(vsym)
			rhs := alHead(alTail(b))
			return xatAuditLetBinds(
				alTail(bnds),
				oldb,
				alPut(newb, vnm, true),
				fn,
				alCons(alCons(rhs, oldb), stk),
				issues,
			)
		}
	}
}

// Validate sequential `let*` binding pairs (bare or typed), extending scope incrementally for each subsequent RHS.
func xatAuditLetstarBinds(bnds any, curb any, fn any, stk any, issues any) any {
	if (bnds == nil) {
		return alValues(curb, stk, issues)
	} else if (pairp(bnds) == nil) {
		return alValues(curb, stk, alCons(alCat(fn, ":bad_let*"), issues))
	} else {
		b := alHead(bnds)
		vsym := func() any { if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) { return xatLetBindSym(alHead(b)) }; return nil }()
		if (vsym == nil) {
			return xatAuditLetstarBinds(alTail(bnds), curb, fn, stk, alCons(alCat(fn, ":bad_let*"), issues))
		} else {
			vnm := alStr(vsym)
			rhs := alHead(alTail(b))
			return xatAuditLetstarBinds(
				alTail(bnds),
				alPut(curb, vnm, true),
				fn,
				alCons(alCons(rhs, curb), stk),
				issues,
			)
		}
	}
}

// Push all test and body forms from `cond` clauses onto the static-audit stack.
func xatAuditCondPush(cls any, bmap any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xatAuditCondPush(alTail(cls), bmap, xatPushSameBound(cl, bmap, stk))
		} else {
			return xatAuditCondPush(alTail(cls), bmap, stk)
		}
	}
}

// Push only the body expressions of `case` clauses (skipping literal keys) onto the static-audit stack.
func xatAuditCasePush(cls any, bmap any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xatAuditCasePush(alTail(cls), bmap, xatPushSameBound(alTail(cl), bmap, stk))
		} else {
			return xatAuditCasePush(alTail(cls), bmap, stk)
		}
	}
}

// Validate bare or typed `(x Type)` lambda parameter specs (rejecting duplicates and `!` unique types) into scope,
// passing over the `&rest` marker so only its trailing binder enters the lambda's lexical scope.
func xatAuditLamParams(params any, bmap any, seen any, fn any, issues any) any {
	if (params == nil) {
		return alValues(bmap, issues)
	} else if (pairp(params) == nil) {
		return alValues(bmap, alCons(alCat(fn, ":bad_lambda"), issues))
	} else if alTruthy(xatRestMarkerP(alHead(params))) {
		return xatAuditLamParams(alTail(params), bmap, seen, fn, issues)
	} else {
		ps := xatLamBindSym(alHead(params))
		if (ps == nil) {
			return xatAuditLamParams(alTail(params), bmap, seen, fn, alCons(alCat(fn, ":bad_lambda"), issues))
		} else {
			pnm := alStr(ps)
			if alHas(seen, pnm) {
				return xatAuditLamParams(alTail(params), bmap, seen, fn, alCons(alCat(fn, ":bad_lambda"), issues))
			} else {
				return xatAuditLamParams(alTail(params), alPut(bmap, pnm, true), alPut(seen, pnm, true), fn, issues)
			}
		}
	}
}

// Validate and bind bare or typed `(var Type)` target variable names of a `mv-let`/`bind` form.
func xatAuditMvVars(vars any, bmap any, seen any, fn any, issues any) any {
	if (vars == nil) {
		return alValues(bmap, issues)
	} else if (pairp(vars) == nil) {
		return alValues(bmap, alCons(alCat(fn, ":bad_mv_let"), issues))
	} else {
		vs := xatLamBindSym(alHead(vars))
		if (vs == nil) {
			return xatAuditMvVars(alTail(vars), bmap, seen, fn, alCons(alCat(fn, ":bad_mv_let"), issues))
		} else {
			vnm := alStr(vs)
			if alHas(seen, vnm) {
				return xatAuditMvVars(alTail(vars), bmap, seen, fn, alCons(alCat(fn, ":bad_mv_let"), issues))
			} else {
				return xatAuditMvVars(alTail(vars), alPut(bmap, vnm, true), alPut(seen, vnm, true), fn, issues)
			}
		}
	}
}

// Reject special forms that cannot legally appear as `->>` thread steps during static auditing.
func xatThreadBadHeadP(h any) any {
	return (alEqual(h, "quote") ||
		alEqual(h, "__xa_vec_lit") ||
		alEqual(h, "if") ||
		alEqual(h, "cond") ||
		alEqual(h, "case") ||
		alEqual(h, "match") ||
		alEqual(h, "recv-match") ||
		alEqual(h, "if-some") ||
		alEqual(h, "when-some") ||
		alEqual(h, "if-match") ||
		alEqual(h, "when-match") ||
		alEqual(h, "pack-dyn") ||
		alEqual(h, "let") ||
		alEqual(h, "let*") ||
		alEqual(h, "par-let") ||
		alEqual(h, "mv-let") ||
		alEqual(h, "bind") ||
		alEqual(h, "lambda") ||
		alEqual(h, "progn") ||
		alEqual(h, "and") ||
		alEqual(h, "or") ||
		alEqual(h, "def") ||
		alEqual(h, "defun") ||
		alEqual(h, "def-") ||
		alEqual(h, "defun-local") ||
		alEqual(h, "struct") ||
		alEqual(h, "defstruct") ||
		alEqual(h, "data") ||
		alEqual(h, "module") ||
		alEqual(h, "import") ||
		alEqual(h, "export") ||
		alEqual(h, "setq") ||
		alEqual(h, "defvar") ||
		alEqual(h, "while") ||
		alEqual(h, "with-arena") ||
		alEqual(h, "catch-return") ||
		alEqual(h, "return-val") ||
		alEqual(h, "values") ||
		alEqual(h, "future") ||
		alEqual(h, "map") ||
		alEqual(h, "->>") ||
		alEqual(h, "quasiquote") ||
		alEqual(h, "unquote") ||
		alEqual(h, "unquote-splicing") ||
		alEqual(h, "defmacro") ||
		alEqual(h, "newtype"))
}

// Check that a list is nil-terminated rather than dotted.
func xatProperListP(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xatProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Audit each `->>` pipeline step for valid heads, no local shadowing, and exact arity (+1 threaded arg).
func xatAuditThreadSteps(fn any, steps any, bound any, arities any, builtins any, stk any, issues any) any {
	if (steps == nil) {
		return alValues(stk, issues)
	} else if (!pairp(steps)) {
		return alValues(stk, alCons(alCat(fn, ":bad_thread"), issues))
	} else {
		st := alHead(steps)
		if symbolp(st) {
			sh := alStr(st)
			iss1 := func() any {
				if ((st == nil) || alTruthy(xatThreadBadHeadP(sh))) {
					return alCons(alCat(fn, ":bad_thread:", sh), issues)
				} else if alHas(bound, sh) {
					return alCons(alCat(fn, ":call_local:", sh), issues)
				} else if alHas(arities, sh) {
					if alTruthy(xatArityCallOkP(sh, 1, arities)) {
						return issues
					} else {
						return alCons(alCat(fn, ":arity:", sh), issues)
					}
				} else if alHas(builtins, sh) {
					return issues
				} else {
					return alCons(alCat(fn, ":unknown:", sh), issues)
				}
			}()
			return xatAuditThreadSteps(fn, alTail(steps), bound, arities, builtins, stk, iss1)
		} else if (pairp(st) && alTruthy(xatProperListP(st))) {
			shd := alHead(st)
			sargs := alTail(st)
			if (symbolp(shd) == nil) {
				return xatAuditThreadSteps(
					fn,
					alTail(steps),
					bound,
					arities,
					builtins,
					xatPushSameBound(sargs, bound, stk),
					alCons(alCat(fn, ":non_sym_head"), issues),
				)
			} else {
				sh := alStr(shd)
				iss1 := func() any {
					if ((shd == nil) || alTruthy(xatThreadBadHeadP(sh))) {
						return alCons(alCat(fn, ":bad_thread:", sh), issues)
					} else if alHas(bound, sh) {
						return alCons(alCat(fn, ":call_local:", sh), issues)
					} else if alHas(arities, sh) {
						if alTruthy(xatArityCallOkP(sh, alWrap((xatListLen(sargs) + 1)), arities)) {
							return issues
						} else {
							return alCons(alCat(fn, ":arity:", sh), issues)
						}
					} else if alHas(builtins, sh) {
						return issues
					} else {
						return alCons(alCat(fn, ":unknown:", sh), issues)
					}
				}()
				return xatAuditThreadSteps(
					fn,
					alTail(steps),
					bound,
					arities,
					builtins,
					xatPushSameBound(sargs, bound, stk),
					iss1,
				)
			}
		} else {
			return xatAuditThreadSteps(
				fn,
				alTail(steps),
				bound,
				arities,
				builtins,
				stk,
				alCons(alCat(fn, ":bad_thread"), issues),
			)
		}
	}
}

// Walk a quasiquoted template and push only depth-0 `unquote`/`unquote-splicing` expressions for auditing.
func xatPushQqUnq(qstk any, bound any, out any) any {
	if (qstk == nil) {
		return out
	} else {
		it := alHead(qstk)
		rem := alTail(qstk)
		e := alHead(it)
		d := alTail(it)
		if (pairp(e) == nil) {
			return xatPushQqUnq(rem, bound, out)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (symbolp(hd) &&
				(alEqual(alStr(hd), "unquote") || alEqual(alStr(hd), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if (d == 0) {
					return xatPushQqUnq(rem, bound, alCons(alCons(alHead(tl), bound), out))
				} else {
					return xatPushQqUnq(alCons(alCons(alHead(tl), alWrap((d - 1))), rem), bound, out)
				}
			} else if (symbolp(hd) && alEqual(alStr(hd), "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
				return xatPushQqUnq(alCons(alCons(alHead(tl), alWrap((d + 1))), rem), bound, out)
			} else {
				return xatPushQqUnq(alCons(alCons(hd, d), alCons(alCons(tl, d), rem)), bound, out)
			}
		}
	}
}

// Explicit-stack static auditor checking unbound vars, unknown calls, arity mismatches, and form syntax.
func xatAuditWalk(fn any, stk any, arities any, builtins any, specials any, issues any) any {
	if (stk == nil) {
		return issues
	} else {
		job := alHead(stk)
		rem := alTail(stk)
		expr := alHead(job)
		bound := alTail(job)
		if ((expr == nil) || alEq(expr, true) || numberp(expr) || stringp(expr)) {
			return xatAuditWalk(fn, rem, arities, builtins, specials, issues)
		} else if symbolp(expr) {
			nm := alStr(expr)
			if (alHas(bound, nm) ||
				alHas(arities, nm) ||
				alHas(builtins, nm) ||
				alEqual(nm, "t") ||
				alEqual(nm, "nil")) {
				return xatAuditWalk(fn, rem, arities, builtins, specials, issues)
			} else {
				return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":unbound:", nm), issues))
			}
		} else if (pairp(expr) == nil) {
			return xatAuditWalk(fn, rem, arities, builtins, specials, issues)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":non_sym_head"), issues))
			} else {
				h := alStr(hd)
				if alEqual(h, "quote") {
					return xatAuditWalk(fn, rem, arities, builtins, specials, issues)
				} else if alEqual(h, "quasiquote") {
					s1 := func() any { if pairp(args) { return xatPushQqUnq([]any{alCons(alHead(args), 0)}, bound, rem) }; return rem }()
					return xatAuditWalk(fn, s1, arities, builtins, specials, issues)
				} else if (alEqual(h, "let") || alEqual(h, "par-let")) {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(!alTruthy(xatProperListP(alTail(args))))) {
						return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_", h), issues))
					} else {
						nb, stk1, iss1 := xatAuditLetBinds(alHead(args), bound, bound, fn, rem, issues)
						return xatAuditWalk(fn, xatPushSameBound(alTail(args), nb, stk1), arities, builtins, specials, iss1)
					}
				} else if alEqual(h, "let*") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(!alTruthy(xatProperListP(alTail(args))))) {
						return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_let*"), issues))
					} else {
						nb, stk1, iss1 := xatAuditLetstarBinds(alHead(args), bound, fn, rem, issues)
						return xatAuditWalk(fn, xatPushSameBound(alTail(args), nb, stk1), arities, builtins, specials, iss1)
					}
				} else if (alEqual(h, "mv-let") || alEqual(h, "bind")) {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(pairp(alTail(alTail(args))) == nil) ||
						(!alTruthy(xatProperListP(alTail(alTail(args)))))) {
						return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_mv_let"), issues))
					} else {
						nb, iss1 := xatAuditMvVars(alHead(args), bound, map[any]any{}, fn, issues)
						return xatAuditWalk(
							fn,
							alCons(alCons(alHead(alTail(args)), bound), xatPushSameBound(alTail(alTail(args)), nb, rem)),
							arities,
							builtins,
							specials,
							iss1,
						)
					}
				} else if alEqual(h, "lambda") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(!alTruthy(xatProperListP(alTail(args))))) {
						return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_lambda"), issues))
					} else {
						nb, iss1 := xatAuditLamParams(alHead(args), bound, map[any]any{}, fn, issues)
						rest := alTail(args)
						hasArrow := (pairp(rest) &&
							symbolp(alHead(rest)) &&
							alEqual(alStr(alHead(rest)), "->") &&
							pairp(alTail(rest)))
						if (alTruthy(hasArrow) &&
							((pairp(alTail(alTail(rest))) == nil) || alTruthy(xatTypeIsUniqueP(alHead(alTail(rest)))))) {
							return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_lambda"), iss1))
						} else {
							return xatAuditWalk(
								fn,
								xatPushSameBound(xatLambdaBody(rest), nb, rem),
								arities,
								builtins,
								specials,
								iss1,
							)
						}
					}
				} else if alEqual(h, "cond") {
					return xatAuditWalk(fn, xatAuditCondPush(args, bound, rem), arities, builtins, specials, issues)
				} else if alEqual(h, "case") {
					if (pairp(args) == nil) {
						return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_case"), issues))
					} else {
						return xatAuditWalk(
							fn,
							alCons(alCons(alHead(args), bound), xatAuditCasePush(alTail(args), bound, rem)),
							arities,
							builtins,
							specials,
							issues,
						)
					}
				} else if alEqual(h, "->>") {
					if ((pairp(args) == nil) || (!alTruthy(xatProperListP(args)))) {
						return xatAuditWalk(fn, rem, arities, builtins, specials, alCons(alCat(fn, ":bad_thread"), issues))
					} else {
						stk1, iss1 := xatAuditThreadSteps(
	fn,
	alTail(args),
	bound,
	arities,
	builtins,
	alCons(alCons(alHead(args), bound), rem),
	issues,
)
						return xatAuditWalk(fn, stk1, arities, builtins, specials, iss1)
					}
				} else if alHas(specials, h) {
					return xatAuditWalk(fn, xatPushSameBound(args, bound, rem), arities, builtins, specials, issues)
				} else {
					arity := alGet(arities, h)
					iss1 := func() any {
						if alHas(bound, h) {
							return alCons(alCat(fn, ":call_local:", h), issues)
						} else if (!(arity == nil)) {
							if alTruthy(xatArityCallOkP(h, xatListLen(args), arities)) {
								return issues
							} else {
								return alCons(alCat(fn, ":arity:", h), issues)
							}
						} else if alHas(builtins, h) {
							return issues
						} else {
							return alCons(alCat(fn, ":unknown:", h), issues)
						}
					}()
					return xatAuditWalk(fn, xatPushSameBound(args, bound, rem), arities, builtins, specials, iss1)
				}
			}
		}
	}
}

// Run `xat-audit-walk` across every top-level function body in the assembled compiler source and validate `type` declarations.
func xatStaticAuditLoop(forms any, arities any, builtins any, specials any, issues any) any {
	if (forms == nil) {
		return reverse(issues)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			if alTruthy(xatIsDefunHead(alHead(f))) {
				hsym := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f))) && pairp(alTail(alTail(alTail(f))))) { return xatDefHdrSym(alHead(alTail(f))) }; return nil }()
				if (hsym == nil) {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, alCons("def:bad_hdr", issues))
				} else {
					fn := alStr(hsym)
					b0, iss0 := xatAuditParams(nth(2, f), map[any]any{}, fn, issues)
					body := xatDefunBody(f)
					iss0b := func() any { if alTruthy(xatProperListP(body)) { return iss0 }; return alCons(alCat(fn, ":bad_body"), iss0) }()
					stk := xatPushSameBound(body, b0, nil)
					iss1 := xatAuditWalk(fn, stk, arities, builtins, specials, iss0b)
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, iss1)
				}
			} else if alTruthy(xatIsTypeHead(alHead(f))) {
				if (pairp(alTail(f)) &&
					pairp(alTail(alTail(f))) &&
					(alTail(alTail(alTail(f))) == nil) &&
					(!(xatTypeHdrSym(alHead(alTail(f))) == nil))) {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, issues)
				} else {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, alCons("type:bad_decl", issues))
				}
			} else if alTruthy(xatIsStructHead(alHead(f))) {
				if (pairp(alTail(f)) && (!(xatTypeHdrSym(alHead(alTail(f))) == nil))) {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, issues)
				} else {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, alCons("struct:bad_hdr", issues))
				}
			} else if alEq(alHead(f), alSym("data")) {
				if (pairp(alTail(f)) && (!(xatTypeHdrSym(alHead(alTail(f))) == nil))) {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, issues)
				} else {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, alCons("data:bad_hdr", issues))
				}
			} else if alEq(alHead(f), alSym("trait")) {
				if (pairp(alTail(f)) &&
					pairp(alHead(alTail(f))) &&
					(!(xatTypeHdrSym(alHead(alTail(f))) == nil)) &&
					pairp(alTail(alTail(f))) &&
					alTruthy(xatTraitSigsOkP(alTail(alTail(f))))) {
					return xatStaticAuditLoop(
						alTail(forms),
						arities,
						builtins,
						specials,
						xatAuditTraitDefaults(
							xatTraitMembers(alTail(alTail(f)), nil),
							arities,
							builtins,
							specials,
							issues,
						),
					)
				} else {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, alCons("trait:bad_hdr", issues))
				}
			} else if alEq(alHead(f), alSym("impl")) {
				ih := xatImplHdr(f)
				if (pairp(ih) &&
					(xatListLen(ih) == 2) &&
					(!(alHead(ih) == nil)) &&
					symbolp(alHead(ih)) &&
					(!(alHead(alTail(ih)) == nil)) &&
					(symbolp(alHead(alTail(ih))) ||
						(pairp(alHead(alTail(ih))) &&
							symbolp(alHead(alHead(alTail(ih)))) &&
							(!(alHead(alHead(alTail(ih))) == nil)))) &&
					pairp(xatImplClausesOf(f))) {
					return xatStaticAuditLoop(
						alTail(forms),
						arities,
						builtins,
						specials,
						xatAuditImplClauses(xatImplClausesOf(f), arities, builtins, specials, issues),
					)
				} else {
					return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, alCons("impl:bad_hdr", issues))
				}
			} else {
				return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, issues)
			}
		} else {
			return xatStaticAuditLoop(alTail(forms), arities, builtins, specials, issues)
		}
	}
}

// Audit the Wave-T11 default method bodies of a trait declaration exactly like impl methods, skipping the bare
// method signatures beside them (a signature declares no body to audit).
func xatAuditTraitDefaults(ms any, arities any, builtins any, specials any, issues any) any {
	if (pairp(ms) == nil) {
		return issues
	} else if (pairp(alHead(ms)) &&
		symbolp(alHead(alHead(ms))) &&
		alTruthy(xatIsTraitDefHead(alHead(alHead(ms))))) {
		return xatAuditTraitDefaults(
			alTail(ms),
			arities,
			builtins,
			specials,
			xatAuditImplClauses([]any{alHead(ms)}, arities, builtins, specials, issues),
		)
	} else {
		return xatAuditTraitDefaults(alTail(ms), arities, builtins, specials, issues)
	}
}

// Audit the method clauses of a Wave-T9C impl declaration exactly like top-level defs: typed parameters bind the
// body scope, bodies must be proper lists, and every callee must be a known definition or builtin.
func xatAuditImplClauses(cls any, arities any, builtins any, specials any, issues any) any {
	if (pairp(cls) == nil) {
		return issues
	} else {
		f := alHead(cls)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alTruthy(xatIsDefunHead(alHead(f))) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f))) &&
			pairp(alTail(alTail(alTail(f)))) &&
			(!(xatDefHdrSym(alHead(alTail(f))) == nil))) {
			fn := alStr(xatDefHdrSym(alHead(alTail(f))))
			b0, iss0 := xatAuditParams(nth(2, f), map[any]any{}, fn, issues)
			body := xatDefunBody(f)
			iss0b := func() any { if alTruthy(xatProperListP(body)) { return iss0 }; return alCons(alCat(fn, ":bad_body"), iss0) }()
			stk := xatPushSameBound(body, b0, nil)
			return xatAuditImplClauses(
				alTail(cls),
				arities,
				builtins,
				specials,
				xatAuditWalk(fn, stk, arities, builtins, specials, iss0b),
			)
		} else {
			return xatAuditImplClauses(alTail(cls), arities, builtins, specials, alCons("impl:bad_method", issues))
		}
	}
}

// Validate the `(m ((x a) ...) -> T [!eff])` shape of every trait method signature, accepting the Wave-T11
// `:super <spec>` entries and default `(def m ((x a) ...) -> T body)` methods a trait body may carry.
func xatTraitSigsOkP(sigs any) any {
	return xatTraitSigsOkLoop(xatTraitMembers(sigs, nil))
}

// Check the shape of every `:super`-filtered trait body entry.
func xatTraitSigsOkLoop(sigs any) any {
	if (sigs == nil) {
		return true
	} else if (!pairp(sigs)) {
		return nil
	} else {
		sg := alHead(sigs)
		return alAnd(
			pairp(sg),
			func() any {
				return alAnd(
					xatProperListP(sg),
					func() any {
						return alAnd(
							(!(alHead(sg) == nil)),
							func() any {
								return alAnd(
									symbolp(alHead(sg)),
									func() any {
										return alAnd(
											pairp(alTail(sg)),
											func() any {
												return alAnd(
													func() any {
														if alTruthy(xatIsDefunHead(alHead(sg))) {
															return alAnd(
																(!(xatDefHdrSym(alHead(alTail(sg))) == nil)),
																func() any {
																	return alAnd(
																		pairp(alTail(alTail(sg))),
																		func() any {
																			return alAnd(xatProperListP(nth(2, sg)), func() any { return (xatListLen(sg) >= 4) })
																		},
																	)
																},
															)
														} else {
															return alAnd(
																xatProperListP(alHead(alTail(sg))),
																func() any {
																	return (pairp(alHead(alTail(sg))) && (xatListLen(sg) >= 4))
																},
															)
														}
													}(),
													func() any {
														return xatTraitSigsOkLoop(alTail(sigs))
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
}

// Entry point for the Phase 0 static-analysis audit over all parsed compiler forms.
func xatStaticAudit(forms any, arities any) any {
	return xatStaticAuditLoop(forms, arities, xatStage0BuiltinsMap(), xatSpecialsMap(), nil)
}

// Push only compound expressions: the tail auditor cannot find a direct call in an atom.
func xatTrPushAll(xs any, flag any, stk any) any {
	if (pairp(xs) == nil) {
		return stk
	} else {
		expr := alHead(xs)
		return xatTrPushAll(
			alTail(xs),
			flag,
			func() any { if pairp(expr) { return alCons(alCons(expr, flag), stk) }; return stk }(),
		)
	}
}

// Push a sequential body onto the tail-recursion stack with only the final form inheriting tail position.
func xatTrPushSeq(xs any, tailFlag any, stk any) any {
	if (pairp(xs) == nil) {
		return stk
	} else if (pairp(alTail(xs)) == nil) {
		return alCons(alCons(alHead(xs), tailFlag), stk)
	} else {
		return xatTrPushSeq(alTail(xs), tailFlag, alCons(alCons(alHead(xs), nil), stk))
	}
}

// Push `let`/`let*` binding RHSs onto the tail-recursion stack marked non-tail.
func xatTrPushLetRhss(bnds any, stk any) any {
	if (pairp(bnds) == nil) {
		return stk
	} else {
		b := alHead(bnds)
		return xatTrPushLetRhss(
			alTail(bnds),
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(alHead(alTail(b)), nil), stk) }; return stk }(),
		)
	}
}

// Push `cond` tests (non-tail) and clause bodies (inheriting tail status) onto the tail-recursion stack.
func xatTrPushCond(cls any, tailFlag any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xatTrPushCond(alTail(cls), tailFlag, stk)
		} else {
			__th_1 := stk
			__th_2 := alCons(alCons(alHead(cl), nil), __th_1)
			__th_3 := xatTrPushSeq(alTail(cl), tailFlag, __th_2)
			return xatTrPushCond(alTail(cls), tailFlag, __th_3)
		}
	}
}

// Push `case` clause bodies onto the tail-recursion stack preserving tail status.
func xatTrPushCase(cls any, tailFlag any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xatTrPushCase(alTail(cls), tailFlag, stk)
		} else {
			return xatTrPushCase(alTail(cls), tailFlag, xatTrPushSeq(alTail(cl), tailFlag, stk))
		}
	}
}

// Push `->>` steps onto the tail-recursion stack with only the final step inheriting tail position.
func xatTrPushThreadSteps(steps any, tailFlag any, stk any) any {
	if (pairp(steps) == nil) {
		return stk
	} else {
		st := alHead(steps)
		form := func() any { if symbolp(st) { return []any{st} }; return st }()
		tf := func() any { if (pairp(alTail(steps)) == nil) { return tailFlag }; return nil }()
		return xatTrPushThreadSteps(alTail(steps), tailFlag, alCons(alCons(form, tf), stk))
	}
}

// Push the initial expression and steps of a `->>` pipeline onto the tail-recursion audit stack.
func xatTrPushThread(args any, tailFlag any, stk any) any {
	if (pairp(args) == nil) {
		return stk
	} else if (pairp(alTail(args)) == nil) {
		return alCons(alCons(alHead(args), tailFlag), stk)
	} else {
		return xatTrPushThreadSteps(alTail(args), tailFlag, alCons(alCons(alHead(args), nil), stk))
	}
}

// Explicit-stack check returning true if a function contains any direct self-call outside tail position.
func xatTrWalk(fn any, stk any) any {
	if (stk == nil) {
		return nil
	} else {
		job := alHead(stk)
		rem := alTail(stk)
		expr := alHead(job)
		inTail := alTail(job)
		if (pairp(expr) == nil) {
			return xatTrWalk(fn, rem)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xatTrWalk(fn, xatTrPushAll(expr, nil, rem))
			} else {
				h := alStr(hd)
				if alEqual(h, "quote") {
					return xatTrWalk(fn, rem)
				} else if alEqual(h, "quasiquote") {
					s1 := func() any { if pairp(args) { return xatPushQqUnq([]any{alCons(alHead(args), 0)}, nil, rem) }; return rem }()
					return xatTrWalk(fn, s1)
				} else if alEqual(h, "if") {
					s1 := alCons(alCons(alHead(args), nil), rem)
					s2 := func() any { if pairp(alTail(args)) { return alCons(alCons(alHead(alTail(args)), inTail), s1) }; return s1 }()
					s3 := func() any { if pairp(alTail(alTail(args))) { return alCons(alCons(nth(2, args), inTail), s2) }; return s2 }()
					return xatTrWalk(fn, s3)
				} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
					__th_1 := rem
					__th_2 := xatTrPushLetRhss(alHead(args), __th_1)
					__th_3 := xatTrPushSeq(alTail(args), inTail, __th_2)
					return xatTrWalk(fn, __th_3)
				} else if (alEqual(h, "mv-let") || alEqual(h, "bind")) {
					s1 := func() any { if pairp(alTail(args)) { return alCons(alCons(alHead(alTail(args)), nil), rem) }; return rem }()
					s2 := func() any { if pairp(alTail(args)) { return xatTrPushSeq(alTail(alTail(args)), inTail, s1) }; return s1 }()
					return xatTrWalk(fn, s2)
				} else if (alEqual(h, "progn") || alEqual(h, "and") || alEqual(h, "or")) {
					return xatTrWalk(fn, xatTrPushSeq(args, inTail, rem))
				} else if alEqual(h, "cond") {
					return xatTrWalk(fn, xatTrPushCond(args, inTail, rem))
				} else if alEqual(h, "case") {
					s1 := func() any { if pairp(args) { return alCons(alCons(alHead(args), nil), rem) }; return rem }()
					s2 := func() any { if pairp(args) { return xatTrPushCase(alTail(args), inTail, s1) }; return s1 }()
					return xatTrWalk(fn, s2)
				} else if alEqual(h, "lambda") {
					return xatTrWalk(fn, xatTrPushAll(xatLambdaBody(alTail(args)), nil, rem))
				} else if alEqual(h, "->>") {
					return xatTrWalk(fn, xatTrPushThread(args, inTail, rem))
				} else if (alEqual(h, fn) && (inTail == nil)) {
					return true
				} else {
					return xatTrWalk(fn, xatTrPushAll(args, nil, rem))
				}
			}
		}
	}
}

// Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant.
// Audit the method clauses of an impl declaration for direct non-tail self-recursion, like any top-level def.
func xatTrImplClauses(cls any, bad any) any {
	if (pairp(cls) == nil) {
		return bad
	} else {
		f := alHead(cls)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alTruthy(xatIsDefunHead(alHead(f))) &&
			pairp(alTail(f)) &&
			(!(xatDefHdrSym(alHead(alTail(f))) == nil))) {
			fn := alStr(xatDefHdrSym(alHead(alTail(f))))
			body := xatDefunBody(f)
			return xatTrImplClauses(
				alTail(cls),
				func() any { if alTruthy(xatTrWalk(fn, xatTrPushSeq(body, true, nil))) { return alCons(fn, bad) }; return bad }(),
			)
		} else {
			return xatTrImplClauses(alTail(cls), bad)
		}
	}
}

// Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant, impl methods included.
func xatAuditTailRecLoop(forms any, bad any) any {
	if (forms == nil) {
		return reverse(bad)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("impl")) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			return xatAuditTailRecLoop(alTail(forms), xatTrImplClauses(xatImplClausesOf(f), bad))
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("trait")) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			return xatAuditTailRecLoop(
				alTail(forms),
				xatTrImplClauses(xatTraitMembers(alTail(alTail(f)), nil), bad),
			)
		} else if (pairp(f) && symbolp(alHead(f)) && alTruthy(xatIsDefunHead(alHead(f))) && pairp(alTail(f))) {
			hsym := xatDefHdrSym(alHead(alTail(f)))
			if (hsym == nil) {
				return xatAuditTailRecLoop(alTail(forms), bad)
			} else {
				fn := alStr(hsym)
				body := xatDefunBody(f)
				stk := xatTrPushSeq(body, true, nil)
				if alTruthy(xatTrWalk(fn, stk)) {
					return xatAuditTailRecLoop(alTail(forms), alCons(fn, bad))
				} else {
					return xatAuditTailRecLoop(alTail(forms), bad)
				}
			}
		} else {
			return xatAuditTailRecLoop(alTail(forms), bad)
		}
	}
}

// Entry point verifying zero non-tail direct self-recursion across the compiler source.
func xatAuditTailRec(forms any) any {
	return xatAuditTailRecLoop(forms, nil)
}

// Collect any compiler definition violating the strict `xa-` / `make-xa-` namespace prefix invariant.
func xatCheckNsLoop(names any, bad any) any {
	if (pairp(names) == nil) {
		return reverse(bad)
	} else {
		d := alHead(names)
		if (alTruthy(xatStartswith(d, "xa-")) || alTruthy(xatStartswith(d, "make-xa-"))) {
			return xatCheckNsLoop(alTail(names), bad)
		} else {
			return xatCheckNsLoop(alTail(names), alCons(d, bad))
		}
	}
}

// Collect any `type`/`struct` declaration name violating the strict `xa-` namespace prefix (disallowing `make-xa-`).
func xatCheckTypeNsLoop(tnames any, bad any) any {
	if (pairp(tnames) == nil) {
		return reverse(bad)
	} else {
		d := alHead(tnames)
		if alTruthy(xatStartswith(d, "xa-")) {
			return xatCheckTypeNsLoop(alTail(tnames), bad)
		} else {
			return xatCheckTypeNsLoop(alTail(tnames), alCons(d, bad))
		}
	}
}

// Advance past ASCII spaces and tabs when scanning sibling tool files for top-level definitions.
func xatSkipSp(s any, idx any, n any) any {
	if (idx >= n) {
		return idx
	} else {
		cc := alAt(s, idx)
		if ((cc == 32) || (cc == 9)) {
			return xatSkipSp(s, alWrap((idx + 1)), n)
		} else {
			return idx
		}
	}
}

// Scan to the end of a symbol token in raw source text for fast tool-defun harvesting.
func xatScanSymEnd(s any, idx any, n any) any {
	if (idx >= n) {
		return idx
	} else {
		cc := alAt(s, idx)
		if ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13) || (cc == 40) || (cc == 41)) {
			return idx
		} else {
			return xatScanSymEnd(s, alWrap((idx + 1)), n)
		}
	}
}

// Advance past whitespace and an optional `(` so generic `(def (name a) ...)` tool headers scan `name`.
func xatScanDefNameStart(s any, idx any, n any) any {
	i0 := xatSkipSp(s, idx, n)
	if ((i0 < n) && (alAt(s, i0) == 40)) {
		return xatSkipSp(s, alWrap((i0 + 1)), n)
	} else {
		return i0
	}
}

// Record a definition at `(`, recognizing the same four literal heads in one scan.
func xatScanDefAt(txt any, pos any, n any, fname any, sibMap any) any {
	kwLen := func() any {
		if alTruthy(stringEqAt(txt, pos, "(def ")) {
			return 5
		} else if alTruthy(stringEqAt(txt, pos, "(defun ")) {
			return 7
		} else if alTruthy(stringEqAt(txt, pos, "(defun-local ")) {
			return 13
		} else if alTruthy(stringEqAt(txt, pos, "(def- ")) {
			return 6
		} else {
			return 0
		}
	}()
	if (kwLen == 0) {
		return sibMap
	} else {
		st := xatScanDefNameStart(txt, alWrap((pos + kwLen)), n)
		en := xatScanSymEnd(txt, st, n)
		if (en > st) {
			nm := stringDowncase(alSub(txt, st, en))
			if alHas(sibMap, nm) {
				return sibMap
			} else {
				return alPut(sibMap, nm, fname)
			}
		} else {
			return sibMap
		}
	}
}

// Walk all newline-anchored definition candidates, preserving the first file for each name.
func xatScanDefLines(txt any, pos any, n any, fname any, sibMap any) any {
	hit := stringFind(txt, "\n(def", pos)
	if (hit < 0) {
		return sibMap
	} else {
		start := alWrap((hit + 1))
		return xatScanDefLines(txt, start, n, fname, xatScanDefAt(txt, start, n, fname, sibMap))
	}
}

// Harvest definition names at byte zero and after newlines without rescanning for each head.
func xatScanFileDefuns(txt any, fname any, sibMap any) any {
	n := alLen(txt)
	return xatScanDefLines(txt, 0, n, fname, xatScanDefAt(txt, 0, n, fname, sibMap))
}

// Scan every `.aln` file of one tools directory into a map of tool defun names to detect collisions with `src/`.
// !caps: !fs-ro
func xatScanSiblingsLoop(parentDir any, files any, sibMap any, fcnt any) (any, any) {
	if (files == nil) {
		return sibMap, fcnt
	} else {
		fn := alHead(files)
		if alTruthy(xatEndswith(fn, ".aln")) {
			p := xatPathJoin(parentDir, fn)
			st := sysStat(p)
			if ((!(st == nil)) && (nth(3, st) == nil)) {
				m2 := xatScanFileDefuns(readFile(p), fn, sibMap)
				return xatScanSiblingsLoop(parentDir, alTail(files), m2, alWrap((fcnt + 1)))
			} else {
				return xatScanSiblingsLoop(parentDir, alTail(files), sibMap, fcnt)
			}
		} else {
			return xatScanSiblingsLoop(parentDir, alTail(files), sibMap, fcnt)
		}
	}
}

// Fold xat-scan-siblings-loop over every `tools/<subdir>` shard directory (tools/cli holds the macOS compiler
// entrypoint and tools/scripts holds standalone scripts, so both are skipped), so future tool shards are collision-checked.
// !caps: !fs-ro
func xatScanToolSubdirsLoop(toolsDir any, entries any, sibMap any, fcnt any) (any, any) {
	if (entries == nil) {
		return sibMap, fcnt
	} else {
		e := alHead(entries)
		p := xatPathJoin(toolsDir, e)
		st := func() any { if (alEqual(e, "cli") || alEqual(e, "scripts") || alTruthy(xatStartswith(e, "."))) { return nil }; return sysStat(p) }()
		if ((!(st == nil)) && alTruthy(nth(3, st))) {
			m2, c2 := xatScanSiblingsLoop(p, sysReaddir(p), sibMap, fcnt)
			return xatScanToolSubdirsLoop(toolsDir, alTail(entries), m2, c2)
		} else {
			return xatScanToolSubdirsLoop(toolsDir, alTail(entries), sibMap, fcnt)
		}
	}
}

// Report any compiler `src/` definition name that collides with a `tools/*.aln` definition.
func xatFindCollisionsLoop(names any, sibMap any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		d := alHead(names)
		if alHas(sibMap, d) {
			return xatFindCollisionsLoop(alTail(names), sibMap, alCons(alCat(d, "@", alGet(sibMap, d)), acc))
		} else {
			return xatFindCollisionsLoop(alTail(names), sibMap, acc)
		}
	}
}

// Embedded-stdlib parity: the xa-std-* names defined by src/xa_stdlib.aln must equal
// those of the backtick-encoded chunks in src/xa_stdlib_embed.aln (xa-prep-embed-std
// rejects the compiler's own source otherwise).
// Recursively collect all string literals inside a parsed `xa-std-*-chunks` definition form.
func xatCollectStrs(f any, acc any) any {
	if stringp(f) {
		return alCons(f, acc)
	} else if pairp(f) {
		return xatCollectStrs(alTail(f), xatCollectStrs(alHead(f), acc))
	} else {
		return acc
	}
}

// Collect, in source order, every top-level def form whose name starts with the given prefix (e.g. `xa-std-embedded-chunks`).
// Lets `xa_stdlib_embed.aln` split its embedded chunks across multiple helper defs (`xa-std-embedded-chunks`,
// `xa-std-embedded-chunks-a`, `xa-std-embedded-chunks-b`, etc.) without losing byte-parity in Phase 0.
func xatFindDefFormsByPrefix(forms any, prefix any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		hsym := func() any { if (pairp(f) && pairp(alTail(f)) && symbolp(alHead(f)) && alTruthy(xatIsDefunHead(alHead(f)))) { return xatDefHdrSym(nth(1, f)) }; return nil }()
		hit := alAnd((!(hsym == nil)), func() any { return xatStartswith(alStr(hsym), prefix) })
		return xatFindDefFormsByPrefix(
			alTail(forms),
			prefix,
			func() any { if alTruthy(hit) { return alCons(f, acc) }; return acc }(),
		)
	}
}

// Fold `xat-collect-strs` over a list of def forms, preserving source order of the collected string literals.
func xatCollectStrsForms(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		return xatCollectStrsForms(alTail(forms), xatCollectStrs(alHead(forms), acc))
	}
}

// Decode escaped parens in runs, allocating one substring per run rather than one per byte.
func xatDecodeEmb(s any, i any, n any, tick any, dollar any, acc any) any {
	hit := func() any {
		if (tick < 0) {
			return dollar
		} else if ((dollar < 0) || (tick < dollar)) {
			return tick
		} else {
			return dollar
		}
	}()
	if (hit < 0) {
		return bytesConcat(reverse(alCons(alSub(s, i, n), acc)))
	} else {
		next := alWrap((hit + 1))
		tickP := (hit == tick)
		acc2 := alCons(func() any { if alTruthy(tickP) { return "(" }; return ")" }(), alCons(alSub(s, i, hit), acc))
		return xatDecodeEmb(
			s,
			next,
			n,
			func() any { if alTruthy(tickP) { return bytesFindByte(s, next, 96) }; return tick }(),
			func() any { if alTruthy(tickP) { return dollar }; return bytesFindByte(s, next, 36) }(),
			acc2,
		)
	}
}

// Extract all `xa-std-*` definition names from parsed stdlib forms.
func xatStdDefNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && pairp(alTail(f)) && symbolp(alHead(f)) && alTruthy(xatIsDefunHead(alHead(f)))) {
			hsym := xatDefHdrSym(nth(1, f))
			if ((!(hsym == nil)) && alTruthy(xatStartswith(alStr(hsym), "xa-std-"))) {
				return xatStdDefNames(alTail(forms), alCons(alStr(hsym), acc))
			} else {
				return xatStdDefNames(alTail(forms), acc)
			}
		} else {
			return xatStdDefNames(alTail(forms), acc)
		}
	}
}

// Find the first name absent from the indexed side of the embedded-stdlib parity check.
// local
func xatFirstMissing(xs []string, ys map[string]bool) *string {
	if (xs == nil) {
		return nil
	} else if (!(alHas(ys, alHead(xs)))) {
		return alSliceHeadOpt(xs)
	} else {
		return xatFirstMissing(alTail(xs), ys)
	}
}

// Verify `src/xa_stdlib.aln` and the decoded chunks in `src/xa_stdlib_embed.aln` define the exact same `xa-std-*` set.
// Accepts a single-def layout (`xa-std-embedded-chunks` / `xa-std-pvec-chunks`) or a multi-def split where
// the chunk strings are spread across any set of defs whose names start with those prefixes.
// !caps: !fs-ro
func xatCheckStdEmbedParity(dir any) any {
	srcForms := xaStdParseLisp(readFile(xatPathJoin(dir, "xa_stdlib.aln")))
	embForms := xaStdParseLisp(readFile(xatPathJoin(dir, "xa_stdlib_embed.aln")))
	c1s := xatFindDefFormsByPrefix(embForms, "xa-std-embedded-chunks", nil)
	c2s := xatFindDefFormsByPrefix(embForms, "xa-std-pvec-chunks", nil)
	if ((c1s == nil) || (c2s == nil)) {
		return "Phase 0 embedded-stdlib parity: chunk defs not found"
	} else {
		raw := stringJoin(reverse(xatCollectStrsForms(c2s, xatCollectStrsForms(c1s, nil))), "")
		dec := xatDecodeEmb(raw, 0, alLen(raw), bytesFindByte(raw, 0, 96), bytesFindByte(raw, 0, 36), nil)
		en := xatStdDefNames(xaStdParseLisp(dec), nil)
		sn := xatStdDefNames(srcForms, nil)
		m1 := xatFirstMissing(en, xatMapPutList(map[any]any{}, sn))
		m2 := func() any { if (m1 == nil) { return xatFirstMissing(sn, xatMapPutList(map[any]any{}, en)) }; return nil }()
		if alTruthy(m1) {
			return alCat("Phase 0 embedded-stdlib parity: ", m1, " is in xa_stdlib_embed.aln but missing from xa_stdlib.aln")
		} else if alTruthy(m2) {
			return alCat("Phase 0 embedded-stdlib parity: ", m2, " is in xa_stdlib.aln but missing from xa_stdlib_embed.aln")
		} else {
			return nil
		}
	}
}

// Check whether assembled compiler forms contain any `defmacro` requiring pre-expansion before auditing.
func xatFormsHasDefmacro(forms any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(forms)))), "defmacro")) {
		return true
	} else {
		return xatFormsHasDefmacro(alTail(forms))
	}
}

// Verify every `defmacro` in the compiler source obeys the `xa-` namespace prefix.
func xatCheckDefmacroNs(forms any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(forms)))), "defmacro") &&
		pairp(alTail(alHead(forms))) &&
		symbolp(alHead(alTail(alHead(forms))))) {
		nm := stringDowncase(alStr(alHead(alTail(alHead(forms)))))
		if alTruthy(xatStartswith(nm, "xa-")) {
			return xatCheckDefmacroNs(alTail(forms))
		} else {
			return nm
		}
	} else {
		return xatCheckDefmacroNs(alTail(forms))
	}
}

// Report whether any expected audit finding is absent from an issue list, so a selfcheck can demand several at once.
// local
func xatMissingAny(xs any, names any) any {
	if (names == nil) {
		return nil
	} else if (member(alHead(names), xs) == nil) {
		return true
	} else {
		return xatMissingAny(xs, alTail(names))
	}
}

// Collect a selfcheck fixture's def names (arity table discarded) for namespace and duplicate-name audits.
// local
func xatScNames(forms any) any {
	_, names := xatCollectAritiesLoop(forms, map[any]any{}, nil, map[any]any{})
	return names
}

// Statically audit a selfcheck fixture against its own arity table and return the issue list.
// local
func xatScAudit(forms any) any {
	ar, _ := xatCollectAritiesLoop(forms, map[any]any{}, nil, map[any]any{})
	return xatStaticAudit(forms, ar)
}

// Parse a known-good auditor fixture and return `(values err arities names tnames)`, where err tags the first
// false static, non-tail, or namespace finding (nil when the fixture audits clean).
// local
func xatScPositive(tag any, src any) (any, any, any, any) {
	forms := xaStdParseLisp(src)
	tnames := xatCollectTypeNamesLoop(forms, nil)
	tdecls := xatMapPutList(map[any]any{}, tnames)
	ar, names := xatCollectAritiesLoop(forms, map[any]any{}, nil, tdecls)
	iss := xatStaticAudit(forms, ar)
	tr := xatAuditTailRec(forms)
	ns := xatAppendList(xatCheckNsLoop(names, nil), xatCheckTypeNsLoop(tnames, nil))
	return func() any {
		if (!(iss == nil)) {
			return alCat(tag, " static issues: ", stringJoin(iss, ", "))
		} else if (!(tr == nil)) {
			return alCat(tag, " false non-tail: ", alHead(tr))
		} else if (!(ns == nil)) {
			return alCat(tag, " false ns: ", alHead(ns))
		} else {
			return nil
		}
	}(), ar, names, tnames
}

// Verify Phase 0 auditor handles Wave 1+2 syntax (generic defs, type aliases, generic structs, typed let/let*/lambda) while still catching real bugs.
func xatPhase0Wave12Selfcheck() any {
	okSrc := alCat("(type xa-Score i64)\n", "(type (xa-Tbl v) (map str v))\n", "(struct (xa-box a) (val a))\n", "(struct xa-sbox (val xa-Score))\n", "(struct xa-ubox (v !vec))\n", "(def (xa-w2-id a) ((x a)) -> a x)\n", "(def- (xa-w2-swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n", "(def (xa-w2-mk a) ((x a)) -> (xa-box a) (make-xa-box x))\n", "(def xa-w2-use ((xs (vec i64)) (u !vec)) -> i64\n", "  (let (((v (!vec i64)) xs)\n", "        ((sb xa-sbox) (make-xa-sbox 1))\n", "        ((ub xa-ubox) (make-xa-ubox u))\n", "        ((f (fn (i64) i64)) (lambda ((k i64)) -> i64 (+ k 1))))\n", "    (let* (((n i64) (vec-len v))\n", "           ((m (!map str i64)) (put (map) \"n\" (funcall f n))))\n", "      (xa-w2-id (+ (xa-sbox-val sb) (+ (vec-len (xa-ubox-v ub)) (get m \"n\")))))))\n")
	badNsForms := xaStdParseLisp("(type BadAlias i64)\n(type (BadGen v) (map str v))\n(type make-xa-bad i64)\n(def (bad-fn a) ((x a)) -> a x)\n")
	badImpForms := xaStdParseLisp("(def xa-imp-p (x . y) x)\n(def xa-imp-l (x) (let ((a 1) . b) a))\n(def xa-imp-b (x) 1 . 2)\n")
	btr := xatAuditTailRec(xaStdParseLisp("(def (xa-bad-rec a) ((x a)) -> a (+ 1 (xa-bad-rec x)))\n"))
	bns := xatAppendList(
		xatCheckNsLoop(xatScNames(badNsForms), nil),
		xatCheckTypeNsLoop(xatCollectTypeNamesLoop(badNsForms, nil), nil),
	)
	bvar := xatScAudit(xaStdParseLisp("(type xa-Env (map str i64))\n(def (xa-bad-var a) ((x a)) -> a (xa-Env y))\n"))
	blet := xatScAudit(xaStdParseLisp("(def xa-bad-let () (let (((123 i64) 1)) 1))\n(def xa-empty-let () (let))\n(def xa-nob-let () (let ((a 1))))\n"))
	btp := xatStaticAudit(
		xaStdParseLisp("(type (xa-dup-tp a a) (pair a a))\n(def (xa-bad-tp t) ((x i64)) x)\n"),
		map[any]any{},
	)
	bimp := xatScAudit(badImpForms)
	bimpTr := xatAuditTailRec(badImpForms)
	bdup := xatFindDupNamesLoop(
		xatScNames(xaStdParseLisp("(def (xa-dup a) ((x a)) -> a x)\n(def xa-dup (x) x)\n")),
		map[any]any{},
		nil,
	)
	bdupts := xatFindDupNamesLoop(
		xatCollectTypeNamesLoop(xaStdParseLisp("(type xa-ts i64)\n(struct xa-ts (a i64))\n"), nil),
		map[any]any{},
		nil,
	)
	toolScan := xatScanFileDefuns("(def (xa-coll a) ((x a)) -> a x)\n", "t.aln", map[any]any{})
	okErr, _, okNames, okTnames := xatScPositive("positive", okSrc)
	okDup := xatFindDupNamesLoop(okNames, map[any]any{}, nil)
	okTdup := xatFindDupNamesLoop(okTnames, map[any]any{}, nil)
	if alTruthy(okErr) {
		return okErr
	} else if (!(okDup == nil)) {
		return alCat("positive false dup: ", alHead(okDup))
	} else if (!(okTdup == nil)) {
		return alCat("positive false type dup: ", alHead(okTdup))
	} else if (member("xa-bad-rec", btr) == nil) {
		return "missed non-tail self-rec in generic def"
	} else if alTruthy(xatMissingAny(bns, []any{"bad-fn", "badalias", "badgen", "make-xa-bad"})) {
		return "missed namespace violation on generic def or type alias"
	} else if alTruthy(xatMissingAny(bvar, []any{"xa-bad-var:unknown:xa-env", "xa-bad-var:unbound:y"})) {
		return "missed unknown type-alias call or unbound runtime var"
	} else if alTruthy(xatMissingAny(blet, []any{"xa-bad-let:bad_let", "xa-empty-let:bad_let", "xa-nob-let:bad_let"})) {
		return "missed malformed/empty let binding"
	} else if alTruthy(xatMissingAny(btp, []any{"type:bad_decl", "def:bad_hdr"})) {
		return "missed duplicate/reserved type parameter"
	} else if (alTruthy(xatMissingAny(bimp, []any{"xa-imp-p:bad_params", "xa-imp-l:bad_let", "xa-imp-b:bad_body"})) ||
		(!(bimpTr == nil))) {
		return "improper list audit mismatch"
	} else if (member("xa-dup", bdup) == nil) {
		return "missed duplicate def across generic/plain headers"
	} else if (member("xa-ts", bdupts) == nil) {
		return "missed type vs struct name collision"
	} else if (alHas(toolScan, "xa-coll") == nil) {
		return "missed generic def in tools collision scanner"
	} else {
		return nil
	}
}

