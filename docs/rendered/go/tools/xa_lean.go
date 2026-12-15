// [Alien pure view (go) | 38 fns, 0 structs | 19 effectful]
// effects: sys-exec=6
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

// Count CPUs visible to this process, not the caller's OpenMP thread request. Fall back to serial if unknown.
// local
// !caps: (!fs-ro !exec !try)
func xalStCpus() int64 {
	if (!alTruthy(xalExecutableP("/usr/bin/nproc"))) {
		return 1
	} else {
		ex := sysExec(
			[]any{"/bin/sh", "-c", "unset OMP_NUM_THREADS OMP_THREAD_LIMIT; exec /usr/bin/nproc"},
			"",
		)
		raw := xalTrimRight(nth(1, ex))
		nbytes := alLen(raw)
		if ((alHead(ex) == 0) && (nbytes > 0) && (nbytes <= 9) && alTruthy(xalAllDigits(raw, 0, nbytes))) {
			n := alInt(raw)
			if (n > 0) {
				return n
			} else {
				return 1
			}
		} else {
			return 1
		}
	}
}

// Resolves Lean, selects serial or parallel self-test execution, and prints the summary banner with elapsed time.
// !caps: (!io !fs !exec !actors !try)
func xalRunSelfTestIn(opts map[string]any, tmpDir string) int64 {
	t0 := sysTimeNs()
	explicit := alMapGetOr(opts, "lean", nil)
	leanBin := xalResolveLean(explicit)
	if ((!(explicit == nil)) && (leanBin == nil)) {
		return xalErr(alCat("explicit --lean binary not found or not executable: ", alStr(explicit)))
	} else {
		cpus := func() any { if (leanBin == nil) { return 1 }; return xalStCpus() }()
		cap_2 := func() any { if (cpus >= 48) { return 16 }; return 8 }()
		njobs := xalMin2(cpus, xalMin2(cap_2, alMapGetOr(opts, "jobs", 12)))
		threads := xalMin2(3, alWrap(alDiv(xalMin2(24, cpus), njobs)))
		preOk := alAnd(
			xalStPreludeOpaque(),
			func() any {
				return alAnd(xalStT18cLeanErasure(), func() any { return xalStMvBoxing() })
			},
		)
		res := func() any { if alTruthy(preOk) { return xalRunSelfTestSuites(leanBin, tmpDir, njobs, threads) }; return alCons(nil, 0) }()
		asRes := func() any { if alTruthy(preOk) { return xalStRunAlienS(leanBin, tmpDir) }; return alCons(nil, 0) }()
		allOk := alAnd(alHead(res), func() any { return alHead(asRes) })
		skips := alWrap((alTail(res) + alTail(asRes)))
		ms := xalFormatMs((sysTimeNs() - t0))
		print(
			alCat("SELF-TEST ", func() any {
				if (!alTruthy(allOk)) {
					return "FAILED"
				} else if (skips > 0) {
					return alCat("PASSED WITH ", alStr(skips), " SKIPPED CHECKS (suite-level; lean not found; not counted as PASS)")
				} else {
					return "ALL PASSED"
				}
			}(), " in ", ms, " ms"),
		)
		if alTruthy(allOk) {
			return 0
		} else {
			return 1
		}
	}
}

// Creates a private `0700` temp directory via `mktemp -d`, runs the self-test under `xa-try`, and cleans up unconditionally.
// !caps: (!io !fs !exec !actors !try)
func xalRunSelfTest(opts any) any {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"umask 077 && exec /usr/bin/mktemp -d \"$1\"",
			"_",
			"/tmp/alien-lean-test.XXXXXXXX",
		},
		"",
	)
	tmpDir := xalTrimRight(nth(1, ex))
	if ((!(alHead(ex) == 0)) || (alLen(tmpDir) == 0)) {
		return xalErr("could not create private Lean self-test directory")
	} else {
		result := xaTry(
			func() any {
				return xalRunSelfTestIn(opts, tmpDir)
			},
		)
		cleanup := sysExec([]any{"/usr/bin/rm", "-rf", "--", tmpDir}, "")
		if (!(alHead(cleanup) == 0)) {
			return xalErr("could not remove private Lean self-test directory")
		} else if alEq(alAt(result, 0), alSym("ok")) {
			return alAt(result, 1)
		} else {
			return xalErr(alCat("Lean self-test failed: ", formatSexp(alAt(result, 1))))
		}
	}
}

// Prints the `alien-lean` CLI usage summary and flags to stdout and returns exit code 0.
// !caps: !io
func xalPrintHelp() any {
	print("Alien -> Lean 4 Mechanized Pure AST & Typed Alien-S Extractor")
	print("")
	print("Usage: alien-lean [options]")
	print("  --file <in.aln>                  Input source file to translate")
	print("  --out <out.lean>                 Output Lean 4 file path (default: stdout)")
	print("  --module <Name>                  Lean 4 namespace name (default: AlienExtracted / AlienSExtracted)")
	print("  --roots <a,b,...>                Extract only these definitions and their callees")
	print("  --emit-prelude                   Emit standalone shared prelude module")
	print("  --import-prelude                 Import shared prelude instead of inlining it")
	print("  --alien-s                        Extract Typed Alien-S (freestanding / runtime leaves)")
	print("  --source <path[:defs]>           Repeatable Typed Alien-S source file or quoted-def spec")
	print("  --quoted-def <d1,d2,...>         Repeatable quoted-def list for --alien-s --file")
	print("  --standalone-leaves              Runtime-leaf mode (no struct-layout/call-leaf, >6 ABI words)")
	print("  --prelude-module <Mod>           Custom prelude module name (requires --alien-s --import-prelude)")
	print("  --mmio-model <trace|ram>         MMIO model for --alien-s (default: trace)")
	print("  --isa-oracle <x86-64|aarch64>    Enable privileged ISA oracle for --alien-s")
	print("  --model-unchecked-as-checked     Opt-in modeling of at-unchecked as checked Slice.load 1")
	print("  --check                          Compare generated output byte-for-byte with existing --out")
	print("  --verify-lean                    Verify emitted Lean 4 with lean -DwarningAsError=true")
	print("  --lean <path>                    Explicit lean4 binary path for --self-test / --verify-lean")
	print("  --jobs <N>                       Requested Lean workers for --self-test (1..16)")
	print("  --stats                          Print stats line")
	print("  --self-test                      Extract suite & verify live with Lean 4 kernel (0 sorry)")
	print("  --help, -h                       Show this help message")
	return 0
}

// Default to a wide-host worker request; execution applies the affinity and thread caps.
func xalDefaultOpts() map[string]any {
	return alNarrow[map[string]any](alPut(alPut(map[any]any{}, "module", "AlienExtracted"), "jobs", 12))
}

// Consumes a required string argument following a CLI flag and resumes argument parsing.
func xalTakeStr(flag string, rest XalStrlist, opts map[string]any, key string) XalRespair {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag))
	} else {
		return xalParseArgsLoop(alTail(rest), alPut(opts, key, alHead(rest)))
	}
}

// Consumes a repeatable string argument and appends it to list `key` in `opts`.
// local
func xalTakeList(flag string, rest XalStrlist, opts map[string]any, key string) XalRespair {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag))
	} else {
		cur := alMapGetOr(opts, key, nil)
		return xalParseArgsLoop(alTail(rest), alPut(opts, key, xalAppendFast(cur, []any{alHead(rest)})))
	}
}

// Tail-recursively parses an integer in 1..16 without BigInt allocation (fails closed as soon as acc > 16).
// local
func xalParseJobsLoop(s string, i int64, n int64, acc int64) *int64 {
	if (acc > 16) {
		return nil
	} else if (i >= n) {
		if (acc >= 1) {
			return acc
		} else {
			panic("non-exhaustive")
		}
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xalParseJobsLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + alWrap((c - 48)))))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Parses and bounds-checks the `--jobs` worker count string as an integer in `1..16`.
func xalParseJobsStr(s string) *int64 {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		return xalParseJobsLoop(s, 0, n, 0)
	}
}

// Consumes and validates the `--jobs` flag value, returning exit code 2 on missing or out-of-range values.
func xalTakeJobs(rest XalStrlist, opts map[string]any) XalRespair {
	if (rest == nil) {
		return alCons(nil, alCons("missing value for --jobs", 2))
	} else {
		v := xalParseJobsStr(alHead(rest))
		if (v == nil) {
			return alCons(nil, alCons(alCat("invalid --jobs value (expected integer 1..16): ", alHead(rest)), 2))
		} else {
			return xalParseArgsLoop(alTail(rest), alPut(opts, "jobs", v))
		}
	}
}

// Tail-recursively parses `alien-lean` CLI flags into an options map or an error diagnostic.
func xalParseArgsLoop(args XalStrlist, opts map[string]any) XalRespair {
	if (args == nil) {
		return alCons(true, opts)
	} else {
		a := alHead(args)
		rest := alTail(args)
		if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return xalParseArgsLoop(rest, alPut(opts, "help", true))
		} else if alEqual(a, "--file") {
			return xalTakeStr(a, rest, opts, "file")
		} else if alEqual(a, "--out") {
			return xalTakeStr(a, rest, opts, "out")
		} else if alEqual(a, "--module") {
			if (rest == nil) {
				return alCons(nil, "missing value for --module")
			} else {
				return xalParseArgsLoop(alTail(rest), alPut(alPut(opts, "module", alHead(rest)), "module-set", true))
			}
		} else if alEqual(a, "--roots") {
			return xalTakeStr(a, rest, opts, "roots")
		} else if alEqual(a, "--emit-prelude") {
			return xalParseArgsLoop(rest, alPut(opts, "emit-prelude", true))
		} else if alEqual(a, "--import-prelude") {
			return xalParseArgsLoop(rest, alPut(opts, "import-prelude", true))
		} else if alEqual(a, "--alien-s") {
			return xalParseArgsLoop(rest, alPut(opts, "alien-s", true))
		} else if alEqual(a, "--source") {
			return xalTakeList(a, rest, opts, "sources")
		} else if alEqual(a, "--quoted-def") {
			return xalTakeList(a, rest, opts, "quoted-defs")
		} else if alEqual(a, "--standalone-leaves") {
			return xalParseArgsLoop(rest, alPut(opts, "standalone-leaves", true))
		} else if alEqual(a, "--prelude-module") {
			return xalTakeStr(a, rest, opts, "prelude-module")
		} else if alEqual(a, "--mmio-model") {
			return xalTakeStr(a, rest, opts, "mmio-model")
		} else if alEqual(a, "--isa-oracle") {
			return xalTakeStr(a, rest, opts, "isa-oracle")
		} else if alEqual(a, "--model-unchecked-as-checked") {
			return xalParseArgsLoop(rest, alPut(opts, "model-unchecked", true))
		} else if alEqual(a, "--check") {
			return xalParseArgsLoop(rest, alPut(opts, "check", true))
		} else if alEqual(a, "--verify-lean") {
			return xalParseArgsLoop(rest, alPut(opts, "verify-lean", true))
		} else if alEqual(a, "--lean") {
			return xalTakeStr(a, rest, opts, "lean")
		} else if alEqual(a, "--jobs") {
			return xalTakeJobs(rest, opts)
		} else if alEqual(a, "--stats") {
			return xalParseArgsLoop(rest, alPut(opts, "stats", true))
		} else if alEqual(a, "--self-test") {
			return xalParseArgsLoop(rest, alPut(opts, "self-test", true))
		} else if alEqual(a, "--") {
			if (rest == nil) {
				return alCons(true, opts)
			} else {
				return alCons(nil, alCat("unexpected argument after --: ", alHead(rest)))
			}
		} else {
			return alCons(nil, alCat("unknown argument: ", a))
		}
	}
}

// Formats the single-line `LEAN defuns=... pure_ok=... lean_lines=... ms=...` metrics output for `--stats`.
func xalFormatStats(dcnt any, pureOk any, lcnt any, ms any) any {
	return alCat("LEAN defuns=", alStr(dcnt), " pure_ok=", func() any { if alTruthy(pureOk) { return "t" }; return "nil" }(), " lean_lines=", alStr(lcnt), " ms=", alStr(ms))
}

// Splits a comma-separated CLI value into non-empty tokens.
// local
func xalSplitCommas(s string, i int64, start int64, acc []string) []string {
	if (i == alLen(s)) {
		return reverse(func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }())
	} else if (alAt(s, i) == 44) {
		return xalSplitCommas(
			s,
			alWrap((i + 1)),
			alWrap((i + 1)),
			func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }(),
		)
	} else {
		return xalSplitCommas(s, alWrap((i + 1)), start, acc)
	}
}

// Flattens repeatable `--quoted-def <d1,d2,...>` entries into an ordered list of names, failing on empty entries.
// local
func xalAsFlattenQdefs(raws []string, acc []string) XalRespair {
	if (raws == nil) {
		return alCons(true, acc)
	} else {
		parts := xalSplitCommas(alHead(raws), 0, 0, nil)
		if (parts == nil) {
			return alCons(nil, "--quoted-def requires at least one definition name")
		} else {
			return xalAsFlattenQdefs(alTail(raws), xalAppendFast(acc, parts))
		}
	}
}

// Finds the last occurrence of byte `b` in string `s`, or `-1` if absent.
// local
func xalAsRfindByte(s string, i int64, b int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == b) {
		return i
	} else {
		return xalAsRfindByte(s, alWrap((i - 1)), b)
	}
}

// Parses one `--source <path>` or `--source <path>:<d1,d2,...>` spec into `(cons path qdef-list)`.
// Colons inside directory components (before the last `/`) are preserved as part of the path.
// local
func xalAsParseSourceSpec(spec string) XalRespair {
	n := alLen(spec)
	col := xalAsRfindByte(spec, alWrap((n - 1)), 58)
	sl := xalAsRfindByte(spec, alWrap((n - 1)), 47)
	if ((col < 0) || (col < sl)) {
		if (n == 0) {
			return alCons(nil, "empty --source path")
		} else {
			return alCons(true, alCons(spec, nil))
		}
	} else {
		p := alSub(spec, 0, col)
		ds := xalSplitCommas(alSub(spec, alWrap((col + 1)), n), 0, 0, nil)
		if (alLen(p) == 0) {
			return alCons(nil, alCat("empty path in --source ", spec))
		} else if (ds == nil) {
			return alCons(nil, alCat("empty quoted-def list in --source ", spec))
		} else {
			return alCons(true, alCons(p, ds))
		}
	}
}

// Returns directory prefix of `path` (`"."` when `path` has no `/`).
// local
func xalAsDirname(path string) string {
	sl := xalAsRfindByte(path, alWrap((alLen(path) - 1)), 47)
	if (sl < 0) {
		return "."
	} else if (sl == 0) {
		return "/"
	} else {
		return alSub(path, 0, sl)
	}
}

// Loads and parses Typed Alien-S forms from one `(path . qdefs)` entry.
// local
// !caps: (!fs-ro !try)
func xalAsLoadOneSource(path string, qdefs []string, standaloneP bool) XalRespair {
	if (!alTruthy(xalRegularFileP(path))) {
		return alCons(nil, alCat("input file not found: ", path))
	} else {
		rd := xalSafeReadFile(path)
		if (alHead(rd) == nil) {
			return rd
		} else {
			pr := tryParseLisp(alTail(rd))
			if (!(alEq(alAt(pr, 0), alSym("ok")))) {
				return alCons(nil, alCat("parse error in ", path, ": ", alStr(alAt(pr, 1))))
			} else if alTruthy(xalAstDepthExceedsP([]any{alCons(alAt(pr, 1), 0)}, 2048)) {
				return alCons(nil, alCat("parse error in ", path, ": AST nesting depth exceeds maximum (2048)"))
			} else if (qdefs == nil) {
				return alCons(true, alAt(pr, 1))
			} else {
				return xalAsExtractQuotedDefs(alAt(pr, 1), qdefs, standaloneP)
			}
		}
	}
}

// Loads all `--source` specs in CLI order and concatenates their extracted Typed Alien-S forms.
// When a raw spec itself names an existing regular file (including a basename containing `:`), loads it whole.
// local
// !caps: (!fs-ro !try)
func xalAsLoadSources(specs []string, standaloneP bool, acc []any) XalRespair {
	if (specs == nil) {
		return alCons(true, acc)
	} else {
		raw := alHead(specs)
		return xalLetOk(
			(sp(func() any { if ((alLen(raw) > 0) && alTruthy(xalRegularFileP(raw))) { return alCons(true, alCons(raw, nil)) }; return xalAsParseSourceSpec(raw) }()))(fs(xalAsLoadOneSource(alHead(sp), alTail(sp), standaloneP))),
			xalAsLoadSources(alTail(specs), standaloneP, xalAppendFast(acc, fs)),
		)
	}
}

// Verifies emitted Alien-S Lean source with `lean -DwarningAsError=true` in an isolated private `0700` tmpdir.
// local
// !caps: (!fs !exec !try)
func xalAsVerifyInTmp(leanBin string, tmpDir string, modName string, src string, importPre bool, preMod string, outPath *string) XalRespair {
	preOk := func() any {
		if (!alTruthy(importPre)) {
			return alCons(true, true)
		} else {
			preLean := alCat(tmpDir, "/", preMod, ".lean")
			preOlean := alCat(tmpDir, "/", preMod, ".olean")
			preSrc := func() any {
				if alEqual(preMod, "AlienSModel") {
					return alCons(true, xalAsEmitPreludeStandalone("AlienSModel"))
				} else {
					dir := func() any { if (outPath == nil) { return "." }; return xalAsDirname(outPath) }()
					cand := alCat(dir, "/", preMod, ".lean")
					if alTruthy(xalRegularFileP(cand)) {
						return xalSafeReadFile(cand)
					} else {
						return alCons(nil, alCat("--verify-lean: custom prelude not found at ", cand))
					}
				}
			}()
			if (alHead(preSrc) == nil) {
				return preSrc
			} else {
				_w := writeFile(preLean, alTail(preSrc))
				ex := xalAsRunLeanStrict(leanBin, tmpDir, preLean, nil, preOlean)
				if ((nth(0, ex) == 0) && alTruthy(xalRegularFileP(preOlean))) {
					return alCons(true, true)
				} else {
					return alCons(nil, alCat("prelude verification failed (rc=", alStr(nth(0, ex)), "): ", nth(1, ex), nth(2, ex)))
				}
			}
		}
	}()
	if (alHead(preOk) == nil) {
		return preOk
	} else {
		target := alCat(tmpDir, "/", modName, ".lean")
		_wt := writeFile(target, src)
		ex := xalAsRunLeanStrict(leanBin, tmpDir, target, importPre, nil)
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		if (!(rc == 0)) {
			return alCons(nil, alCat("Lean verification failed (rc=", alStr(rc), "):\n", out, err))
		} else if (!(alTruthy(xalStNoSorryAxP(out, err)))) {
			return alCons(nil, "Lean verification failed: sorryAx detected")
		} else {
			return alCons(true, true)
		}
	}
}

// Allocates a private `0700` temp directory, runs strict Lean 4 verification, and removes the temp directory unconditionally.
// !caps: (!fs !exec !try)
func xalAsVerifyLean(opts map[string]any, modName string, src string, importPre bool, preMod string) XalRespair {
	explicit := alMapGetOr(opts, "lean", nil)
	leanBin := xalResolveLean(explicit)
	if (leanBin == nil) {
		if (!(explicit == nil)) {
			return alCons(nil, alCat("explicit --lean binary not found or not executable: ", alStr(explicit)))
		} else {
			return alCons(nil, "--verify-lean requires a lean binary (pass --lean <path> or install ~/.local/bin/lean)")
		}
	} else {
		ex := sysExec(
			[]any{
				"/bin/sh",
				"-c",
				"umask 077 && exec /usr/bin/mktemp -d \"$1\"",
				"_",
				"/tmp/alien-s-verify.XXXXXXXX",
			},
			"",
		)
		tmpDir := xalTrimRight(nth(1, ex))
		if ((!(alHead(ex) == 0)) || (alLen(tmpDir) == 0)) {
			return alCons(nil, "could not create private --verify-lean temp directory")
		} else {
			res := xaTry(
				func() any {
					return xalAsVerifyInTmp(leanBin, tmpDir, modName, src, importPre, preMod, alMapGetOr(opts, "out", nil))
				},
			)
			clean := sysExec([]any{"/usr/bin/rm", "-rf", "--", tmpDir}, "")
			if (!(alHead(clean) == 0)) {
				return alCons(nil, "could not remove private --verify-lean temp directory")
			} else if alEq(alAt(res, 0), alSym("ok")) {
				return alAt(res, 1)
			} else {
				return alCons(nil, alCat("--verify-lean failed: ", formatSexp(alAt(res, 1))))
			}
		}
	}
}

// Finalizes `--alien-s` output: runs `--verify-lean` and `--check` or writes `--out`/stdout and optional `--stats`.
// local
// !caps: (!io !fs !exec !try)
func xalAsFinishOutput(opts map[string]any, modName string, res string, importPre bool, preMod string, stats *[]any, t0 int64) int64 {
	outPath := alMapGetOr(opts, "out", nil)
	checkP := alMapGetOr(opts, "check", nil)
	verifyP := alMapGetOr(opts, "verify-lean", nil)
	wantStats := alMapGetOr(opts, "stats", nil)
	vres := func() any { if alTruthy(verifyP) { return xalAsVerifyLean(opts, modName, res, importPre, preMod) }; return alCons(true, true) }()
	if (alHead(vres) == nil) {
		return xalErr(alTail(vres))
	} else if alTruthy(checkP) {
		if (outPath == nil) {
			return xalErr("--check requires --out <existing.lean>")
		} else if (!alTruthy(xalRegularFileP(outPath))) {
			return xalErr(alCat("--check target not found: ", outPath))
		} else {
			rd := xalSafeReadFile(outPath)
			if (alHead(rd) == nil) {
				return xalErr(alTail(rd))
			} else if (!(alEqual(alTail(rd), res))) {
				return xalErr(alCat("--check drift detected: ", outPath, " differs from freshly extracted Lean 4"))
			} else {
				return 0
			}
		}
	} else {
		stLine := func() any { if (stats == nil) { return alCat("ALIEN-S prelude=1 lines=", alStr(xalCountLines(res)), " ms=", alStr(xalMsSince(t0))) }; return alCat("ALIEN-S structs=", alStr(alAt(stats, 0)), " leaves=", alStr(alAt(stats, 1)), " isr_leaves=", alStr(alAt(stats, 2)), " priv_leaves=", alStr(alAt(stats, 3)), " lines=", alStr(alAt(stats, 4)), " ms=", alStr(xalMsSince(t0))) }()
		inputs := func() any {
			f := alMapGetOr(opts, "file", nil)
			srcs := xalSourcePaths(alMapGetOr(opts, "sources", nil), nil)
			if (f == nil) {
				return srcs
			} else {
				return alCons(f, srcs)
			}
		}()
		if (!(outPath == nil)) {
			werr := xalSafeWriteOut(outPath, res, inputs)
			if (!(werr == nil)) {
				return xalErr(werr)
			} else {
				if alTruthy(wantStats) {
					print(stLine)
				}
				return 0
			}
		} else {
			xalWriteStdout(res)
			if alTruthy(wantStats) {
				xalWriteStderr(alCat(stLine, "\n"))
			}
			return 0
		}
	}
}

// Validates `--alien-s` CLI options and dispatches prelude emission or Typed Alien-S module extraction.
// local
// !caps: (!io !fs !exec !try)
func xalRunAlienS(opts map[string]any) int64 {
	t0 := sysTimeNs()
	emitPre := alMapGetOr(opts, "emit-prelude", nil)
	importPre := alMapGetOr(opts, "import-prelude", nil)
	preModRaw := alMapGetOr(opts, "prelude-module", nil)
	preMod := func() any { if (preModRaw == nil) { return "AlienSModel" }; return preModRaw }()
	modName := func() any {
		if alTruthy(alMapGetOr(opts, "module-set", nil)) {
			return alMapGetOr(opts, "module", "AlienSExtracted")
		} else if alTruthy(emitPre) {
			return "AlienSModel"
		} else {
			return "AlienSExtracted"
		}
	}()
	mmioModel := alMapGetOr(opts, "mmio-model", "trace")
	isaOracle := alMapGetOr(opts, "isa-oracle", nil)
	inFile := alMapGetOr(opts, "file", nil)
	sources := alMapGetOr(opts, "sources", nil)
	qdefsRaw := alMapGetOr(opts, "quoted-defs", nil)
	standaloneP := alMapGetOr(opts, "standalone-leaves", nil)
	explicitLean := alMapGetOr(opts, "lean", nil)
	if ((!(explicitLean == nil)) && (xalResolveLean(explicitLean) == nil)) {
		return xalErr(alCat("explicit --lean binary not found or not executable: ", alStr(explicitLean)))
	} else if (!alTruthy(xalAsValidLeanModP(modName))) {
		return xalErr(alCat("invalid Lean --module name: ", modName))
	} else if ((!(preModRaw == nil)) && (!alTruthy(importPre))) {
		return xalErr("--prelude-module requires --import-prelude")
	} else if (!alTruthy(xalAsValidLeanSegP(preMod))) {
		return xalErr(alCat("invalid --prelude-module name (single non-keyword identifier required): ", preMod))
	} else if (!(alEqual(mmioModel, "trace") || alEqual(mmioModel, "ram"))) {
		return xalErr(alCat("invalid --mmio-model (expected trace or ram): ", mmioModel))
	} else if ((!(isaOracle == nil)) && (!(alEqual(isaOracle, "x86-64") || alEqual(isaOracle, "aarch64")))) {
		return xalErr(alCat("invalid --isa-oracle (expected x86-64 or aarch64): ", isaOracle))
	} else if alTruthy(emitPre) {
		if ((!(inFile == nil)) || (!(sources == nil)) || alTruthy(importPre)) {
			return xalErr("--emit-prelude cannot be combined with --file, --source, or --import-prelude")
		} else {
			return xalAsFinishOutput(opts, modName, xalAsEmitPreludeStandalone(modName), nil, preMod, nil, t0)
		}
	} else if ((!(inFile == nil)) && (!(sources == nil))) {
		return xalErr("--file and --source are mutually exclusive")
	} else if ((!(sources == nil)) && (!(qdefsRaw == nil))) {
		return xalErr("--quoted-def cannot be combined with --source (use --source <path>:<d1,d2>)")
	} else if ((inFile == nil) && (sources == nil)) {
		return xalErr("--alien-s requires --file <in.aln>, --source <path[:defs]>, or --emit-prelude")
	} else {
		rootsS := alMapGetOr(opts, "roots", nil)
		roots := func() any { if (rootsS == nil) { return nil }; return xalSplitCommas(rootsS, 0, 0, nil) }()
		if ((!(rootsS == nil)) && (roots == nil)) {
			return xalErr("--roots needs at least one name")
		} else {
			formsRes := func() any {
				if (!(sources == nil)) {
					return xalAsLoadSources(sources, standaloneP, nil)
				} else if (qdefsRaw == nil) {
					return xalAsLoadOneSource(inFile, nil, standaloneP)
				} else {
					qf := xalAsFlattenQdefs(qdefsRaw, nil)
					if (alHead(qf) == nil) {
						return qf
					} else {
						return xalAsLoadOneSource(inFile, alTail(qf), standaloneP)
					}
				}
			}()
			if (alHead(formsRes) == nil) {
				return xalErr(alTail(formsRes))
			} else {
				cfg := alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, "module", modName), "import-prelude", importPre), "prelude-module", preMod), "mmio-model", mmioModel), "isa-oracle", isaOracle), "standalone-leaves", standaloneP), "model-unchecked", alMapGetOr(opts, "model-unchecked", nil)), "roots", roots)
				ares := xalAsAnalyzeModule(alTail(formsRes), cfg)
				if (alHead(ares) == nil) {
					return xalErr(alTail(ares))
				} else {
					em := xalAsEmitModule(alTail(ares), cfg)
					return xalAsFinishOutput(opts, modName, alAt(em, 0), importPre, preMod, alAt(em, 1), t0)
				}
			}
		}
	}
}

// Parses for `--roots` slicing: depth and f64 checks run now, the non-UTF-8 check after pruning (xal-roots-prune).
// local
func xalParseLispForRoots(src string) XalRespair {
	r := tryParseLisp(src)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alCons(nil, alCat("parse error: ", alStr(alAt(r, 1))))
	} else if alTruthy(xalAstDepthExceedsP([]any{alCons(alAt(r, 1), 0)}, 2048)) {
		return alCons(nil, "AST nesting depth exceeds maximum (2048)")
	} else if alTruthy(xalHasF64P([]any{alAt(r, 1)})) {
		return alCons(nil, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)")
	} else {
		return alCons(true, alAt(r, 1))
	}
}

// Returns an error message when `--self-test` is combined with extraction or `--alien-s` options (only `--lean` and `--jobs` are allowed).
// local
func xalCheckSelfTestConflicts(opts map[string]any) *string {
	if (alTruthy(alMapGetOr(opts, "file", nil)) ||
		alTruthy(alMapGetOr(opts, "out", nil)) ||
		alTruthy(alMapGetOr(opts, "module-set", nil)) ||
		alTruthy(alMapGetOr(opts, "roots", nil)) ||
		alTruthy(alMapGetOr(opts, "emit-prelude", nil)) ||
		alTruthy(alMapGetOr(opts, "import-prelude", nil)) ||
		alTruthy(alMapGetOr(opts, "alien-s", nil)) ||
		alTruthy(alMapGetOr(opts, "stats", nil)) ||
		alTruthy(xalCheckNoAlienSFlags(opts))) {
		return "--self-test cannot be combined with extraction options (only --lean and --jobs are allowed)"
	} else {
		panic("non-exhaustive")
	}
}

// Returns an error message if any `--alien-s`-only option was passed without `--alien-s`.
// local
func xalCheckNoAlienSFlags(opts map[string]any) *string {
	if (!(alMapGetOr(opts, "sources", nil) == nil)) {
		return "--source requires --alien-s"
	} else if (!(alMapGetOr(opts, "quoted-defs", nil) == nil)) {
		return "--quoted-def requires --alien-s"
	} else if alTruthy(alMapGetOr(opts, "standalone-leaves", nil)) {
		return "--standalone-leaves requires --alien-s"
	} else if (!(alMapGetOr(opts, "prelude-module", nil) == nil)) {
		return "--prelude-module requires --alien-s"
	} else if (!(alMapGetOr(opts, "mmio-model", nil) == nil)) {
		return "--mmio-model requires --alien-s"
	} else if (!(alMapGetOr(opts, "isa-oracle", nil) == nil)) {
		return "--isa-oracle requires --alien-s"
	} else if alTruthy(alMapGetOr(opts, "model-unchecked", nil)) {
		return "--model-unchecked-as-checked requires --alien-s"
	} else if alTruthy(alMapGetOr(opts, "check", nil)) {
		return "--check requires --alien-s"
	} else if alTruthy(alMapGetOr(opts, "verify-lean", nil)) {
		return "--verify-lean requires --alien-s"
	} else {
		return nil
	}
}

// Return true when `p` contains ASCII control bytes unsafe in file paths.
// local
func xalPathBadCtrlP(p string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		c := alAt(p, i)
		return ((c < 32) || (c == 127))
	}()) {
		return true
	} else {
		return xalPathBadCtrlP(p, alWrap((i + 1)), n)
	}
}

// Strip trailing slashes from a path while preserving `"/"`.
// local
func xalStripSlashes(p string, n int64) string {
	if ((n > 1) && (alAt(p, alWrap((n - 1))) == 47)) {
		return xalStripSlashes(p, alWrap((n - 1)))
	} else {
		return alSub(p, 0, n)
	}
}

// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// !caps: (!fs-ro !try)
func xalOutSymlinkHitLoop(p string, i int64, n int64) any {
	if (i > n) {
		return nil
	} else if ((i < n) && (!(alAt(p, i) == 47))) {
		return xalOutSymlinkHitLoop(p, alWrap((i + 1)), n)
	} else {
		pfx := alSub(p, 0, i)
		if ((alLen(pfx) == 0) || alEqual(pfx, ".") || alEqual(pfx, "..")) {
			return xalOutSymlinkHitLoop(p, alWrap((i + 1)), n)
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
				return xalOutSymlinkHitLoop(p, alWrap((i + 1)), n)
			}
		}
	}
}

// Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
// local
// !caps: (!fs-ro !exec !try)
func xalSameFileP(a string, b string) bool {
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

// Check whether `out-path` aliases any input path in `inputs`.
// local
// !caps: (!fs-ro !exec !try)
func xalAliasesAnyP(outPath string, inputs any) bool {
	if (inputs == nil) {
		return nil
	} else if (stringp(alHead(inputs)) && alTruthy(xalSameFileP(outPath, alHead(inputs)))) {
		return true
	} else {
		return xalAliasesAnyP(outPath, alTail(inputs))
	}
}

// Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
// local
// !caps: (!fs-ro !exec !try)
func xalValidateOutPath(outPath any, inputs any) any {
	if (outPath == nil) {
		return nil
	} else if ((alLen(outPath) == 0) || alTruthy(xalPathBadCtrlP(outPath, 0, alLen(outPath)))) {
		return alCat("invalid --out path: ", outPath)
	} else {
		p := xalStripSlashes(outPath, alLen(outPath))
		shit := xalOutSymlinkHitLoop(
			p,
			func() any { if ((alLen(p) > 0) && (alAt(p, 0) == 47)) { return 1 }; return 0 }(),
			alLen(p),
		)
		if (!(shit == nil)) {
			return alCat("Security error: refusing symlinked --out path: ", shit)
		} else if alTruthy(xalAliasesAnyP(outPath, inputs)) {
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

// Extract path portion from `--source <path[:defs]>` entries for output alias checking (matching `xal-as-parse-source-spec`).
// local
func xalSourcePaths(srcs any, acc any) any {
	if (srcs == nil) {
		return reverse(acc)
	} else {
		s := alHead(srcs)
		n := alLen(s)
		c := xalAsRfindByte(s, alWrap((n - 1)), 58)
		sl := xalAsRfindByte(s, alWrap((n - 1)), 47)
		p := func() any { if ((c > 0) && (c > sl)) { return alSub(s, 0, c) }; return s }()
		return xalSourcePaths(alTail(srcs), alCons(p, alCons(s, acc)))
	}
}

// Write `text` to `out-path` after validating safety, returning nil on success or an error message string.
// local
// !caps: (!fs !fs-ro !exec !try)
func xalSafeWriteOut(outPath string, text string, inputs any) any {
	oerr := xalValidateOutPath(outPath, inputs)
	if (!(oerr == nil)) {
		return oerr
	} else {
		wr := xaTry(
			func() any {
				return writeFile(outPath, text)
			},
		)
		if (vecp(wr) && alEq(alAt(wr, 0), alSym("ok"))) {
			return nil
		} else {
			return alCat("cannot write output file: ", outPath)
		}
	}
}

// Read `path` under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
// local
// !caps: (!fs-ro !try)
func xalSafeReadFile(path string) any {
	rd := xaTry(
		func() any {
			return readFile(path)
		},
	)
	if (vecp(rd) && alEq(alAt(rd, 0), alSym("ok"))) {
		return alCons(true, alAt(rd, 1))
	} else {
		return alCons(nil, alCat("cannot read file: ", path))
	}
}

// Reads an Alien source file, extracts it to Lean 4, writes to `--out` or stdout, and optionally prints stats.
// !caps: (!io !fs !exec !try)
func xalRunExtractFile(opts map[string]any) int64 {
	inPath := alMapGetOr(opts, "file", nil)
	outPath := alMapGetOr(opts, "out", nil)
	oerr := func() any { if (inPath == nil) { return nil }; return xalValidateOutPath(outPath, []any{inPath}) }()
	if (inPath == nil) {
		return xalErr("missing --file <in.aln> (or pass --self-test / --help)")
	} else if (!alTruthy(xalRegularFileP(inPath))) {
		return xalErr(alCat("input file not found: ", inPath))
	} else if (!(oerr == nil)) {
		return xalErr(oerr)
	} else {
		t0 := sysTimeNs()
		rootsS := alMapGetOr(opts, "roots", nil)
		roots := func() any { if (rootsS == nil) { return nil }; return xalSplitCommas(rootsS, 0, 0, nil) }()
		rd := xalSafeReadFile(inPath)
		if (alHead(rd) == nil) {
			return xalErr(alTail(rd))
		} else {
			src := alTail(rd)
			pres := func() any {
				if ((!(rootsS == nil)) && (roots == nil)) {
					return alCons(nil, "--roots needs at least one name")
				} else if (roots == nil) {
					return xalParseLispGuarded(src)
				} else {
					return xalParseLispForRoots(src)
				}
			}()
			if (alHead(pres) == nil) {
				return xalErr(alCat("parse error in ", inPath, ": ", alTail(pres)))
			} else {
				modName := alMapGetOr(opts, "module", "AlienExtracted")
				wantStats := alMapGetOr(opts, "stats", nil)
				if (!alTruthy(xalAsValidLeanModP(modName))) {
					return xalErr(alCat("invalid Lean --module name: ", modName))
				} else {
					ok, res, dcnt, lcnt := xalTranslateProgramRoots(
	xalT18cLeanEraseForms(alTail(pres), nil),
	modName,
	func() any { if alTruthy(opts["import-prelude"]) { return alSym("open") }; return nil }(),
	roots,
)
					if (ok == nil) {
						return xalErr(res)
					} else {
						ms := xalMsSince(t0)
						stLine := xalFormatStats(dcnt, true, lcnt, ms)
						if (!(outPath == nil)) {
							werr := xalSafeWriteOut(outPath, res, []any{inPath})
							if (!(werr == nil)) {
								return xalErr(werr)
							} else {
								if alTruthy(wantStats) {
									print(stLine)
								}
								return 0
							}
						} else {
							xalWriteStdout(res)
							if alTruthy(wantStats) {
								xalWriteStderr(alCat(stLine, "\n"))
							}
							return 0
						}
					}
				}
			}
		}
	}
}

// Emits the standalone shared AlienPrelude.lean module to `--out` or stdout.
// local
// !caps: (!io !fs !exec !try)
func xalRunEmitPrelude(opts map[string]any) int64 {
	outPath := alMapGetOr(opts, "out", nil)
	res := xalEmitPreludeStandalone()
	if (!(outPath == nil)) {
		werr := xalSafeWriteOut(outPath, res, nil)
		if (!(werr == nil)) {
			return xalErr(werr)
		} else {
			return 0
		}
	} else {
		xalWriteStdout(res)
		return 0
	}
}

// Exported `alien-lean` CLI entrypoint dispatching `--help`, `--self-test`, `--alien-s`, `--emit-prelude`, and file extraction.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() any {
	argv := sysArgv()
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	if (args == nil) {
		return xalErr("no arguments given (use --help for usage)")
	} else {
		pres := xalParseArgsLoop(args, xalDefaultOpts())
		if (alHead(pres) == nil) {
			if pairp(alTail(pres)) {
				return xalErrCode(alHead(alTail(pres)), alTail(alTail(pres)))
			} else {
				return xalErr(alTail(pres))
			}
		} else {
			opts := alTail(pres)
			if alTruthy(alGet(opts, "help")) {
				return xalPrintHelp()
			} else if alTruthy(alGet(opts, "self-test")) {
				serr := xalCheckSelfTestConflicts(opts)
				if (!(serr == nil)) {
					return xalErr(serr)
				} else {
					return xalRunSelfTest(opts)
				}
			} else if alTruthy(alGet(opts, "alien-s")) {
				return xalRunAlienS(opts)
			} else {
				bad := xalCheckNoAlienSFlags(opts)
				if (!(bad == nil)) {
					return xalErr(bad)
				} else if alTruthy(alGet(opts, "emit-prelude")) {
					return xalRunEmitPrelude(opts)
				} else {
					return xalRunExtractFile(opts)
				}
			}
		}
	}
}

