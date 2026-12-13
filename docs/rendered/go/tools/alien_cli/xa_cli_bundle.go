// [Alien pure view (go) | 223 fns, 0 structs | 96 effectful]
// effects: sys-exec=5, io=2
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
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

// Fold an ASCII uppercase byte (A-Z) to lowercase (a-z).
func xacAsciiTolower(c int64) int64 {
	if ((c >= 65) && (c <= 90)) {
		return alWrap((c + 32))
	} else {
		return c
	}
}

// Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token.
func xacMatchDefmacroAtP(s string, i int64, n int64) bool {
	return ((alWrap((i + 8)) <= n) &&
		(xacAsciiTolower(alAt(s, i)) == 100) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 1)))) == 101) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 2)))) == 102) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 3)))) == 109) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 4)))) == 97) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 5)))) == 99) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 6)))) == 114) &&
		(xacAsciiTolower(alAt(s, alWrap((i + 7)))) == 111) &&
		((alWrap((i + 8)) == n) || alTruthy(xacIsDelim(alAt(s, alWrap((i + 8)))))))
}

// Decode a backslash escape character inside a '|...|' escaped Alien symbol.
func xacBarUnescChar(c int64) int64 {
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

// Return the expected lowercase ASCII byte at position pos of the keyword 'defmacro'.
func xacDefmacroByte(pos int64) int64 {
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

// Scan a '|...|' escaped symbol to check whether its unescaped spelling is 'defmacro'.
func xacScanBarDefmacro(s string, idx int64, n int64, pos int64, ok bool) struct{ Head bool; Tail int64 } {
	if (idx >= n) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: n}
	} else {
		cc := alAt(s, idx)
		if (cc == 124) {
			return struct{ Head bool; Tail int64 }{Head: alAnd(ok, func() any { return (pos == 8) }), Tail: alWrap((idx + 1))}
		} else if (cc == 92) {
			if (alWrap((idx + 1)) >= n) {
				return struct{ Head bool; Tail int64 }{Head: nil, Tail: n}
			} else {
				uc := xacBarUnescChar(alAt(s, alWrap((idx + 1))))
				nok := alAnd(ok, func() any { return ((pos < 8) && (xacAsciiTolower(uc) == xacDefmacroByte(pos))) })
				return xacScanBarDefmacro(s, alWrap((idx + 2)), n, alWrap((pos + 1)), nok)
			}
		} else {
			nok := alAnd(ok, func() any { return ((pos < 8) && (xacAsciiTolower(cc) == xacDefmacroByte(pos))) })
			return xacScanBarDefmacro(s, alWrap((idx + 1)), n, alWrap((pos + 1)), nok)
		}
	}
}

// Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro token.
func xacMayHaveDefmacroLoop(s string, i int64, n int64, prevDelim bool) bool {
	if (i >= n) {
		return nil
	} else {
		cc := alAt(s, i)
		if (cc == 59) {
			return xacMayHaveDefmacroLoop(s, xacSkipComment(s, alWrap((i + 1)), n), n, true)
		} else if (cc == 34) {
			return xacMayHaveDefmacroLoop(s, xacSkipStrBytes(s, alWrap((i + 1)), n), n, true)
		} else if (alTruthy(prevDelim) && (cc == 124)) {
			res := xacScanBarDefmacro(s, alWrap((i + 1)), n, 0, true)
			if alTruthy(alHead(res)) {
				return true
			} else {
				return xacMayHaveDefmacroLoop(s, alTail(res), n, true)
			}
		} else if alTruthy(xacIsDelim(cc)) {
			return xacMayHaveDefmacroLoop(s, alWrap((i + 1)), n, true)
		} else if (alTruthy(prevDelim) && alTruthy(xacMatchDefmacroAtP(s, i, n))) {
			return true
		} else {
			return xacMayHaveDefmacroLoop(s, alWrap((i + 1)), n, nil)
		}
	}
}

// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
func xacSkipShebang(s string, n int64) int64 {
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

// Conservative fast check determining whether a source file may contain a defmacro form needing expansion.
func xacMayHaveDefmacroP(s any) bool {
	if (s == nil) {
		return nil
	} else if ((bytesFindByte(s, 0, 124) < 0) && (stringFind(stringDowncase(s), "defmacro", 0) < 0)) {
		return nil
	} else {
		n := alLen(s)
		return xacMayHaveDefmacroLoop(s, xacSkipShebang(s, n), n, true)
	}
}

// Check the CLI and environment bypasses using a single /proc/self/environ read before looking at the cache filesystem.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroCacheEnabledP(opts XacOpts) bool {
	if alTruthy(alGet(opts, "no-macro-cache")) {
		return nil
	} else {
		eb := xacReadProcEnv()
		return ((!(alEqual(xacEnvInBuf(eb, "NO_CACHE"), "1"))) &&
			(!(alEqual(xacEnvInBuf(eb, "ALIEN_NO_MACRO_CACHE"), "1"))) &&
			(!(alEqual(xacEnvInBuf(eb, "ALIEN_NO_DERIVED_CACHE"), "1"))) &&
			(!(alEqual(xacEnvInBuf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1"))))
	}
}

// Treat an empty override as unset so cache directory precedence is unambiguous.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroCacheEnv(name string) any {
	value := xacGetenv(name)
	if (alTruthy(value) && (alLen(value) > 0)) {
		return value
	} else {
		return nil
	}
}

// Build the ordered list of `(abs-path . make-parent)` macro-cache directory candidates.
// Explicit overrides return at most one candidate (no silent fallback on an unsafe/relative override).
// Default discovery prefers `$HOME/.cache/alien-macros`, falling back to `$HOME/.alien-macros` and
// `$XDG_RUNTIME_DIR/alien-macros` when `$HOME/.cache` is group/world-writable (e.g., mode 2775).
// local
// !caps: (!fs-ro !exec !try)
func xacMacroCacheRoots() []any {
	direct := xacMacroCacheEnv("ALIEN_MACRO_CACHE")
	if alTruthy(direct) {
		if alTruthy(xacAbsPathP(direct)) {
			return []any{alCons(direct, nil)}
		} else {
			panic("non-exhaustive")
		}
	} else {
		derived := xacMacroCacheEnv("ALIEN_DERIVED_CACHE")
		if alTruthy(derived) {
			if alTruthy(xacAbsPathP(derived)) {
				return []any{alCons(xacPathJoin(derived, "macros"), true)}
			} else {
				panic("non-exhaustive")
			}
		} else {
			xdg := xacMacroCacheEnv("XDG_CACHE_HOME")
			if alTruthy(xacAbsPathP(xdg)) {
				return []any{alCons(xacPathJoin(xdg, "alien-macros"), nil)}
			} else {
				home := xacMacroCacheEnv("HOME")
				rt := xacMacroCacheEnv("XDG_RUNTIME_DIR")
				c2 := func() any { if alTruthy(xacAbsPathP(rt)) { return []any{alCons(xacPathJoin(rt, "alien-macros"), nil)} }; return nil }()
				c1 := func() any { if alTruthy(xacAbsPathP(home)) { return alCons(alCons(xacPathJoin(home, ".cache/alien-macros"), true), alCons(alCons(xacPathJoin(home, ".alien-macros"), nil), c2)) }; return c2 }()
				return c1
			}
		}
	}
}

// Linux only exposes mode through sys-lstat. Without DAC bypass, successful search of
// a mode-0700 directory proves ownership (POSIX ACL masks also exclude group/named users).
// local
// !caps: (!fs-ro !try)
func xacMacroCacheDacP() bool {
	r := xaTry(
		func() any {
			return readFile("/proc/self/status")
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		s := alAt(r, 1)
		i := stringFind(s, "\nCapEff:\t", 0)
		end := func() any { if (i < 0) { return -1 }; return bytesFindByte(s, alWrap((i + 9)), 10) }()
		return ((end == alWrap((i + 25))) &&
			(i >= 0) &&
			alTruthy(func() any {
				c := alAt(s, alWrap((end - 1)))
				return ((c == 48) || (c == 49) || (c == 56) || (c == 57))
			}()))
	} else {
		panic("non-exhaustive")
	}
}

// Verify every directory component, returning the first missing path if safe to create.
// A standard sticky temp directory must be followed by a private, searchable directory.
// local
// !caps: (!fs-ro !try)
func xacMacroDirState(parent string, segs XacStrlist, sticky bool) any {
	dir := xacPathJoin(parent, alHead(segs))
	st := xacTryLstat(dir)
	if (st == nil) {
		return dir
	} else {
		mode := nth(2, st)
		if (!(alTruthy(nth(3, st)))) {
			return alSym("unsafe")
		} else if ((alTruthy(sticky) || (alTail(segs) == nil)) &&
			(!(((mode & 4095) == 448) && alTruthy(xacTryLstat(alCat(dir, "/.")))))) {
			return alSym("unsafe")
		} else if (alTail(segs) == nil) {
			return alSym("ready")
		} else if ((mode & 18) == 0) {
			return xacMacroDirState(dir, alTail(segs), nil)
		} else if ((alEqual(dir, "/tmp") || alEqual(dir, "/var/tmp") || alEqual(dir, "/dev/shm")) &&
			(!((mode & 512) == 0)) &&
			alTruthy(xacProtectedSymlinksP())) {
			return xacMacroDirState(dir, alTail(segs), true)
		} else {
			return alSym("unsafe")
		}
	}
}

// Create one component at a time; never chmod or mark an existing user directory.
// local
// !caps: !exec
func xacMacroCreateDir(dir string, leaf bool) any {
	return sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"PATH=/usr/bin:/bin:/usr/local/bin; unset -f mkdir chmod printf 2>/dev/null; umask 077; if mkdir -- \"$1\"; then chmod -- 00700 \"$1\" 2>/dev/null || chmod -- 0700 \"$1\" || exit; if [ \"$2\" = yes ]; then printf '%s\\n' 'Alien macro cache' > \"$1/.alien-cache-marker\"; fi; fi",
			"_",
			dir,
			func() any { if alTruthy(leaf) { return "yes" }; return "no" }(),
		},
		"",
	)
}

// Only create the leaf and, for a managed path, its immediate parent. Recheck after each creation.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroEnsureDir(dir string, segs XacStrlist, makeParent bool) any {
	state := xacMacroDirState("/", segs, nil)
	if alEq(state, alSym("ready")) {
		return dir
	} else if alEqual(state, dir) {
		xaTry(
			func() any {
				return xacMacroCreateDir(dir, true)
			},
		)
		if alEq(xacMacroDirState("/", segs, nil), alSym("ready")) {
			return dir
		} else {
			return nil
		}
	} else if (alTruthy(makeParent) && alEqual(state, xacPathParent(dir))) {
		xaTry(
			func() any {
				return xacMacroCreateDir(state, nil)
			},
		)
		return xacMacroEnsureDir(dir, segs, nil)
	} else {
		return nil
	}
}

// Try each `(abs-path . make-parent)` candidate in order until one passes every safety check.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroTryRoots(roots []any) any {
	if (roots == nil) {
		return nil
	} else {
		root := alHead(roots)
		abs := alHead(root)
		segs := xacSplitPathSegs(abs)
		ready := func() any { if (alTruthy(segs) && (!alTruthy(xacHasBadPathCtrlP(abs))) && (!alTruthy(xacHasDotSegP(segs)))) { return xacMacroEnsureDir(alCat("/", stringJoin(segs, "/")), segs, alTail(root)) }; return nil }()
		if alTruthy(ready) {
			return ready
		} else {
			return xacMacroTryRoots(alTail(roots))
		}
	}
}

// Return a private, searchable cache directory or nil. Unsafe and unsupported hosts miss silently.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroCacheDir(opts XacOpts) any {
	if (alTruthy(xacMacroCacheEnabledP(opts)) && alTruthy(xacMacroCacheDacP())) {
		return xacMacroTryRoots(xacMacroCacheRoots())
	} else {
		return nil
	}
}

// Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars.
// local
func xacMacroHexLoop(raw string, i int64, acc XacStrlist) string {
	if (i == 32) {
		return bytesConcat(reverse(acc))
	} else {
		b := alAt(raw, i)
		return xacMacroHexLoop(
			raw,
			alWrap((i + 1)),
			alCons(xacHexNibble((b & 15)), alCons(xacHexNibble(alShr(b, 4)), acc)),
		)
	}
}

// Format the SHA-256 of source bytes without delegating to a subprocess.
func xacMacroDigest(src string) string {
	return xacMacroHexLoop(sha256(src), 0, nil)
}

// Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`).
// local
func xacMacroHex64Loop(s string, i int64) bool {
	if (i == 64) {
		return true
	} else {
		c := alAt(s, i)
		if (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102))) {
			return xacMacroHex64Loop(s, alWrap((i + 1)))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Split stdout lines from a batched stat invocation, ignoring a single trailing newline.
// local
func xacStatSplitLines(s string, i int64, n int64, acc XacStrlist) XacStrlist {
	if (i >= n) {
		return reverse(acc)
	} else {
		nl := bytesFindByte(s, i, 10)
		end := func() any { if (nl < 0) { return n }; return nl }()
		ln := xacTrim(alSub(s, i, end))
		return xacStatSplitLines(
			s,
			func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }(),
			n,
			alCons(ln, acc),
		)
	}
}

// Stat metadata for multiple paths in one `/usr/bin/stat` call, returning matching lines or nil on error.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroStatFps(paths XacStrlist) any {
	if (paths == nil) {
		return nil
	} else {
		cmd := func() any { if alTruthy(xacHostIsMacosP()) { return append([]any{"/usr/bin/stat", "-L", "-f", "%d:%i:%z:%m:%c:%Xp", "--"}, paths) }; return append([]any{"/usr/bin/stat", "-Lc", "%d:%i:%s:%y:%z:%f", "--"}, paths) }()
		ex := sysExec(cmd, "")
		if (!(alHead(ex) == 0)) {
			return nil
		} else {
			raw := nth(1, ex)
			lines := xacStatSplitLines(raw, 0, alLen(raw), nil)
			if (alLen(lines) == alLen(paths)) {
				return lines
			} else {
				return nil
			}
		}
	}
}

// Stat metadata for large (>256 KiB) compiler binaries capturing device, inode, size, mtime/ctime (ns on Linux), and mode.
// local
// !caps: (!fs-ro !exec !try)
func xacMacroCompilerStatFp(path string) any {
	lines := xacMacroStatFps([]any{path})
	if (pairp(lines) && (alLen(alHead(lines)) > 0)) {
		return alHead(lines)
	} else {
		return nil
	}
}

// Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption.
// local
// !caps: (!fs-ro !try)
func xacMacroReadCompSha(cf string) any {
	st := xacTryLstat(cf)
	if (alTruthy(st) && (nth(2, st) == 33152) && (alHead(st) == 64)) {
		r := xaTry(
			func() any {
				return readFile(cf)
			},
		)
		if (alEq(alAt(r, 0), alSym("ok")) &&
			stringp(alAt(r, 1)) &&
			(alLen(alAt(r, 1)) == 64) &&
			alTruthy(xacMacroHex64Loop(alAt(r, 1), 0))) {
			return alAt(r, 1)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Collect `comp_<64hex>.sha256` sidecar filenames in the macro cache dir for bounded pruning.
// local
func xacMacroCompFiles(names XacStrlist, acc XacStrlist) XacStrlist {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		ok := alAnd(
			(alLen(name) == 76),
			func() any {
				return alAnd(
					xacStartsWithP(name, "comp_"),
					func() any {
						return alAnd(
							xacStrEndsWithP(name, ".sha256"),
							func() any {
								return xacMacroHex64Loop(alSub(name, 5, 69), 0)
							},
						)
					},
				)
			},
		)
		return xacMacroCompFiles(
			alTail(names),
			func() any { if alTruthy(ok) { return alCons(name, acc) }; return acc }(),
		)
	}
}

// Unlink excess `comp_*.sha256` sidecars beyond the small per-directory cap, never removing `keep`.
// local
// !caps: !fs
func xacMacroPruneCompLoop(dir string, files XacStrlist, keep string, excess int64) any {
	if ((files == nil) || (excess <= 0)) {
		return nil
	} else {
		p := xacPathJoin(dir, alHead(files))
		rm := func() any {
			if alEqual(p, keep) {
				return 0
			} else if alTruthy(sysUnlink(p)) {
				return 1
			} else {
				return 0
			}
		}()
		return xacMacroPruneCompLoop(dir, alTail(files), keep, alWrap((excess - rm)))
	}
}

// Atomically publish a cached compiler SHA-256 sidecar (mode 0600) and cap total `comp_*.sha256` files at 16.
// local
// !caps: (!fs !try)
func xacMacroPublishCompSha(dir string, cf string, digest string) any {
	id := xacReadProcUuid()
	if alTruthy(id) {
		tmp := xacPathJoin(dir, alCat(".tmp.", id, ".sha256"))
		_ = xaTry(
			func() any {
				if (alTruthy(bytesWriteFile(digest, tmp, 384)) && alTruthy(sysRename(tmp, cf))) {
					cfs := xacMacroCompFiles(sysReaddir(dir), nil)
					n := alLen(cfs)
					if (n > 16) {
						return xacMacroPruneCompLoop(dir, cfs, cf, alWrap((n - 16)))
					} else {
						return nil
					}
				} else {
					return nil
				}
			},
		)
		sysUnlink(tmp)
		return nil
	} else {
		return nil
	}
}

// Hash small compilers/wrappers (<=256 KiB) directly in-process with zero forks; cache full SHA-256 of larger
// binaries (<=64 MiB) in a private `comp_*.sha256` sidecar keyed by `(path, dev:ino:size:mtime_ns:ctime_ns:mode)`,
// reusing an optional precomputed stat fingerprint `pre-sfp` to avoid duplicate `/usr/bin/stat` forks.
// local
// !caps: (!fs !exec !try)
func xacMacroCompilerDigestFp(dir string, path string, size int64, preSfp any) any {
	r := xaTry(
		func() any {
			if (size <= 262144) {
				body := readFile(path)
				if (alLen(body) == size) {
					return xacMacroDigest(body)
				} else {
					return nil
				}
			} else {
				sfp := func() any { if (stringp(preSfp) && (alLen(preSfp) > 0)) { return preSfp }; return xacMacroCompilerStatFp(path) }()
				if (sfp == nil) {
					return nil
				} else if (size > 67108864) {
					return alCat("stat:", sfp)
				} else {
					cf := xacPathJoin(
						dir,
						alCat("comp_", xacMacroDigest(alCat("comp-sha-v1\n", path, "\n", sfp)), ".sha256"),
					)
					hit := xacMacroReadCompSha(cf)
					if stringp(hit) {
						return hit
					} else {
						body := readFile(path)
						if ((alLen(body) == size) && alEqual(sfp, xacMacroCompilerStatFp(path))) {
							h := xacMacroDigest(body)
							xacMacroPublishCompSha(dir, cf, h)
							return h
						} else {
							return nil
						}
					}
				}
			}
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Compute or load the verified compiler binary SHA-256 digest without a precomputed stat fingerprint.
// local
// !caps: (!fs !exec !try)
func xacMacroCompilerDigest(dir string, path string, size int64) any {
	return xacMacroCompilerDigestFp(dir, path, size, nil)
}

// Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
// optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
// local
// !caps: (!fs !exec !try)
func xacMacroContextWith(opts XacOpts, compiler string, preComp any) any {
	dir := xacMacroCacheDir(opts)
	reuse := alAnd(
		dir,
		func() any {
			return alAnd(
				preComp,
				func() any {
					return (stringp(alAt(preComp, 0)) &&
						stringp(alAt(preComp, 2)) &&
						alEqual(alAt(preComp, 1), xacTryStat(alAt(preComp, 0))))
				},
			)
		},
	)
	path := func() any {
		if (dir == nil) {
			return nil
		} else if alTruthy(reuse) {
			return alAt(preComp, 0)
		} else {
			return xacRealpath(compiler)
		}
	}()
	st := func() any {
		if (path == nil) {
			return nil
		} else if alTruthy(reuse) {
			return alAt(preComp, 1)
		} else {
			return xacTryStat(path)
		}
	}()
	digest := func() any {
		if (st == nil) {
			return nil
		} else if alTruthy(reuse) {
			return alAt(preComp, 2)
		} else if alTruthy(xacStatRegularP(st)) {
			return xacMacroCompilerDigest(dir, path, alHead(st))
		} else {
			return nil
		}
	}()
	mode := func() any { if alTruthy(alGet(opts, "acr")) { return "acr" }; return "stock" }()
	if (alTruthy(digest) && alEqual(st, xacTryStat(path))) {
		return alCons(dir, formatSexp([]any{path, st, digest, mode}))
	} else {
		return nil
	}
}

// Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`).
// Failed probes bypass caching, and ACR vs non-ACR cache entries stay strictly isolated.
// local
// !caps: (!fs !exec !try)
func xacMacroContext(opts XacOpts, compiler string) any {
	return xacMacroContextWith(opts, compiler, nil)
}

// Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct.
// local
func xacMacroKey(ctx any, kind string, src string) string {
	return xacMacroDigest(alCat(func() any { if alEqual(kind, "prog") { return "alien-macro-cache-v7\n" }; return "alien-macro-cache-v5\n" }(), kind, "\n", alTail(ctx), "\n", src))
}

// Give an entry's payload and sidecar the same basename.
// local
func xacMacroEntry(ctx any, kind string, key string) string {
	return xacPathJoin(alHead(ctx), alCat(kind, "_", key))
}

// Verify a private regular payload and its exact digest; return bytes, never an unchecked path.
// local
// !caps: (!fs-ro !try)
func xacMacroRead(entry string) any {
	src := alCat(entry, ".aln")
	sum := alCat(entry, ".sha256")
	ss := xacTryLstat(sum)
	ps := func() any { if (alTruthy(ss) && (nth(2, ss) == 33152) && (alHead(ss) == 64)) { return xacTryLstat(src) }; return nil }()
	if (alTruthy(ps) && (nth(2, ps) == 33152) && (alHead(ps) <= 33554432)) {
		r := xaTry(
			func() any {
				body := readFile(src)
				if alEqual(readFile(sum), xacMacroDigest(body)) {
					return body
				} else {
					return nil
				}
			},
		)
		if alEq(alAt(r, 0), alSym("ok")) {
			return alAt(r, 1)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Identify only entries in this cache's namespace for best-effort bounded pruning.
// local
func xacMacroPruneStems(names XacStrlist, acc XacStrlist) XacStrlist {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		n := alLen(name)
		suffix := func() any {
			if alTruthy(xacStrEndsWithP(name, ".aln")) {
				return 4
			} else if alTruthy(xacStrEndsWithP(name, ".sha256")) {
				return 7
			} else {
				return 0
			}
		}()
		stem := alSub(name, 0, alWrap((n - suffix)))
		valid := alAnd(
			(suffix > 0),
			func() any {
				return alAnd(
					alOr(
						alAnd((alLen(stem) == 68), func() any { return xacStartsWithP(stem, "mod_") }),
						func() any {
							return alAnd(
								(alLen(stem) == 69),
								func() any {
									return alOr(xacStartsWithP(stem, "skip_"), func() any { return xacStartsWithP(stem, "prog_") })
								},
							)
						},
					),
					func() any {
						return xacUuidCharsP(stem, alWrap((alLen(stem) - 64)), alLen(stem))
					},
				)
			},
		)
		return xacMacroPruneStems(
			alTail(names),
			func() any { if alTruthy(valid) { return alCons(stem, acc) }; return acc }(),
		)
	}
}

// Remove cache pairs when the number of artifact files exceeds twice the entry budget.
// local
// !caps: !fs
func xacMacroPruneLoop(dir string, stems XacStrlist, keep string, excess int64) any {
	if ((stems == nil) || (excess <= 0)) {
		return nil
	} else {
		entry := xacPathJoin(dir, alHead(stems))
		removed := func() any { if alEqual(entry, keep) { return 0 }; return alWrap((func() any { if alTruthy(sysUnlink(alCat(entry, ".aln"))) { return 1 }; return 0 }() + func() any { if alTruthy(sysUnlink(alCat(entry, ".sha256"))) { return 1 }; return 0 }())) }()
		return xacMacroPruneLoop(dir, alTail(stems), keep, alWrap((excess - removed)))
	}
}

// Reap only regular staging files in our namespace that predate this publication by at least a day.
// local
// !caps: (!fs !try)
func xacMacroPruneTemps(dir string, names XacStrlist, cutoff int64) any {
	if (names == nil) {
		return nil
	} else {
		name := alHead(names)
		n := alLen(name)
		end := func() any {
			if alTruthy(xacStrEndsWithP(name, ".aln")) {
				return alWrap((n - 4))
			} else if alTruthy(xacStrEndsWithP(name, ".sha256")) {
				return alWrap((n - 7))
			} else {
				return 0
			}
		}()
		if ((end >= 41) &&
			(end <= 69) &&
			alTruthy(xacStartsWithP(name, ".tmp.")) &&
			alTruthy(xacUuidCharsP(name, 5, end))) {
			path := xacPathJoin(dir, name)
			st := xacTryLstat(path)
			if (alTruthy(xacStatRegularP(st)) && (nth(1, st) < cutoff)) {
				sysUnlink(path)
			}
		}
		return xacMacroPruneTemps(dir, alTail(names), cutoff)
	}
}

// Publish checked pairs atomically. A corrupt pair is replaced, not unlinked by racing readers.
// local
// !caps: (!fs !try)
func xacMacroPublish(ctx any, entry string, body string) any {
	id := func() any { if (alLen(body) <= 33554432) { return xacReadProcUuid() }; return nil }()
	if alTruthy(id) {
		dir := alHead(ctx)
		tmp := xacPathJoin(dir, alCat(".tmp.", id))
		s := alCat(tmp, ".sha256")
		p := alCat(tmp, ".aln")
		_ = xaTry(
			func() any {
				if (alTruthy(bytesWriteFile(xacMacroDigest(body), s, 384)) &&
					alTruthy(bytesWriteFile(body, p, 384)) &&
					alTruthy(sysRename(s, alCat(entry, ".sha256"))) &&
					alTruthy(sysRename(p, alCat(entry, ".aln")))) {
					names := sysReaddir(dir)
					published := xacTryLstat(alCat(entry, ".aln"))
					stems := xacMacroPruneStems(names, nil)
					n := alLen(stems)
					if alTruthy(published) {
						xacMacroPruneTemps(dir, names, (nth(1, published) - 86400))
					}
					if (n > 1024) {
						return xacMacroPruneLoop(dir, stems, entry, alWrap((n - 1024)))
					} else {
						return nil
					}
				} else {
					return nil
				}
			},
		)
		sysUnlink(s)
		sysUnlink(p)
		return nil
	} else {
		return nil
	}
}

// Delete only private staging files or directories. Cache entries are never passed to cleanup.
// !caps: (!fs !exec !try)
func xacCleanupSourceStage(pair any) any {
	if alTruthy(pair) {
		tok := alHead(pair)
		if alEq(tok, alSym("file")) {
			_ = xaTry(
				func() any {
					return sysUnlink(alTail(pair))
				},
			)
			return nil
		} else {
			return xacRmTempDir(tok)
		}
	} else {
		return nil
	}
}

// Snapshot source in private staging so a later cache replacement or prune cannot change compiler input.
// !caps: (!fs !exec !try)
func xacStageSource(src string) XacResult[any] {
	sf := xacAllocStagingFile(xacTmpBase(), src)
	if alTruthy(sf) {
		return alCons(true, sf)
	} else {
		return xacLetOkWith(
			e(alCons(nil, e)),
			dir(xacMktempDir("xa_cli_src"))(),
			func() any {
				path := xacPathJoin(dir, "source.aln")
				r := xaTry(
					func() any {
						return bytesWriteFile(src, path, 384)
					},
				)
				if alEq(alAt(r, 0), alSym("ok")) {
					return alCons(true, alCons(dir, path))
				} else {
					xacRmTempDir(dir)
					return alCons(nil, "cannot write temporary source")
				}
			}(),
		)
	}
}

// Run the native pure macro expander, preserving the subprocess's status and diagnostics.
// local
// !caps: !exec
func xacMacroRun(runner any, entry string, path string) any {
	return sysExec(
		append(alHead(runner), []any{alTail(runner), "--call", entry, "--aln-file-arg", path, "--raw"}),
		"",
	)
}

// Expand the exact bytes used as the cache key, not an input path that may have changed.
// local
// !caps: (!fs !exec !try)
func xacMacroRunSnapshot(runner any, entry string, src string) any {
	st := xacStageSource(src)
	if alTruthy(alHead(st)) {
		pair := alTail(st)
		r := xaTry(
			func() any {
				return xacMacroRun(runner, entry, alTail(pair))
			},
		)
		xacCleanupSourceStage(pair)
		if alEq(alAt(r, 0), alSym("ok")) {
			return alAt(r, 1)
		} else {
			return []any{1, "", formatSexp(alAt(r, 1))}
		}
	} else {
		return []any{1, "", alTail(st)}
	}
}

// Collect exported macro names of a module from its `(export ...)` headers and local macro set `mset`.
// local
func xacT2ExportedMacs(hdrs []any, mset XacStrset, acc XacStrlist) XacStrlist {
	if ((hdrs == nil) || (alLen(mset) == 0)) {
		return acc
	} else {
		h := alHead(hdrs)
		if (pairp(h) && symbolp(alHead(h)) && alEqual(stringDowncase(alStr(alHead(h))), "export")) {
			syms := alTail(h)
			if (pairp(syms) && symbolp(alHead(syms)) && alEqual(alStr(alHead(syms)), "*")) {
				return mapKeys(mset)
			} else {
				return xacT2ExportedMacs(alTail(hdrs), mset, xacT2FilterMacs(syms, mset, acc))
			}
		} else {
			return xacT2ExportedMacs(alTail(hdrs), mset, acc)
		}
	}
}

// Keep symbols in `syms` that belong to `mset`.
// local
func xacT2FilterMacs(syms any, mset XacStrset, acc XacStrlist) XacStrlist {
	if (!pairp(syms)) {
		return acc
	} else {
		s := alHead(syms)
		return xacT2FilterMacs(
			alTail(syms),
			mset,
			func() any { if (symbolp(s) && (!(s == nil)) && alHas(mset, stringDowncase(alStr(s)))) { return alCons(stringDowncase(alStr(s)), acc) }; return acc }(),
		)
	}
}

// Add `<pfx>/<m>` (or bare `<m>` when `pfx` is `""`) for each macro name `m` in `ms` into `acc`.
// local
func xacT2PutMacTargets(ms XacStrlist, pfx string, onlySet any, acc XacStrset) XacStrset {
	if (ms == nil) {
		return acc
	} else {
		m := alHead(ms)
		keep := ((onlySet == nil) || alHas(onlySet, m))
		k := func() any { if (alLen(pfx) == 0) { return m }; return alCat(pfx, "/", m) }()
		return xacT2PutMacTargets(
			alTail(ms),
			pfx,
			onlySet,
			func() any { if alTruthy(keep) { return alPut(acc, k, true) }; return acc }(),
		)
	}
}

// Parse `(import D [:as A] [:only (...)])` options into `(cons alias-or-nil only-set-or-nil)` for Tier-2 analysis.
// local
func xacT2ImpOpts(opts any, alias any, onlySet any) struct{ Head any; Tail any } {
	if (!(pairp(opts) && symbolp(alHead(opts)) && pairp(alTail(opts)))) {
		return struct{ Head any; Tail any }{Head: alias, Tail: onlySet}
	} else {
		k := stringDowncase(alStr(alHead(opts)))
		if (alEqual(k, ":as") && symbolp(alHead(alTail(opts))) && (!(alHead(alTail(opts)) == nil))) {
			return xacT2ImpOpts(alTail(alTail(opts)), stringDowncase(alStr(alHead(alTail(opts)))), onlySet)
		} else if alEqual(k, ":only") {
			return xacT2ImpOpts(alTail(alTail(opts)), alias, xacMacAddSymList(alHead(alTail(opts)), map[any]any{}))
		} else {
			return xacT2ImpOpts(alTail(alTail(opts)), alias, onlySet)
		}
	}
}

// Collect all qualified and unqualified target symbols by which `hdrs` imports exported macros from `exp-macs`.
// local
func xacT2ImpTargets(hdrs []any, expMacs map[string]XacStrlist, acc XacStrset) XacStrset {
	if (hdrs == nil) {
		return acc
	} else {
		h := alHead(hdrs)
		if (pairp(h) &&
			symbolp(alHead(h)) &&
			alEqual(stringDowncase(alStr(alHead(h))), "import") &&
			pairp(alTail(h)) &&
			symbolp(alHead(alTail(h))) &&
			(!(alHead(alTail(h)) == nil))) {
			dname := stringDowncase(alStr(alHead(alTail(h))))
			if (!(alHas(expMacs, dname))) {
				return xacT2ImpTargets(alTail(hdrs), expMacs, acc)
			} else {
				ms := expMacs[dname]
				io := xacT2ImpOpts(alTail(alTail(h)), nil, nil)
				alias := alHead(io)
				oset := alTail(io)
				a1 := xacT2PutMacTargets(ms, dname, nil, acc)
				a2 := func() any {
					if stringp(alias) {
						return xacT2PutMacTargets(ms, alias, nil, a1)
					} else if (!(oset == nil)) {
						return xacT2PutMacTargets(ms, "", oset, a1)
					} else {
						return xacT2PutMacTargets(ms, "", nil, a1)
					}
				}()
				return xacT2ImpTargets(alTail(hdrs), expMacs, a2)
			}
		} else {
			return xacT2ImpTargets(alTail(hdrs), expMacs, acc)
		}
	}
}

// Return true when any symbol token in AST worklist `stk` matches a key in `targets`.
// local
func xacT2AnySymHitP(stk []any, targets XacStrset) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if ((!(x == nil)) && alHas(targets, stringDowncase(alStr(x)))) {
				return true
			} else {
				return xacT2AnySymHitP(rem, targets)
			}
		} else if pairp(x) {
			return xacT2AnySymHitP(alCons(alHead(x), alCons(alTail(x), rem)), targets)
		} else if vecp(x) {
			return xacT2AnySymHitP(xacMacroPushVec(x, 0, alLen(x), rem), targets)
		} else {
			return xacT2AnySymHitP(rem, targets)
		}
	}
}

// Return true when module `body` has both a private `def-`/`defun-local` and a `struct`/`data`/`trait`/`impl` decl
// (guaranteed to trigger `xa-mod-flat-drops-privacy-p` when flattened).
// local
func xacT2ModPrivDeclP(body any, hasPriv bool, hasDecl bool) bool {
	if (alTruthy(hasPriv) && alTruthy(hasDecl)) {
		return true
	} else if (!pairp(body)) {
		return nil
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			return xacT2ModPrivDeclP(
				alTail(body),
				alOr(hasPriv, func() any { return (alEqual(hn, "def-") || alEqual(hn, "defun-local")) }),
				alOr(
					hasDecl,
					func() any {
						return (alEqual(hn, "struct") ||
							alEqual(hn, "defstruct") ||
							alEqual(hn, "data") ||
							alEqual(hn, "trait") ||
							alEqual(hn, "impl"))
					},
				),
			)
		} else {
			return xacT2ModPrivDeclP(alTail(body), hasPriv, hasDecl)
		}
	}
}

// Scan top-level `forms` to prove `xa-expand-program-source-cacheable` must return `;; xa-nocache: flattened module privacy`.
// local
func xacT2FlatPrivScan(forms any, seenNonMod bool, mppFails bool, hasPrivDecl bool, expMacs map[string]XacStrlist) bool {
	if (alTruthy(mppFails) && alTruthy(hasPrivDecl)) {
		return true
	} else if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			(!(alHead(alTail(f)) == nil))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			sp := xacMpmSplitHdrs(alTail(alTail(f)), nil)
			hdrs := alHead(sp)
			body := alTail(sp)
			pd := alOr(hasPrivDecl, func() any { return xacT2ModPrivDeclP(body, nil, nil) })
			mf0 := alOr(mppFails, func() any { return seenNonMod })
			mf := func() any {
				if (alTruthy(mf0) || (alLen(expMacs) == 0)) {
					return mf0
				} else {
					tgts := xacT2ImpTargets(hdrs, expMacs, map[any]any{})
					return alAnd((alLen(tgts) > 0), func() any { return xacT2AnySymHitP([]any{body}, tgts) })
				}
			}()
			mset := func() any { if alTruthy(seenNonMod) { return map[any]any{} }; return xacMpmCollectMacs(body, map[any]any{}) }()
			ems := func() any { if (alLen(mset) == 0) { return nil }; return xacT2ExportedMacs(hdrs, mset, nil) }()
			em2 := func() any { if (ems == nil) { return expMacs }; return alPut(expMacs, mname, ems) }()
			return xacT2FlatPrivScan(alTail(forms), seenNonMod, mf, pd, em2)
		} else {
			return xacT2FlatPrivScan(alTail(forms), true, mppFails, hasPrivDecl, expMacs)
		}
	}
}

// Fast in-process check matching `xa-expand-program-source-cacheable`'s flattened-module-privacy nocache rejection,
// avoiding a wasted 0.7-1.1s subprocess fork on every cold or edited multi-module build.
// local
func xacMacroProgFlatPrivNocacheP(src string) bool {
	if ((stringFind(src, "(module", 0) < 0) && (stringFind(stringDowncase(src), "(module", 0) < 0)) {
		return nil
	} else {
		r := xacParseLisp(src)
		return (alTruthy(alHead(r)) && alTruthy(xacT2FlatPrivScan(alTail(r), nil, nil, nil, map[any]any{})))
	}
}

// Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either.
// local
// !caps: (!fs !exec !try)
func xacMacroProgram(runner any, ctx any, path string, src string, required bool) any {
	if (ctx == nil) {
		return xacMacroRun(runner, "xa-expand-program-source", path)
	} else {
		entry := xacMacroEntry(ctx, "prog", xacMacroKey(ctx, "prog", src))
		hit := xacMacroRead(entry)
		if stringp(hit) {
			return []any{0, hit, ""}
		} else {
			skip := xacMacroEntry(ctx, "skip", xacMacroKey(ctx, "prog-skip", src))
			r := func() any {
				if alEqual(xacMacroRead(skip), "skip") {
					return []any{1, "", ""}
				} else if ((!alTruthy(required)) && alTruthy(xacMacroProgFlatPrivNocacheP(src))) {
					return []any{1, "", ""}
				} else {
					return xacMacroRunSnapshot(runner, "xa-expand-program-source-cacheable", src)
				}
			}()
			if ((nth(0, r) == 0) && (!(alTruthy(stringEqAt(nth(1, r), 0, ";; xa-nocache:"))))) {
				xacMacroPublish(ctx, entry, nth(1, r))
				return r
			} else {
				if (nth(0, r) == 0) {
					xacMacroPublish(ctx, skip, "skip")
				}
				if alTruthy(required) {
					return xacMacroRunSnapshot(runner, "xa-expand-program-source", src)
				} else {
					return []any{1, "", ""}
				}
			}
		}
	}
}

// Release the staging snapshot of an expansion. It never points at a cache entry.
// !caps: (!fs !exec !try)
func xacCleanupMac(mpair any) any {
	return xacCleanupSourceStage(mpair)
}

// Check whether any top-level form in `forms` is a surviving `(defmacro ...)`.
// local
func xacFormsHaveDefmacroP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "defmacro")) {
			return true
		} else {
			return xacFormsHaveDefmacroP(alTail(forms))
		}
	}
}

// Detect surviving top-level `defmacro` forms in an expanded payload so compile/JIT never runs a spurious second pass.
// local
func xacExpandedHasDefmacroP(txt string) bool {
	return (alTruthy(xacMayHaveDefmacroP(txt)) &&
		alTruthy(func() any {
			r := xacParseLisp(txt)
			if alTruthy(alHead(r)) {
				return xacFormsHaveDefmacroP(alTail(r))
			} else {
				return true
			}
		}()))
}

// For compile/JIT, only split out expansion when caching is available. Tooling must expand even without it.
// local
// !caps: (!fs !exec !try)
func xacExpandMacroInput(opts XacOpts, runner any, srcPath string, src string, bundle any, required bool) XacTagged[any] {
	ctx := func() any { if alTruthy(bundle) { return alAt(alHead(bundle), 1) }; return xacMacroContext(opts, alTail(runner)) }()
	if (alTruthy(ctx) || alTruthy(required)) {
		r := xacMacroProgram(runner, ctx, srcPath, src, required)
		if (nth(0, r) == 0) {
			if ((!alTruthy(required)) && alTruthy(xacExpandedHasDefmacroP(nth(1, r)))) {
				return alCons(alSym("direct"), srcPath)
			} else {
				return xacLetOkWith(
					e(func() any { if alTruthy(required) { return alCons(alSym("err"), e) }; return alCons(alSym("direct"), srcPath) }()),
					(stage(xacStageSource(nth(1, r))))(),
					alCons(alSym("expanded"), stage),
				)
			}
		} else if alTruthy(required) {
			return alCons(alSym("err"), xacPickErrMsg(nth(1, r), nth(2, r), "macro expansion failed"))
		} else {
			return alCons(alSym("direct"), srcPath)
		}
	} else {
		return alCons(alSym("direct"), srcPath)
	}
}

// Reuse the validated compiler when the bundler already resolved it for Tier 1.
// local
// !caps: (!fs-ro !exec !try)
func xacBundleCompiler(opts XacOpts, selfDir string, bundle any) XacResult[string] {
	runner := func() any { if alTruthy(bundle) { return alAt(alHead(bundle), 2) }; return nil }()
	if alTruthy(runner) {
		return alCons(true, alTail(runner))
	} else {
		return xacResolveCompiler(opts, selfDir)
	}
}

// Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup.
// !caps: (!fs !exec !try)
func xacMaybeExpandMacros(opts XacOpts, selfDir string, srcPath string, bundle any) XacTagged[any] {
	r := xaTry(
		func() any {
			return readFile(srcPath)
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alCons(alSym("err"), formatSexp(alAt(r, 1)))
	} else if (!(alTruthy(xacMayHaveDefmacroP(alAt(r, 1))))) {
		return alCons(alSym("direct"), srcPath)
	} else {
		return xacLetOkWith(
			e(alCons(alSym("err"), e)),
			(compiler(xacBundleCompiler(opts, selfDir, bundle)))(),
			xacExpandMacroInput(opts, alCons(nil, compiler), srcPath, alAt(r, 1), bundle, true),
		)
	}
}

// Skip expansion when the source has no macro token, reusing pre-read text `pre-src` when non-nil.
// local
// !caps: (!fs !exec !try)
func xacMacroSourceInputSrc(opts XacOpts, runner any, srcPath string, bundle any, required bool, preSrc any) XacTagged[any] {
	src := func() any { if stringp(preSrc) { return preSrc }; return nil }()
	if stringp(src) {
		if alTruthy(xacMayHaveDefmacroP(src)) {
			return xacExpandMacroInput(opts, runner, srcPath, src, bundle, required)
		} else {
			return alCons(alSym("direct"), srcPath)
		}
	} else {
		r := xaTry(
			func() any {
				return readFile(srcPath)
			},
		)
		if (!(alEq(alAt(r, 0), alSym("ok")))) {
			if alTruthy(required) {
				return alCons(alSym("err"), formatSexp(alAt(r, 1)))
			} else {
				return alCons(alSym("direct"), srcPath)
			}
		} else if alTruthy(xacMayHaveDefmacroP(alAt(r, 1))) {
			return xacExpandMacroInput(opts, runner, srcPath, alAt(r, 1), bundle, required)
		} else {
			return alCons(alSym("direct"), srcPath)
		}
	}
}

// Skip expansion when the source has no macro token. Report required reads as tagged errors so callers can clean up.
// local
// !caps: (!fs !exec !try)
func xacMacroSourceInput(opts XacOpts, runner any, srcPath string, bundle any, required bool) XacTagged[any] {
	return xacMacroSourceInputSrc(opts, runner, srcPath, bundle, required, nil)
}

// Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files.
// local
// !caps: (!fs !exec !try)
func xacMacroCompileInputSrc(opts XacOpts, runner any, srcPath string, bundle any, preSrc any) XacTagged[any] {
	if (stringp(preSrc) && (!alTruthy(xacMayHaveDefmacroP(preSrc)))) {
		return alCons(alSym("direct"), srcPath)
	} else if alTruthy(xacMacroCacheEnabledP(opts)) {
		r := xaTry(
			func() any {
				return xacMacroSourceInputSrc(opts, runner, srcPath, bundle, nil, preSrc)
			},
		)
		if alEq(alAt(r, 0), alSym("ok")) {
			return alAt(r, 1)
		} else {
			return alCons(alSym("direct"), srcPath)
		}
	} else {
		return alCons(alSym("direct"), srcPath)
	}
}

// Opportunistically expand for compile/JIT, falling back to the original compiler path after a failed cache probe.
// local
// !caps: (!fs !exec !try)
func xacMacroCompileInput(opts XacOpts, runner any, srcPath string, bundle any) XacTagged[any] {
	return xacMacroCompileInputSrc(opts, runner, srcPath, bundle, nil)
}

// Find the first active CLI option key in ks rejected by a mode's allowed-key predicate.
func xacFindBadOptKey(ks XacStrlist, opts XacOpts, allowedP func(string) bool) any {
	if (ks == nil) {
		return nil
	} else {
		k := alHead(ks)
		if ((!(alGet(opts, k) == nil)) && (!alTruthy(allowedP(k)))) {
			return k
		} else {
			return xacFindBadOptKey(alTail(ks), opts, allowedP)
		}
	}
}

// Whitelist option keys permitted alongside --expand-macros.
func xacExpandMacrosAllowedKeyP(k string) bool {
	return (alEqual(k, "lean-out-flag") ||
		alEqual(k, "expand-macros") ||
		alEqual(k, "file") ||
		alEqual(k, "orig-file") ||
		alEqual(k, "lean-out") ||
		alEqual(k, "compiler") ||
		alEqual(k, "lib-dir") ||
		alEqual(k, "mod-cache") ||
		alEqual(k, "no-macro-cache") ||
		alEqual(k, "json") ||
		alEqual(k, "assemble"))
}

// Find the first active CLI option key incompatible with --expand-macros.
func xacExpandMacrosBadKey(ks XacStrlist, opts XacOpts) any {
	return xacFindBadOptKey(ks, opts, xacExpandMacrosAllowedKeyP)
}

// Validate that --expand-macros is not combined with conflicting flags.
func xacExpandMacrosConflictErr(opts XacOpts) any {
	badk := xacExpandMacrosBadKey(mapKeys(opts), opts)
	if (badk == nil) {
		return nil
	} else {
		return alCat("--expand-macros cannot be combined with ", xacFlagForKey(opts, badk))
	}
}

// Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets.
// !caps: (!fs-ro !exec !try)
func xacValidateExpandOut(opts XacOpts, outP any, compiler string) any {
	if (outP == nil) {
		return nil
	} else if ((alLen(outP) == 0) || alTruthy(xacHasBadPathCtrlP(outP))) {
		return alCat("invalid --out path: ", outP)
	} else {
		shit := xacPathSymlinkHit(outP)
		if (!(shit == nil)) {
			return alCat("Security error: refusing symlinked --out path: ", shit)
		} else if alTruthy(xacBuildOutputAliasP(opts, outP, compiler)) {
			return "output aliases a compiler input"
		} else if alTruthy(func() any {
			st := xacTryStat(outP)
			return alAnd(st, func() any { return nth(3, st) })
		}()) {
			return alCat("--out path is a directory: ", outP)
		} else if ((!(alEqual(outP, "/dev/null"))) &&
			alTruthy(func() any {
				lst := xacTryLstat(outP)
				return alAnd(lst, func() any { return (!((nth(2, lst) & 61440) == 32768)) })
			}())) {
			return alCat("Security error: refusing non-regular --out path: ", outP)
		} else {
			return nil
		}
	}
}

// Handle --expand-macros: bundle imports, run xa-expand-program-source in the compiler, and emit to stdout or --out.
// !caps: (!io !fs !exec !try)
func xacDoExpandMacros(opts XacOpts, selfDir string, t0 int64) int64 {
	fileP := alGet(opts, "file")
	confErr := xacExpandMacrosConflictErr(opts)
	if (!(confErr == nil)) {
		return xacErrOpts(opts, "expand-macros", confErr, 1, t0)
	} else if (fileP == nil) {
		return xacErrOpts(opts, "expand-macros", "--expand-macros requires --file <path>", 1, t0)
	} else if (!alTruthy(xacRegularFileP(fileP))) {
		return xacErrOpts(opts, "expand-macros", alCat("input file not found: ", fileP), 1, t0)
	} else {
		return xacLetTagged(
			e(xacErrOpts(opts, "expand-macros", e, 1, t0)),
			alSym("bundled"),
			workPath,
			bpair,
			xacPrepareBundledFile(opts, fileP, selfDir),
			xacLetOkWith(
				e(
					func() any {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, "expand-macros", e, 1, t0)
					}(),
				),
				(compiler(xacBundleCompiler(opts, selfDir, bpair)))(),
				func() any {
					outP := alGet(opts, "lean-out")
					oerr := xacValidateExpandOut(opts, outP, compiler)
					if (!(oerr == nil)) {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, "expand-macros", oerr, 1, t0)
					} else {
						probe := xaTry(
							func() any {
								src := readFile(workPath)
								ctx := func() any {
									if alTruthy(bpair) {
										return alAt(alHead(bpair), 1)
									} else if alTruthy(xacMayHaveDefmacroP(src)) {
										return xacMacroContext(opts, compiler)
									} else {
										return nil
									}
								}()
								return xacMacroProgram(alCons(nil, compiler), ctx, workPath, src, true)
							},
						)
						ex := func() any { if alEq(alAt(probe, 0), alSym("ok")) { return alAt(probe, 1) }; return []any{1, "", formatSexp(alAt(probe, 1))} }()
						rc := nth(0, ex)
						out := nth(1, ex)
						err := nth(2, ex)
						nrc := xacNormRc(rc)
						xacCleanupBundle(bpair)
						if (!(rc == 0)) {
							if alTruthy(alGet(opts, "json")) {
								return xacEmitJsonErr("expand-macros", xacPickErrMsg(out, err, "macro expansion failed"), nrc, t0)
							} else {
								xacForwardIo(out, err)
								return nrc
							}
						} else {
							outTxt := func() any { if ((alLen(out) > 0) && (!(alAt(out, -1) == 10))) { return alCat(out, "\n") }; return out }()
							wres := func() any {
								if (outP == nil) {
									return []any{alSym("ok"), nil}
								} else {
									return xaTry(
										func() any {
											return writeFile(outP, outTxt)
										},
									)
								}
							}()
							if (!(alEq(alAt(wres, 0), alSym("ok")))) {
								return xacErrOpts(
									opts,
									"expand-macros",
									alCat("cannot write --out file ", outP, ": ", func() any { if stringp(alAt(wres, 1)) { return alAt(wres, 1) }; return formatSexp(alAt(wres, 1)) }()),
									1,
									t0,
								)
							} else if alTruthy(alGet(opts, "json")) {
								print(
									bytesConcat(
										[]any{
											"{\"ok\":true,\"stage\":\"expand-macros\",\"file\":",
											xacJsonStr(xacOrigLabel(opts, "file")),
											func() any { if (outP == nil) { return alCat(",\"stdout\":", xacJsonStr(out)) }; return alCat(",\"out\":", xacJsonStr(outP)) }(),
											",\"rc\":0,\"ms\":",
											xacFormatMs((sysTimeNs() - t0)),
											"}",
										},
									),
								)
								return 0
							} else {
								if (outP == nil) {
									xacForwardIo(out, err)
								}
								return 0
							}
						}
					}
				}(),
			),
		)
	}
}

// Whitelist option keys permitted alongside --emit-air / --emit-air-l.
func xacEmitAirAllowedKeyP(k string) bool {
	return (alEqual(k, "lean-out-flag") ||
		alEqual(k, "lean-out") ||
		alEqual(k, "emit-air") ||
		alEqual(k, "emit-air-l") ||
		alEqual(k, "no-macro-cache") ||
		alEqual(k, "mod-cache") ||
		alEqual(k, "file") ||
		alEqual(k, "orig-file") ||
		alEqual(k, "compiler") ||
		alEqual(k, "lib-dir") ||
		alEqual(k, "caps") ||
		alEqual(k, "shake") ||
		alEqual(k, "no-shake") ||
		alEqual(k, "o2") ||
		alEqual(k, "o1-set") ||
		alEqual(k, "strict-types") ||
		alEqual(k, "fp-contract") ||
		alEqual(k, "json") ||
		alEqual(k, "assemble"))
}

// Find the first active CLI option key incompatible with --emit-air / --emit-air-l.
func xacEmitAirBadKey(ks XacStrlist, opts XacOpts) any {
	return xacFindBadOptKey(ks, opts, xacEmitAirAllowedKeyP)
}

// Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l.
func xacEmitAirConflictErr(opts XacOpts) any {
	if (alTruthy(alGet(opts, "emit-air")) && alTruthy(alGet(opts, "emit-air-l"))) {
		return "--emit-air and --emit-air-l are mutually exclusive"
	} else if (!(alGet(opts, "manifest") == nil)) {
		return "--emit-air/--emit-air-l does not support --aln-manifest (use --file <path>)"
	} else if alTruthy(xacHasBadCtrlP(alGet(opts, "caps"))) {
		return "unsafe control character in --caps"
	} else {
		badk := xacEmitAirBadKey(mapKeys(opts), opts)
		if (badk == nil) {
			return nil
		} else {
			return alCat(func() any { if alTruthy(alGet(opts, "emit-air-l")) { return "--emit-air-l" }; return "--emit-air" }(), " cannot be combined with ", xacFlagForKey(opts, badk))
		}
	}
}

// Serialize caps, shake, and O2 options into the S-expression arg list for AIR text emission.
func xacEmitAirArgsStr(opts XacOpts) string {
	capsStr := alMapGetOr(opts, "caps", "all")
	return alCat("(", xacLispStr(capsStr), " ", func() any { if alTruthy(alGet(opts, "shake")) { return "t " }; return "nil " }(), func() any { if alTruthy(alGet(opts, "o2")) { return "t)" }; return "nil)" }())
}

// Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out.
// !caps: (!io !fs !exec !try)
func xacDoEmitAir(opts XacOpts, selfDir string, t0 int64) int64 {
	isL := alGet(opts, "emit-air-l")
	stage := func() any { if alTruthy(isL) { return "emit-air-l" }; return "emit-air" }()
	fileP := alGet(opts, "file")
	confErr := xacEmitAirConflictErr(opts)
	if (!(confErr == nil)) {
		return xacErrOpts(opts, stage, confErr, 1, t0)
	} else if (fileP == nil) {
		return xacErrOpts(opts, stage, alCat("--", stage, " requires --file <path>"), 1, t0)
	} else if (!alTruthy(xacRegularFileP(fileP))) {
		return xacErrOpts(opts, stage, alCat("input file not found: ", fileP), 1, t0)
	} else {
		return xacLetTagged(
			e(xacErrOpts(opts, stage, e, 1, t0)),
			alSym("bundled"),
			workPath,
			bpair,
			xacPrepareBundledFile(opts, fileP, selfDir),
			xacLetOkWith(
				e(
					func() any {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, stage, e, 1, t0)
					}(),
				),
				(compiler(xacBundleCompiler(opts, selfDir, bpair)))(),
				func() any {
					outP := alGet(opts, "lean-out")
					oerr := xacValidateExpandOut(opts, outP, compiler)
					if (!(oerr == nil)) {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, stage, oerr, 1, t0)
					} else {
						entry := func() any { if alTruthy(isL) { return "xa-emit-air-l-text" }; return "xa-emit-air-text" }()
						cmd0 := []any{
							compiler,
							"--call",
							entry,
							"--aln-file-arg",
							workPath,
							"--args",
							xacEmitAirArgsStr(opts),
							"--raw",
						}
						cmd1 := func() any { if alTruthy(alGet(opts, "strict-types")) { return append(cmd0, []any{"--strict-types"}) }; return cmd0 }()
						fpc := alGet(opts, "fp-contract")
						cmd := func() any { if (fpc == nil) { return cmd1 }; return append(cmd1, []any{"--", alCat("--fp-contract=", fpc)}) }()
						ex := sysExec(cmd, "")
						rc := nth(0, ex)
						out := nth(1, ex)
						err := nth(2, ex)
						nrc := xacNormRc(rc)
						xacCleanupBundle(bpair)
						if (!(rc == 0)) {
							if alTruthy(alGet(opts, "json")) {
								return xacEmitJsonErr(stage, xacPickErrMsg(out, err, "AIR emission failed"), nrc, t0)
							} else {
								xacForwardIo(out, err)
								return nrc
							}
						} else {
							outTxt := func() any { if ((alLen(out) > 0) && (!(alAt(out, -1) == 10))) { return alCat(out, "\n") }; return out }()
							wres := func() any {
								if (outP == nil) {
									return []any{alSym("ok"), nil}
								} else {
									return xaTry(
										func() any {
											return writeFile(outP, outTxt)
										},
									)
								}
							}()
							if (!(alEq(alAt(wres, 0), alSym("ok")))) {
								return xacErrOpts(
									opts,
									stage,
									alCat("cannot write --out file ", outP, ": ", func() any { if stringp(alAt(wres, 1)) { return alAt(wres, 1) }; return formatSexp(alAt(wres, 1)) }()),
									1,
									t0,
								)
							} else if alTruthy(alGet(opts, "json")) {
								print(
									bytesConcat(
										[]any{
											"{\"ok\":true,\"stage\":",
											xacJsonStr(stage),
											",\"file\":",
											xacJsonStr(xacOrigLabel(opts, "file")),
											func() any { if (outP == nil) { return alCat(",\"stdout\":", xacJsonStr(outTxt)) }; return alCat(",\"out\":", xacJsonStr(outP)) }(),
											",\"rc\":0,\"ms\":",
											xacFormatMs((sysTimeNs() - t0)),
											"}",
										},
									),
								)
								return 0
							} else {
								if (outP == nil) {
									xacForwardIo(outTxt, err)
								}
								return 0
							}
						}
					}
				}(),
			),
		)
	}
}

// Return the smaller non-negative position of a and b, or -1 when both are negative.
// local
func xacMinPos(a int64, b int64) int64 {
	if ((a >= 0) && (b >= 0)) {
		if (a < b) {
			return a
		} else {
			return b
		}
	} else if (a >= 0) {
		return a
	} else {
		return b
	}
}

// Find earliest index >= start where s[st..st+5] matches ASCII case-insensitive "import",
// scanning on the rarer 'p'/'P' byte at offset +2 to minimize candidate probes.
// local
func xacFindImportCiFrom(s string, i int64, last int64, pLo int64, pHi int64) int64 {
	p1 := func() any { if ((pLo == -2) || ((pLo >= 0) && (pLo < i))) { return bytesFindByte(s, i, 112) }; return pLo }()
	p2 := func() any { if ((pHi == -2) || ((pHi >= 0) && (pHi < i))) { return bytesFindByte(s, i, 80) }; return pHi }()
	hit := xacMinPos(p1, p2)
	if ((hit < 0) || (hit > last)) {
		return -1
	} else {
		st := alWrap((hit - 2))
		if (((bytesU32At(s, st) & 3755991007) == 1330662729) &&
			((bytesU32At(s, hit) & 3755991007) == 1414680400)) {
			return st
		} else {
			return xacFindImportCiFrom(s, alWrap((hit + 1)), last, p1, p2)
		}
	}
}

// Return earliest index >= start where case-insensitive "import" occurs in s, or -1.
// local
func xacFindImportPos(s string, start int64, n int64) int64 {
	if (alWrap((start + 6)) > n) {
		return -1
	} else {
		return xacFindImportCiFrom(s, alWrap((start + 2)), alWrap((n - 4)), -2, -2)
	}
}

// Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source.
func xacFindImportCase(s string, i int64, last int64, lead int64) bool {
	p := bytesFindByte(s, i, lead)
	return ((p >= 0) &&
		(p <= last) &&
		((((bytesU32At(s, p) & 3755991007) == 1330662729) &&
				((bytesU32At(s, alWrap((p + 2))) & 3755991007) == 1414680400)) ||
			alTruthy(xacFindImportCase(s, alWrap((p + 1)), last, lead))))
}

// Strictly O(n) string-body skipper retaining the next '"' position across non-quote escapes (\n, \\, etc.).
// local
func xacSkipStrBodyQ(s string, i int64, n int64, q int64) int64 {
	if (i >= n) {
		return -1
	} else {
		q1 := func() any { if ((q == -2) || ((q >= 0) && (q < i))) { return bytesFindByte(s, i, 34) }; return q }()
		if (q1 < 0) {
			return -1
		} else {
			bs := bytesFindByte(s, i, 92)
			if ((bs < 0) || (bs > q1)) {
				return alWrap((q1 + 1))
			} else if (alWrap((bs + 1)) >= n) {
				return -1
			} else {
				return xacSkipStrBodyQ(s, alWrap((bs + 2)), n, q1)
			}
		}
	}
}

// Advance past a double-quoted string literal body starting at i in O(n) time, returning index after closing '"' or -1 on EOF.
func xacSkipStrBody(s string, i int64, n int64) int64 {
	return xacSkipStrBodyQ(s, i, n, -2)
}

// Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors.
// local
func xacScanCodeImportFast(s string, i int64, n int64, nq int64, ns int64, nb int64, ni int64) bool {
	if (i >= n) {
		return nil
	} else {
		b1 := func() any { if ((nb == -2) || ((nb >= 0) && (nb < i))) { return bytesFindByte(s, i, 124) }; return nb }()
		i1 := func() any { if ((ni == -2) || ((ni >= 0) && (ni < i))) { return xacFindImportPos(s, i, n) }; return ni }()
		hit := xacMinPos(b1, i1)
		if (hit < 0) {
			return nil
		} else {
			q1 := func() any { if ((nq == -2) || ((nq >= 0) && (nq < i))) { return bytesFindByte(s, i, 34) }; return nq }()
			s1 := func() any { if ((ns == -2) || ((ns >= 0) && (ns < i))) { return bytesFindByte(s, i, 59) }; return ns }()
			delim := xacMinPos(q1, s1)
			if ((delim < 0) || (hit < delim)) {
				return true
			} else if (delim == q1) {
				nxt := xacSkipStrBody(s, alWrap((delim + 1)), n)
				if (nxt < 0) {
					return true
				} else {
					return xacScanCodeImportFast(s, nxt, n, -2, s1, b1, i1)
				}
			} else {
				nl := bytesFindByte(s, alWrap((delim + 1)), 10)
				if (nl < 0) {
					return nil
				} else {
					return xacScanCodeImportFast(s, alWrap((nl + 1)), n, q1, -2, b1, i1)
				}
			}
		}
	}
}

// Return nil when no '|' or case-insensitive "import" occurs outside strings and comments, skipping full AST parse.
func xacSrcMayHaveImportCodeP(s string) bool {
	n := alLen(s)
	st := xacSkipShebang(s, n)
	return xacScanCodeImportFast(s, st, n, -2, -2, -2, -2)
}

// Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse.
func xacMayHaveImportP(s any) bool {
	return ((!(s == nil)) &&
		((bytesFindByte(s, 0, 124) >= 0) ||
			(bytesFindByte(s, 0, 92) >= 0) ||
			(xacFindImportPos(s, 0, alLen(s)) >= 0)))
}

// Check whether a byte is a valid leading character of a dotted module path segment (letter or underscore).
func xacModSegStartP(c int64) bool {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || (c == 95))
}

// Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen).
func xacModSegCharP(c int64) bool {
	return (alTruthy(xacModSegStartP(c)) || ((c >= 48) && (c <= 57)) || (c == 45))
}

// Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset).
func xacValidModNameLoop(s string, i int64, n int64, segLen int64, segCnt int64) bool {
	if (i >= n) {
		return ((segLen > 0) && (segCnt <= 8))
	} else {
		c := alAt(s, i)
		if (c == 46) {
			if ((segLen == 0) || (segCnt >= 8)) {
				return nil
			} else {
				return xacValidModNameLoop(s, alWrap((i + 1)), n, 0, alWrap((segCnt + 1)))
			}
		} else if (segLen == 0) {
			if alTruthy(xacModSegStartP(c)) {
				return xacValidModNameLoop(s, alWrap((i + 1)), n, 1, segCnt)
			} else {
				panic("non-exhaustive")
			}
		} else if alTruthy(xacModSegCharP(c)) {
			return xacValidModNameLoop(s, alWrap((i + 1)), n, alWrap((segLen + 1)), segCnt)
		} else {
			return nil
		}
	}
}

// Enforce module name syntax (1..64 bytes, safe dotted segments) to block path traversal in (import ...).
func xacValidModNameP(name any) bool {
	if ((name == nil) || (!stringp(name))) {
		return nil
	} else {
		n := alLen(name)
		if ((n == 0) || (n > 64)) {
			return nil
		} else {
			return xacValidModNameLoop(name, 0, n, 0, 1)
		}
	}
}

// Tail-recursively split a validated dotted module name on '.' into path segments.
func xacSplitModSegsLoop(s string, i int64, n int64, start int64, acc XacStrlist) XacStrlist {
	if (i >= n) {
		return reverse(alCons(alSub(s, start, n), acc))
	} else if (alAt(s, i) == 46) {
		return xacSplitModSegsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(alSub(s, start, i), acc))
	} else {
		return xacSplitModSegsLoop(s, alWrap((i + 1)), n, start, acc)
	}
}

// Split a module name like 'a.b.c' into relative directory/file segments.
func xacSplitModSegs(name string) XacStrlist {
	return xacSplitModSegsLoop(name, 0, alLen(name), 0, nil)
}

// Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link.
// !caps: (!fs-ro !try)
func xacSymlinkP(path any) bool {
	if ((path == nil) || (alLen(path) == 0) || alTruthy(xacHasBadPathCtrlP(path))) {
		return nil
	} else {
		return xacLstatSymlinkP(xacStripTrailingSlashes(path))
	}
}

// Check via sys-stat that a path exists and is a directory.
// !caps: (!fs-ro !try)
func xacDirP(p string) bool {
	st := xacTryStat(p)
	return ((!(st == nil)) && (!(nth(3, st) == nil)))
}

// Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
func xacProcEnvFindLoop(buf string, pos int64, n int64, name string, nlen int64) any {
	if (pos >= n) {
		return nil
	} else {
		nul := bytesFindByte(buf, pos, 0)
		end := func() any { if (nul < 0) { return n }; return nul }()
		elen := alWrap((end - pos))
		if ((elen > nlen) &&
			(alAt(buf, alWrap((pos + nlen))) == 61) &&
			alTruthy(xacMatchAtLoop(buf, pos, name, 0, nlen))) {
			return alCons(true, alSub(buf, alWrap((pos + alWrap((nlen + 1)))), end))
		} else {
			return xacProcEnvFindLoop(buf, alWrap((end + 1)), n, name, nlen)
		}
	}
}

// Read /proc/self/environ once into a reusable buffer (or nil when procfs is absent).
// local
// !caps: (!fs-ro !try)
func xacReadProcEnv() any {
	pr := xaTry(
		func() any {
			return readFile("/proc/self/environ")
		},
	)
	if alEq(alAt(pr, 0), alSym("ok")) {
		return alAt(pr, 1)
	} else {
		return nil
	}
}

// Look up an environment variable in a pre-read /proc/self/environ buffer, falling back to xac-getenv when nil.
// local
// !caps: (!fs-ro !exec !try)
func xacEnvInBuf(buf any, name string) any {
	if stringp(buf) {
		hit := xacProcEnvFindLoop(buf, 0, alLen(buf), name, alLen(name))
		if (hit == nil) {
			return nil
		} else {
			return alTail(hit)
		}
	} else {
		return xacGetenv(name)
	}
}

// Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
// !caps: (!fs-ro !exec !try)
func xacGetenv(name string) any {
	pr := xaTry(
		func() any {
			return readFile("/proc/self/environ")
		},
	)
	if alEq(alAt(pr, 0), alSym("ok")) {
		buf := alAt(pr, 1)
		hit := xacProcEnvFindLoop(buf, 0, alLen(buf), name, alLen(name))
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

// Check whether a segment list contains "." or ".." traversal components.
func xacHasDotSegP(segs XacStrlist) bool {
	if (segs == nil) {
		return nil
	} else if (alEqual(alHead(segs), ".") || alEqual(alHead(segs), "..")) {
		return true
	} else {
		return xacHasDotSegP(alTail(segs))
	}
}

// Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error.
// !caps: (!fs-ro !exec !try)
func xacLogicalCwd() any {
	phys := xacCurrentDir()
	if (phys == nil) {
		return nil
	} else {
		pwdRaw := xacGetenv("PWD")
		if ((!(pwdRaw == nil)) && alTruthy(xacAbsPathP(pwdRaw)) && (!alTruthy(xacHasBadCtrlP(pwdRaw)))) {
			pwdClean := xacStripTrailingSlashes(pwdRaw)
			if ((!alTruthy(xacHasDotSegP(xacSplitPathSegs(pwdClean)))) &&
				alTruthy(xacDirP(pwdClean)) &&
				alEqual(xacRealpath(pwdClean), phys)) {
				return pwdClean
			} else {
				return phys
			}
		} else {
			return phys
		}
	}
}

// Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
// !caps: (!fs-ro !try)
func xacWalkAbsSymlinkStack(segs XacStrlist, stk XacStrlist) any {
	if (segs == nil) {
		return nil
	} else {
		seg := alHead(segs)
		rem := alTail(segs)
		if (alEqual(seg, "") || alEqual(seg, ".")) {
			return xacWalkAbsSymlinkStack(rem, stk)
		} else if alEqual(seg, "..") {
			return xacWalkAbsSymlinkStack(rem, func() any { if (stk == nil) { return nil }; return alTail(stk) }())
		} else {
			nextP := func() any { if (stk == nil) { return alCat("/", seg) }; return alCat(alHead(stk), "/", seg) }()
			if alTruthy(xacLstatSymlinkP(nextP)) {
				os := func() any { if (stk == nil) { return xacAppleOsSymlinkTarget(nextP) }; return nil }()
				if (os == nil) {
					return nextP
				} else {
					return xacWalkAbsSymlinkStack(rem, []any{os, "/private"})
				}
			} else {
				return xacWalkAbsSymlinkStack(rem, alCons(nextP, stk))
			}
		}
	}
}

// Incrementally walk a relative path's segments with a normalized stack (preserving leading '..'), lstat-checking every pushed component before '..' can pop it.
// !caps: (!fs-ro !try)
func xacWalkRelSymlinkStack(segs XacStrlist, stk any) any {
	if (segs == nil) {
		return nil
	} else {
		seg := alHead(segs)
		rem := alTail(segs)
		if (alEqual(seg, "") || alEqual(seg, ".")) {
			return xacWalkRelSymlinkStack(rem, stk)
		} else if alEqual(seg, "..") {
			if ((!(stk == nil)) && (!(alEqual(alHead(alHead(stk)), "..")))) {
				return xacWalkRelSymlinkStack(rem, alTail(stk))
			} else {
				nextP := func() any { if (stk == nil) { return ".." }; return alCat(alTail(alHead(stk)), "/..") }()
				return xacWalkRelSymlinkStack(rem, alCons(alCons("..", nextP), stk))
			}
		} else {
			nextP := func() any { if (stk == nil) { return seg }; return alCat(alTail(alHead(stk)), "/", seg) }()
			if alTruthy(xacLstatSymlinkP(nextP)) {
				return nextP
			} else {
				return xacWalkRelSymlinkStack(rem, alCons(alCons(seg, nextP), stk))
			}
		}
	}
}

// Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot evade symlink guards.
// !caps: (!fs-ro !try)
func xacCheckAbsSymlinkHit(absPath string) any {
	return xacWalkAbsSymlinkStack(xacSplitPathSegs(absPath), nil)
}

// Check every incrementally-pushed prefix of a relative path without prepending $PWD.
// !caps: (!fs-ro !try)
func xacCheckRelSymlinkHit(relPath string) any {
	return xacWalkRelSymlinkStack(xacSplitPathSegs(relPath), nil)
}

// Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths.
// !caps: (!fs-ro !try)
func xacModPathSymlinkHit(path any) any {
	if ((path == nil) || (alLen(path) == 0)) {
		return nil
	} else if alTruthy(xacHasBadPathCtrlP(path)) {
		return path
	} else {
		p := xacStripTrailingSlashes(path)
		if alTruthy(xacAbsPathP(p)) {
			return xacCheckAbsSymlinkHit(p)
		} else {
			return xacCheckRelSymlinkHit(p)
		}
	}
}

// Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat, optionally permitting legal POSIX tab/LF/CR bytes.
// !caps: (!fs-ro !exec !try)
func xacPathSymlinkHitEx(path any, allowWsCtrl bool) any {
	if ((path == nil) || (alLen(path) == 0)) {
		return nil
	} else if alTruthy(func() any { if alTruthy(allowWsCtrl) { return xacHasBadCtrlP(path) }; return xacHasBadPathCtrlP(path) }()) {
		return path
	} else {
		p := xacStripTrailingSlashes(path)
		if alTruthy(xacAbsPathP(p)) {
			return xacCheckAbsSymlinkHit(p)
		} else {
			lcwd := xacLogicalCwd()
			if (lcwd == nil) {
				return path
			} else {
				return xacCheckAbsSymlinkHit(xacPathJoin(lcwd, p))
			}
		}
	}
}

// Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat.
// !caps: (!fs-ro !exec !try)
func xacPathSymlinkHit(path any) any {
	return xacPathSymlinkHitEx(path, nil)
}

// Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory.
// !caps: (!fs-ro !try)
func xacValidateLibDir(opts XacOpts) any {
	ld := alGet(opts, "lib-dir")
	if (ld == nil) {
		return nil
	} else if ((alLen(ld) == 0) || alTruthy(xacHasBadPathCtrlP(ld))) {
		return alCat("--lib-dir is invalid: ", ld)
	} else {
		shit := xacModPathSymlinkHit(ld)
		if (!(shit == nil)) {
			return alCat("Security error: refusing symlinked --lib-dir path: ", shit)
		} else {
			st := xacTryStat(ld)
			if ((st == nil) || (nth(3, st) == nil)) {
				return alCat("--lib-dir is not an existing directory: ", ld)
			} else {
				return nil
			}
		}
	}
}

// Walk module segments under a verified root via sys-lstat, refusing symlinks and non-regular leaf files.
// !caps: (!fs-ro !try)
func xacProbeModSegsLoop(cur string, segs XacStrlist) XacTagged[any] {
	if (segs == nil) {
		return alCons(alSym("missing"), nil)
	} else {
		lastP := (alTail(segs) == nil)
		seg := func() any { if alTruthy(lastP) { return alCat(alHead(segs), ".aln") }; return alHead(segs) }()
		nextP := func() any { if (alAt(cur, -1) == 47) { return alCat(cur, seg) }; return alCat(cur, "/", seg) }()
		st := xacTryLstat(nextP)
		if (st == nil) {
			return alCons(alSym("missing"), nil)
		} else if ((nth(2, st) & 61440) == 40960) {
			return alCons(alSym("sec"), alCat("Security error: refusing symlinked module path: ", nextP))
		} else if alTruthy(lastP) {
			if ((nth(2, st) & 61440) == 32768) {
				return alCons(alSym("ok"), nextP)
			} else {
				return alCons(alSym("sec"), alCat("Security error: module path is not a regular file: ", nextP))
			}
		} else if (nth(3, st) == nil) {
			return alCons(alSym("missing"), nil)
		} else {
			return xacProbeModSegsLoop(nextP, alTail(segs))
		}
	}
}

// Pre-validate a module search root once (control chars, symlink-free prefix, and directory check) for repeated DFS lookups.
// local
// !caps: (!fs-ro !try)
func xacPrepModRoot(root any) XacTagged[any] {
	if ((root == nil) || (alLen(root) == 0)) {
		return alCons(alSym("missing"), nil)
	} else if alTruthy(xacHasBadPathCtrlP(root)) {
		return alCons(alSym("sec"), alCat("Security error: invalid search root: ", root))
	} else {
		r := xacStripTrailingSlashes(root)
		if (alLen(r) == 0) {
			return alCons(alSym("missing"), nil)
		} else {
			shit := xacModPathSymlinkHit(r)
			if (!(shit == nil)) {
				return alCons(alSym("sec"), alCat("Security error: refusing symlinked module path: ", shit))
			} else {
				rst := xacTryLstat(r)
				if ((rst == nil) || (nth(3, rst) == nil)) {
					return alCons(alSym("missing"), nil)
				} else {
					return alCons(alSym("ok"), r)
				}
			}
		}
	}
}

// Probe a module under an already-validated search root descriptor without repeating ancestor lstat walks.
// local
// !caps: (!fs-ro !try)
func xacProbePreppedRoot(prep XacTagged[any], segs XacStrlist) XacTagged[any] {
	if alEq(alHead(prep), alSym("ok")) {
		return xacProbeModSegsLoop(alTail(prep), segs)
	} else {
		return prep
	}
}

// Locate an imported module file using pre-validated entry-dir and lib-dir descriptors.
// local
// !caps: (!fs-ro !try)
func xacFindModFilePrepped(modName string, entryR XacTagged[any], libR XacTagged[any], entryDir string, libDir any) XacTagged[string] {
	if (!alTruthy(xacValidModNameP(modName))) {
		return alCons(alSym("err"), alCat("Security error: invalid module name: ", modName))
	} else {
		segs := xacSplitModSegs(modName)
		r1 := xacProbePreppedRoot(entryR, segs)
		if alEq(alHead(r1), alSym("ok")) {
			return r1
		} else if alEq(alHead(r1), alSym("sec")) {
			return alCons(alSym("err"), alTail(r1))
		} else if (!(libDir == nil)) {
			r2 := xacProbePreppedRoot(libR, segs)
			if alEq(alHead(r2), alSym("ok")) {
				return r2
			} else if alEq(alHead(r2), alSym("sec")) {
				return alCons(alSym("err"), alTail(r2))
			} else {
				return alCons(alSym("err"), alCat("Module error: module '", modName, "' not found in ", entryDir, " or ", libDir))
			}
		} else {
			return alCons(alSym("err"), alCat("Module error: module '", modName, "' not found in ", entryDir))
		}
	}
}

// Safely resolve a module under a trusted root via native sys-lstat, refusing symlinks at any ancestor or leaf and requiring a regular file.
// !caps: (!fs-ro !try)
func xacProbeModInRoot(root string, segs XacStrlist) XacTagged[any] {
	return xacProbePreppedRoot(xacPrepModRoot(root), segs)
}

// Locate an imported module file by probing the entry directory first and optional --lib-dir second.
// !caps: (!fs-ro !try)
func xacFindModFile(modName string, entryDir string, libDir any) XacTagged[string] {
	return xacFindModFilePrepped(
		modName,
		xacPrepModRoot(entryDir),
		xacPrepModRoot(libDir),
		entryDir,
		libDir,
	)
}

// Format a non-symbol (import ...) argument for security error reporting.
func xacFormatBadModArg(arg any) string {
	if stringp(arg) {
		return arg
	} else if (arg == nil) {
		return "nil"
	} else if alEq(arg, true) {
		return "t"
	} else if symbolp(arg) {
		return alStr(arg)
	} else {
		return formatSexp(arg)
	}
}

// Validate one (import <sym>) form against module naming rules and self-import cycles, deduplicating seen imports.
func xacCheckImportForm(form struct{ Head any; Tail any }, curMod any, seenImps XacStrset, impsRev XacStrlist) XacResult[any] {
	if (!pairp(form.Tail)) {
		return alCons(nil, "Security error: invalid module name: ")
	} else {
		arg := alHead(alTail(form))
		if (!symbolp(arg)) {
			return alCons(nil, alCat("Security error: invalid module name: ", xacFormatBadModArg(arg)))
		} else {
			nm := alStr(arg)
			if (!alTruthy(xacValidModNameP(nm))) {
				return alCons(nil, alCat("Security error: invalid module name: ", nm))
			} else if ((!(curMod == nil)) && alEqual(nm, curMod)) {
				return alCons(nil, alCat("Module error: circular import detected: ", curMod, " -> ", curMod))
			} else if alHas(seenImps, nm) {
				return alCons(true, alCons(seenImps, impsRev))
			} else {
				return alCons(true, alCons(alPut(seenImps, nm, true), alCons(nm, impsRev)))
			}
		}
	}
}

// Scan direct child forms inside a (module ...) block to collect and validate its (import ...) declarations.
func xacScanModChildren(forms any, curMod any, seenImps XacStrset, impsRev XacStrlist) XacResult[any] {
	if (!pairp(forms)) {
		return alCons(true, alCons(seenImps, impsRev))
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			return xacLetOk(
				(ir(xacCheckImportForm(f, curMod, seenImps, impsRev)))(),
				xacScanModChildren(alTail(forms), curMod, alHead(ir), alTail(ir)),
			)
		} else {
			return xacScanModChildren(alTail(forms), curMod, seenImps, impsRev)
		}
	}
}

// Walk top-level forms of a file to collect inline (module ...) names and deduplicated (import ...) dependencies.
func xacScanAstModsLoop(forms any, inlines XacStrset, seenImps XacStrset, impsRev XacStrlist) XacResult[any] {
	if (!pairp(forms)) {
		return alCons(true, []any{inlines, reverse(impsRev)})
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("module"))) {
			mname := func() any { if (pairp(alTail(f)) && symbolp(alHead(alTail(f)))) { return alStr(alHead(alTail(f))) }; return nil }()
			in2 := func() any { if (!(mname == nil)) { return alPut(inlines, mname, true) }; return inlines }()
			return xacLetOk(
				(cr(func() any { if pairp(alTail(f)) { return xacScanModChildren(alTail(alTail(f)), mname, seenImps, impsRev) }; return alCons(true, alCons(seenImps, impsRev)) }()))(),
				xacScanAstModsLoop(alTail(forms), in2, alHead(cr), alTail(cr)),
			)
		} else if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			return xacLetOk(
				(ir(xacCheckImportForm(f, nil, seenImps, impsRev)))(),
				xacScanAstModsLoop(alTail(forms), inlines, alHead(ir), alTail(ir)),
			)
		} else {
			return xacScanAstModsLoop(alTail(forms), inlines, seenImps, impsRev)
		}
	}
}

// Scan a parsed file's top-level forms for inline module declarations and imported module names.
func xacScanAstModsImports(forms any) XacResult[any] {
	return xacScanAstModsLoop(forms, map[any]any{}, map[any]any{}, nil)
}

// Filter out inline-defined modules from an import list, retaining only external file dependencies.
func xacFilterExtImportsLoop(imps XacStrlist, inlines XacStrset, acc XacStrlist) XacStrlist {
	if (imps == nil) {
		return reverse(acc)
	} else {
		m := alHead(imps)
		if alHas(inlines, m) {
			return xacFilterExtImportsLoop(alTail(imps), inlines, acc)
		} else {
			return xacFilterExtImportsLoop(alTail(imps), inlines, alCons(m, acc))
		}
	}
}

// Format a circular (import ...) chain from the active DFS stack for module error diagnostics.
func xacFormatCycleLoop(active XacStrlist, target string, acc XacStrlist) string {
	if (active == nil) {
		return stringJoin(alCons(target, acc), " -> ")
	} else {
		m := alHead(active)
		if alEqual(m, target) {
			return stringJoin(alCons(m, acc), " -> ")
		} else {
			return xacFormatCycleLoop(alTail(active), target, alCons(m, acc))
		}
	}
}

// Push pending ('visit mod depth) frames onto the explicit iterative DFS stack.
func xacPushVisitFrames(imps XacStrlist, depth int64, stack []any) []any {
	if (imps == nil) {
		return stack
	} else {
		return xacPushVisitFrames(
			alTail(imps),
			depth,
			alCons([]any{alSym("visit"), alHead(imps), depth}, stack),
		)
	}
}

// Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`.
// local
// !caps: (!fs-ro !exec !try)
func xacMcEnabledBufP(eb any) bool {
	return ((!(alEqual(xacEnvInBuf(eb, "NO_CACHE"), "1"))) &&
		(!(alEqual(xacEnvInBuf(eb, "ALIEN_NO_MOD_CACHE"), "1"))) &&
		(!(alEqual(xacEnvInBuf(eb, "ALIEN_NO_DERIVED_CACHE"), "1"))) &&
		(!(alEqual(xacEnvInBuf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1"))))
}

// Return true when `--mod-cache` is not disabled by global or script cache bypass env vars.
// local
// !caps: (!fs-ro !exec !try)
func xacMcEnabledP() bool {
	return xacMcEnabledBufP(xacReadProcEnv())
}

// Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`).
// local
// !caps: (!fs-ro !exec !try)
func xacMcDefaultRoots() []any {
	direct := xacMacroCacheEnv("ALIEN_MOD_CACHE")
	if alTruthy(direct) {
		if alTruthy(xacAbsPathP(direct)) {
			return []any{alCons(direct, nil)}
		} else {
			panic("non-exhaustive")
		}
	} else {
		derived := xacMacroCacheEnv("ALIEN_DERIVED_CACHE")
		if alTruthy(derived) {
			if alTruthy(xacAbsPathP(derived)) {
				return []any{alCons(xacPathJoin(derived, "modcache"), true)}
			} else {
				panic("non-exhaustive")
			}
		} else {
			xdg := xacMacroCacheEnv("XDG_CACHE_HOME")
			if alTruthy(xacAbsPathP(xdg)) {
				return []any{alCons(xacPathJoin(xdg, "alien-modcache"), nil)}
			} else {
				home := xacMacroCacheEnv("HOME")
				rt := xacMacroCacheEnv("XDG_RUNTIME_DIR")
				c2 := func() any { if alTruthy(xacAbsPathP(rt)) { return []any{alCons(xacPathJoin(rt, "alien-modcache"), nil)} }; return nil }()
				if alTruthy(xacAbsPathP(home)) {
					return alCons(alCons(xacPathJoin(home, ".cache/alien-modcache"), true), alCons(alCons(xacPathJoin(home, ".alien-modcache"), nil), c2))
				} else {
					return c2
				}
			}
		}
	}
}

// Filter out `.` segments while rejecting `..` segments; returns `(cons t segs)` or `(cons nil nil)`.
// local
func xacMcCleanSegs(segs XacStrlist, acc XacStrlist) struct{ Head bool; Tail any } {
	if (segs == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else if alEqual(alHead(segs), ".") {
		return xacMcCleanSegs(alTail(segs), acc)
	} else if alEqual(alHead(segs), "..") {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	} else {
		return xacMcCleanSegs(alTail(segs), alCons(alHead(segs), acc))
	}
}

// Normalize an explicit `--mod-cache` directory to a clean absolute path (resolving relative paths against CWD).
// local
// !caps: (!fs-ro !try)
func xacMcNormAbs(raw string) any {
	if ((alLen(raw) == 0) || alTruthy(xacHasBadPathCtrlP(raw))) {
		return nil
	} else {
		abs := func() any {
			if alTruthy(xacAbsPathP(raw)) {
				return raw
			} else {
				cr := xaTry(
					func() any {
						return sysGetcwd()
					},
				)
				if (alEq(alAt(cr, 0), alSym("ok")) && stringp(alAt(cr, 1)) && alTruthy(xacAbsPathP(alAt(cr, 1)))) {
					return xacPathJoin(alAt(cr, 1), raw)
				} else {
					return nil
				}
			}
		}()
		segs := func() any { if stringp(abs) { return xacSplitPathSegs(abs) }; return nil }()
		cln := func() any { if pairp(segs) { return xacMcCleanSegs(segs, nil) }; return alCons(nil, nil) }()
		if (alTruthy(alHead(cln)) && pairp(alTail(cln))) {
			return alCons(alCat("/", stringJoin(alTail(cln), "/")), alTail(cln))
		} else {
			return nil
		}
	}
}

// Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
// Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
// !caps: (!fs !exec !try)
func xacMcResolveDirChecked(opts XacOpts) XacTagged[any] {
	optV := alGet(opts, "mod-cache")
	eb := xacReadProcEnv()
	if (!stringp(optV)) {
		envV := xacEnvInBuf(eb, "ALIEN_MOD_CACHE")
		if ((envV == nil) ||
			(alLen(envV) == 0) ||
			(!alTruthy(xacAbsPathP(envV))) ||
			(!alTruthy(xacMcEnabledBufP(eb)))) {
			return alCons(alSym("off"), nil)
		} else {
			ready := func() any { if alTruthy(xacMacroCacheDacP()) { return xacMacroTryRoots([]any{alCons(envV, nil)}) }; return nil }()
			if stringp(ready) {
				return alCons(alSym("ok"), ready)
			} else {
				return alCons(alSym("off"), nil)
			}
		}
	} else if (!alTruthy(xacMcEnabledBufP(eb))) {
		return alCons(alSym("off"), nil)
	} else if (alLen(optV) > 0) {
		if (!(alTruthy(alHead(xacMcCleanSegs(xacSplitPathSegs(optV), nil))))) {
			return alCons(alSym("err"), alCat("unsafe --mod-cache directory: ", optV, " (--mod-cache path must not contain '..')"))
		} else {
			norm := func() any { if alTruthy(xacMacroCacheDacP()) { return xacMcNormAbs(optV) }; return nil }()
			if (norm == nil) {
				return alCons(alSym("err"), alCat("unsafe --mod-cache directory: ", optV, " (must be a private mode-0700 non-symlink directory)"))
			} else {
				ready := xacMacroEnsureDir(alHead(norm), alTail(norm), nil)
				if stringp(ready) {
					return alCons(alSym("ok"), ready)
				} else {
					return alCons(alSym("err"), alCat("unsafe --mod-cache directory: ", optV, " (must be a private mode-0700 non-symlink directory)"))
				}
			}
		}
	} else {
		ready := func() any { if alTruthy(xacMacroCacheDacP()) { return xacMacroTryRoots(xacMcDefaultRoots()) }; return nil }()
		if stringp(ready) {
			return alCons(alSym("ok"), ready)
		} else {
			return alCons(alSym("off"), nil)
		}
	}
}

// Compute verified SHA-256 fingerprints for both compiler and CLI self-exe in ONE batched `/usr/bin/stat` call.
// Returns `(vec comp-rec self-fp)` where `comp-rec` is `#(comp-real comp-st comp-fp)` or nil.
// !caps: (!fs !exec !try)
func xacMcDualFps(mcDir string, compiler any) []any {
	cpath := func() any { if (stringp(compiler) && (alLen(compiler) > 0)) { return xacRealpath(compiler) }; return nil }()
	spath := xacMcSelfExePath(nil)
	cst := func() any { if stringp(cpath) { return xacTryStat(cpath) }; return nil }()
	sst := func() any { if stringp(spath) { return xacTryStat(spath) }; return nil }()
	cBig := alAnd(xacStatRegularP(cst), func() any { return (alHead(cst) > 262144) })
	sBig := alAnd(xacStatRegularP(sst), func() any { return (alHead(sst) > 262144) })
	fps := func() any {
		if (alTruthy(cBig) && alTruthy(sBig)) {
			return xacMacroStatFps([]any{cpath, spath})
		} else if alTruthy(cBig) {
			return xacMacroStatFps([]any{cpath})
		} else if alTruthy(sBig) {
			return xacMacroStatFps([]any{spath})
		} else {
			return nil
		}
	}()
	csfp := func() any { if (alTruthy(cBig) && pairp(fps)) { return alHead(fps) }; return nil }()
	ssfp := func() any {
		if (alTruthy(cBig) && alTruthy(sBig) && pairp(fps) && pairp(alTail(fps))) {
			return alHead(alTail(fps))
		} else if ((!alTruthy(cBig)) && alTruthy(sBig) && pairp(fps)) {
			return alHead(fps)
		} else {
			return nil
		}
	}()
	cdig := func() any { if alTruthy(xacStatRegularP(cst)) { return xacMacroCompilerDigestFp(mcDir, cpath, alHead(cst), csfp) }; return nil }()
	sdig := func() any { if alTruthy(xacStatRegularP(sst)) { return xacMacroCompilerDigestFp(mcDir, spath, alHead(sst), ssfp) }; return nil }()
	crec := func() any { if (stringp(cdig) && (alLen(cdig) == 64) && alEqual(cst, xacTryStat(cpath))) { return []any{cpath, cst, cdig} }; return nil }()
	sfp := func() any { if (stringp(sdig) && (alLen(sdig) == 64) && alEqual(sst, xacTryStat(spath))) { return sdig }; return nil }()
	return []any{crec, sfp}
}

// Compute a verified compiler binary SHA-256 fingerprint cached inside `mc-dir`, failing closed (nil) on any error.
// !caps: (!fs !exec !try)
func xacMcCompFp(mcDir string, compiler any) any {
	if (!(stringp(compiler) && (alLen(compiler) > 0))) {
		return nil
	} else {
		path := xacRealpath(compiler)
		st := func() any { if stringp(path) { return xacTryStat(path) }; return nil }()
		dig := func() any { if alTruthy(xacStatRegularP(st)) { return xacMacroCompilerDigest(mcDir, path, alHead(st)) }; return nil }()
		if (stringp(dig) && (alLen(dig) == 64) && alEqual(st, xacTryStat(path))) {
			return dig
		} else {
			return nil
		}
	}
}

// Resolve the running CLI binary path via `/proc/self/exe` (zero `!io`, Linux) or `argv0` fallback (macOS).
// local
// !caps: (!fs-ro !try)
func xacMcSelfExePath(argv0 any) any {
	out := sysReadlink("/proc/self/exe")
	if (stringp(out) && (alLen(out) > 1) && alTruthy(xacAbsPathP(out))) {
		return out
	} else if (stringp(argv0) && (alLen(argv0) > 0)) {
		return xacRealpath(argv0)
	} else {
		return nil
	}
}

// Compute the verified SHA-256 fingerprint of the running `alien` CLI driver binary, failing closed (nil) on error.
// !caps: (!fs !exec !try)
func xacMcSelfFp(mcDir string) any {
	return xacMcCompFp(mcDir, xacMcSelfExePath(nil))
}

// Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors.
// local
// !caps: (!fs !exec !try)
func xacMcMetaContext(opts XacOpts) XacTagged[any] {
	dr := xacMcResolveDirChecked(opts)
	if alEq(alHead(dr), alSym("err")) {
		return dr
	} else if (!(alEq(alHead(dr), alSym("ok")))) {
		return alCons(alSym("off"), nil)
	} else {
		dir := alTail(dr)
		sfp := xacMcSelfFp(dir)
		if stringp(sfp) {
			return alCons(alSym("ok"), alCons(dir, sfp))
		} else {
			return alCons(alSym("off"), nil)
		}
	}
}

// Collect `--mod-cache` artifact filenames (`.mc1`, `.mc2`, `.mc3`) for bounded pruning.
// local
func xacMcPruneFiles(names XacStrlist, acc XacStrlist) XacStrlist {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		n := alLen(nm)
		ok := alOr(
			alAnd(
				(n == 72),
				func() any {
					return alAnd(
						xacStartsWithP(nm, "mod_"),
						func() any {
							return alAnd(xacStrEndsWithP(nm, ".mc1"), func() any { return xacMacroHex64Loop(alSub(nm, 4, 68), 0) })
						},
					)
				},
			),
			func() any {
				return alOr(
					alAnd(
						(n == 71),
						func() any {
							return alAnd(
								xacStartsWithP(nm, "pf_"),
								func() any {
									return alAnd(xacStrEndsWithP(nm, ".mc2"), func() any { return xacMacroHex64Loop(alSub(nm, 3, 67), 0) })
								},
							)
						},
					),
					func() any {
						return alAnd(
							(n == 72),
							func() any {
								return alAnd(
									xacStartsWithP(nm, "art_"),
									func() any {
										return alAnd(xacStrEndsWithP(nm, ".mc3"), func() any { return xacMacroHex64Loop(alSub(nm, 4, 68), 0) })
									},
								)
							},
						)
					},
				)
			},
		)
		return xacMcPruneFiles(
			alTail(names),
			func() any { if alTruthy(ok) { return alCons(nm, acc) }; return acc }(),
		)
	}
}

// Unlink excess `--mod-cache` files beyond the per-directory cap, never removing `keep`.
// local
// !caps: !fs
func xacMcPruneLoop(dir string, files XacStrlist, keep string, excess int64) any {
	if ((files == nil) || (excess <= 0)) {
		return nil
	} else {
		p := xacPathJoin(dir, alHead(files))
		rm := func() any {
			if alEqual(p, keep) {
				return 0
			} else if alTruthy(sysUnlink(p)) {
				return 1
			} else {
				return 0
			}
		}()
		return xacMcPruneLoop(dir, alTail(files), keep, alWrap((excess - rm)))
	}
}

// Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication.
// !caps: (!fs !try)
func xacMcPruneDir(dir string, keep string) any {
	xaTry(
		func() any {
			names := sysReaddir(dir)
			files := xacMcPruneFiles(names, nil)
			n := alLen(files)
			if (n > 1024) {
				return xacMcPruneLoop(dir, files, keep, alWrap((n - 1024)))
			} else {
				return nil
			}
		},
	)
	return nil
}

// Verify that every element of `xs` is a string.
// local
func xacMcStrListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && stringp(alHead(xs))) {
		return xacMcStrListP(alTail(xs))
	} else {
		return nil
	}
}

// Convert a list of strings into a `xac-StrSet` map.
// local
func xacMcStrsToSet(xs XacStrlist, acc XacStrset) XacStrset {
	if (xs == nil) {
		return acc
	} else {
		return xacMcStrsToSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil.
// local
// !caps: (!fs-ro !try)
func xacMcReadMeta(path string, key string) any {
	st := xacTryLstat(path)
	if (!(alTruthy(st) && (nth(2, st) == 33152) && (alHead(st) <= 4194304))) {
		return nil
	} else {
		r := xaTry(
			func() any {
				return readFile(path)
			},
		)
		if (!(alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1)))) {
			return nil
		} else {
			raw := alAt(r, 1)
			n := alLen(raw)
			if ((n < 74) || (!(alEqual(alSub(raw, 0, 7), "ALNMC1\n"))) || (!(alAt(raw, 71) == 10))) {
				return nil
			} else {
				csum := alSub(raw, 7, 71)
				payload := alSub(raw, 72, n)
				want := xacMacroDigest(alCat("ALNMC1-SUM\n", key, "\n", payload))
				if (!(alEqual(want, csum))) {
					return nil
				} else {
					pr := tryParseLisp(payload)
					if (!(alEq(alAt(pr, 0), alSym("ok")) && pairp(alAt(pr, 1)) && (alTail(alAt(pr, 1)) == nil))) {
						return nil
					} else {
						rec := alHead(alAt(pr, 1))
						if (pairp(rec) &&
							pairp(alTail(rec)) &&
							pairp(alTail(alTail(rec))) &&
							(alTail(alTail(alTail(rec))) == nil) &&
							alTruthy(xacMcStrListP(alHead(rec))) &&
							alTruthy(xacMcStrListP(alHead(alTail(rec))))) {
							return []any{xacMcStrsToSet(alHead(rec), map[any]any{}), alHead(alTail(rec)), (!(nth(2, rec) == nil))}
						} else {
							return nil
						}
					}
				}
			}
		}
	}
}

// Atomically write a key-bound mode-0600 `ALNMC1` metadata entry via random UUID temp + `sys-rename` + pruning.
// local
// !caps: (!fs !try)
func xacMcWriteMeta(dir string, path string, key string, inlines XacStrset, imps XacStrlist, singleP bool) any {
	id := xacReadProcUuid()
	if (id == nil) {
		return nil
	} else {
		payload := formatSexp([]any{mapKeys(inlines), imps, func() any { if alTruthy(singleP) { return true }; return nil }()})
		csum := xacMacroDigest(alCat("ALNMC1-SUM\n", key, "\n", payload))
		body := alCat("ALNMC1\n", csum, "\n", payload)
		tmp := xacPathJoin(dir, alCat(".tmp.", id, ".mc1"))
		wr := xaTry(
			func() any {
				return alAnd(bytesWriteFile(body, tmp, 384), func() any { return sysRename(tmp, path) })
			},
		)
		if (alEq(alAt(wr, 0), alSym("ok")) && alTruthy(alAt(wr, 1))) {
			return xacMcPruneDir(dir, path)
		} else {
			xaTry(
				func() any {
					return sysUnlink(tmp)
				},
			)
			return nil
		}
	}
}

// Scan imports for one file, serving from `--mod-cache` when `mc-ctx` is active and valid.
// local
// !caps: (!fs !try)
func xacMcScanFileImports(mcCtx any, path string, txt string) XacResult[any] {
	if (mcCtx == nil) {
		return xacScanFileImports(path, txt)
	} else {
		key := xacMacroDigest(alCat("ALNMC1-META\n", alTail(mcCtx), "\n", alStr(alLen(txt)), "\n", txt))
		cpath := xacPathJoin(alHead(mcCtx), alCat("mod_", key, ".mc1"))
		hit := xacMcReadMeta(cpath, key)
		if (!(hit == nil)) {
			return alCons(true, hit)
		} else {
			res := xacScanFileImports(path, txt)
			if alTruthy(alHead(res)) {
				info := alTail(res)
				xacMcWriteMeta(alHead(mcCtx), cpath, key, alAt(info, 0), alAt(info, 1), alAt(info, 2))
				return res
			} else {
				return res
			}
		}
	}
}

// Scan an Alien source file for inline module names, external imports, and single-module flag using the zero-AST fast scanner,
// falling back to full `xac-parse-lisp` on malformed syntax, nested modules, or `|...|` heads.
func xacScanFileImports(path string, txt string) XacResult[any] {
	fr := xacFastScanImports(txt)
	if alEq(alAt(fr, 0), alSym("ok")) {
		return alCons(true, []any{alAt(fr, 1), alAt(fr, 2), alAt(fr, 3), nil})
	} else if alEq(alAt(fr, 0), alSym("err")) {
		return alCons(nil, alAt(fr, 1))
	} else {
		return xacLetOkWith(
			e(alCons(nil, alCat("parse error in ", path, ": ", e))),
			forms(xacParseLisp(txt))(),
			xacLetOk(
				info(xacScanAstModsImports(forms))(),
				alCons(true, []any{
					alAt(info, 0),
					alAt(info, 1),
					(pairp(forms) &&
						(alTail(forms) == nil) &&
						pairp(alHead(forms)) &&
						alEq(alHead(alHead(forms)), alSym("module"))),
					forms,
				}),
			),
		)
	}
}

// Resolve dependencies in topological order using pre-validated search roots, retaining parsed forms for Tier 1.
// local
// !caps: (!fs !exec !try)
func xacResolveDfsPrepped(stack []any, visiting XacStrset, active XacStrlist, visited XacStrset, cnt int64, orderedRev []any, entryDir string, libDir any, entryR XacTagged[any], libR XacTagged[any], mcCtx any) XacResult[any] {
	if (stack == nil) {
		return alCons(true, reverse(orderedRev))
	} else {
		fr := alHead(stack)
		rem := alTail(stack)
		tag := alHead(fr)
		mname := nth(1, fr)
		if alEq(tag, alSym("finish")) {
			return xacResolveDfsPrepped(
				rem,
				alDel(visiting, mname),
				alTail(active),
				alPut(visited, mname, true),
				cnt,
				alCons(nth(2, fr), orderedRev),
				entryDir,
				libDir,
				entryR,
				libR,
				mcCtx,
			)
		} else {
			depth := nth(2, fr)
			if alHas(visited, mname) {
				return xacResolveDfsPrepped(
					rem,
					visiting,
					active,
					visited,
					cnt,
					orderedRev,
					entryDir,
					libDir,
					entryR,
					libR,
					mcCtx,
				)
			} else if alHas(visiting, mname) {
				return alCons(nil, alCat("Module error: circular import detected: ", xacFormatCycleLoop(active, mname, []any{mname})))
			} else if (depth > 64) {
				return alCons(nil, "Module error: import recursion depth exceeds limit (64)")
			} else if (cnt >= 256) {
				return alCons(nil, "Module error: resolved module count exceeds limit (256)")
			} else {
				return xacLetErrWith(
					e(alCons(nil, e)),
					(mpath(xacFindModFilePrepped(mname, entryR, libR, entryDir, libDir)))(),
					xacLetOkWith(
						e(alCons(nil, alCat("Module error: ", e))),
						mtxt(xacTryReadFile(mpath))(),
						xacLetOk(
							(info(xacMcScanFileImports(mcCtx, mpath, mtxt)))(),
							func() any {
								inlines := alAt(info, 0)
								imps := alAt(info, 1)
								if (!(alHas(inlines, mname))) {
									return alCons(nil, alCat("Module error: file ", mpath, " must declare (module ", mname, " ...)"))
								} else if alTruthy(xacStrListContainsP(imps, mname)) {
									return alCons(nil, alCat("Module error: circular import detected: ", mname, " -> ", mname))
								} else {
									extImps := xacFilterExtImportsLoop(imps, inlines, nil)
									part := []any{alCons(mpath, mtxt), mname, extImps, alAt(info, 2), alVecGetOr(info, 3, nil)}
									st1 := alCons([]any{alSym("finish"), mname, part}, rem)
									st2 := xacPushVisitFrames(reverse(extImps), alWrap((depth + 1)), st1)
									return xacResolveDfsPrepped(
										st2,
										alPut(visiting, mname, true),
										alCons(mname, active),
										visited,
										alWrap((cnt + 1)),
										orderedRev,
										entryDir,
										libDir,
										entryR,
										libR,
										mcCtx,
									)
								}
							}(),
						),
					),
				)
			}
		}
	}
}

// Resolve dependencies in topological order, retaining each file's name, imports and single-module flag for Tier 1.
// !caps: (!fs !exec !try)
func xacResolveDfsLoop(stack []any, visiting XacStrset, active XacStrlist, visited XacStrset, cnt int64, orderedRev []any, entryDir string, libDir any, mcCtx any) XacResult[any] {
	return xacResolveDfsPrepped(
		stack,
		visiting,
		active,
		visited,
		cnt,
		orderedRev,
		entryDir,
		libDir,
		xacPrepModRoot(entryDir),
		xacPrepModRoot(libDir),
		mcCtx,
	)
}

// Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path.
// !caps: (!fs-ro !exec !try)
func xacModuleOutputAliasLoop(output any, outSt any, modules any) any {
	if (modules == nil) {
		return nil
	} else {
		return alOr(
			xacOutputAliasStP(output, outSt, alHead(alHead(modules))),
			func() any {
				return xacModuleOutputAliasLoop(output, outSt, alTail(modules))
			},
		)
	}
}

// Check whether a build output path aliases any resolved imported module file.
// !caps: (!fs-ro !exec !try)
func xacModuleOutputAliasP(output any, modules []XacStrpair) bool {
	if ((output == nil) || (modules == nil)) {
		return nil
	} else {
		outSt := xacTryStat(output)
		if (outSt == nil) {
			return nil
		} else {
			return xacModuleOutputAliasLoop(output, outSt, modules)
		}
	}
}

// Project resolved records back to source pairs for bundling and output-alias checks.
// local
func xacDepSourcePairs(parts []any, acc []XacStrpair) []XacStrpair {
	if (parts == nil) {
		return reverse(acc)
	} else {
		return xacDepSourcePairs(alTail(parts), alCons(alAt(alHead(parts), 0), acc))
	}
}

// Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe).
// local
// !caps: (!fs !exec !try)
func xacResolveEntryDepsInfoMc(opts XacOpts, entryPath string, libOk bool, preMc any) XacTagged[any] {
	libErr := func() any { if alTruthy(libOk) { return nil }; return xacValidateLibDir(opts) }()
	if (!(libErr == nil)) {
		return alCons(alSym("err"), libErr)
	} else {
		mcRes := func() any { if alEq(preMc, alSym("probe")) { return xacMcMetaContext(opts) }; return preMc }()
		if alEq(alHead(mcRes), alSym("err")) {
			return mcRes
		} else {
			return xacLetOkWith(
				e(alCons(alSym("err"), e)),
				src(xacTryReadFile(entryPath))(),
				func() any {
					mcCtx := func() any { if alEq(alHead(mcRes), alSym("ok")) { return alTail(mcRes) }; return nil }()
					if (!alTruthy(xacSrcMayHaveImportCodeP(src))) {
						return alCons(alSym("direct"), alCons(entryPath, src))
					} else {
						return xacLetOkWith(
							e(alCons(alSym("err"), e)),
							(info(xacMcScanFileImports(mcCtx, entryPath, src)))(),
							func() any {
								inlines := alAt(info, 0)
								imps := alAt(info, 1)
								extImps := xacFilterExtImportsLoop(imps, inlines, nil)
								if (extImps == nil) {
									return alCons(alSym("direct"), alCons(entryPath, src))
								} else {
									entryDir := xacDirname(entryPath)
									libDir := alGet(opts, "lib-dir")
									entryR := xacPrepModRoot(entryDir)
									libR := xacPrepModRoot(libDir)
									initSt := xacPushVisitFrames(reverse(extImps), 1, nil)
									return xacLetOkWith(
										e(alCons(alSym("err"), e)),
										mods(
											xacResolveDfsPrepped(
												initSt,
												map[any]any{},
												nil,
												map[any]any{},
												0,
												nil,
												entryDir,
												libDir,
												entryR,
												libR,
												mcCtx,
											),
										)(),
										func() any {
											pairs := xacDepSourcePairs(mods, nil)
											if (alTruthy(xacModuleOutputAliasP(alGet(opts, "bin"), pairs)) ||
												alTruthy(xacModuleOutputAliasP(alGet(opts, "out-obj"), pairs)) ||
												alTruthy(xacModuleOutputAliasP(alGet(opts, "link-exe"), pairs)) ||
												alTruthy(xacModuleOutputAliasP(alGet(opts, "link-shared"), pairs)) ||
												alTruthy(xacModuleOutputAliasP(alGet(opts, "link-staticlib"), pairs)) ||
												alTruthy(xacModuleOutputAliasP(alGet(opts, "emit-header"), pairs)) ||
												alTruthy(xacModuleOutputAliasP(alGet(opts, "emit-modulemap"), pairs)) ||
												((alTruthy(alGet(opts, "expand-macros")) ||
														alTruthy(alGet(opts, "emit-air")) ||
														alTruthy(alGet(opts, "emit-air-l"))) &&
													alTruthy(xacModuleOutputAliasP(alGet(opts, "lean-out"), pairs)))) {
												return alCons(alSym("err"), "output aliases an imported source")
											} else {
												return alCons(alSym("mods"), append(mods, []any{[]any{alCons(entryPath, src), nil, nil, nil, alVecGetOr(info, 3, nil)}}))
											}
										}(),
									)
								}
							}(),
						)
					}
				}(),
			)
		}
	}
}

// Resolve transitive imports and retain their metadata for macro expansion, with the entry record last.
// local
// !caps: (!fs !exec !try)
func xacResolveEntryDepsInfo(opts XacOpts, entryPath string, libOk bool) XacTagged[any] {
	return xacResolveEntryDepsInfoMc(opts, entryPath, libOk, alSym("probe"))
}

// Return the original source pairs to callers that do not need Tier 1 dependency metadata.
// local
// !caps: (!fs !exec !try)
func xacResolveEntryDepsEx(opts XacOpts, entryPath string, libOk bool) XacTagged[any] {
	r := xacResolveEntryDepsInfo(opts, entryPath, libOk)
	if alEq(alHead(r), alSym("mods")) {
		return alCons(alSym("mods"), xacDepSourcePairs(alTail(r), nil))
	} else {
		return r
	}
}

// Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing.
// !caps: (!fs !exec !try)
func xacResolveEntryDeps(opts XacOpts, entryPath string) XacTagged[any] {
	return xacResolveEntryDepsEx(opts, entryPath, nil)
}

// Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
// stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
func xacConcatPairContentsLoop(pairs []XacStrpair, acc XacStrlist) string {
	if (pairs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		raw := alTail(alHead(pairs))
		n := alLen(raw)
		sb := xacSkipShebang(raw, n)
		txt := func() any { if (sb > 0) { return alCat("\n", alSub(raw, sb, n)) }; return raw }()
		tn := alLen(txt)
		acc1 := alCons(txt, acc)
		acc2 := func() any { if ((tn > 0) && (alAt(txt, -1) == 10)) { return acc1 }; return alCons("\n", acc1) }()
		return xacConcatPairContentsLoop(alTail(pairs), acc2)
	}
}

// Check raw bundle parts so macro-free builds never resolve or hash a compiler for the cache.
// local
func xacMacroPairsP(pairs []XacStrpair) bool {
	return (alTruthy(pairs) &&
		(alTruthy(xacMayHaveDefmacroP(alTail(alHead(pairs)))) ||
			alTruthy(xacMacroPairsP(alTail(pairs)))))
}

// Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid.
// local
func xacMacroHdrName(hdr any) any {
	s := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
	if (symbolp(s) && (!(s == nil))) {
		return stringDowncase(alStr(s))
	} else {
		return nil
	}
}

// Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms.
// local
func xacMacroAddName(nm any, names XacStrset) any {
	if (stringp(nm) && (alLen(nm) > 0) && (!(alTruthy(xacStartsWithP(nm, "__mg_"))))) {
		return alPut(names, nm, true)
	} else {
		return nil
	}
}

// Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs.
// local
func xacMacroAddStructFields(sname string, stk []any, names XacStrset) any {
	if (stk == nil) {
		return names
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xacMacroAddStructFields(sname, rem, names)
		} else if symbolp(x) {
			fn := stringDowncase(alStr(x))
			a := xacMacroAddName(alCat(sname, "-", fn), names)
			b := func() any { if alTruthy(a) { return xacMacroAddName(alCat(sname, "-with-", fn), a) }; return nil }()
			if alTruthy(b) {
				return xacMacroAddStructFields(sname, rem, b)
			} else {
				return nil
			}
		} else if pairp(x) {
			return xacMacroAddStructFields(sname, alCons(alHead(x), alCons(alTail(x), rem)), names)
		} else {
			return xacMacroAddStructFields(sname, rem, names)
		}
	}
}

// Record `<variant>-<field>` accessor names for a top-level `data` variant's field list.
// local
func xacMacroAddDataFields(vname string, fields any, names XacStrset) any {
	if (fields == nil) {
		return names
	} else if (!pairp(fields)) {
		return nil
	} else {
		fl := alHead(fields)
		fs := func() any { if pairp(fl) { return alHead(fl) }; return fl }()
		n1 := func() any { if (symbolp(fs) && (!(fs == nil))) { return xacMacroAddName(alCat(vname, "-", stringDowncase(alStr(fs))), names) }; return names }()
		if alTruthy(n1) {
			return xacMacroAddDataFields(vname, alTail(fields), n1)
		} else {
			return nil
		}
	}
}

// Record constructor, predicate, field-accessor, and nullary variant names for every variant of a top-level `data` form.
// local
func xacMacroAddDataVarsEx(vars any, names XacStrset, nulls XacStrset) any {
	if (vars == nil) {
		return alCons(names, nulls)
	} else if (!pairp(vars)) {
		return nil
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return stringDowncase(alStr(vs)) }; return nil }()
		n1 := func() any { if alTruthy(vn) { return xacMacroAddName(vn, names) }; return nil }()
		n2 := func() any { if alTruthy(n1) { return xacMacroAddName(alCat(vn, "-p"), n1) }; return nil }()
		n3 := func() any { if (alTruthy(n2) && pairp(v)) { return xacMacroAddDataFields(vn, alTail(v), n2) }; return n2 }()
		isNullary := (symbolp(v) || (pairp(v) && (alTail(v) == nil)))
		nu1 := func() any { if (alTruthy(n3) && alTruthy(isNullary) && alTruthy(vn)) { return alPut(nulls, vn, true) }; return nulls }()
		if alTruthy(n3) {
			return xacMacroAddDataVarsEx(alTail(vars), n3, nu1)
		} else {
			return nil
		}
	}
}

// Record method names declared by a top-level `trait` form.
// local
func xacMacroAddTraitMethods(ms any, names XacStrset) any {
	if (ms == nil) {
		return names
	} else if (!pairp(ms)) {
		return nil
	} else {
		m := alHead(ms)
		mn := func() any { if (pairp(m) && symbolp(alHead(m)) && (!(alHead(m) == nil))) { return stringDowncase(alStr(alHead(m))) }; return nil }()
		n1 := func() any { if alTruthy(mn) { return xacMacroAddName(mn, names) }; return nil }()
		if alTruthy(n1) {
			return xacMacroAddTraitMethods(alTail(ms), n1)
		} else {
			return nil
		}
	}
}

// Collect top-level `(vec all-names type-names nullary-variants)` outside `(module ...)` blocks; return nil on
// top-level `defmacro`, `progn`, bare expressions, or malformed forms.
// local
func xacMacroAmbientForms(forms any, names XacStrset, typs XacStrset, nulls XacStrset) any {
	if (forms == nil) {
		return []any{names, typs, nulls}
	} else if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		if ((!pairp(f)) || (!symbolp(alHead(f))) || (alHead(f) == nil) || (xacProperListLenLoop(f, 0) < 2)) {
			return nil
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			st := func() any {
				if (alEqual(hn, "module") ||
					alEqual(hn, "import") ||
					alEqual(hn, "export") ||
					alEqual(hn, "impl") ||
					alEqual(hn, "export-c")) {
					return []any{names, typs, nulls}
				} else if (alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "defvar") ||
					alEqual(hn, "extern-c")) {
					n1 := xacMacroAddName(xacMacroHdrName(alHead(alTail(f))), names)
					if alTruthy(n1) {
						return []any{n1, typs, nulls}
					} else {
						return nil
					}
				} else if alEqual(hn, "type") {
					tn := xacMacroHdrName(alHead(alTail(f)))
					n1 := func() any { if alTruthy(tn) { return xacMacroAddName(tn, names) }; return nil }()
					if alTruthy(n1) {
						return []any{n1, alPut(typs, tn, true), nulls}
					} else {
						return nil
					}
				} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
					sn := xacMacroHdrName(alHead(alTail(f)))
					a := func() any { if alTruthy(sn) { return xacMacroAddName(sn, names) }; return nil }()
					b := func() any { if alTruthy(a) { return xacMacroAddName(alCat("make-", sn), a) }; return nil }()
					c := func() any { if alTruthy(b) { return xacMacroAddName(alCat(sn, "-p"), b) }; return nil }()
					d := func() any { if alTruthy(c) { return xacMacroAddStructFields(sn, alTail(alTail(f)), c) }; return nil }()
					if alTruthy(d) {
						return []any{d, alPut(typs, sn, true), nulls}
					} else {
						return nil
					}
				} else if alEqual(hn, "data") {
					dn := xacMacroHdrName(alHead(alTail(f)))
					a := func() any { if alTruthy(dn) { return xacMacroAddName(dn, names) }; return nil }()
					b := func() any { if alTruthy(a) { return xacMacroAddName(alCat(dn, "-p"), a) }; return nil }()
					pr := func() any { if alTruthy(b) { return xacMacroAddDataVarsEx(alTail(alTail(f)), b, nulls) }; return nil }()
					if alTruthy(pr) {
						return []any{alHead(pr), alPut(typs, dn, true), alTail(pr)}
					} else {
						return nil
					}
				} else if alEqual(hn, "trait") {
					tn := xacMacroHdrName(alHead(alTail(f)))
					a := func() any { if alTruthy(tn) { return xacMacroAddName(tn, names) }; return nil }()
					b := func() any { if alTruthy(a) { return xacMacroAddTraitMethods(alTail(alTail(f)), a) }; return nil }()
					if alTruthy(b) {
						return []any{b, typs, nulls}
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if alTruthy(st) {
				return xacMacroAmbientForms(alTail(forms), alAt(st, 0), alAt(st, 1), alAt(st, 2))
			} else {
				return nil
			}
		}
	}
}

// Scan all non-single-module bundle parts (entry file and multi-form files) for ambient top-level names;
// return `(vec amb-all amb-types amb-nullaries)` or nil if any part is unparseable or holds a top-level macro/progn/expr.
// local
func xacMacroAmbientScope(parts []any, names XacStrset, typs XacStrset, nulls XacStrset) any {
	if (parts == nil) {
		return []any{names, typs, nulls}
	} else {
		part := alHead(parts)
		if alTruthy(alAt(part, 3)) {
			return xacMacroAmbientScope(alTail(parts), names, typs, nulls)
		} else {
			cached := alVecGetOr(part, 4, nil)
			r := func() any { if (!(cached == nil)) { return alCons(true, cached) }; return xacParseLisp(alTail(alAt(part, 0))) }()
			if alTruthy(alHead(r)) {
				st := xacMacroAmbientForms(alTail(r), names, typs, nulls)
				if alTruthy(st) {
					return xacMacroAmbientScope(alTail(parts), alAt(st, 0), alAt(st, 1), alAt(st, 2))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Push vector elements onto an iterative AST worklist.
// local
func xacMacroPushVec(v any, i int64, n int64, stk []any) []any {
	if (i >= n) {
		return stk
	} else {
		return xacMacroPushVec(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), stk))
	}
}

// Collect all lowercased symbol names appearing anywhere in an AST worklist.
// local
func xacMacAllSyms(stk []any, out XacStrlist) XacStrlist {
	if (stk == nil) {
		return out
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xacMacAllSyms(rem, alCons(stringDowncase(alStr(x)), out))
		} else if pairp(x) {
			return xacMacAllSyms(alCons(alHead(x), alCons(alTail(x), rem)), out)
		} else if vecp(x) {
			return xacMacAllSyms(xacMacroPushVec(x, 0, alLen(x), rem), out)
		} else {
			return xacMacAllSyms(rem, out)
		}
	}
}

// Add one parameter or binder name (ignoring `&rest`) into a lexical-shadowing set.
// local
func xacMacBindOne(p any, lex XacStrset) XacStrset {
	s := func() any { if pairp(p) { return alHead(p) }; return p }()
	if (symbolp(s) && (!(s == nil))) {
		sn := stringDowncase(alStr(s))
		if alEqual(sn, "&rest") {
			return lex
		} else {
			return alNarrow[XacStrset](alPut(lex, sn, true))
		}
	} else {
		return lex
	}
}

// Add all parameter names from a proper or dotted parameter list into a lexical-shadowing set.
// local
func xacMacBindPs(ps any, lex XacStrset) XacStrset {
	if (ps == nil) {
		return lex
	} else if pairp(ps) {
		return xacMacBindPs(alTail(ps), xacMacBindOne(alHead(ps), lex))
	} else {
		return xacMacBindOne(ps, lex)
	}
}

// Push proper or dotted list elements paired with lexical set `lex` onto the eval-symbol worklist.
// local
func xacMacPushLex(xs any, lex XacStrset, stk []any) []any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xacMacPushLex(alTail(xs), lex, alCons(alCons(alHead(xs), lex), stk))
	} else {
		return alCons(alCons(xs, lex), stk)
	}
}

// Push all elements (including dotted tail) onto a plain AST worklist.
// local
func xacMacPushAny(xs any, stk []any) []any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xacMacPushAny(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Push vector elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
// local
func xacMacPushQqVec(v any, i int64, n int64, d int64, stk []any) []any {
	if (i >= n) {
		return stk
	} else {
		return xacMacPushQqVec(v, alWrap((i + 1)), n, d, alCons(alCons(alVecRef(v, i), d), stk))
	}
}

// Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
// local
func xacMacPushQqList(xs any, d int64, stk []any) []any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xacMacPushQqList(alTail(xs), d, alCons(alCons(alHead(xs), d), stk))
	} else {
		return alCons(alCons(xs, d), stk)
	}
}

// Walk a quasiquote template (including `#(...)` vectors) and enqueue only depth-0 `unquote`/`unquote-splicing` expressions.
// local
func xacMacPushQqUnq(stk []any, lex XacStrset, out []any) []any {
	if (stk == nil) {
		return out
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		d := alTail(it)
		if vecp(e) {
			return xacMacPushQqUnq(xacMacPushQqVec(e, 0, alLen(e), d, rem), lex, out)
		} else if (!pairp(e)) {
			return xacMacPushQqUnq(rem, lex, out)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return xacMacPushQqUnq(xacMacPushQqList(tl, d, rem), lex, out)
			} else if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "unquote") ||
					alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if (d == 0) {
					return xacMacPushQqUnq(rem, lex, alCons(alCons(alHead(tl), lex), out))
				} else {
					return xacMacPushQqUnq(alCons(alCons(alHead(tl), alWrap((d - 1))), rem), lex, out)
				}
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return xacMacPushQqUnq(alCons(alCons(alHead(tl), alWrap((d + 1))), rem), lex, out)
			} else {
				return xacMacPushQqUnq(alCons(alCons(hd, d), alCons(alCons(tl, d), rem)), lex, out)
			}
		}
	}
}

// Collect pattern-bound variable names (excluding `_`) from a `match`/`recv-match` pattern.
// local
func xacMacPatLex(stk []any, lex XacStrset) XacStrset {
	if (stk == nil) {
		return lex
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || alEq(p, true) || numberp(p) || f64p(p) || stringp(p)) {
			return xacMacPatLex(rem, lex)
		} else if symbolp(p) {
			sn := stringDowncase(alStr(p))
			if alEqual(sn, "_") {
				return xacMacPatLex(rem, lex)
			} else {
				return xacMacPatLex(rem, alPut(lex, sn, true))
			}
		} else if pairp(p) {
			if (symbolp(alHead(p)) &&
				(alEqual(stringDowncase(alStr(alHead(p))), "quote") ||
					alEqual(stringDowncase(alStr(alHead(p))), "__xa_vec_lit"))) {
				return xacMacPatLex(rem, lex)
			} else {
				return xacMacPatLex(xacMacPushAny(alTail(p), rem), lex)
			}
		} else {
			return xacMacPatLex(rem, lex)
		}
	}
}

// Shadowing set of one `match` clause pattern (bare top-level `else` binds nothing).
// local
func xacMacClausePatLex(pat any, lex XacStrset) XacStrset {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return lex
	} else {
		return xacMacPatLex([]any{pat}, lex)
	}
}

// Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked.
// local
func xacMacPushPatCtors(pstk []any, lex XacStrset, stk []any) []any {
	if (pstk == nil) {
		return stk
	} else {
		p := alHead(pstk)
		rem := alTail(pstk)
		if (!pairp(p)) {
			return xacMacPushPatCtors(rem, lex, stk)
		} else {
			hd := alHead(p)
			if (!symbolp(hd)) {
				return xacMacPushPatCtors(rem, lex, stk)
			} else {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xacMacPushPatCtors(rem, lex, stk)
				} else if (alEqual(hn, "or") ||
					alEqual(hn, "cons") ||
					alEqual(hn, "list") ||
					alEqual(hn, "vec") ||
					alEqual(hn, "and") ||
					alEqual(hn, "as")) {
					return xacMacPushPatCtors(xacMacPushAny(alTail(p), rem), lex, stk)
				} else {
					return xacMacPushPatCtors(xacMacPushAny(alTail(p), rem), lex, alCons(alCons(hd, lex), stk))
				}
			}
		}
	}
}

// Enqueue `let`/`let*`/`par-let` binding RHSs and typed-binder type annotations, returning `(vec stk blex out)`.
// local
func xacMacScanLetBnds(bnds any, lex XacStrset, blex XacStrset, isSt bool, stk []any, out XacStrlist) any {
	if (!pairp(bnds)) {
		return []any{stk, blex, out}
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			lhs := alHead(b)
			s1 := alCons(alCons(alHead(alTail(b)), func() any { if alTruthy(isSt) { return blex }; return lex }()), stk)
			nb := xacMacBindOne(lhs, blex)
			out1 := func() any { if (pairp(lhs) && pairp(alTail(lhs))) { return xacMacAllSyms([]any{alTail(lhs)}, out) }; return out }()
			return xacMacScanLetBnds(alTail(bnds), lex, nb, isSt, s1, out1)
		} else {
			nb := xacMacBindOne(func() any { if pairp(b) { return alHead(b) }; return b }(), blex)
			return xacMacScanLetBnds(alTail(bnds), lex, nb, isSt, stk, out)
		}
	}
}

// Enqueue parameter type annotations and refinement predicates of a `def*` or `lambda` parameter list.
// local
func xacMacScanParamMeta(ps any, lex XacStrset, stk []any, out XacStrlist) struct{ Head []any; Tail XacStrlist } {
	if (!pairp(ps)) {
		return struct{ Head []any; Tail XacStrlist }{Head: stk, Tail: out}
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p))) {
			out1 := xacMacAllSyms([]any{alHead(alTail(p))}, out)
			stk1 := func() any { if pairp(alTail(alTail(p))) { return alCons(alCons(nth(2, p), lex), stk) }; return stk }()
			return xacMacScanParamMeta(alTail(ps), lex, stk1, out1)
		} else {
			return xacMacScanParamMeta(alTail(ps), lex, stk, out)
		}
	}
}

// Enqueue `case` clause bodies (skipping datum keys) for free-symbol scanning.
// local
func xacMacScanCaseCls(cls any, lex XacStrset, stk []any) []any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xacMacScanCaseCls(alTail(cls), lex, xacMacPushLex(alTail(cl), lex, stk))
		} else {
			return xacMacScanCaseCls(alTail(cls), lex, stk)
		}
	}
}

// Enqueue `match`/`recv-match` pattern constructors, `:after` timeouts, and arm bodies with pattern vars shadowed.
// local
func xacMacScanMatchCls(cls any, isrecv bool, lex XacStrset, stk []any) []any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		if (!pairp(cl)) {
			return xacMacScanMatchCls(alTail(cls), isrecv, lex, stk)
		} else {
			pat := alHead(cl)
			crem := alTail(cl)
			if (alTruthy(isrecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
				pairp(alTail(pat))) {
				return xacMacScanMatchCls(
					alTail(cls),
					isrecv,
					lex,
					alCons(alCons(alHead(alTail(pat)), lex), xacMacPushLex(crem, lex, stk)),
				)
			} else {
				nlex := xacMacClausePatLex(pat, lex)
				stk1 := xacMacPushPatCtors([]any{pat}, lex, xacMacPushLex(crem, nlex, stk))
				return xacMacScanMatchCls(alTail(cls), isrecv, lex, stk1)
			}
		}
	}
}

// Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`, `case`).
// local
func xacMacScanEvalSyms(stk []any, out XacStrlist) XacStrlist {
	if (stk == nil) {
		return out
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		lex := alTail(it)
		if symbolp(e) {
			sn := stringDowncase(alStr(e))
			if alHas(lex, sn) {
				return xacMacScanEvalSyms(rem, out)
			} else {
				return xacMacScanEvalSyms(rem, alCons(sn, out))
			}
		} else if (!pairp(e)) {
			return xacMacScanEvalSyms(rem, out)
		} else if (!symbolp(alHead(e))) {
			return xacMacScanEvalSyms(xacMacPushLex(e, lex, rem), out)
		} else {
			hd := alHead(e)
			args := alTail(e)
			hn := stringDowncase(alStr(alHead(e)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xacMacScanEvalSyms(rem, out)
			} else if (alEqual(hn, "quasiquote") && pairp(args) && (alTail(args) == nil)) {
				return xacMacScanEvalSyms(xacMacPushQqUnq([]any{alCons(alHead(args), 0)}, lex, rem), out)
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(args)) {
				pr := xacMacScanLetBnds(alHead(args), lex, lex, alEqual(hn, "let*"), rem, out)
				return xacMacScanEvalSyms(xacMacPushLex(alTail(args), alAt(pr, 1), alAt(pr, 0)), alAt(pr, 2))
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) && pairp(args) && pairp(alTail(args))) {
				nlex := xacMacBindPs(alHead(args), lex)
				return xacMacScanEvalSyms(
					alCons(alCons(alHead(alTail(args)), lex), xacMacPushLex(alTail(alTail(args)), nlex, rem)),
					out,
				)
			} else if (alEqual(hn, "lambda") && pairp(args)) {
				nlex := xacMacBindPs(alHead(args), lex)
				pm := xacMacScanParamMeta(alHead(args), nlex, rem, out)
				aft0 := alTail(args)
				hasRet := alAnd(
					pairp(aft0),
					func() any {
						return alAnd(xacArrowSymP(alHead(aft0)), func() any { return pairp(alTail(aft0)) })
					},
				)
				out1 := func() any { if alTruthy(hasRet) { return xacMacAllSyms([]any{alHead(alTail(aft0))}, alTail(pm)) }; return alTail(pm) }()
				stk1 := func() any { if (alTruthy(hasRet) && pairp(alHead(alTail(aft0))) && pairp(alTail(alHead(alTail(aft0))))) { return alCons(alCons(alHead(alTail(alHead(alTail(aft0)))), alPut(nlex, "result", true)), alHead(pm)) }; return alHead(pm) }()
				aft1 := func() any { if alTruthy(hasRet) { return alTail(alTail(aft0)) }; return aft0 }()
				body := xacSkipCapSpec(aft1)
				return xacMacScanEvalSyms(xacMacPushLex(body, nlex, stk1), out1)
			} else if (alEqual(hn, "case") && pairp(args)) {
				return xacMacScanEvalSyms(
					alCons(alCons(alHead(args), lex), xacMacScanCaseCls(alTail(args), lex, rem)),
					out,
				)
			} else if (alEqual(hn, "match") && pairp(args)) {
				return xacMacScanEvalSyms(
					alCons(alCons(alHead(args), lex), xacMacScanMatchCls(alTail(args), nil, lex, rem)),
					out,
				)
			} else if alEqual(hn, "recv-match") {
				return xacMacScanEvalSyms(xacMacScanMatchCls(args, true, lex, rem), out)
			} else {
				return xacMacScanEvalSyms(alCons(alCons(hd, lex), xacMacPushLex(args, lex, rem)), out)
			}
		}
	}
}

// Add lowercased symbols from an `(export ...)` or `:only (...)` list into an `xac-StrSet`.
// local
func xacMacAddSymList(xs any, acc XacStrset) XacStrset {
	if (!pairp(xs)) {
		return acc
	} else {
		s := alHead(xs)
		return xacMacAddSymList(
			alTail(xs),
			func() any { if (symbolp(s) && (!(s == nil))) { return alPut(acc, stringDowncase(alStr(s)), true) }; return acc }(),
		)
	}
}

// Collect all names defined inside one module body (used for local def sets and `(export *)` resolution).
// local
func xacMacModDefSet(body any, defs XacStrset, typs XacStrset) struct{ Head XacStrset; Tail XacStrset } {
	if (!pairp(body)) {
		return struct{ Head XacStrset; Tail XacStrset }{Head: defs, Tail: typs}
	} else {
		f := alHead(body)
		if ((!pairp(f)) || (!symbolp(alHead(f))) || (!pairp(alTail(f)))) {
			return xacMacModDefSet(alTail(body), defs, typs)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "defmacro")) {
				nm := xacMacroHdrName(alHead(alTail(f)))
				return xacMacModDefSet(
					alTail(body),
					func() any { if alTruthy(nm) { return alPut(defs, nm, true) }; return defs }(),
					typs,
				)
			} else if alEqual(hn, "type") {
				tn := xacMacroHdrName(alHead(alTail(f)))
				return xacMacModDefSet(
					alTail(body),
					func() any { if alTruthy(tn) { return alPut(defs, tn, true) }; return defs }(),
					func() any { if alTruthy(tn) { return alPut(typs, tn, true) }; return typs }(),
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				sn := xacMacroHdrName(alHead(alTail(f)))
				d1 := func() any { if alTruthy(sn) { return alPut(alPut(alPut(defs, sn, true), alCat("make-", sn), true), alCat(sn, "-p"), true) }; return defs }()
				d2 := func() any { if alTruthy(sn) { return alOr(xacMacroAddStructFields(sn, alTail(alTail(f)), d1), func() any { return d1 }) }; return d1 }()
				return xacMacModDefSet(
					alTail(body),
					d2,
					func() any { if alTruthy(sn) { return alPut(typs, sn, true) }; return typs }(),
				)
			} else if alEqual(hn, "data") {
				dn := xacMacroHdrName(alHead(alTail(f)))
				d1 := func() any { if alTruthy(dn) { return alPut(alPut(defs, dn, true), alCat(dn, "-p"), true) }; return defs }()
				pr := func() any { if alTruthy(dn) { return xacMacroAddDataVarsEx(alTail(alTail(f)), d1, map[any]any{}) }; return nil }()
				d2 := func() any { if alTruthy(pr) { return alHead(pr) }; return d1 }()
				return xacMacModDefSet(
					alTail(body),
					d2,
					func() any { if alTruthy(dn) { return alPut(typs, dn, true) }; return typs }(),
				)
			} else if alEqual(hn, "trait") {
				tn := xacMacroHdrName(alHead(alTail(f)))
				d1 := func() any { if alTruthy(tn) { return alPut(defs, tn, true) }; return defs }()
				d2 := func() any { if alTruthy(tn) { return alOr(xacMacroAddTraitMethods(alTail(alTail(f)), d1), func() any { return d1 }) }; return d1 }()
				return xacMacModDefSet(alTail(body), d2, typs)
			} else {
				return xacMacModDefSet(alTail(body), defs, typs)
			}
		}
	}
}

// Collect exported names of a dependency `(module dname ...)` form into an `xac-StrSet`.
// local
func xacMacModExports(body any, allDefs XacStrset, exps XacStrset) XacStrset {
	if (!pairp(body)) {
		return exps
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "export")) {
			syms := alTail(f)
			if (pairp(syms) && symbolp(alHead(syms)) && alEqual(alStr(alHead(syms)), "*")) {
				return allDefs
			} else {
				return xacMacModExports(alTail(body), allDefs, xacMacAddSymList(syms, exps))
			}
		} else {
			return xacMacModExports(alTail(body), allDefs, exps)
		}
	}
}

// Check whether an `(import mod ...)` clause is unqualified (no `:as`), returning `(cons t only-list-or-nil)` or `nil`.
// local
func xacMacUnqualImpOpts(opts any, only any) any {
	if (opts == nil) {
		return alCons(true, only)
	} else if (!pairp(opts)) {
		return nil
	} else if (!symbolp(alHead(opts))) {
		return nil
	} else {
		k := stringDowncase(alStr(alHead(opts)))
		if alEqual(k, ":as") {
			return nil
		} else if (alEqual(k, ":only") && pairp(alTail(opts))) {
			return xacMacUnqualImpOpts(alTail(alTail(opts)), alHead(alTail(opts)))
		} else {
			return nil
		}
	}
}

// Put every key from `src` into `dst`.
// local
func xacMacUnionSet(ks XacStrlist, dst XacStrset) XacStrset {
	if (ks == nil) {
		return dst
	} else {
		return xacMacUnionSet(alTail(ks), alPut(dst, alHead(ks), true))
	}
}

// Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form.
// local
func xacMacPutStructVmap(sname string, stk []any, f any, vmap map[string]any) map[string]any {
	if (stk == nil) {
		return vmap
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xacMacPutStructVmap(sname, rem, f, vmap)
		} else if symbolp(x) {
			fn := stringDowncase(alStr(x))
			return xacMacPutStructVmap(
				sname,
				rem,
				f,
				alPut(alPut(vmap, alCat(sname, "-", fn), f), alCat(sname, "-with-", fn), f),
			)
		} else if pairp(x) {
			return xacMacPutStructVmap(sname, alCons(alHead(x), alCons(alTail(x), rem)), f, vmap)
		} else {
			return xacMacPutStructVmap(sname, rem, f, vmap)
		}
	}
}

// Index data variant constructors/predicates into `vmap` pointing to the defining `data` form.
// local
func xacMacPutDataVmap(vars any, f any, vmap map[string]any) map[string]any {
	if (!pairp(vars)) {
		return vmap
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		v1 := func() any {
			if (symbolp(vs) && (!(vs == nil))) {
				vn := stringDowncase(alStr(vs))
				return alPut(alPut(vmap, vn, f), alCat(vn, "-p"), f)
			} else {
				return vmap
			}
		}()
		return xacMacPutDataVmap(alTail(vars), f, v1)
	}
}

// Index target module macros, local+imported defs, pure helper value map, and type map in one body pass.
// local
func xacMacIndexTarget(body any, depExps map[string]XacStrset, macs []any, mset XacStrset, defs XacStrset, vmap map[string]any, tmap map[string]any) any {
	if (!pairp(body)) {
		return []any{reverse(macs), mset, defs, vmap, tmap}
	} else {
		f := alHead(body)
		if ((!pairp(f)) || (!symbolp(alHead(f))) || (!pairp(alTail(f)))) {
			return xacMacIndexTarget(alTail(body), depExps, macs, mset, defs, vmap, tmap)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "defmacro") {
				mn := xacMacroHdrName(alHead(alTail(f)))
				return xacMacIndexTarget(
					alTail(body),
					depExps,
					alCons(f, macs),
					func() any { if alTruthy(mn) { return alPut(mset, mn, true) }; return mset }(),
					func() any { if alTruthy(mn) { return alPut(defs, mn, true) }; return defs }(),
					vmap,
					tmap,
				)
			} else if alEqual(hn, "import") {
				dn := func() any { if symbolp(alHead(alTail(f))) { return stringDowncase(alStr(alHead(alTail(f)))) }; return nil }()
				uo := func() any { if alTruthy(dn) { return xacMacUnqualImpOpts(alTail(alTail(f)), nil) }; return nil }()
				defs1 := func() any {
					if (uo == nil) {
						return defs
					} else if (!(alTail(uo) == nil)) {
						return xacMacAddSymList(alTail(uo), defs)
					} else if (alTruthy(dn) && alHas(depExps, dn)) {
						return xacMacUnionSet(mapKeys(depExps[dn]), defs)
					} else {
						return defs
					}
				}()
				return xacMacIndexTarget(alTail(body), depExps, macs, mset, defs1, vmap, tmap)
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				nm := xacMacroHdrName(alHead(alTail(f)))
				return xacMacIndexTarget(
					alTail(body),
					depExps,
					macs,
					mset,
					func() any { if alTruthy(nm) { return alPut(defs, nm, true) }; return defs }(),
					func() any { if (alTruthy(nm) && (xacProperListLenLoop(f, 0) >= 4)) { return alPut(vmap, nm, f) }; return vmap }(),
					tmap,
				)
			} else if alEqual(hn, "type") {
				tn := xacMacroHdrName(alHead(alTail(f)))
				return xacMacIndexTarget(
					alTail(body),
					depExps,
					macs,
					mset,
					func() any { if alTruthy(tn) { return alPut(defs, tn, true) }; return defs }(),
					vmap,
					func() any { if alTruthy(tn) { return alPut(tmap, tn, f) }; return tmap }(),
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				sn := xacMacroHdrName(alHead(alTail(f)))
				d1 := func() any { if alTruthy(sn) { return alPut(alPut(alPut(defs, sn, true), alCat("make-", sn), true), alCat(sn, "-p"), true) }; return defs }()
				d2 := func() any { if alTruthy(sn) { return alOr(xacMacroAddStructFields(sn, alTail(alTail(f)), d1), func() any { return d1 }) }; return d1 }()
				v1 := func() any {
					if alTruthy(sn) {
						return xacMacPutStructVmap(
							sn,
							alTail(alTail(f)),
							f,
							alPut(alPut(vmap, alCat("make-", sn), f), alCat(sn, "-p"), f),
						)
					} else {
						return vmap
					}
				}()
				return xacMacIndexTarget(
					alTail(body),
					depExps,
					macs,
					mset,
					d2,
					v1,
					func() any { if alTruthy(sn) { return alPut(tmap, sn, f) }; return tmap }(),
				)
			} else if alEqual(hn, "data") {
				dn := xacMacroHdrName(alHead(alTail(f)))
				d1 := func() any { if alTruthy(dn) { return alPut(alPut(defs, dn, true), alCat(dn, "-p"), true) }; return defs }()
				pr := func() any { if alTruthy(dn) { return xacMacroAddDataVarsEx(alTail(alTail(f)), d1, map[any]any{}) }; return nil }()
				d2 := func() any { if alTruthy(pr) { return alHead(pr) }; return d1 }()
				v1 := func() any { if alTruthy(dn) { return xacMacPutDataVmap(alTail(alTail(f)), f, alPut(vmap, alCat(dn, "-p"), f)) }; return vmap }()
				return xacMacIndexTarget(
					alTail(body),
					depExps,
					macs,
					mset,
					d2,
					v1,
					func() any { if alTruthy(dn) { return alPut(tmap, dn, f) }; return tmap }(),
				)
			} else if alEqual(hn, "trait") {
				tn := xacMacroHdrName(alHead(alTail(f)))
				d1 := func() any { if alTruthy(tn) { return alPut(defs, tn, true) }; return defs }()
				d2 := func() any { if alTruthy(tn) { return alOr(xacMacroAddTraitMethods(alTail(alTail(f)), d1), func() any { return d1 }) }; return d1 }()
				return xacMacIndexTarget(alTail(body), depExps, macs, mset, d2, vmap, tmap)
			} else {
				return xacMacIndexTarget(alTail(body), depExps, macs, mset, defs, vmap, tmap)
			}
		}
	}
}

// Collect symbols from `all-s` that appear in `vmap` (ADT constructors) or `tmap` (local types).
// local
func xacMacFilterLocalRefs(allS XacStrlist, vmap map[string]any, tmap map[string]any, acc XacStrlist) XacStrlist {
	if (allS == nil) {
		return acc
	} else {
		nm := alHead(allS)
		if (alHas(tmap, nm) ||
			(alHas(vmap, nm) &&
				alTruthy(func() any {
					hf := vmap[nm]
					return (pairp(hf) && symbolp(alHead(hf)) && alEqual(stringDowncase(alStr(alHead(hf))), "data"))
				}()))) {
			return xacMacFilterLocalRefs(alTail(allS), vmap, tmap, alCons(nm, acc))
		} else {
			return xacMacFilterLocalRefs(alTail(allS), vmap, tmap, acc)
		}
	}
}

// Test whether any symbol in `xs` is present in `sset`.
// local
func xacMacAnyInSetP(xs XacStrlist, sset XacStrset) bool {
	if (xs == nil) {
		return nil
	} else if alHas(sset, alHead(xs)) {
		return true
	} else {
		return xacMacAnyInSetP(alTail(xs), sset)
	}
}

// Check whether any `defmacro` in `macs` is multi-wave (evaluates another module macro or mentions `defmacro`).
// local
func xacMacAnyMultiWaveP(macs []any, mset XacStrset) bool {
	if (macs == nil) {
		return nil
	} else {
		mf := alHead(macs)
		if (xacProperListLenLoop(mf, 0) < 4) {
			return true
		} else {
			ps := nth(2, mf)
			body := alTail(alTail(alTail(mf)))
			mlex := xacMacBindPs(ps, map[any]any{})
			esyms := xacMacScanEvalSyms(xacMacPushLex(body, mlex, nil), nil)
			allS := xacMacAllSyms([]any{body}, nil)
			if (alTruthy(xacMacAnyInSetP(esyms, mset)) || alTruthy(xacStrListContainsP(allS, "defmacro"))) {
				return true
			} else {
				return xacMacAnyMultiWaveP(alTail(macs), mset)
			}
		}
	}
}

// Extract all compile-time referenced symbols (evaluated body, param/return types & refinements) of a module helper form.
// When `multi-wave` is true, include all symbols in the helper body so quoted Wave-2 code cannot bypass conflict checks.
// local
func xacMacHelperSyms(hf any, vmap map[string]any, tmap map[string]any, multiWave bool) XacStrlist {
	hhd := stringDowncase(alStr(alHead(hf)))
	if (alEqual(hhd, "struct") ||
		alEqual(hhd, "defstruct") ||
		alEqual(hhd, "data") ||
		alEqual(hhd, "type")) {
		return xacMacAllSyms([]any{alTail(alTail(hf))}, nil)
	} else if ((alEqual(hhd, "def") ||
			alEqual(hhd, "defun") ||
			alEqual(hhd, "def-") ||
			alEqual(hhd, "defun-local")) &&
		(xacProperListLenLoop(hf, 0) >= 4)) {
		ps := nth(2, hf)
		hlex := xacMacBindPs(ps, map[any]any{})
		pm := xacMacScanParamMeta(ps, hlex, nil, nil)
		rest0 := alTail(alTail(alTail(hf)))
		hasRet := alAnd(
			pairp(rest0),
			func() any {
				return alAnd(xacArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
			},
		)
		out1 := func() any { if alTruthy(hasRet) { return xacMacAllSyms([]any{alHead(alTail(rest0))}, alTail(pm)) }; return alTail(pm) }()
		stk1 := func() any { if (alTruthy(hasRet) && pairp(alHead(alTail(rest0))) && pairp(alTail(alHead(alTail(rest0))))) { return alCons(alCons(alHead(alTail(alHead(alTail(rest0)))), alPut(hlex, "result", true)), alHead(pm)) }; return alHead(pm) }()
		rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
		hbody := xacSkipCapSpec(rest1)
		es := xacMacScanEvalSyms(xacMacPushLex(hbody, hlex, stk1), out1)
		allB := xacMacAllSyms([]any{hbody}, nil)
		if alTruthy(multiWave) {
			return append(allB, es)
		} else {
			return xacMacFilterLocalRefs(allB, vmap, tmap, es)
		}
	} else {
		return nil
	}
}

// Collect initial compile-time symbol roots from all `defmacro` bodies in `macs`.
// local
func xacMacMacroRoots(macs []any, vmap map[string]any, tmap map[string]any, multiWave bool, acc XacStrlist) XacStrlist {
	if (macs == nil) {
		return acc
	} else {
		mf := alHead(macs)
		if (xacProperListLenLoop(mf, 0) < 4) {
			return xacMacMacroRoots(alTail(macs), vmap, tmap, multiWave, xacMacAllSyms([]any{mf}, acc))
		} else {
			ps := nth(2, mf)
			body := alTail(alTail(alTail(mf)))
			mlex := xacMacBindPs(ps, map[any]any{})
			esyms := xacMacScanEvalSyms(xacMacPushLex(body, mlex, nil), nil)
			allS := xacMacAllSyms([]any{body}, nil)
			acc1 := func() any { if alTruthy(multiWave) { return append(allS, acc) }; return xacMacFilterLocalRefs(allS, vmap, tmap, append(esyms, acc)) }()
			return xacMacMacroRoots(alTail(macs), vmap, tmap, multiWave, acc1)
		}
	}
}

// Follow reachable module-internal macro helpers and return true iff any genuinely free compile-time symbol hits
// `amb-all`; if a reachable helper calls another module macro (indirect multi-wave), restart conservatively.
// local
func xacMacReachConflictLoop(todo XacStrlist, macs []any, mset XacStrset, mDefs XacStrset, vmap map[string]any, tmap map[string]any, ambAll XacStrset, multiWave bool, seen XacStrset) bool {
	if (todo == nil) {
		return nil
	} else {
		nm := alHead(todo)
		rem := alTail(todo)
		if ((stringFind(nm, "/", 0) >= 0) || alHas(seen, nm)) {
			return xacMacReachConflictLoop(rem, macs, mset, mDefs, vmap, tmap, ambAll, multiWave, seen)
		} else if ((!alTruthy(multiWave)) && alHas(mset, nm)) {
			return xacMacReachConflictLoop(
				xacMacMacroRoots(macs, vmap, tmap, true, nil),
				macs,
				mset,
				mDefs,
				vmap,
				tmap,
				ambAll,
				true,
				map[any]any{},
			)
		} else if (!(alHas(mDefs, nm))) {
			if alHas(ambAll, nm) {
				return true
			} else {
				return xacMacReachConflictLoop(
					rem,
					macs,
					mset,
					mDefs,
					vmap,
					tmap,
					ambAll,
					multiWave,
					alPut(seen, nm, true),
				)
			}
		} else {
			s1 := alPut(seen, nm, true)
			t1 := func() any { if alHas(vmap, nm) { return append(xacMacHelperSyms(vmap[nm], vmap, tmap, multiWave), rem) }; return rem }()
			t2 := func() any { if alHas(tmap, nm) { return append(xacMacHelperSyms(tmap[nm], vmap, tmap, multiWave), t1) }; return t1 }()
			return xacMacReachConflictLoop(t2, macs, mset, mDefs, vmap, tmap, ambAll, multiWave, s1)
		}
	}
}

// Check whether any `(struct ...)`/`(defstruct ...)` field spec in `body` references an ambient type not defined locally.
// local
func xacMacStructTypeConflictP(body any, localTyps XacStrset, ambTyps XacStrset) bool {
	if (!pairp(body)) {
		return nil
	} else {
		f := alHead(body)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(alHead(f)))
				return (alEqual(hn, "struct") || alEqual(hn, "defstruct"))
			}()) &&
			pairp(alTail(f))) {
			syms := xacMacAllSyms([]any{alTail(alTail(f))}, nil)
			if alTruthy(xacMacAnyOutsideP(syms, localTyps, ambTyps)) {
				return true
			} else {
				return xacMacStructTypeConflictP(alTail(body), localTyps, ambTyps)
			}
		} else {
			return xacMacStructTypeConflictP(alTail(body), localTyps, ambTyps)
		}
	}
}

// Return true iff any symbol in `syms` is in `target` and NOT in `local`.
// local
func xacMacAnyOutsideP(syms XacStrlist, local XacStrset, target XacStrset) bool {
	if (syms == nil) {
		return nil
	} else {
		s := alHead(syms)
		if (alHas(target, s) && (!(alHas(local, s)))) {
			return true
		} else {
			return xacMacAnyOutsideP(alTail(syms), local, target)
		}
	}
}

// Check whether any `match`/`recv-match` pattern in `stk` mentions an ambient nullary ADT variant not defined in `m-defs`.
// local
func xacMacMatchNullaryConflictP(stk []any, mDefs XacStrset, ambNulls XacStrset) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xacMacMatchNullaryConflictP(rem, mDefs, ambNulls)
		} else {
			hd := alHead(x)
			if (symbolp(hd) &&
				alTruthy(func() any {
					hn := stringDowncase(alStr(hd))
					return (alEqual(hn, "match") || alEqual(hn, "recv-match"))
				}())) {
				cls := func() any { if alEqual(stringDowncase(alStr(hd)), "match") { return func() any { if pairp(alTail(x)) { return alTail(alTail(x)) }; return nil }() }; return alTail(x) }()
				if alTruthy(xacMacMatchClsNullaryP(cls, mDefs, ambNulls)) {
					return true
				} else {
					return xacMacMatchNullaryConflictP(xacMacPushAny(alTail(x), rem), mDefs, ambNulls)
				}
			} else {
				return xacMacMatchNullaryConflictP(alCons(hd, alCons(alTail(x), rem)), mDefs, ambNulls)
			}
		}
	}
}

// Check clause heads of one `match`/`recv-match` against `amb-nulls` (ignoring local defs).
// local
func xacMacMatchClsNullaryP(cls any, mDefs XacStrset, ambNulls XacStrset) bool {
	if (!pairp(cls)) {
		return nil
	} else {
		cl := alHead(cls)
		if (pairp(cl) &&
			alTruthy(xacMacAnyOutsideP(xacMacAllSyms([]any{alHead(cl)}, nil), mDefs, ambNulls))) {
			return true
		} else {
			return xacMacMatchClsNullaryP(alTail(cls), mDefs, ambNulls)
		}
	}
}

// Parse a single-module part once (reusing cached forms in slot 4 when present) into `#(mod-form typ-conflict-p dname exps)` or nil.
// local
func xacMacPartMeta(src string, cachedForms any, ambTyps XacStrset) any {
	r := func() any { if (!(cachedForms == nil)) { return alCons(true, cachedForms) }; return xacParseLisp(src) }()
	forms := func() any { if alTruthy(alHead(r)) { return alTail(r) }; return nil }()
	m := func() any { if (pairp(forms) && (alTail(forms) == nil)) { return alHead(forms) }; return nil }()
	if ((!pairp(m)) ||
		(!symbolp(alHead(m))) ||
		(!(alEqual(stringDowncase(alStr(alHead(m))), "module"))) ||
		(!pairp(alTail(m))) ||
		(!symbolp(alHead(alTail(m))))) {
		return nil
	} else {
		body := alTail(alTail(m))
		dt := xacMacModDefSet(body, map[any]any{}, map[any]any{})
		tconf := alAnd(
			(alLen(ambTyps) > 0),
			func() any {
				return xacMacStructTypeConflictP(body, alTail(dt), ambTyps)
			},
		)
		dname := stringDowncase(alStr(alHead(alTail(m))))
		exps := xacMacModExports(body, alHead(dt), map[any]any{})
		return []any{m, tconf, dname, exps}
	}
}

// Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
// reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
// local
func xacMacroPartConflictsP(part any, depExps map[string]XacStrset, amb any) bool {
	ambAll := alAt(amb, 0)
	ambTyps := alAt(amb, 1)
	ambNulls := alAt(amb, 2)
	if (alLen(ambAll) == 0) {
		return nil
	} else {
		pm := xacMacPartMeta(alTail(alAt(part, 0)), alVecGetOr(part, 4, nil), ambTyps)
		if ((pm == nil) || alTruthy(alAt(pm, 1))) {
			return true
		} else {
			body := alTail(alTail(alAt(pm, 0)))
			idx := xacMacIndexTarget(
				body,
				depExps,
				nil,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			)
			macs := alAt(idx, 0)
			mset := alAt(idx, 1)
			mDefs := alAt(idx, 2)
			vmap := alAt(idx, 3)
			tmap := alAt(idx, 4)
			return (((alLen(ambNulls) > 0) && alTruthy(xacMacMatchNullaryConflictP(body, mDefs, ambNulls))) ||
				alTruthy(func() any {
					mw := xacMacAnyMultiWaveP(macs, mset)
					roots := xacMacMacroRoots(macs, vmap, tmap, mw, nil)
					return xacMacReachConflictLoop(roots, macs, mset, mDefs, vmap, tmap, ambAll, mw, map[any]any{})
				}()))
		}
	}
}

// Order a target's clean dependency closure and accumulate cached `dep-exps` (returning `'conflict` on any bypassed or type-conflicting dep).
// local
func xacMacroDepsLoop(pending []any, cleanDeps map[string]any, conflictDeps XacStrset, seen XacStrset, acc []XacStrpair, depExps map[string]XacStrset, ambTyps XacStrset, needExps bool) XacTagged[any] {
	if (pending == nil) {
		return alCons(alSym("ok"), alCons(reverse(acc), depExps))
	} else {
		item := alHead(pending)
		rest := alTail(pending)
		if pairp(item) {
			return xacMacroDepsLoop(
				rest,
				cleanDeps,
				conflictDeps,
				seen,
				alCons(item, acc),
				depExps,
				ambTyps,
				needExps,
			)
		} else if alHas(seen, item) {
			return xacMacroDepsLoop(rest, cleanDeps, conflictDeps, seen, acc, depExps, ambTyps, needExps)
		} else if alHas(conflictDeps, item) {
			return alCons(alSym("conflict"), nil)
		} else if alHas(cleanDeps, item) {
			dep := cleanDeps[item]
			dm := func() any {
				if alTruthy(needExps) {
					return alOr(
						alAt(dep, 2),
						func() any {
							return xacMacPartMeta(alTail(alAt(dep, 0)), alAt(dep, 3), ambTyps)
						},
					)
				} else {
					return nil
				}
			}()
			if (alTruthy(needExps) && ((dm == nil) || alTruthy(alAt(dm, 1)))) {
				return alCons(alSym("conflict"), nil)
			} else {
				return xacMacroDepsLoop(
					append(alAt(dep, 1), alCons(alAt(dep, 0), rest)),
					cleanDeps,
					conflictDeps,
					alPut(seen, item, true),
					acc,
					func() any { if alTruthy(needExps) { return alPut(depExps, alAt(dm, 2), alAt(dm, 3)) }; return depExps }(),
					ambTyps,
					needExps,
				)
			}
		} else {
			return alCons(alSym("miss"), nil)
		}
	}
}

// Build `(cons input dep-exps)` for a target module, `'conflict` on caller shadowing, or `nil` when closure is incomplete.
// local
func xacMacroModuleInputEx(part any, cleanDeps map[string]any, conflictDeps XacStrset, amb any) any {
	if alTruthy(alAt(part, 3)) {
		imports := alAt(part, 2)
		pair := alAt(part, 0)
		needExps := (alLen(alAt(amb, 0)) > 0)
		if (imports == nil) {
			return alCons(alTail(pair), map[any]any{})
		} else {
			deps := xacMacroDepsLoop(
				imports,
				cleanDeps,
				conflictDeps,
				map[any]any{},
				nil,
				map[any]any{},
				alAt(amb, 1),
				needExps,
			)
			if alEq(alHead(deps), alSym("ok")) {
				return alCons(xacConcatPairContentsLoop(append(alHead(alTail(deps)), []any{pair}), nil), alTail(alTail(deps)))
			} else if alEq(alHead(deps), alSym("conflict")) {
				return alSym("conflict")
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Only a single macro-free module with the target name can replace one source pair in the bundle.
// local
func xacMacroModuleOutputP(out string, name string) bool {
	return ((!alTruthy(xacMayHaveDefmacroP(out))) &&
		alTruthy(func() any {
			r := xacParseLisp(out)
			forms := alTail(r)
			form := func() any { if pairp(forms) { return alHead(forms) }; return nil }()
			return alAnd(
				alHead(r),
				func() any {
					return (pairp(form) &&
						(alTail(forms) == nil) &&
						alEq(alHead(form), alSym("module")) &&
						pairp(alTail(form)) &&
						symbolp(alHead(alTail(form))) &&
						alEqual(alStr(alHead(alTail(form))), name) &&
						(xacProperListLenLoop(form, 0) >= 2))
				},
			)
		}()))
}

// Split leading `(import ...)`/`(export ...)` headers from body forms inside a module form.
// local
func xacMpmSplitHdrs(xs any, hdrs []any) struct{ Head []any; Tail any } {
	if (pairp(xs) &&
		pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(xs))))
			return (alEqual(h, "import") || alEqual(h, "export"))
		}())) {
		return xacMpmSplitHdrs(alTail(xs), alCons(alHead(xs), hdrs))
	} else {
		return struct{ Head []any; Tail any }{Head: reverse(hdrs), Tail: xs}
	}
}

// Collect lowercase names of top-level `(defmacro <name> ...)` forms in a module body.
// local
func xacMpmCollectMacs(body any, acc XacStrset) XacStrset {
	if (!pairp(body)) {
		return acc
	} else {
		f := alHead(body)
		return xacMpmCollectMacs(
			alTail(body),
			func() any {
				if (pairp(f) &&
					symbolp(alHead(f)) &&
					alEqual(stringDowncase(alStr(alHead(f))), "defmacro") &&
					pairp(alTail(f)) &&
					symbolp(alHead(alTail(f))) &&
					(!(alHead(alTail(f)) == nil))) {
					return alPut(acc, stringDowncase(alStr(alHead(alTail(f)))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// True when an `(export ...)` symbol list contains `*` or any macro name in `mset`.
// local
func xacMpmExportsMacSymsP(syms any, mset XacStrset) bool {
	if (!pairp(syms)) {
		return nil
	} else if (symbolp(alHead(syms)) &&
		(!(alHead(syms) == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(alHead(syms)))
			return (alEqual(s, "*") || alHas(mset, s))
		}())) {
		return true
	} else {
		return xacMpmExportsMacSymsP(alTail(syms), mset)
	}
}

// True when any `(export ...)` clause in `hdrs` exports `*` or a macro in `mset`.
// local
func xacMpmHdrsExportMacP(hdrs []any, mset XacStrset) bool {
	if (hdrs == nil) {
		return nil
	} else if (pairp(alHead(hdrs)) &&
		symbolp(alHead(alHead(hdrs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(hdrs)))), "export") &&
		alTruthy(xacMpmExportsMacSymsP(alTail(alHead(hdrs)), mset))) {
		return true
	} else {
		return xacMpmHdrsExportMacP(alTail(hdrs), mset)
	}
}

// Fast in-process check matching `xa-expand-module-private-macros-source`'s `NOT_PRIVATE_MODULE` rejection using optional cached forms.
// local
func xacMacroNotPrivateFormsP(src string, cachedForms any) bool {
	r := func() any { if (!(cachedForms == nil)) { return alCons(true, cachedForms) }; return xacParseLisp(src) }()
	forms := alTail(r)
	mf := func() any { if (alTruthy(alHead(r)) && pairp(forms) && (alTail(forms) == nil)) { return alHead(forms) }; return nil }()
	if (pairp(mf) &&
		symbolp(alHead(mf)) &&
		alEqual(stringDowncase(alStr(alHead(mf))), "module") &&
		pairp(alTail(mf)) &&
		symbolp(alHead(alTail(mf)))) {
		sp := xacMpmSplitHdrs(alTail(alTail(mf)), nil)
		mset := xacMpmCollectMacs(alTail(sp), map[any]any{})
		return ((alLen(mset) == 0) || alTruthy(xacMpmHdrsExportMacP(alHead(sp), mset)))
	} else {
		panic("non-exhaustive")
	}
}

// Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker.
// local
// !caps: (!fs !try)
func xacMacroFinishModRun(ctx any, src string, name string, entry string, skip string, r any) string {
	rc := nth(0, r)
	out := nth(1, r)
	if ((rc == 0) && alTruthy(xacMacroModuleOutputP(out, name))) {
		xacMacroPublish(ctx, entry, out)
		return out
	} else {
		msg := alCat(out, nth(2, r))
		if ((rc == 0) ||
			(stringFind(msg, "NOT_PRIVATE_MODULE:", 0) >= 0) ||
			(stringFind(msg, "Unknown exported function", 0) >= 0)) {
			xacMacroPublish(ctx, skip, "skip")
		}
		return src
	}
}

// Spawn one Tier-1 expansion job asynchronously via `proc-spawn` into private staging files, or return nil to run sequentially.
// local
// !caps: (!fs !exec !try)
func xacMacroSpawnParJob(compiler string, job []any) any {
	base := xacTmpBase()
	inSf := xacAllocStagingFile(base, alAt(job, 2))
	outSf := func() any { if alTruthy(inSf) { return xacAllocStagingFile(base, "") }; return nil }()
	errSf := func() any { if alTruthy(outSf) { return xacAllocStagingFile(base, "") }; return nil }()
	if (errSf == nil) {
		xacCleanupSourceStage(outSf)
		xacCleanupSourceStage(inSf)
		return nil
	} else {
		sr := xaTry(
			func() any {
				return procSpawn(
					[]any{
						"/bin/sh",
						"-c",
						"exec \"$1\" --call xa-expand-module-private-macros-source --aln-file-arg \"$2\" --raw >\"$3\" 2>\"$4\"",
						"_",
						compiler,
						alTail(inSf),
						alTail(outSf),
						alTail(errSf),
					},
				)
			},
		)
		if alEq(alAt(sr, 0), alSym("ok")) {
			return []any{alAt(sr, 1), inSf, outSf, errSf, job}
		} else {
			xacCleanupSourceStage(errSf)
			xacCleanupSourceStage(outSf)
			xacCleanupSourceStage(inSf)
			return nil
		}
	}
}

// Spawn up to `lim` jobs from `jobs` concurrently; returns `(cons spawned-rev remaining-jobs)`.
// local
// !caps: (!fs !exec !try)
func xacMacroSpawnBatch(compiler string, jobs [][]any, lim int64, acc []any) struct{ Head []any; Tail [][]any } {
	if ((jobs == nil) || (lim <= 0)) {
		return struct{ Head []any; Tail [][]any }{Head: acc, Tail: jobs}
	} else {
		sp := xacMacroSpawnParJob(compiler, alHead(jobs))
		return xacMacroSpawnBatch(
			compiler,
			alTail(jobs),
			alWrap((lim - 1)),
			alCons(func() any { if alTruthy(sp) { return alCons(alSym("par"), sp) }; return alCons(alSym("seq"), alHead(jobs)) }(), acc),
		)
	}
}

// Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`.
// local
// !caps: (!fs !exec !try)
func xacMacroWaitOne(runner any, ctx any, item any) struct{ Head int64; Tail string } {
	if alEq(alHead(item), alSym("seq")) {
		job := alTail(item)
		part := alAt(job, 1)
		src := alTail(alAt(part, 0))
		r := xacMacroRunSnapshot(runner, "xa-expand-module-private-macros-source", alAt(job, 2))
		return struct{ Head int64; Tail string }{Head: alAt(job, 0), Tail: xacMacroFinishModRun(ctx, src, alAt(part, 1), alAt(job, 3), alAt(job, 4), r)}
	} else {
		sp := alTail(item)
		h := alAt(sp, 0)
		inSf := alAt(sp, 1)
		outSf := alAt(sp, 2)
		errSf := alAt(sp, 3)
		job := alAt(sp, 4)
		part := alAt(job, 1)
		src := alTail(alAt(part, 0))
		wr := xaTry(
			func() any {
				return procWait(h)
			},
		)
		rc := func() any { if alEq(alAt(wr, 0), alSym("ok")) { return alAt(wr, 1) }; return 1 }()
		ro := xaTry(
			func() any {
				return readFile(alTail(outSf))
			},
		)
		re := xaTry(
			func() any {
				return readFile(alTail(errSf))
			},
		)
		out := func() any { if (alEq(alAt(ro, 0), alSym("ok")) && stringp(alAt(ro, 1))) { return alAt(ro, 1) }; return "" }()
		err := func() any { if (alEq(alAt(re, 0), alSym("ok")) && stringp(alAt(re, 1))) { return alAt(re, 1) }; return "" }()
		xacCleanupSourceStage(errSf)
		xacCleanupSourceStage(outSf)
		xacCleanupSourceStage(inSf)
		return struct{ Head int64; Tail string }{Head: alAt(job, 0), Tail: xacMacroFinishModRun(ctx, src, alAt(part, 1), alAt(job, 3), alAt(job, 4), []any{rc, out, err})}
	}
}

// Run a wave of Tier-1 cache misses in parallel batches of up to 8 workers, returning `idx -> expanded-src` map.
// local
// !caps: (!fs !exec !try)
func xacMacroRunWave(runner any, ctx any, jobs [][]any, resM map[int64]string) map[int64]string {
	if (jobs == nil) {
		return resM
	} else if ((alTail(jobs) == nil) || (!(alHead(runner) == nil))) {
		one := xacMacroWaitOne(runner, ctx, alCons(alSym("seq"), alHead(jobs)))
		return xacMacroRunWave(runner, ctx, alTail(jobs), alPut(resM, alHead(one), alTail(one)))
	} else {
		sp := xacMacroSpawnBatch(alTail(runner), jobs, 8, nil)
		res2 := xacMacroWaitBatch(runner, ctx, reverse(alHead(sp)), resM)
		return xacMacroRunWave(runner, ctx, alTail(sp), res2)
	}
}

// Drain a spawned batch of Tier-1 jobs into `res-m`.
// local
// !caps: (!fs !exec !try)
func xacMacroWaitBatch(runner any, ctx any, items []any, resM map[int64]string) map[int64]string {
	if (items == nil) {
		return resM
	} else {
		one := xacMacroWaitOne(runner, ctx, alHead(items))
		return xacMacroWaitBatch(runner, ctx, alTail(items), alPut(resM, alHead(one), alTail(one)))
	}
}

// True when every import name in `imps` is present in `done-set`.
// local
func xacMacAllInSetP(imps XacStrlist, doneSet XacStrset) bool {
	if (imps == nil) {
		return true
	} else if alHas(doneSet, alHead(imps)) {
		return xacMacAllInSetP(alTail(imps), doneSet)
	} else {
		return nil
	}
}

// Record a finished module `part` with final text `txt` into `(vec out-m clean-deps conflict-deps done-set)`.
// local
func xacMacRecordDone(idx int64, part any, txt string, conflict bool, ambTyps XacStrset, outM map[int64]XacStrpair, cleanDeps map[string]any, conflictDeps XacStrset, doneSet XacStrset) []any {
	item := alAt(part, 0)
	next := func() any { if alEq(txt, alTail(item)) { return item }; return alCons(alHead(item), txt) }()
	mname := alAt(part, 1)
	cdeps := func() any { if (alTruthy(conflict) && stringp(mname)) { return alPut(conflictDeps, mname, true) }; return conflictDeps }()
	dset := func() any { if stringp(mname) { return alPut(doneSet, mname, true) }; return doneSet }()
	clean := func() any {
		if (alTruthy(alAt(part, 3)) && stringp(mname) && (xacMayHaveDefmacroP(alTail(next)) == nil)) {
			dm := func() any {
				if (alLen(ambTyps) > 0) {
					return xacMacPartMeta(
						alTail(next),
						func() any { if alEq(txt, alTail(item)) { return alVecGetOr(part, 4, nil) }; return nil }(),
						ambTyps,
					)
				} else {
					return nil
				}
			}()
			return alPut(cleanDeps, mname, []any{
				next,
				alAt(part, 2),
				dm,
				func() any { if alEq(txt, alTail(item)) { return alVecGetOr(part, 4, nil) }; return nil }(),
			})
		} else {
			return cleanDeps
		}
	}()
	return []any{alPut(outM, idx, next), clean, cdeps, dset}
}

// Scan remaining indexed non-entry parts for one topological wave: handle hits/skips/conflicts in-process and collect misses into `jobs`.
// local
// !caps: (!fs !try)
func xacMacWaveStep(ctx any, rem []struct{ Head int64; Tail any }, amb any, outM map[int64]XacStrpair, cleanDeps map[string]any, conflictDeps XacStrset, doneSet XacStrset, jobs [][]any, later []struct{ Head int64; Tail any }) []any {
	if (rem == nil) {
		return []any{outM, cleanDeps, conflictDeps, doneSet, reverse(jobs), reverse(later)}
	} else {
		ip := alHead(rem)
		idx := alHead(ip)
		part := alTail(ip)
		item := alAt(part, 0)
		src := alTail(item)
		imps := alAt(part, 2)
		if (!(alTruthy(xacMacAllInSetP(imps, doneSet)))) {
			return xacMacWaveStep(
				ctx,
				alTail(rem),
				amb,
				outM,
				cleanDeps,
				conflictDeps,
				doneSet,
				jobs,
				alCons(ip, later),
			)
		} else {
			hasMac := xacMayHaveDefmacroP(src)
			if (!alTruthy(hasMac)) {
				st := xacMacRecordDone(idx, part, src, nil, alAt(amb, 1), outM, cleanDeps, conflictDeps, doneSet)
				return xacMacWaveStep(
					ctx,
					alTail(rem),
					amb,
					alAt(st, 0),
					alAt(st, 1),
					alAt(st, 2),
					alAt(st, 3),
					jobs,
					later,
				)
			} else {
				ires := xacMacroModuleInputEx(part, cleanDeps, conflictDeps, amb)
				input := func() any { if pairp(ires) { return alHead(ires) }; return nil }()
				conflict := alOr(
					alEq(ires, alSym("conflict")),
					func() any {
						return alAnd(pairp(ires), func() any { return xacMacroPartConflictsP(part, alTail(ires), amb) })
					},
				)
				if alTruthy(conflict) {
					st := xacMacRecordDone(idx, part, src, true, alAt(amb, 1), outM, cleanDeps, conflictDeps, doneSet)
					return xacMacWaveStep(
						ctx,
						alTail(rem),
						amb,
						alAt(st, 0),
						alAt(st, 1),
						alAt(st, 2),
						alAt(st, 3),
						jobs,
						later,
					)
				} else {
					entry := func() any { if alTruthy(input) { return xacMacroEntry(ctx, "mod", xacMacroKey(ctx, "mod", input)) }; return nil }()
					hit := func() any { if alTruthy(entry) { return xacMacroRead(entry) }; return nil }()
					if stringp(hit) {
						st := xacMacRecordDone(idx, part, hit, nil, alAt(amb, 1), outM, cleanDeps, conflictDeps, doneSet)
						return xacMacWaveStep(
							ctx,
							alTail(rem),
							amb,
							alAt(st, 0),
							alAt(st, 1),
							alAt(st, 2),
							alAt(st, 3),
							jobs,
							later,
						)
					} else {
						skip := xacMacroEntry(
							ctx,
							"skip",
							xacMacroKey(ctx, "skip", func() any { if alTruthy(input) { return input }; return src }()),
						)
						if alEqual(xacMacroRead(skip), "skip") {
							st := xacMacRecordDone(idx, part, src, nil, alAt(amb, 1), outM, cleanDeps, conflictDeps, doneSet)
							return xacMacWaveStep(
								ctx,
								alTail(rem),
								amb,
								alAt(st, 0),
								alAt(st, 1),
								alAt(st, 2),
								alAt(st, 3),
								jobs,
								later,
							)
						} else if ((input == nil) || alTruthy(xacMacroNotPrivateFormsP(src, alVecGetOr(part, 4, nil)))) {
							xacMacroPublish(ctx, skip, "skip")
							st := xacMacRecordDone(idx, part, src, nil, alAt(amb, 1), outM, cleanDeps, conflictDeps, doneSet)
							return xacMacWaveStep(
								ctx,
								alTail(rem),
								amb,
								alAt(st, 0),
								alAt(st, 1),
								alAt(st, 2),
								alAt(st, 3),
								jobs,
								later,
							)
						} else {
							return xacMacWaveStep(
								ctx,
								alTail(rem),
								amb,
								outM,
								cleanDeps,
								conflictDeps,
								doneSet,
								alCons([]any{idx, part, input, entry, skip}, jobs),
								later,
							)
						}
					}
				}
			}
		}
	}
}

// Commit completed parallel wave job outputs into `(vec out-m clean-deps conflict-deps done-set)`.
// local
func xacMacCommitWave(jobs [][]any, resM map[int64]string, ambTyps XacStrset, outM map[int64]XacStrpair, cleanDeps map[string]any, conflictDeps XacStrset, doneSet XacStrset) []any {
	if (jobs == nil) {
		return []any{outM, cleanDeps, conflictDeps, doneSet}
	} else {
		job := alHead(jobs)
		idx := alAt(job, 0)
		part := alAt(job, 1)
		txt := alMapGetOr(resM, idx, alTail(alAt(part, 0)))
		st := xacMacRecordDone(idx, part, txt, nil, ambTyps, outM, cleanDeps, conflictDeps, doneSet)
		return xacMacCommitWave(
			alTail(jobs),
			resM,
			ambTyps,
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
		)
	}
}

// Populate any remaining stalled wave items with their raw `(path . src)` pairs so `out-m` never has missing indices.
// local
func xacMacFillRaw(rem []struct{ Head int64; Tail any }, outM map[int64]XacStrpair) map[int64]XacStrpair {
	if (rem == nil) {
		return outM
	} else {
		ip := alHead(rem)
		return xacMacFillRaw(alTail(rem), alPut(outM, alHead(ip), alAt(alTail(ip), 0)))
	}
}

// Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order.
// local
// !caps: (!fs !exec !try)
func xacMacroModulesWaves(runner any, ctx any, rem []struct{ Head int64; Tail any }, amb any, outM map[int64]XacStrpair, cleanDeps map[string]any, conflictDeps XacStrset, doneSet XacStrset) map[int64]XacStrpair {
	if (rem == nil) {
		return outM
	} else {
		ws := xacMacWaveStep(ctx, rem, amb, outM, cleanDeps, conflictDeps, doneSet, nil, nil)
		jobs := alAt(ws, 4)
		later := alAt(ws, 5)
		if (jobs == nil) {
			if ((later == nil) || (alLen(later) == alLen(rem))) {
				return xacMacFillRaw(later, alAt(ws, 0))
			} else {
				return xacMacroModulesWaves(
					runner,
					ctx,
					later,
					amb,
					alAt(ws, 0),
					alAt(ws, 1),
					alAt(ws, 2),
					alAt(ws, 3),
				)
			}
		} else {
			resM := xacMacroRunWave(runner, ctx, jobs, map[any]any{})
			st := xacMacCommitWave(jobs, resM, alAt(amb, 1), alAt(ws, 0), alAt(ws, 1), alAt(ws, 2), alAt(ws, 3))
			return xacMacroModulesWaves(
				runner,
				ctx,
				later,
				amb,
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				alAt(st, 3),
			)
		}
	}
}

// Index non-entry parts as `(idx . part)` and return `(cons indexed-non-entry entry-pair)`.
// local
func xacMacIndexNonEntry(parts []any, idx int64, acc []struct{ Head int64; Tail any }) struct{ Head []struct{ Head int64; Tail any }; Tail XacStrpair } {
	if (alTail(parts) == nil) {
		return struct{ Head []struct{ Head int64; Tail any }; Tail XacStrpair }{Head: reverse(acc), Tail: alAt(alHead(parts), 0)}
	} else {
		return xacMacIndexNonEntry(alTail(parts), alWrap((idx + 1)), alCons(alCons(idx, alHead(parts)), acc))
	}
}

// Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`.
// local
func xacMacCollectOrdered(idx int64, n int64, outM map[int64]XacStrpair, entryItem XacStrpair, acc []XacStrpair) []XacStrpair {
	if (idx >= n) {
		return reverse(alCons(entryItem, acc))
	} else {
		return xacMacCollectOrdered(alWrap((idx + 1)), n, outM, entryItem, alCons(outM[idx], acc))
	}
}

// Preserve bundle order and index preceding macro-free modules, bypassing Tier 1 without publishing `skip_` when
// caller top-level names overlap free compile-time references of the target's macros or its type/pattern scopes.
// local
// !caps: (!fs !exec !try)
func xacMacroModulesLoop(runner any, ctx any, parts []any, amb any) []XacStrpair {
	ix := xacMacIndexNonEntry(parts, 0, nil)
	nonEntry := alHead(ix)
	entryItem := alTail(ix)
	outM := xacMacroModulesWaves(
		runner,
		ctx,
		nonEntry,
		amb,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
	return xacMacCollectOrdered(0, alLen(nonEntry), outM, entryItem, nil)
}

// Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`.
// local
// !caps: (!fs !exec !try)
func xacFinishBundleMacros(opts XacOpts, selfDir string, runner any, preComp any, resolved []any, pairs []XacStrpair) []any {
	macRunner := func() any {
		if (alTruthy(xacMacroCacheEnabledP(opts)) && alTruthy(xacMacroPairsP(pairs))) {
			if alTruthy(runner) {
				return runner
			} else {
				r := xacResolveCompiler(opts, selfDir)
				if alTruthy(alHead(r)) {
					return alCons(nil, alTail(r))
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}()
	ctx := func() any { if alTruthy(macRunner) { return xacMacroContextWith(opts, alTail(macRunner), preComp) }; return nil }()
	amb := func() any { if alTruthy(ctx) { return xacMacroAmbientScope(resolved, map[any]any{}, map[any]any{}, map[any]any{}) }; return nil }()
	parts := func() any { if alTruthy(amb) { return xacMacroModulesLoop(macRunner, ctx, resolved, amb) }; return pairs }()
	src := xacConcatPairContentsLoop(parts, nil)
	entryTxt := alTail(alHead(reverse(pairs)))
	return []any{ctx, macRunner, entryTxt, src}
}

// Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
// `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))`), and `keep-direct-src`
// (when true, returns `('direct-fast . (entry-path . src))` for standalone files so callers avoid re-reading `entry-path`).
// local
// !caps: (!fs !exec !try)
func xacPrepareBundleSrcOpt(opts XacOpts, entryPath string, libOk bool, selfDir string, runner any, preMc any, preComp any, stageP bool, keepDirectSrc bool) XacTagged[any] {
	dres := xacResolveEntryDepsInfoMc(opts, entryPath, libOk, preMc)
	if alEq(alHead(dres), alSym("err")) {
		return dres
	} else if alEq(alHead(dres), alSym("direct")) {
		if (!alTruthy(stageP)) {
			return alCons(alSym("direct-src"), alTail(dres))
		} else if alTruthy(keepDirectSrc) {
			return alCons(alSym("direct-fast"), alTail(dres))
		} else {
			return alCons(alSym("direct"), entryPath)
		}
	} else {
		resolved := alTail(dres)
		pairs := xacDepSourcePairs(resolved, nil)
		if (!alTruthy(stageP)) {
			return alCons(alSym("raw"), []any{resolved, pairs, xacConcatPairContentsLoop(pairs, nil)})
		} else {
			mv := xacFinishBundleMacros(opts, selfDir, runner, preComp, resolved, pairs)
			return xacLetOkWith(
				e(alCons(alSym("err"), e)),
				(stage(xacStageSource(alAt(mv, 3))))(),
				alCons(alSym("bundled"), alCons([]any{stage, alAt(mv, 0), alAt(mv, 1), alAt(mv, 2)}, alTail(stage))),
			)
		}
	}
}

// Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
// and `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))` for zero-macro Layer-3 hits).
// local
// !caps: (!fs !exec !try)
func xacPrepareBundleSrcEx(opts XacOpts, entryPath string, libOk bool, selfDir string, runner any, preMc any, preComp any, stageP bool) XacTagged[any] {
	return xacPrepareBundleSrcOpt(opts, entryPath, libOk, selfDir, runner, preMc, preComp, stageP, nil)
}

// Materialize imports and carry one cache context through both expansion tiers. The bundle record is
// (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
// `--verify` can tell entry modules from library modules without re-reading the entry file.
// local
// !caps: (!fs !exec !try)
func xacPrepareBundledFileEx(opts XacOpts, entryPath string, libOk bool, selfDir string, runner any) XacTagged[any] {
	return xacPrepareBundleSrcEx(opts, entryPath, libOk, selfDir, runner, alSym("probe"), nil, true)
}

// Return a self-contained entry directly or snapshot resolved imports for source tooling.
// !caps: (!fs !exec !try)
func xacPrepareBundledFile(opts XacOpts, entryPath string, selfDir string) XacTagged[any] {
	return xacPrepareBundledFileEx(opts, entryPath, nil, selfDir, nil)
}

// Release only the staging snapshot, not the cache context or any of its entries.
// !caps: (!fs !exec !try)
func xacCleanupBundle(bpair any) any {
	if alTruthy(bpair) {
		return xacCleanupSourceStage(alAt(alHead(bpair), 0))
	} else {
		return nil
	}
}

