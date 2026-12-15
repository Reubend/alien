// [Alien pure view (go) | 14 fns, 0 structs | 6 effectful]
// effects: sys-exec=1
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// Print CLI usage and flag documentation for `alien-render --help` and return exit code 0.
// !caps: !io
func xarPrintHelp() any {
	print("Alien -> Python / JS / TS / Rust / Go / Erlang / C++20 / Swift / Kotlin / Compact Alien Pure Code-Review Renderer")
	print("")
	print("Usage: alien-render [options] [<in.aln>]")
	print("  --file <in.aln>     Input Alien source file (or pass positional <in.aln>)")
	print("  --lang <L>           Target: py|python|js|javascript|ts|typescript|rust|rs|go|golang|erl|erlang|cpp|c++|cxx|swift|kotlin|kt|compact|alien (default: py)")
	print("  --out <out-file>     Output file path (default: stdout)")
	print("  --annotate           Emit # Alien: / // Alien: / % Alien: / ; Alien: comments above top-level defs")
	print("  --stats              Emit RENDER stats line (stderr if stdout, stdout if --out)")
	print("  --self-test          Run built-in Python ast.parse, Node --check, gofmt -e, Erlang, C++20 g++, Swift, Kotlin & compact self-test suite")
	print("  --help, -h           Show this help message")
	return 0
}

// Normalize CLI `--lang` target aliases (`python`->`py`, `javascript`->`js`, `typescript`->`ts`,
// `rs`->`rust`, `c++`/`cxx`->`cpp`, `kt`->`kotlin`, `alien`->`compact`).
func xarNormLang(raw any) any {
	low := stringDowncase(raw)
	if alTruthy(xarStrEq2(low, "py", "python")) {
		return "py"
	} else if alTruthy(xarStrEq2(low, "js", "javascript")) {
		return "js"
	} else if alTruthy(xarStrEq2(low, "ts", "typescript")) {
		return "ts"
	} else if alTruthy(xarStrEq2(low, "rust", "rs")) {
		return "rust"
	} else if alTruthy(xarStrEq2(low, "go", "golang")) {
		return "go"
	} else if alTruthy(xarStrEq2(low, "erl", "erlang")) {
		return "erl"
	} else if (alEqual(low, "cpp") || alEqual(low, "c++") || alEqual(low, "cxx")) {
		return "cpp"
	} else if alEqual(low, "swift") {
		return "swift"
	} else if alTruthy(xarStrEq2(low, "kotlin", "kt")) {
		return "kotlin"
	} else if alTruthy(xarStrEq2(low, "compact", "alien")) {
		return "compact"
	} else {
		return nil
	}
}

// Return the default CLI options map (`--lang py`).
func xarDefaultOpts() any {
	return alPut(map[any]any{}, "lang", "py")
}

// Consume a required string argument following a CLI flag or return a missing-value error.
func xarTakeStr(flag string, rest XarStrlist, opts map[any]any, key string) XarParseres {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag))
	} else {
		return xarParseArgsLoop(alTail(rest), alPut(opts, key, alHead(rest)))
	}
}

// Tail-recursive CLI argument parser supporting flags, `--` end-of-options, and a single positional
// input path.
func xarParseArgsLoop(args XarStrlist, opts map[any]any) XarParseres {
	if (args == nil) {
		return alCons(true, opts)
	} else {
		a := alHead(args)
		rest := alTail(args)
		if alTruthy(xarStrEq2(a, "--help", "-h")) {
			return xarParseArgsLoop(rest, alPut(opts, "help", true))
		} else if alEqual(a, "--file") {
			if (!(alGet(opts, "file") == nil)) {
				return alCons(nil, "duplicate --file / input file argument")
			} else {
				return xarTakeStr(a, rest, opts, "file")
			}
		} else if alEqual(a, "--lang") {
			if (rest == nil) {
				return alCons(nil, "missing value for --lang")
			} else {
				nl := xarNormLang(alHead(rest))
				if (nl == nil) {
					return alCons(nil, alCat("unsupported --lang: ", alHead(rest)))
				} else {
					return xarParseArgsLoop(alTail(rest), alPut(alPut(opts, "lang", nl), "lang-set", true))
				}
			}
		} else if alEqual(a, "--out") {
			if (!(alGet(opts, "out") == nil)) {
				return alCons(nil, "duplicate --out option")
			} else {
				return xarTakeStr(a, rest, opts, "out")
			}
		} else if alEqual(a, "--annotate") {
			return xarParseArgsLoop(rest, alPut(opts, "annotate", true))
		} else if alEqual(a, "--stats") {
			return xarParseArgsLoop(rest, alPut(opts, "stats", true))
		} else if alEqual(a, "--self-test") {
			return xarParseArgsLoop(rest, alPut(opts, "self-test", true))
		} else if alEqual(a, "--") {
			if (rest == nil) {
				return alCons(true, opts)
			} else if ((alTail(rest) == nil) && (alGet(opts, "file") == nil)) {
				return alCons(true, alPut(opts, "file", alHead(rest)))
			} else {
				return alCons(nil, "unexpected extra positional arguments after --")
			}
		} else if ((alLen(a) > 0) && (alAt(a, 0) == 45)) {
			return alCons(nil, alCat("unknown option: ", a))
		} else {
			if (alGet(opts, "file") == nil) {
				return xarParseArgsLoop(rest, alPut(opts, "file", a))
			} else {
				return alCons(nil, alCat("unexpected positional argument: ", a))
			}
		}
	}
}

// Format the single-line `RENDER lang=... defuns=... structs=... effectful=... lines=... ms=...`
// summary for `--stats`.
func xarFormatStats(lang string, df int64, st int64, ef int64, lines int64, ms int64) string {
	return alCat("RENDER lang=", lang, " defuns=", alStr(df), " structs=", alStr(st), " effectful=", alStr(ef), " lines=", alStr(lines), " ms=", alStr(ms))
}

// Return true when `p` contains ASCII control bytes (NUL, LF, CR, etc.) unsafe in file paths.
// local
func xarPathBadCtrlP(p string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		c := alAt(p, i)
		return ((c < 32) || (c == 127))
	}()) {
		return true
	} else {
		return xarPathBadCtrlP(p, alWrap((i + 1)), n)
	}
}

// Strip trailing slashes from a path while preserving `"/"`.
// local
func xarStripSlashes(p string, n int64) string {
	if ((n > 1) && (alAt(p, alWrap((n - 1))) == 47)) {
		return xarStripSlashes(p, alWrap((n - 1)))
	} else {
		return alSub(p, 0, n)
	}
}

// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// !caps: (!fs-ro !try)
func xarOutSymlinkHitLoop(p string, i int64, n int64) any {
	if (i > n) {
		return nil
	} else if ((i < n) && (!(alAt(p, i) == 47))) {
		return xarOutSymlinkHitLoop(p, alWrap((i + 1)), n)
	} else {
		pfx := alSub(p, 0, i)
		if ((alLen(pfx) == 0) || alEqual(pfx, ".") || alEqual(pfx, "..")) {
			return xarOutSymlinkHitLoop(p, alWrap((i + 1)), n)
		} else {
			lr := xaTry(
				func() any {
					return sysLstat(pfx)
				},
			)
			st := func() any { if (vecp(lr) && alEq(alAt(lr, 0), alSym("ok"))) { return alAt(lr, 1) }; return nil }()
			if ((!(st == nil)) && ((nth(2, st) & 61440) == 40960)) {
				return pfx
			} else {
				return xarOutSymlinkHitLoop(p, alWrap((i + 1)), n)
			}
		}
	}
}

// Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
// local
// !caps: (!fs-ro !exec !try)
func xarSameFileP(a string, b string) bool {
	ra := xaTry(
		func() any {
			return sysStat(a)
		},
	)
	rb := xaTry(
		func() any {
			return sysStat(b)
		},
	)
	sa := func() any { if (vecp(ra) && alEq(alAt(ra, 0), alSym("ok"))) { return alAt(ra, 1) }; return nil }()
	sb := func() any { if (vecp(rb) && alEq(alAt(rb, 0), alSym("ok"))) { return alAt(rb, 1) }; return nil }()
	if ((sa == nil) || (sb == nil)) {
		return nil
	} else if ((!(alEqual(nth(0, sa), nth(0, sb)))) ||
		(!(alEqual(nth(1, sa), nth(1, sb)))) ||
		(!(nth(2, sa) == nth(2, sb)))) {
		return nil
	} else if alEqual(a, b) {
		return true
	} else {
		return (alHead(sysExec([]any{"/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b}, "")) == 0)
	}
}

// Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
// local
// !caps: (!fs-ro !exec !try)
func xarValidateOutPath(outPath any, inPath string) any {
	if (outPath == nil) {
		return nil
	} else if ((alLen(outPath) == 0) || alTruthy(xarPathBadCtrlP(outPath, 0, alLen(outPath)))) {
		return alCat("invalid --out path: ", outPath)
	} else {
		p := xarStripSlashes(outPath, alLen(outPath))
		shit := xarOutSymlinkHitLoop(
			p,
			func() any { if ((alLen(p) > 0) && (alAt(p, 0) == 47)) { return 1 }; return 0 }(),
			alLen(p),
		)
		if (!(shit == nil)) {
			return alCat("Security error: refusing symlinked --out path: ", shit)
		} else if alTruthy(xarSameFileP(outPath, inPath)) {
			return alCat("refusing to overwrite input file: ", outPath)
		} else {
			sr := xaTry(
				func() any {
					return sysStat(outPath)
				},
			)
			st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
			if (st == nil) {
				return nil
			} else if alTruthy(nth(3, st)) {
				return alCat("--out path is a directory: ", outPath)
			} else if ((!((nth(2, st) & 61440) == 32768)) && (!(alEqual(outPath, "/dev/null")))) {
				return alCat("--out path is not a regular file: ", outPath)
			} else {
				return nil
			}
		}
	}
}

// Read, parse, and render the input `.aln` file to stdout or `--out`, emitting optional `--stats`,
// catching render errors cleanly as `alien-render: error:`, and returning CLI exit code 0 or 1.
// !caps: (!io !fs !exec !try)
func xarRunRenderFile(opts map[any]any) int64 {
	inPath := alGet(opts, "file")
	outPath := alGet(opts, "out")
	oerr := func() any { if (inPath == nil) { return nil }; return xarValidateOutPath(outPath, inPath) }()
	if (inPath == nil) {
		return xarErr("missing --file <in.aln> or <in.aln> (use --help for usage)")
	} else if (!alTruthy(xarTryRegularFileP(inPath))) {
		return xarErr(alCat("input file not found: ", inPath))
	} else if (!(oerr == nil)) {
		return xarErr(oerr)
	} else {
		t0 := sysTimeNs()
		rd := xaTry(
			func() any {
				return readFile(inPath)
			},
		)
		if (!(vecp(rd) && alEq(alAt(rd, 0), alSym("ok")))) {
			return xarErr(alCat("cannot read input file: ", inPath))
		} else {
			src := alAt(rd, 1)
			pres := xarParseLisp(src)
			if (alHead(pres) == nil) {
				return xarErr(alCat("parse error in ", inPath, ": ", alTail(pres)))
			} else {
				lang := alMapGetOr(opts, "lang", "py")
				outPath_2 := alGet(opts, "out")
				wantAnn := alGet(opts, "annotate")
				wantStats := alGet(opts, "stats")
				tr := xaTry(
					func() any {
						out, df, st, ef, lines := func() any { if alEqual(lang, "compact") { return xarRenderCompactSrc(src, alTail(pres), opts) }; return xarRenderProgramSrc(src, alTail(pres), lang, wantAnn) }()
						return []any{out, df, st, ef, lines}
					},
				)
				if (!(vecp(tr) && alEq(alAt(tr, 0), alSym("ok")))) {
					return xarErr(alCat("render error in ", inPath, ": ", alStr(func() any { if vecp(tr) { return alAt(tr, 1) }; return tr }())))
				} else {
					res := alAt(tr, 1)
					out := alAt(res, 0)
					df := alAt(res, 1)
					st := alAt(res, 2)
					ef := alAt(res, 3)
					lines := alAt(res, 4)
					ms := xarMsSince(t0)
					stLine := xarFormatStats(lang, df, st, ef, lines, ms)
					if (!(outPath_2 == nil)) {
						wr := xaTry(
							func() any {
								return writeFile(outPath_2, out)
							},
						)
						if (!(vecp(wr) && alEq(alAt(wr, 0), alSym("ok")))) {
							return xarErr(alCat("cannot write output file: ", outPath_2))
						} else {
							if alTruthy(wantStats) {
								print(stLine)
							}
							return 0
						}
					} else {
						xarWriteStdout(out)
						if alTruthy(wantStats) {
							xarWriteStderr(alCat(stLine, "\n"))
						}
						return 0
					}
				}
			}
		}
	}
}

// Check that a non-empty CLI argument contains only ASCII digits before converting it as a `--st-case` index.
func xarDigitsOnlyP(s string, i int64, n int64) bool {
	if (n == 0) {
		return nil
	} else if (i >= n) {
		return true
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xarDigitsOnlyP(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Exported CLI entrypoint for `alien-render`: parse `sys-argv` and dispatch to `--help`,
// `--self-test`, or single-file rendering.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() any {
	argv := sysArgv()
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	if (args == nil) {
		return xarErr("no arguments given (use --help for usage)")
	} else if (alEqual(alHead(args), "--st-case") && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
		sidx := alHead(alTail(args))
		if ((alLen(sidx) > 9) || (!(alTruthy(xarDigitsOnlyP(sidx, 0, alLen(sidx)))))) {
			return xarErr(alCat("invalid --st-case index: ", sidx))
		} else {
			idx := alInt(sidx)
			if ((idx < 1) || (idx > 52)) {
				return xarErr(alCat("invalid --st-case index (expected 1..52): ", sidx))
			} else if alTruthy(xarStRunOne(idx, nth(2, args))) {
				return 0
			} else {
				return 1
			}
		}
	} else {
		pres := xarParseArgsLoop(args, xarDefaultOpts())
		if (alHead(pres) == nil) {
			return xarErr(alTail(pres))
		} else {
			opts := alTail(pres)
			if alTruthy(alGet(opts, "help")) {
				return xarPrintHelp()
			} else if alTruthy(alGet(opts, "self-test")) {
				if (alTruthy(alGet(opts, "file")) ||
					alTruthy(alGet(opts, "out")) ||
					alTruthy(alGet(opts, "lang-set")) ||
					alTruthy(alGet(opts, "annotate")) ||
					alTruthy(alGet(opts, "stats"))) {
					return xarErr("--self-test cannot be combined with other options or input files")
				} else {
					return xarRunSelfTest()
				}
			} else {
				return xarRunRenderFile(opts)
			}
		}
	}
}

