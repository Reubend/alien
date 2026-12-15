// [Alien pure view (go) | 181 fns, 0 structs | 96 effectful]
// effects: sys-exec=1, spawn=1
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alRecv() any { return nil }

// import str as s

// import cli as cli

// import sh as sh

// import testkit as tk

// import xa_run_tests_lib as exp-manifest

// List of string tokens (argv, lines, file paths, tool names).
type XrtStrList = []string

// Fixed-arity command result triple #(rc stdout stderr).
type XrtCmdRes = []any

// Timed job execution result #(rc stdout stderr elapsed-ms).
type XrtJobRes = []any

// Immutable runner accounting state #(fails-rev skipped-rev skiplines-rev capture-p captured-rev).
type XrtState = []any

// Tagged job specification #(kind label log-save payload).
type XrtJob = []any

// Indexed actor-wave work item #(idx job).
type XrtIdxJob = []any

// Map from string keys to boolean membership flags.
type XrtStrSet = map[string]bool

// Map from worker actor PID to boolean live-monitor membership.
type XrtPidSet = map[AlPid[any]]bool

// Map from worker actor PID to its active indexed job item.
type XrtActiveMap = map[AlPid[any]]XrtIdxJob

// Map from 0-based submission index to settled timed job result.
type XrtResMap = map[int64]XrtJobRes

// Immutable runner configuration map.
type XrtCfg = map[string]any

// Convert a dynamic sh ExecRes vector into a statically checked #(rc stdout stderr) tuple.
func xrtAsCmdRes(r []any) XrtCmdRes {
	return []any{alAt(r, 0), alAt(r, 1), alAt(r, 2)}
}

// Write non-empty text to stdout without adding a duplicate trailing newline.
// !caps: !io
func xrtWriteStdout(text string) any {
	n := alLen(text)
	if (n == 0) {
		return nil
	} else if (alAt(text, alWrap((n - 1))) == 10) {
		return print(alSub(text, 0, alWrap((n - 1))))
	} else {
		return print(text)
	}
}

// Write non-empty text to stderr via print-err without adding a duplicate trailing newline.
// !caps: !io
func xrtWriteStderr(text string) any {
	n := alLen(text)
	if (n == 0) {
		return nil
	} else if (alAt(text, alWrap((n - 1))) == 10) {
		return printErr(alSub(text, 0, alWrap((n - 1))))
	} else {
		return printErr(text)
	}
}

// Combine captured stdout and stderr strings without gluing adjacent lines when stdout lacks a trailing LF.
func xrtCombineOutput(out string, err string) string {
	if (alLen(err) == 0) {
		return out
	} else if (alLen(out) == 0) {
		return err
	} else if (alAt(out, alWrap((alLen(out) - 1))) == 10) {
		return alCat(out, err)
	} else {
		return alCat(out, "\n", err)
	}
}

// Check whether a string contains no unsafe control bytes (CR, LF, NUL) or '..' path segments.
func xrtSafeHomeP(home any) any {
	return (stringp(home) &&
		(alLen(home) > 0) &&
		(alAt(home, 0) == 47) &&
		(bytesFindByte(home, 0, 0) < 0) &&
		(bytesFindByte(home, 0, 10) < 0) &&
		(bytesFindByte(home, 0, 13) < 0) &&
		(!(alTruthy(s.endsWith(home, "/..")))) &&
		(!(alTruthy(s.contains(home, "/../")))))
}

// Build the augmented PATH including rootless user tool directories.
func xrtAugmentPath(home any, basePath any) any {
	base := func() any { if stringp(basePath) { return basePath }; return "/usr/bin:/bin" }()
	if (!alTruthy(xrtSafeHomeP(home))) {
		return base
	} else {
		return s.joinNonempty(
			[]any{
				alCat(home, "/.local/bin"),
				alCat(home, "/.local/lean4/bin"),
				alCat(home, "/.elan/bin"),
				alCat(home, "/.cargo/bin"),
				base,
			},
			":",
		)
	}
}

// Test whether dir looks like an Alien repository root containing compiler sources and CLI tool.
// !caps: !fs-ro
func xrtRepoRootP(dir any) any {
	return alAnd(
		stringp(dir),
		func() any {
			return alAnd(
				(alLen(dir) > 0),
				func() any {
					return alAnd(
						sh.fileP(sh.pathJoin(dir, "src/xa_ir_asm.aln")),
						func() any {
							return sh.fileP(sh.pathJoin(dir, "tools/xa_cli.aln"))
						},
					)
				},
			)
		},
	)
}

// Walk upward from dir (bounded to 16 levels) to locate an enclosing Alien repository root, or nil.
// !caps: !fs-ro
func xrtWalkUpRepo(dir *string, depth int64) *string {
	if ((dir == nil) || (depth <= 0)) {
		return nil
	} else if alTruthy(xrtRepoRootP(dir)) {
		return dir
	} else {
		parent := sh.dirname(dir)
		if alEqual(parent, dir) {
			return nil
		} else {
			return xrtWalkUpRepo(parent, alWrap((depth - 1)))
		}
	}
}

// Scan colon-separated absolute PATH directories in order for an executable regular file matching name.
// !caps: !fs-ro
func xrtWhichInDirs(name string, dirs XrtStrList) *string {
	if (dirs == nil) {
		return nil
	} else {
		d := alHead(dirs)
		if ((alLen(d) == 0) || (!(alAt(d, 0) == 47))) {
			return xrtWhichInDirs(name, alTail(dirs))
		} else {
			p := sh.pathJoin(d, name)
			if (alTruthy(sh.fileP(p)) && alTruthy(sh.execP(p))) {
				return p
			} else {
				return xrtWhichInDirs(name, alTail(dirs))
			}
		}
	}
}

// Locate a bare executable strictly along search-path in PATH precedence order with zero forks.
// !caps: !fs-ro
func xrtWhichInPath(name any, searchPath any) *string {
	if ((!stringp(name)) ||
		(alLen(name) == 0) ||
		alEqual(name, ".") ||
		alEqual(name, "..") ||
		alTruthy(s.contains(name, "/"))) {
		return nil
	} else if ((!stringp(searchPath)) || (alLen(searchPath) == 0)) {
		return nil
	} else {
		return xrtWhichInDirs(name, s.splitChar(searchPath, ":"))
	}
}

// Resolve the canonical path of the running executable via /proc/self/exe with PATH/slash-safe argv0 fallback.
// !caps: (!fs-ro !exec)
func xrtSelfExe(argv0 string, basePath string) string {
	lnk := sysReadlink("/proc/self/exe")
	if (stringp(lnk) && (alLen(lnk) > 1) && (alAt(lnk, 0) == 47) && alTruthy(sh.fileP(lnk))) {
		return lnk
	} else if ((alLen(argv0) > 0) && alTruthy(s.contains(argv0, "/"))) {
		rp := sh.realpath(argv0)
		if (stringp(rp) && alTruthy(sh.fileP(rp))) {
			return rp
		} else {
			return ""
		}
	} else if (alLen(argv0) > 0) {
		hit := xrtWhichInPath(argv0, basePath)
		if (!(hit == nil)) {
			return hit
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Detect the Alien repository root from ALIEN_REPO_ROOT, CWD, ALIEN_SCRIPT_PATH ancestors, executable ancestors, or CWD ancestors.
// !caps: !fs-ro
func xrtDetectRepoRoot(envRepo *string, curDir string, selfExe string, envScript *string) string {
	dSp := func() any { if ((!(envScript == nil)) && (alLen(envScript) > 0)) { return sh.dirname(envScript) }; return "" }()
	d1 := func() any { if (alLen(selfExe) > 0) { return sh.dirname(selfExe) }; return "" }()
	if ((!(envRepo == nil)) && (alLen(envRepo) > 0) && alTruthy(xrtRepoRootP(envRepo))) {
		return *envRepo
	} else if alTruthy(xrtRepoRootP(curDir)) {
		return curDir
	} else {
		fromSp := func() any { if (alLen(dSp) > 0) { return xrtWalkUpRepo(dSp, 16) }; return nil }()
		if (!(fromSp == nil)) {
			return fromSp
		} else {
			fromExe := func() any { if (alLen(d1) > 0) { return xrtWalkUpRepo(d1, 16) }; return nil }()
			if (!(fromExe == nil)) {
				return fromExe
			} else {
				up := xrtWalkUpRepo(curDir, 16)
				if (!(up == nil)) {
					return up
				} else {
					return curDir
				}
			}
		}
	}
}

// Test whether path is a non-symlink regular file with at least one read permission bit via sys-lstat.
// !caps: !fs-ro
func xrtPlainRegFileP(path any) any {
	if ((!stringp(path)) || (alLen(path) == 0)) {
		return nil
	} else {
		st := sysLstat(path)
		return ((!(st == nil)) &&
			(!(alTruthy(nth(3, st)))) &&
			((nth(2, st) & 61440) == 32768) &&
			(!((nth(2, st) & 292) == 0)))
	}
}

// Filter sys-readdir entries (excluding hidden dotfiles) by prefix, suffix, exclusion, and regular-file status.
// !caps: !fs-ro
func xrtFilterDirFiles(absDir any, relDir any, entries any, pfx any, sfx any, excl any, acc any) any {
	if (entries == nil) {
		return s.sortStrings(acc)
	} else {
		nm := alHead(entries)
		if ((alLen(nm) > 0) &&
			(!(alAt(nm, 0) == 46)) &&
			((alLen(pfx) == 0) || alTruthy(s.startsWith(nm, pfx))) &&
			((alLen(sfx) == 0) || alTruthy(s.endsWith(nm, sfx))) &&
			((excl == nil) || (!(alEqual(nm, excl)))) &&
			alTruthy(sh.fileP(sh.pathJoin(absDir, nm)))) {
			return xrtFilterDirFiles(
				absDir,
				relDir,
				alTail(entries),
				pfx,
				sfx,
				excl,
				alCons(sh.pathJoin(relDir, nm), acc),
			)
		} else {
			return xrtFilterDirFiles(absDir, relDir, alTail(entries), pfx, sfx, excl, acc)
		}
	}
}

// List sorted repo-relative regular files under rel-dir matching optional prefix, suffix, and exclusion.
// !caps: !fs-ro
func xrtListMatchingFiles(repoRoot any, relDir any, pfx any, sfx any, excl any) any {
	absDir := sh.pathJoin(repoRoot, relDir)
	if (!alTruthy(sh.dirP(absDir))) {
		return nil
	} else {
		return xrtFilterDirFiles(absDir, relDir, sysReaddir(absDir), pfx, sfx, excl, nil)
	}
}

// Parse NUL-delimited /proc/self/environ into a map keeping only keys in want-set (zero forks).
// local
func xrtParseProcEnvLoop(buf string, pos int64, n int64, want XrtStrSet, acc map[string]string) map[string]string {
	if (pos >= n) {
		return acc
	} else {
		nul := bytesFindByte(buf, pos, 0)
		end := func() any { if (nul < 0) { return n }; return nul }()
		eqp := bytesFindByte(buf, pos, 61)
		if ((eqp > pos) && (eqp < end)) {
			k := alSub(buf, pos, eqp)
			if alHas(want, k) {
				return xrtParseProcEnvLoop(
					buf,
					alWrap((end + 1)),
					n,
					want,
					alPut(acc, k, alSub(buf, alWrap((eqp + 1)), end)),
				)
			} else {
				return xrtParseProcEnvLoop(buf, alWrap((end + 1)), n, want, acc)
			}
		} else {
			return xrtParseProcEnvLoop(buf, alWrap((end + 1)), n, want, acc)
		}
	}
}

// Build a membership map from a list of environment variable names.
// local
func xrtStrListToSet(xs XrtStrList, acc XrtStrSet) XrtStrSet {
	if (xs == nil) {
		return acc
	} else {
		return xrtStrListToSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Read requested environment variables directly from /proc/self/environ without forking, falling back to sh/getenv-many.
// local
// !caps: (!fs-ro !exec !try)
func xrtGetenvMany(names XrtStrList) map[string]string {
	r := xaTry(
		func() string {
			return readFile("/proc/self/environ")
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
		buf := alAt(r, 1)
		return xrtParseProcEnvLoop(buf, 0, alLen(buf), xrtStrListToSet(names, map[any]any{}), map[any]any{})
	} else {
		return sh.getenvMany(names)
	}
}

// Load runner environment variables without forking when procfs is available and construct the immutable config map.
// !caps: (!fs-ro !exec !try)
func xrtBuildConfig(argv0 any) any {
	envm := xrtGetenvMany(
		[]any{
			"HOME",
			"PATH",
			"ALIEN_TEST_JOBS",
			"ALIEN_DEPS_DONE",
			"CC",
			"MAKE",
			"FULL_A64_COMPILER",
			"ALIEN_REPO_ROOT",
			"ALIEN_SCRIPT_PATH",
			"OMP_NUM_THREADS",
			"OMP_THREAD_LIMIT",
		},
	)
	cur := sysGetcwd()
	home := func() any { if alHas(envm, "HOME") { return alGet(envm, "HOME") }; return "" }()
	basePath := func() any { if alHas(envm, "PATH") { return alGet(envm, "PATH") }; return "/usr/bin:/bin" }()
	augPath := xrtAugmentPath(home, basePath)
	selfExe := xrtSelfExe(argv0, augPath)
	envRepo := func() any { if alHas(envm, "ALIEN_REPO_ROOT") { return alGet(envm, "ALIEN_REPO_ROOT") }; return nil }()
	envScript := func() any { if alHas(envm, "ALIEN_SCRIPT_PATH") { return alGet(envm, "ALIEN_SCRIPT_PATH") }; return nil }()
	repo := xrtDetectRepoRoot(envRepo, cur, selfExe, envScript)
	scriptPath := s.joinNonempty([]any{sh.pathJoin(repo, "build"), augPath}, ":")
	ccVal := func() any { if alHas(envm, "CC") { return alGet(envm, "CC") }; return "cc" }()
	makeVal := func() any { if alHas(envm, "MAKE") { return alGet(envm, "MAKE") }; return "make" }()
	fullA64 := func() any { if (alHas(envm, "FULL_A64_COMPILER") && (alLen(alGet(envm, "FULL_A64_COMPILER")) > 0)) { return alGet(envm, "FULL_A64_COMPILER") }; return "1" }()
	depsDone := (alHas(envm, "ALIEN_DEPS_DONE") && (alLen(alGet(envm, "ALIEN_DEPS_DONE")) > 0))
	hasEnvJobs := alHas(envm, "ALIEN_TEST_JOBS")
	envJobs := func() any { if alTruthy(hasEnvJobs) { return alGet(envm, "ALIEN_TEST_JOBS") }; return nil }()
	hasOmpEnv := ((alHas(envm, "OMP_NUM_THREADS") && (alLen(alGet(envm, "OMP_NUM_THREADS")) > 0)) ||
		(alHas(envm, "OMP_THREAD_LIMIT") && (alLen(alGet(envm, "OMP_THREAD_LIMIT")) > 0)))
	needCd := (!(alEqual(cur, repo)))
	return map[any]any{
		"repo": repo,
		"cwd": cur,
		"need-cd": needCd,
		"self-exe": selfExe,
		"home": home,
		"aug-path": augPath,
		"script-path": scriptPath,
		"cc": ccVal,
		"make": makeVal,
		"full-a64": fullA64,
		"deps-done": depsDone,
		"has-env-jobs": hasEnvJobs,
		"env-jobs": envJobs,
		"has-omp-env": hasOmpEnv,
	}
}

// Declare CLI option specs parsed by cli (keeping jobs as string for strict 1..9999 validation).
func xrtCliSpecs() any {
	return []any{
		[]any{"jobs", alSym("str"), "-j", nil, "Max parallel jobs (1..9999; default auto 1..8)"},
		[]any{"gc-size", alSym("str"), nil, nil, "Runtime GC nursery size in bytes (ELF _start flag)"},
		[]any{"gc-thresh", alSym("str"), nil, nil, "Runtime GC threshold in bytes (ELF _start flag)"},
		[]any{"fast", alSym("flag"), nil, nil, "Run the default AlienWeb suite (web only)"},
		[]any{"full", alSym("flag"), nil, nil, "Include long fuzz and DST suites (web only)"},
	}
}

// Format the concise usage string plus cli option details.
func xrtUsageText(prog any) any {
	p := func() any { if (stringp(prog) && (alLen(prog) > 0)) { return prog }; return "alien-runner" }()
	return alCat("usage: ", p, " [-j N|--jobs N] [deps|test|web|examples|verify|all|fuzz|summary-selftest]\n\n", cli.formatUsage(p, "Native Alien test, examples, and verification runner.", xrtCliSpecs()))
}

// Scan past leading '0' bytes in an all-digit string, returning the index of the first non-zero digit.
func xrtSkipZeros(raw any, i any, n any) any {
	if (i >= n) {
		return n
	} else if (alAt(raw, i) == 48) {
		return xrtSkipZeros(raw, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Strictly validate a jobs string (digits only, 1..9999 after stripping leading zeros) without huge-int noise.
func xrtValidateJobs(raw any) any {
	if ((!stringp(raw)) || (!alTruthy(s.digitsP(raw)))) {
		return cli.err(alCat("ERROR: invalid jobs value '", func() any { if stringp(raw) { return raw }; return "" }(), "' (expected positive integer >= 1)"))
	} else {
		n := alLen(raw)
		nz := xrtSkipZeros(raw, 0, n)
		norm := alSub(raw, nz, n)
		nl := alLen(norm)
		if (nl > 4) {
			return cli.err(alCat("ERROR: invalid jobs value '", raw, "' (expected positive integer 1..9999)"))
		} else if (nl == 0) {
			return cli.err(alCat("ERROR: invalid jobs value '", raw, "' (expected positive integer >= 1)"))
		} else {
			v := alInt(norm)
			if (v < 1) {
				return cli.err(alCat("ERROR: invalid jobs value '", raw, "' (expected positive integer >= 1)"))
			} else {
				return cli.ok(v)
			}
		}
	}
}

// Strictly validate a --gc-size or --gc-thresh value (unsigned decimal integer 0..4294967296).
func xrtValidateGcOpt(flag any, raw any) any {
	if (raw == nil) {
		return cli.ok(nil)
	} else if ((!stringp(raw)) || (!alTruthy(s.digitsP(raw)))) {
		return cli.err(alCat("ERROR: invalid value '", func() any { if stringp(raw) { return raw }; return "" }(), "' for '", flag, "' (expected integer 0..4294967296)"))
	} else {
		n := alLen(raw)
		nz := xrtSkipZeros(raw, 0, n)
		norm := alSub(raw, nz, n)
		if (alLen(norm) == 0) {
			return cli.ok(0)
		} else if (alLen(norm) > 10) {
			return cli.err(alCat("ERROR: invalid value '", raw, "' for '", flag, "' (expected integer 0..4294967296)"))
		} else {
			v := alInt(norm)
			if (v > 4294967296) {
				return cli.err(alCat("ERROR: invalid value '", raw, "' for '", flag, "' (expected integer 0..4294967296)"))
			} else {
				return cli.ok(v)
			}
		}
	}
}

// Reject `--gc-size=...` or `--gc-thresh=...` forms before `--` because ELF `_start` only accepts space-separated values.
func xrtCheckRawGcEq(args any) any {
	if (args == nil) {
		return cli.ok(true)
	} else if alEqual(alHead(args), "--") {
		return cli.ok(true)
	} else if (alTruthy(s.startsWith(alHead(args), "--gc-size=")) ||
		alTruthy(s.startsWith(alHead(args), "--gc-thresh="))) {
		return cli.err(alCat("ERROR: unsupported syntax '", alHead(args), "' (use space-separated --gc-size N / --gc-thresh N)"))
	} else {
		return xrtCheckRawGcEq(alTail(args))
	}
}

// Parse comma-separated strictly ascending Linux CPU range tokens (e.g. "0,2-3") into inclusive (lo . hi) pairs, or nil on invalid syntax.
// local
func xrtParseCpuRangeList(parts XrtStrList, prevHi int64, acc []struct{ Head int64; Tail int64 }) *[]struct{ Head int64; Tail int64 } {
	if (parts == nil) {
		if (acc == nil) {
			return nil
		} else {
			return reverse(acc)
		}
	} else {
		seg := s.trim(alHead(parts))
		dash := s.indexOf(seg, "-")
		if (alLen(seg) == 0) {
			return nil
		} else if (dash < 0) {
			if alTruthy(s.digitsP(seg)) {
				v := alInt(seg)
				if ((v >= 0) && (v <= 65536) && (v > prevHi)) {
					return xrtParseCpuRangeList(alTail(parts), v, alCons(alCons(v, v), acc))
				} else {
					panic("non-exhaustive")
				}
			} else {
				panic("non-exhaustive")
			}
		} else {
			loS := alSub(seg, 0, dash)
			hiS := alSub(seg, alWrap((dash + 1)), alLen(seg))
			if ((alLen(loS) > 0) && (alLen(hiS) > 0) && alTruthy(s.digitsP(loS)) && alTruthy(s.digitsP(hiS))) {
				lo := alInt(loS)
				hi := alInt(hiS)
				if ((lo >= 0) && (hi >= lo) && (hi <= 65536) && (lo > prevHi)) {
					return xrtParseCpuRangeList(alTail(parts), hi, alCons(alCons(lo, hi), acc))
				} else {
					panic("non-exhaustive")
				}
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Sum the number of CPUs covered by a list of inclusive (lo . hi) ranges.
// local
func xrtSumCpuRanges(rs []struct{ Head int64; Tail int64 }, acc int64) int64 {
	if (rs == nil) {
		return acc
	} else {
		r := alHead(rs)
		return xrtSumCpuRanges(alTail(rs), alWrap((acc + alWrap((alWrap((alTail(r) - alHead(r))) + 1)))))
	}
}

// Count CPUs in the intersection of two sorted disjoint inclusive (lo . hi) range lists in O(|a| + |b|).
// local
func xrtIntersectCpuRanges(a []struct{ Head int64; Tail int64 }, b []struct{ Head int64; Tail int64 }, acc int64) int64 {
	if ((a == nil) || (b == nil)) {
		return acc
	} else {
		ra := alHead(a)
		rb := alHead(b)
		alo := alHead(ra)
		ahi := alTail(ra)
		blo := alHead(rb)
		bhi := alTail(rb)
		lo := func() any { if (alo > blo) { return alo }; return blo }()
		hi := func() any { if (ahi < bhi) { return ahi }; return bhi }()
		add := func() any { if (lo <= hi) { return alWrap((alWrap((hi - lo)) + 1)) }; return 0 }()
		if (ahi <= bhi) {
			return xrtIntersectCpuRanges(alTail(a), b, alWrap((acc + add)))
		} else {
			return xrtIntersectCpuRanges(a, alTail(b), alWrap((acc + add)))
		}
	}
}

// Extract the trimmed Cpus_allowed_list value from /proc/self/status text, or nil.
// local
func xrtExtractCpusAllowed(txt string) *string {
	key := "\nCpus_allowed_list:"
	klen := alLen(key)
	p0 := func() any {
		if alTruthy(s.startsWith(txt, "Cpus_allowed_list:")) {
			return 18
		} else {
			hit := stringFind(txt, key, 0)
			if (hit < 0) {
				return -1
			} else {
				return alWrap((hit + klen))
			}
		}
	}()
	if (p0 < 0) {
		return nil
	} else {
		nl := bytesFindByte(txt, p0, 10)
		end := func() any { if (nl < 0) { return alLen(txt) }; return nl }()
		val := s.trim(alSub(txt, p0, end))
		if (alLen(val) > 0) {
			return val
		} else {
			panic("non-exhaustive")
		}
	}
}

// Count effective affinity-allowed online CPUs via /proc/self/status Cpus_allowed_list intersected with sysfs online, or -1 if unavailable.
// local
// !caps: (!fs-ro !try)
func xrtDetectAffinityCpus() int64 {
	rs := xaTry(
		func() string {
			return readFile("/proc/self/status")
		},
	)
	if (!(vecp(rs) && alEq(alAt(rs, 0), alSym("ok")))) {
		return -1
	} else {
		allowedS := xrtExtractCpusAllowed(alAt(rs, 1))
		if (allowedS == nil) {
			return -1
		} else {
			allowed := xrtParseCpuRangeList(s.splitChar(allowedS, ","), -1, nil)
			if (allowed == nil) {
				return -1
			} else {
				ro := xaTry(
					func() string {
						return readFile("/sys/devices/system/cpu/online")
					},
				)
				online := func() any {
					if (vecp(ro) && alEq(alAt(ro, 0), alSym("ok"))) {
						ot := s.trim(alAt(ro, 1))
						if (alLen(ot) > 0) {
							return xrtParseCpuRangeList(s.splitChar(ot, ","), -1, nil)
						} else {
							return nil
						}
					} else {
						return nil
					}
				}()
				if (!(online == nil)) {
					return xrtIntersectCpuRanges(allowed, online, 0)
				} else {
					return xrtSumCpuRanges(allowed, 0)
				}
			}
		}
	}
}

// Auto-detect default parallel job count honoring process CPU affinity (taskset/cpuset) and OMP_* env vars, clamped to 1..8.
// local
// !caps: (!fs-ro !exec !try)
func xrtDetectJobsWith(hasOmpEnv bool) int64 {
	fastN := func() any { if alTruthy(hasOmpEnv) { return -1 }; return xrtDetectAffinityCpus() }()
	n := func() any { if (fastN > 0) { return fastN }; return sh.nproc() }()
	if (n < 1) {
		return 4
	} else if (n > 8) {
		return 8
	} else {
		return n
	}
}

// Auto-detect default parallel job count honoring process CPU affinity (falling back to sh/nproc), clamped to 1..8.
// !caps: (!fs-ro !exec !try)
func xrtDetectJobs() any {
	return xrtDetectJobsWith(nil)
}

// Clamp a parallel worker count to the 1..16 range accepted by Alien tool --jobs flags.
func xrtCap16(n any) any {
	if (n > 16) {
		return 16
	} else if (n < 1) {
		return 1
	} else {
		return n
	}
}

// Clamp a parallel worker count to the 1..64 range accepted by alien-test --jobs.
func xrtCap64(n any) any {
	if (n > 64) {
		return 64
	} else if (n < 1) {
		return 1
	} else {
		return n
	}
}

// Recognize a supported subcommand before probing the toolchain.
func xrtValidCmdP(cmd any) any {
	return (alEqual(cmd, "deps") ||
		alEqual(cmd, "test") ||
		alEqual(cmd, "web") ||
		alEqual(cmd, "examples") ||
		alEqual(cmd, "verify") ||
		alEqual(cmd, "all") ||
		alEqual(cmd, "fuzz") ||
		alEqual(cmd, "summary-selftest"))
}

// System-path optional tools probed strictly via sh/sys-which.
func xrtSysTools() any {
	return []any{"as", "ld", "objdump", "ldd", "python3", "node", "gcc"}
}

// PATH/user-dir optional tools probed via sh/which (with specialized probes for lean and qemu-aarch64).
func xrtPathTools() any {
	return []any{"rustc", "cargo", "lean", "make", "timeout", "qemu-aarch64", "go", "erlc", "erl"}
}

// Required native binaries under build/ that must exist and be executable for any gate to run.
func xrtRequiredBins() any {
	return []any{
		"alien-compiler",
		"alien",
		"alien-link",
		"alien-eval",
		"alien-air-eval",
		"alien-opt",
		"alien-test",
		"alien-lean",
		"alien-verify",
		"alien-render",
		"alien-fuzz",
		"alien-ir-verify",
		"alien-fmt",
		"alien-run",
		"alien-runner",
	}
}

// Probe an optional tool along aug-path in PATH order (checking qemu-aarch64-static fallback for qemu-aarch64).
// !caps: !fs-ro
func xrtProbePathTool(name string, augPath string) *string {
	hit := xrtWhichInPath(name, augPath)
	if (!(hit == nil)) {
		return hit
	} else if alEqual(name, "qemu-aarch64") {
		return xrtWhichInPath("qemu-aarch64-static", augPath)
	} else {
		return nil
	}
}

// Probe and print status lines for system-path optional host tools.
// !caps: (!io !fs-ro !exec)
func xrtDepsSysLoop(tools any) any {
	if (tools == nil) {
		return nil
	} else {
		tname := alHead(tools)
		hit := sh.sysWhich(tname)
		if stringp(hit) {
			print(alCat("  found    ", tname, ": ", hit))
		} else {
			print(alCat("  MISSING  ", tname, " (dependent checks will [SKIP]; checked /usr/bin, /bin, /usr/local/bin, ~/.local/bin)"))
		}
		return xrtDepsSysLoop(alTail(tools))
	}
}

// Probe and print status lines for PATH/user-dir optional host tools in PATH precedence order.
// !caps: (!io !fs-ro)
func xrtDepsPathLoop(tools any, augPath any) any {
	if (tools == nil) {
		return nil
	} else {
		tname := alHead(tools)
		hit := xrtProbePathTool(tname, augPath)
		if stringp(hit) {
			print(alCat("  found    ", tname, ": ", hit))
		} else {
			print(alCat("  MISSING  ", tname, " (dependent checks will [SKIP])"))
		}
		return xrtDepsPathLoop(alTail(tools), augPath)
	}
}

// Check that every required build/<bin> artifact exists and is executable, returning missing names.
// !caps: (!io !fs-ro)
func xrtDepsBinsLoop(repoRoot any, bins any, missingRev any) any {
	if (bins == nil) {
		return reverse(missingRev)
	} else {
		b := alHead(bins)
		p := sh.pathJoin(repoRoot, alCat("build/", b))
		if (alTruthy(sh.fileP(p)) && alTruthy(sh.execP(p))) {
			return xrtDepsBinsLoop(repoRoot, alTail(bins), missingRev)
		} else {
			print(alCat("  MISSING  build/", b, " (REQUIRED: build it first, see Makefile)"))
			return xrtDepsBinsLoop(repoRoot, alTail(bins), alCons(b, missingRev))
		}
	}
}

// Run the full dependency preflight; fail closed (exit 1) if any required build/ binary is missing.
// !caps: (!io !fs-ro !exec)
func xrtRunDeps(repoRoot any, augPath any) any {
	print("--- dependency preflight (kernel-only core; everything below is OPTIONAL) ---")
	xrtDepsSysLoop(xrtSysTools())
	xrtDepsPathLoop(xrtPathTools(), augPath)
	missing := xrtDepsBinsLoop(repoRoot, xrtRequiredBins(), nil)
	print("--- end preflight ---")
	if (missing == nil) {
		return 0
	} else {
		printErr(alCat("FATAL: required build artifacts missing: ", stringJoin(missing, " "), " (not optional tools; nothing was verified)"))
		return 1
	}
}

// Construct a fresh immutable runner state #(fails-rev skipped-rev skiplines-rev capture-p captured-rev).
func xrtNewState(captureP bool) XrtState {
	return []any{nil, nil, nil, captureP, nil}
}

// Emit one line either directly to stdout (normal mode) or into the state capture buffer (selftest mode).
// !caps: !io
func xrtEmitLine(st XrtState, line string) XrtState {
	if alTruthy(alAt(st, 3)) {
		return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), true, alCons(line, alAt(st, 4))}
	} else {
		print(line)
		return st
	}
}

// Emit captured multi-line step output directly to stdout or append its lines to the state capture buffer.
func xrtEmitOutputLines(lines XrtStrList, capRev XrtStrList) XrtStrList {
	if (lines == nil) {
		return capRev
	} else {
		return xrtEmitOutputLines(alTail(lines), alCons(alHead(lines), capRev))
	}
}

// Emit a step's combined output string to stdout or into the selftest capture buffer without extra blank lines.
// !caps: !io
func xrtEmitOutput(st XrtState, text string) XrtState {
	if (alLen(text) == 0) {
		return st
	} else if alTruthy(alAt(st, 3)) {
		return []any{
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			true,
			xrtEmitOutputLines(s.splitLines(text), alAt(st, 4)),
		}
	} else {
		xrtWriteStdout(text)
		return st
	}
}

// Return the full newline-joined text captured in a selftest state.
func xrtCapturedText(st XrtState) string {
	return stringJoin(reverse(alAt(st, 4)), "\n")
}

// Prepend formatted "  (<label>) <skip-line>" entries onto skiplines-rev in submission order.
func xrtAppendSkiplines(label string, skips XrtStrList, skiplinesRev XrtStrList) XrtStrList {
	if (skips == nil) {
		return skiplinesRev
	} else {
		return xrtAppendSkiplines(
			label,
			alTail(skips),
			alCons(alCat("  (", label, ") ", alHead(skips)), skiplinesRev),
		)
	}
}

// Test whether path is a symbolic link without following it via sys-lstat (zero forks).
// !caps: !fs-ro
func xrtSymlinkP(path any) bool {
	if ((!stringp(path)) || (alLen(path) == 0)) {
		return nil
	} else {
		st := sysLstat(path)
		return ((!(st == nil)) && ((nth(2, st) & 61440) == 40960))
	}
}

// Save step output and exit code sidecar (<path> and <path>.rc) safely, refusing symlinks and catching I/O errors.
// !caps: (!io !fs !try)
func xrtSaveLog(logSave string, text string, rc int64) any {
	if (alLen(logSave) > 0) {
		rcPath := alCat(logSave, ".rc")
		if (alTruthy(xrtSymlinkP(logSave)) || alTruthy(xrtSymlinkP(rcPath))) {
			printErr(alCat("WARNING: refusing to write log through symlink: ", logSave))
			return nil
		} else {
			tr := xaTry(
				func() bool {
					writeFile(logSave, text)
					writeFile(rcPath, alCat(alStr(rc), "\n"))
					return true
				},
			)
			if alEq(alAt(tr, 0), alSym("ok")) {
				return nil
			} else {
				printErr(alCat("WARNING: failed to save log ", logSave, ": ", alStr(alAt(tr, 1))))
				return nil
			}
		}
	} else {
		return nil
	}
}

// Emit a step's header, output, and [PASS]/[PASS-WITH-SKIPS]/[FAIL] verdict, updating runner state.
// !caps: (!io !fs !try)
func xrtRecordStep(st XrtState, label string, combined string, rc int64, durStr string, logSave string) XrtState {
	_sv := xrtSaveLog(logSave, combined, rc)
	st1 := xrtEmitLine(st, alCat(">>> ", label))
	st2 := xrtEmitOutput(st1, combined)
	skips := func() any {
		if ((stringFind(combined, "[SKIP]", 0) >= 0) ||
			(stringFind(combined, "elf_vs_gas=SKIPPED(", 0) >= 0)) {
			return tk.skipScan(combined)
		} else {
			return nil
		}
	}()
	nsk := alLen(skips)
	durSfx := func() any { if (alLen(durStr) > 0) { return alCat(" (", durStr, ")") }; return "" }()
	if (!(rc == 0)) {
		st3 := xrtEmitLine(st2, alCat("[FAIL] ", label, " (rc=", alStr(rc), ")"))
		return []any{alCons(label, alAt(st3, 0)), alAt(st3, 1), alAt(st3, 2), alAt(st3, 3), alAt(st3, 4)}
	} else if (nsk > 0) {
		tools := tk.skipTools(skips)
		toolsDisp := func() any { if (alLen(tools) > 0) { return tools }; return "see [SKIP] lines" }()
		toolsSum := func() any { if (alLen(tools) > 0) { return tools }; return "unspecified" }()
		verdict := alCat("[PASS-WITH-SKIPS] ", label, " (", alStr(nsk), " skipped: ", toolsDisp, "; skipped checks are NOT verified)", durSfx)
		stepRec := alCat("  ", label, ": ", alStr(nsk), " skipped (", toolsSum, ")")
		st3 := xrtEmitLine(st2, verdict)
		return []any{
			alAt(st3, 0),
			alCons(stepRec, alAt(st3, 1)),
			xrtAppendSkiplines(label, skips, alAt(st3, 2)),
			alAt(st3, 3),
			alAt(st3, 4),
		}
	} else {
		return xrtEmitLine(st2, alCat("[PASS] ", label, durSfx))
	}
}

// Emit every string in xs sequentially through xrt-emit-line.
// !caps: !io
func xrtEmitList(st XrtState, xs XrtStrList) XrtState {
	if (xs == nil) {
		return st
	} else {
		return xrtEmitList(xrtEmitLine(st, alHead(xs)), alTail(xs))
	}
}

// Emit failure labels prefixed with two spaces through xrt-emit-line.
// !caps: !io
func xrtEmitFails(st XrtState, xs XrtStrList) XrtState {
	if (xs == nil) {
		return st
	} else {
		return xrtEmitFails(xrtEmitLine(st, alCat("  ", alHead(xs))), alTail(xs))
	}
}

// Print the honest final runner summary and return (cons rc final-state); skips never yield plain all-passed.
// !caps: !io
func xrtSummary(st XrtState) struct{ Head int64; Tail XrtState } {
	fails := reverse(alAt(st, 0))
	skipped := reverse(alAt(st, 1))
	skiplines := reverse(alAt(st, 2))
	nsteps := alLen(skipped)
	nskips := alLen(skiplines)
	st1 := xrtEmitLine(st, "=== alien-runner summary ===")
	st2 := func() any {
		if (nsteps > 0) {
			sa := xrtEmitLine(
				st1,
				alCat("SKIPPED: ", alStr(nskips), " skipped check(s) in ", alStr(nsteps), " step(s) (optional tools missing; NOT verified):"),
			)
			sb := xrtEmitList(sa, skipped)
			return xrtEmitList(sb, skiplines)
		} else {
			return st1
		}
	}()
	if (!(fails == nil)) {
		st3 := xrtEmitLine(st2, "FAILED steps:")
		st4 := xrtEmitFails(st3, fails)
		return struct{ Head int64; Tail XrtState }{Head: 1, Tail: st4}
	} else if (nsteps > 0) {
		st3 := xrtEmitLine(
			st2,
			alCat("PASSED-WITH-SKIPS: all executed steps passed, but ", alStr(nskips), " check(s) were skipped (see SKIPPED list above); this is NOT a full pass"),
		)
		return struct{ Head int64; Tail XrtState }{Head: 0, Tail: st3}
	} else {
		st3 := xrtEmitLine(st2, "all steps passed (0 checks skipped)")
		return struct{ Head int64; Tail XrtState }{Head: 0, Tail: st3}
	}
}

// Whitelist of intentionally allowed duplicate top-level definitions (currently empty).
func xrtDupDefsAllow() any {
	return nil
}

// Test whether byte c is ASCII horizontal/vertical whitespace (space, tab, VT, FF, CR).
func xrtHwsByteP(c any) any {
	return ((c == 32) || (c == 9) || (c == 11) || (c == 12) || (c == 13))
}

// Test whether byte c belongs to [a-z0-9-] for matching def-* definition form keywords.
func xrtDefDashByteP(c any) any {
	return (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 45))
}

// Verify every byte in kw[i..n) is in [a-z0-9-].
func xrtAllDefDashP(kw any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xrtDefDashByteP(alAt(kw, i))) {
		return xrtAllDefDashP(kw, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Test whether a column-0 form head matches def|defun|defun-local|defmacro|defvar|defconst|defstruct|defn|def-[a-z0-9-]*.
func xrtDefKeywordP(kw any) any {
	return alOr(
		alEqual(kw, "def"),
		func() any {
			return alOr(
				alEqual(kw, "defun"),
				func() any {
					return alOr(
						alEqual(kw, "defun-local"),
						func() any {
							return alOr(
								alEqual(kw, "defmacro"),
								func() any {
									return alOr(
										alEqual(kw, "defvar"),
										func() any {
											return alOr(
												alEqual(kw, "defconst"),
												func() any {
													return alOr(
														alEqual(kw, "defstruct"),
														func() any {
															return alOr(
																alEqual(kw, "defn"),
																func() any {
																	return alAnd(
																		(alLen(kw) >= 4),
																		func() any {
																			return alAnd(s.startsWith(kw, "def-"), func() any { return xrtAllDefDashP(kw, 4, alLen(kw)) })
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
				},
			)
		},
	)
}

// Test whether byte c terminates the defined name token in dup_defs_check (whitespace or []()).
func xrtNameDelimP(c any) any {
	return alOr(
		xrtHwsByteP(c),
		func() any {
			return ((c == 10) || (c == 40) || (c == 41) || (c == 91) || (c == 93))
		},
	)
}

// Scan forward over non-whitespace bytes to find the end of a column-0 form keyword.
func xrtScanKwEnd(ln any, i any, n any) any {
	if ((i < n) &&
		(!(alTruthy(xrtHwsByteP(alAt(ln, i))))) &&
		(!(alAt(ln, i) == 40)) &&
		(!(alAt(ln, i) == 41)) &&
		(!(alAt(ln, i) == 91)) &&
		(!(alAt(ln, i) == 93))) {
		return xrtScanKwEnd(ln, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Scan forward past horizontal whitespace bytes.
func xrtSkipHws(ln any, i any, n any) any {
	if ((i < n) && alTruthy(xrtHwsByteP(alAt(ln, i)))) {
		return xrtSkipHws(ln, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Scan forward over name token bytes (anything except whitespace, '[', ']', '(', ')').
func xrtScanNameEnd(ln any, i any, n any) any {
	if ((i < n) && (!(alTruthy(xrtNameDelimP(alAt(ln, i)))))) {
		return xrtScanNameEnd(ln, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Extract the top-level defined symbol name from a column-0 source line (plain or generic header), or return nil if not a definition.
func xrtExtractDefName(ln string) *string {
	n := alLen(ln)
	if ((n < 5) || (!(alAt(ln, 0) == 40))) {
		return nil
	} else {
		kwEnd := xrtScanKwEnd(ln, 1, n)
		kw := alSub(ln, 1, kwEnd)
		if ((!alTruthy(xrtDefKeywordP(kw))) || (kwEnd >= n) || (!(alTruthy(xrtHwsByteP(alAt(ln, kwEnd)))))) {
			return nil
		} else {
			nm0 := xrtSkipHws(ln, kwEnd, n)
			nmStart := func() any { if ((nm0 < n) && (alAt(ln, nm0) == 40)) { return xrtSkipHws(ln, alWrap((nm0 + 1)), n) }; return nm0 }()
			nmEnd := xrtScanNameEnd(ln, nmStart, n)
			if (nmEnd > nmStart) {
				return alSub(ln, nmStart, nmEnd)
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Test whether byte c ends a bare atom for the builtin reader (xa-std-is-delim: tab, LF, CR, space, `"`, `'`, `(`,
// `)`, `,`, `;`, backtick), so the duplicate-definition scanner opens literals exactly where parse-lisp does.
func xrtReaderDelimP(c int64) bool {
	return ((c == 9) ||
		(c == 10) ||
		(c == 13) ||
		(c == 32) ||
		(c == 34) ||
		(c == 39) ||
		(c == 40) ||
		(c == 41) ||
		(c == 44) ||
		(c == 59) ||
		(c == 96))
}

// Test whether ln[i] exists and is byte b.
func xrtByteAtP(ln string, i int64, n int64, b int64) bool {
	return ((i < n) && (alAt(ln, i) == b))
}

// Advance the reader's lexical state over ln[i..n): 0 = code, 34 = inside a "string", 124 = inside a |symbol| (both
// span lines; a backslash escapes one byte). `at-tok` marks a token start, the only place `|` opens a symbol.
func xrtLexLineState(ln string, i int64, n int64, st int64, atTok bool) int64 {
	if (i >= n) {
		return st
	} else {
		c := alAt(ln, i)
		if (!(st == 0)) {
			if (c == 92) {
				return xrtLexLineState(ln, alWrap((i + 2)), n, st, nil)
			} else if (c == st) {
				return xrtLexLineState(ln, alWrap((i + 1)), n, 0, true)
			} else {
				return xrtLexLineState(ln, alWrap((i + 1)), n, st, nil)
			}
		} else if (!alTruthy(atTok)) {
			if alTruthy(xrtReaderDelimP(c)) {
				return xrtLexLineState(ln, i, n, 0, true)
			} else {
				return xrtLexLineState(ln, alWrap((i + 1)), n, 0, nil)
			}
		} else if (c == 59) {
			return 0
		} else if ((c == 34) || (c == 124)) {
			return xrtLexLineState(ln, alWrap((i + 1)), n, c, nil)
		} else if (((c == 44) && alTruthy(xrtByteAtP(ln, alWrap((i + 1)), n, 64))) ||
			((c == 35) && alTruthy(xrtByteAtP(ln, alWrap((i + 1)), n, 40)))) {
			return xrtLexLineState(ln, alWrap((i + 2)), n, 0, true)
		} else if alTruthy(xrtReaderDelimP(c)) {
			return xrtLexLineState(ln, alWrap((i + 1)), n, 0, true)
		} else {
			return xrtLexLineState(ln, alWrap((i + 1)), n, 0, nil)
		}
	}
}

// Return the lexical state after one whole line, skipping the byte walk when no byte can change it.
func xrtLineEndState(ln string, st int64) int64 {
	if (st == 0) {
		if ((bytesFindByte(ln, 0, 34) < 0) && (bytesFindByte(ln, 0, 124) < 0)) {
			return 0
		} else {
			return xrtLexLineState(ln, 0, alLen(ln), 0, true)
		}
	} else if ((bytesFindByte(ln, 0, st) < 0) && (bytesFindByte(ln, 0, 92) < 0)) {
		return st
	} else {
		return xrtLexLineState(ln, 0, alLen(ln), st, nil)
	}
}

// Collect column-0 definition names from lines that start outside every multi-line string or |symbol| literal
// (embedded source payloads hold column-0 `(defun ...` text), returning (values names state-at-EOF).
func xrtCollectDefNamesLines(lines XrtStrList, st int64, acc XrtStrList) (XrtStrList, int64) {
	if (lines == nil) {
		return acc, st
	} else {
		ln := alHead(lines)
		nm := func() any { if (st == 0) { return xrtExtractDefName(ln) }; return nil }()
		return xrtCollectDefNamesLines(
			alTail(lines),
			xrtLineEndState(ln, st),
			func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Drop a line-0 `#!` shebang, which the builtin reader skips as a comment.
func xrtDropShebang(lines XrtStrList) XrtStrList {
	if ((!(lines == nil)) && alTruthy(s.startsWith(alHead(lines), "#!"))) {
		return alTail(lines)
	} else {
		return lines
	}
}

// Collect column-0 definition names across repo-relative files via pure read-file, returning (values names bad)
// where bad lists the files that end inside a string or |symbol| literal (their line states cannot be trusted).
// !caps: !fs-ro
func xrtCollectDefNamesFiles(rootDir string, relFiles XrtStrList, acc XrtStrList, bad XrtStrList) (XrtStrList, XrtStrList) {
	if (relFiles == nil) {
		return acc, bad
	} else {
		rel := alHead(relFiles)
		full := sh.pathJoin(rootDir, rel)
		src := func() any { if alTruthy(sh.fileP(full)) { return readFile(full) }; return "" }()
		acc2, st := xrtCollectDefNamesLines(xrtDropShebang(s.splitLines(src)), 0, acc)
		return xrtCollectDefNamesFiles(
			rootDir,
			alTail(relFiles),
			acc2,
			func() any { if (st == 0) { return bad }; return alCons(rel, bad) }(),
		)
	}
}

// Format the failure for files whose source ends inside a string or |symbol| literal.
func xrtUnterminatedMsg(files XrtStrList) string {
	return alCat("unterminated string or |symbol| literal (duplicate-definition scan cannot trust its line state) in:\n", stringJoin(reverse(files), "\n"), "\n")
}

// Scan a sorted list of strings and return sorted unique names that appear at least twice (excluding whitelist).
func xrtFindSortedDups(xs XrtStrList, prev *string, prevDup bool, allow XrtStrList, acc XrtStrList) XrtStrList {
	if (xs == nil) {
		return reverse(acc)
	} else {
		cur := alHead(xs)
		if ((!(prev == nil)) && alEqual(cur, prev)) {
			if (alTruthy(prevDup) || (!(member(cur, allow) == nil))) {
				return xrtFindSortedDups(alTail(xs), cur, true, allow, acc)
			} else {
				return xrtFindSortedDups(alTail(xs), cur, true, allow, alCons(cur, acc))
			}
		} else {
			return xrtFindSortedDups(alTail(xs), cur, nil, allow, acc)
		}
	}
}

// Compute sorted unique duplicate definition names from an unsorted list of extracted names.
func xrtDupNamesOnly(names XrtStrList) XrtStrList {
	return xrtFindSortedDups(s.sortStrings(names), nil, nil, xrtDupDefsAllow(), nil)
}

// Check each tools/*.aln file individually for duplicate top-level definitions and unterminated literals.
// !caps: !fs-ro
func xrtDupDefsToolsLoop(rootDir string, files XrtStrList, outRev XrtStrList, failP bool) (bool, XrtStrList) {
	if (files == nil) {
		return failP, outRev
	} else {
		rel := alHead(files)
		names, bad := xrtCollectDefNamesFiles(rootDir, []any{rel}, nil, nil)
		dups := xrtDupNamesOnly(names)
		out1 := func() any { if (bad == nil) { return outRev }; return alCons(xrtUnterminatedMsg(bad), outRev) }()
		out2 := func() any { if (dups == nil) { return out1 }; return alCons(alCat("duplicate top-level definition in ", rel, ":\n", stringJoin(dups, "\n"), "\n"), out1) }()
		return xrtDupDefsToolsLoop(
			rootDir,
			alTail(files),
			out2,
			alOr(failP, func() any { return ((!(bad == nil)) || (!(dups == nil))) }),
		)
	}
}

// Check tools/*.aln (per file) and src/xa_*.aln (across modules, excluding xa_compiler_all.aln) for duplicate defs.
// !caps: !fs-ro
func xrtDupDefsCheck(rootDir string) XrtCmdRes {
	toolFiles := xrtListMatchingFiles(rootDir, "tools", "", ".aln", nil)
	srcFiles := xrtListMatchingFiles(rootDir, "src", "xa_", ".aln", "xa_compiler_all.aln")
	fail1, out1 := xrtDupDefsToolsLoop(rootDir, toolFiles, nil, nil)
	srcNames, srcBad := xrtCollectDefNamesFiles(rootDir, srcFiles, nil, nil)
	srcDups := xrtDupNamesOnly(srcNames)
	out1b := func() any { if (srcBad == nil) { return out1 }; return alCons(xrtUnterminatedMsg(srcBad), out1) }()
	fail2 := alOr(fail1, func() any { return ((!(srcBad == nil)) || (!(srcDups == nil))) })
	out2 := func() any { if (srcDups == nil) { return out1b }; return alCons(alCat("duplicate top-level definition across src/xa_*.aln:\n", stringJoin(srcDups, "\n"), "\n"), out1b) }()
	return []any{
		func() any { if alTruthy(fail2) { return 1 }; return 0 }(),
		bytesConcat(reverse(out2)),
		"",
	}
}

// Scan one line of tools/bootstrap/stage0_vm.c for every `reg_builtin(vm, "<nonempty>"` registration.
func xrtScanVmBuiltinsLine(ln any, pos any, n any, have any) any {
	hit := stringFind(ln, "reg_builtin(vm,", pos)
	if (hit < 0) {
		return have
	} else {
		p1 := xrtSkipHws(ln, alWrap((hit + 15)), n)
		if ((p1 < n) && (alAt(ln, p1) == 34)) {
			q2 := bytesFindByte(ln, alWrap((p1 + 1)), 34)
			if (q2 < 0) {
				return have
			} else if (q2 > alWrap((p1 + 1))) {
				nm := alSub(ln, alWrap((p1 + 1)), q2)
				return xrtScanVmBuiltinsLine(ln, alWrap((q2 + 1)), n, alPut(have, nm, true))
			} else {
				return xrtScanVmBuiltinsLine(ln, alWrap((q2 + 1)), n, have)
			}
		} else {
			return xrtScanVmBuiltinsLine(ln, alWrap((hit + 15)), n, have)
		}
	}
}

// Scan tools/bootstrap/stage0_vm.c line-by-line for every `reg_builtin(vm, "<name>"` registration and return a HAMT set.
func xrtScanVmBuiltinsLines(lines any, have any) any {
	if (lines == nil) {
		return have
	} else {
		ln := alHead(lines)
		return xrtScanVmBuiltinsLines(alTail(lines), xrtScanVmBuiltinsLine(ln, 0, alLen(ln), have))
	}
}

// Find the byte offset of the first unquoted ';' comment character on a Lisp line, or n if absent.
func xrtLispCommentCut(ln any, i any, n any, inStr any, esc any) any {
	if (i >= n) {
		return n
	} else {
		c := alAt(ln, i)
		if alTruthy(inStr) {
			if alTruthy(esc) {
				return xrtLispCommentCut(ln, alWrap((i + 1)), n, true, nil)
			} else if (c == 92) {
				return xrtLispCommentCut(ln, alWrap((i + 1)), n, true, true)
			} else if (c == 34) {
				return xrtLispCommentCut(ln, alWrap((i + 1)), n, nil, nil)
			} else {
				return xrtLispCommentCut(ln, alWrap((i + 1)), n, true, nil)
			}
		} else if (c == 34) {
			return xrtLispCommentCut(ln, alWrap((i + 1)), n, true, nil)
		} else if (c == 59) {
			return i
		} else {
			return xrtLispCommentCut(ln, alWrap((i + 1)), n, nil, nil)
		}
	}
}

// Extract every double-quoted string literal on a comment-stripped line, deduplicating via seen map.
func xrtExtractQuotedLoop(ln string, pos int64, n int64, seen XrtStrSet, accRev XrtStrList) (XrtStrSet, XrtStrList) {
	q1 := bytesFindByte(ln, pos, 34)
	if ((q1 < 0) || (alWrap((q1 + 1)) >= n)) {
		return seen, accRev
	} else {
		q2 := bytesFindByte(ln, alWrap((q1 + 1)), 34)
		if (q2 < 0) {
			return seen, accRev
		} else {
			nm := alSub(ln, alWrap((q1 + 1)), q2)
			if ((alLen(nm) > 0) && (!(alHas(seen, nm)))) {
				return xrtExtractQuotedLoop(ln, alWrap((q2 + 1)), n, alPut(seen, nm, true), alCons(nm, accRev))
			} else {
				return xrtExtractQuotedLoop(ln, alWrap((q2 + 1)), n, seen, accRev)
			}
		}
	}
}

// Parse xat-stage0-vm-names and xat-stage0-native-only-names from tools/xa_self_test.aln lines.
func xrtParseStage0Lists(lines XrtStrList, sec int64, seenV XrtStrSet, vmnRev XrtStrList, seenN XrtStrSet, natRev XrtStrList) (XrtStrList, XrtStrList) {
	if (lines == nil) {
		return reverse(vmnRev), reverse(natRev)
	} else {
		ln := alHead(lines)
		sec2 := func() any {
			if alTruthy(s.contains(ln, "(def xat-stage0-vm-names")) {
				return 1
			} else if alTruthy(s.contains(ln, "(def xat-stage0-native-only-names")) {
				return 2
			} else if alTruthy(s.contains(ln, "(def xat-stage0-builtins-map")) {
				return 0
			} else {
				return sec
			}
		}()
		if ((sec2 == 1) || (sec2 == 2)) {
			n := alLen(ln)
			cut := xrtLispCommentCut(ln, 0, n, nil, nil)
			clean := func() any { if (cut < n) { return alSub(ln, 0, cut) }; return ln }()
			if (sec2 == 1) {
				sv2, vr2 := xrtExtractQuotedLoop(clean, 0, alLen(clean), seenV, vmnRev)
				return xrtParseStage0Lists(alTail(lines), sec2, sv2, vr2, seenN, natRev)
			} else {
				sn2, nr2 := xrtExtractQuotedLoop(clean, 0, alLen(clean), seenN, natRev)
				return xrtParseStage0Lists(alTail(lines), sec2, seenV, vmnRev, sn2, nr2)
			}
		} else {
			return xrtParseStage0Lists(alTail(lines), sec2, seenV, vmnRev, seenN, natRev)
		}
	}
}

// Partition names into those missing from have (want-present = nil) or unexpectedly present (want-present = t).
func xrtFilterHave(names XrtStrList, have XrtStrSet, wantPresent bool, acc XrtStrList) XrtStrList {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		inH := alHas(have, nm)
		if alTruthy(func() any { if alTruthy(wantPresent) { return inH }; return (!alTruthy(inH)) }()) {
			return xrtFilterHave(alTail(names), have, wantPresent, alCons(nm, acc))
		} else {
			return xrtFilterHave(alTail(names), have, wantPresent, acc)
		}
	}
}

// Pure Alien port of stage0_map_check: verify xat-stage0-vm-names vs tools/bootstrap/stage0_vm.c builtins.
// !caps: !fs-ro
func xrtStage0MapCheck(repoRoot string) XrtCmdRes {
	vmPath := sh.pathJoin(repoRoot, "tools/bootstrap/stage0_vm.c")
	stPath := sh.pathJoin(repoRoot, "tools/self_test/xa_st_core.aln")
	if (!alTruthy(sh.fileP(vmPath))) {
		return []any{1, "", alCat("missing ", vmPath, "\n")}
	} else if (!alTruthy(sh.fileP(stPath))) {
		return []any{1, "", alCat("missing ", stPath, "\n")}
	} else {
		vmSrc := readFile(vmPath)
		have := xrtScanVmBuiltinsLines(s.splitLines(vmSrc), map[any]any{})
		stSrc := readFile(stPath)
		vmn, nat := xrtParseStage0Lists(s.splitLines(stSrc), 0, map[any]any{}, nil, map[any]any{}, nil)
		miss := xrtFilterHave(vmn, have, nil, nil)
		both := xrtFilterHave(nat, have, true, nil)
		m1 := func() any { if (miss == nil) { return nil }; return []any{alCat("names in xat-stage0-vm-names missing from stage0_vm.c: ", stringJoin(miss, " "))} }()
		m2 := func() any {
			if (both == nil) {
				return m1
			} else {
				return append(
					m1,
					[]any{alCat("names in xat-stage0-native-only-names that stage0_vm.c provides (move them): ", stringJoin(both, " "))},
				)
			}
		}()
		m3 := func() any { if ((vmn == nil) || (nat == nil)) { return append(m2, []any{"could not parse the stage0 name lists"}) }; return m2 }()
		if (m3 == nil) {
			return []any{0, "", ""}
		} else {
			return []any{1, alCat(stringJoin(m3, "\n"), "\n"), ""}
		}
	}
}

// Resolve an executable command token (slash path or strict PATH-order lookup along search-path).
// !caps: !fs-ro
func xrtResolveBinInPath(bin any, searchPath string) *string {
	if ((!stringp(bin)) || (alLen(bin) == 0)) {
		return nil
	} else if alTruthy(s.contains(bin, "/")) {
		if (alTruthy(sh.fileP(bin)) && alTruthy(sh.execP(bin))) {
			return bin
		} else {
			panic("non-exhaustive")
		}
	} else {
		return xrtWhichInPath(bin, searchPath)
	}
}

// Compile tools/bootstrap/stage0_vm.c with CC into a private temp dir and run --self-test ([SKIP] if CC absent).
// !caps: (!fs !exec)
func xrtStage0VmSelftest(repoRoot string, ccCmd any, augPath string) XrtCmdRes {
	parts0 := s.splitWs(func() any { if stringp(ccCmd) { return ccCmd }; return "" }())
	parts := func() any { if (parts0 == nil) { return []any{"cc"} }; return parts0 }()
	ccBin := alHead(parts)
	resolved := xrtResolveBinInPath(ccBin, augPath)
	if (resolved == nil) {
		return []any{0, alCat("[SKIP] stage0_vm --self-test: ", ccBin, " not found\n"), ""}
	} else {
		s0d := sh.mktempDir("alien-s0vm")
		if (s0d == nil) {
			return []any{1, "", "stage0_vm_selftest: failed to create temp dir\n"}
		} else {
			outBin := sh.pathJoin(s0d, "stage0_vm")
			srcC := sh.pathJoin(repoRoot, "tools/bootstrap/stage0_vm.c")
			envp := []any{alCons("PATH", augPath)}
			compileArgv := append(
				alCons(resolved, alTail(parts)),
				[]any{"-O2", "-std=c11", "-Wall", "-Wextra", "-o", outBin, srcC, "-lm"},
			)
			cr := xrtAsCmdRes(sh.execEnv(envp, compileArgv, ""))
			if (!(alAt(cr, 0) == 0)) {
				sh.rmRf(s0d)
				return cr
			} else {
				rr := xrtAsCmdRes(sh.execEnv(envp, []any{outBin, "--self-test"}, ""))
				sh.rmRf(s0d)
				return []any{
					alAt(rr, 0),
					xrtCombineOutput(xrtCombineOutput(alAt(cr, 1), alAt(cr, 2)), alAt(rr, 1)),
					alAt(rr, 2),
				}
			}
		}
	}
}

// Canonical ordered list of the compiler modules matching Makefile COMPILER_MODULES.
func xrtCompilerModules() any {
	return []any{
		"src/xa_ir_asm.aln",
		"src/xa_ir_asm_enc.aln",
		"src/xa_obj_elf.aln",
		"src/xa_obj_macho.aln",
		"src/xa_obj_coff.aln",
		"src/xa_obj_wasm.aln",
		"src/xa_stdlib.aln",
		"src/xa_stdlib_embed.aln",
		"src/xa_air.aln",
		"src/xa_air_fmt.aln",
		"src/xa_air_verify.aln",
		"src/xa_air_verify_term.aln",
		"src/xa_air_verify_b.aln",
		"src/xa_air_lower.aln",
		"src/xa_air_lower_plan.aln",
		"src/xa_air_lower_expr.aln",
		"src/xa_air_lower_mod.aln",
		"src/xa_air_lower_dual.aln",
		"src/xa_air_lower_h2l.aln",
		"src/xa_air_lower_h2l_ops.aln",
		"src/xa_air_lower_h2l_flow.aln",
		"src/xa_air_lower_tvec.aln",
		"src/xa_ffi_abi.aln",
		"src/xa_air_rt.aln",
		"src/xa_air_rt_expand.aln",
		"src/xa_air_rt_core.aln",
		"src/xa_air_rt_core_str.aln",
		"src/xa_air_rt_link.aln",
		"src/xa_air_rt_link_b.aln",
		"src/xa_air_rt_pal.aln",
		"src/xa_air_rt_pal_ffi.aln",
		"src/xa_air_rt_pal_lib.aln",
		"src/xa_air_rt_pal_win.aln",
		"src/xa_air_rt_w1_num.aln",
		"src/xa_air_rt_w1_num_big.aln",
		"src/xa_air_rt_w1_data.aln",
		"src/xa_air_rt_w1_data_hamt_a.aln",
		"src/xa_air_rt_w1_data_hamt_b.aln",
		"src/xa_air_rt_w1_data_str.aln",
		"src/xa_air_rt_w1_data_pvec.aln",
		"src/xa_air_rt_w1_data_bytes.aln",
		"src/xa_air_rt_w1_data_poly.aln",
		"src/xa_air_rt_w1_data_aead.aln",
		"src/xa_air_rt_w1_data_blake2b.aln",
		"src/xa_air_rt_w1_data_sha1.aln",
		"src/xa_air_rt_w1_data_hmac.aln",
		"src/xa_air_rt_w1_data_modexp.aln",
		"src/xa_air_rt_w1_data_siv.aln",
		"src/xa_air_rt_w1_sys.aln",
		"src/xa_air_rt_w1_sys_gc.aln",
		"src/xa_air_rt_w1_sys_gc_b.aln",
		"src/xa_air_rt_w1_sys_io.aln",
		"src/xa_air_rt_w1_fd.aln",
		"src/xa_air_rt_w1_r5.aln",
		"src/xa_air_rt_w1_uring.aln",
		"src/xa_air_rt_w2_sb.aln",
		"src/xa_air_rt_w2_sb_iso.aln",
		"src/xa_air_rt_w2_par.aln",
		"src/xa_air_rt_w2_par_lock.aln",
		"src/xa_air_rt_w2_par_pool.aln",
		"src/xa_air_rt_w2_par_tcp.aln",
		"src/xa_air_rt_x64_tmpl.aln",
		"src/xa_air_rt_x64_tmpl_core.aln",
		"src/xa_air_rt_x64_tmpl_num.aln",
		"src/xa_air_rt_x64_tmpl_data.aln",
		"src/xa_air_rt_x64_tmpl_sys.aln",
		"src/xa_air_rt_x64_tmpl_sb.aln",
		"src/xa_air_rt_x64_tmpl_par.aln",
		"src/xa_air_rt_x64_tmpl_pal.aln",
		"src/xa_air_opt.aln",
		"src/xa_air_opt_b.aln",
		"src/xa_air_opt_airh.aln",
		"src/xa_air_opt_sroa.aln",
		"src/xa_air_opt_ipa.aln",
		"src/xa_air_opt_ipa_ret.aln",
		"src/xa_air_opt_airl_a.aln",
		"src/xa_air_opt_airl_a2.aln",
		"src/xa_air_opt_licm.aln",
		"src/xa_air_opt_loop.aln",
		"src/xa_air_opt_loop_vec.aln",
		"src/xa_air_opt_loop_vec_u8.aln",
		"src/xa_air_opt_loop_slp.aln",
		"src/xa_air_opt_loop_bw.aln",
		"src/xa_air_opt_kb.aln",
		"src/xa_air_opt_airl_c.aln",
		"src/xa_air_opt_airl_b.aln",
		"src/xa_air_opt_pwf.aln",
		"src/xa_air_ra.aln",
		"src/xa_air_ra_live.aln",
		"src/xa_air_ra_alloc.aln",
		"src/xa_air_ra_emit.aln",
		"src/xa_be_x64.aln",
		"src/xa_be_x64_isel_a.aln",
		"src/xa_be_x64_isel_a2.aln",
		"src/xa_be_x64_isel_b.aln",
		"src/xa_be_x64_isel_c.aln",
		"src/xa_be_x64_term.aln",
		"src/xa_be_x64_peep.aln",
		"src/xa_be_x64_peep_b.aln",
		"src/xa_be_x64_opts_a.aln",
		"src/xa_be_x64_opts_a2.aln",
		"src/xa_be_x64_opts_b.aln",
		"src/xa_be_x64_api.aln",
		"src/xa_be_x64_api_b.aln",
		"src/xa_be_x64_tramp.aln",
		"src/xa_be_x64_leaf.aln",
		"src/xa_be_leaf_iv.aln",
		"src/xa_be_leaf_rw.aln",
		"src/xa_be_leaf_rw2.aln",
		"src/xa_be_leaf_rw3.aln",
		"src/xa_be_leaf_unify.aln",
		"src/xa_be_leaf_splice.aln",
		"src/xa_be_leaf_frame.aln",
		"src/xa_be_leaf_mir.aln",
		"src/xa_be_leaf_a64.aln",
		"src/xa_be_leaf_unwind.aln",
		"src/xa_be_leaf_meta.aln",
		"src/xa_be_x64_media_leaf.aln",
		"src/xa_be_x64_r5_leaf.aln",
		"src/xa_be_a64.aln",
		"src/xa_be_a64_asm_a.aln",
		"src/xa_be_a64_asm_b.aln",
		"src/xa_be_a64_elf.aln",
		"src/xa_be_a64_abi.aln",
		"src/xa_be_a64_isel_a.aln",
		"src/xa_be_a64_isel_b.aln",
		"src/xa_be_a64_term.aln",
		"src/xa_be_a64_api_a.aln",
		"src/xa_be_a64_api_b.aln",
		"src/xa_be_a64_peep.aln",
		"src/xa_be_a64_prog_a.aln",
		"src/xa_be_a64_prog_b.aln",
		"src/xa_be_a64_media_leaf.aln",
		"src/xa_be_a64_r5_leaf.aln",
		"src/xa_be_a64_r5_leaf_b.aln",
		"src/xa_be_a64_tramp.aln",
		"src/xa_be_wasm.aln",
		"src/xa_be_wasm_isel.aln",
		"src/xa_be_wasm_isel_b.aln",
		"src/xa_be_wasm_vec.aln",
		"src/xa_be_wasm_vec_b.aln",
		"src/xa_be_wasm_diet.aln",
		"src/xa_be_wasm_cfg.aln",
		"src/xa_be_wasm_media_leaf.aln",
		"src/xa_be_wasm_r5_leaf.aln",
		"src/xa_comp_mac.aln",
		"src/xa_comp_mac_struct.aln",
		"src/xa_comp_newtype.aln",
		"src/xa_comp_mac_match.aln",
		"src/xa_comp_mpat.aln",
		"src/xa_comp_mac_expand.aln",
		"src/xa_comp_mac_expand_b.aln",
		"src/xa_comp_mac_hygiene.aln",
		"src/xa_comp_mac_module.aln",
		"src/xa_comp_traits.aln",
		"src/xa_comp_traits_mono.aln",
		"src/xa_comp_traits_prepass.aln",
		"src/xa_comp_traits_mp.aln",
		"src/xa_comp_traits_at.aln",
		"src/xa_comp_traits_xu.aln",
		"src/xa_comp_tref.aln",
		"src/xa_comp_trdyn.aln",
		"src/xa_comp_types.aln",
		"src/xa_comp_types_unify.aln",
		"src/xa_comp_types_join.aln",
		"src/xa_comp_types_bipoly.aln",
		"src/xa_comp_types_apply.aln",
		"src/xa_comp_types_chk.aln",
		"src/xa_comp_types_strict.aln",
		"src/xa_comp_nt_erase.aln",
		"src/xa_comp_o2.aln",
		"src/xa_comp_o2_rewrite.aln",
		"src/xa_comp_o2_fbip.aln",
		"src/xa_air_opt_r2.aln",
		"src/xa_air_opt_r3.aln",
		"src/xa_air_opt_r4.aln",
		"src/xa_air_opt_lsr.aln",
		"src/xa_air_opt_r5.aln",
		"src/xa_air_opt_r6.aln",
		"src/xa_air_opt_r7.aln",
		"src/xa_air_opt_r8.aln",
		"src/xa_comp_o2_noalloc.aln",
		"src/xa_comp_caps.aln",
		"src/xa_comp_caps_check.aln",
		"src/xa_comp_borrow.aln",
		"src/xa_comp_effclaim.aln",
		"src/xa_comp_sym.aln",
		"src/xa_comp_vecn.aln",
		"src/xa_comp_vecn_lin.aln",
		"src/xa_comp_vecn_unify.aln",
		"src/xa_comp_refine.aln",
		"src/xa_comp_refine_ctr.aln",
		"src/xa_comp_rec.aln",
		"src/xa_comp_rec_ty.aln",
		"src/xa_comp_mty.aln",
		"src/xa_comp_mod.aln",
		"src/xa_comp_mod_b.aln",
		"src/xa_comp_mod_xao.aln",
		"src/xa_comp_mod_iface.aln",
		"src/xa_comp_mod_macro.aln",
		"src/xa_comp_mod_mprelude.aln",
		"src/xa_comp_mod_mir.aln",
		"src/xa_comp_mod_tramp.aln",
		"src/xa_comp_mod_m4b.aln",
		"src/xa_comp_mod_m4b_b.aln",
		"src/xa_comp_mod_obj.aln",
		"src/xa_comp_mod_freestanding.aln",
		"src/xa_comp_modscope.aln",
		"src/xa_comp_word.aln",
		"src/xa_comp_aead_x64.aln",
		"src/xa_comp_aead_simd_x64.aln",
		"src/xa_comp_aead_a64.aln",
		"src/xa_dwarf_cfi.aln",
		"src/xa_dwarf.aln",
		"src/xa_dwarf_obj.aln",
		"src/xa_dwarf_stmt.aln",
		"src/xa_dwarf_a64.aln",
		"src/xa_dwarf_loc.aln",
		"src/xa_acr_driver.aln",
		"src/xa_acr_x64_switch.aln",
		"src/xa_acr_a64_switch.aln",
		"src/xa_acr_links.aln",
		"src/xa_acr_runtime.aln",
		"src/xa_acr_runtime_core.aln",
		"src/xa_acr_runtime_sched.aln",
		"src/xa_acr_dirty_io.aln",
		"src/xa_acr_dirty_io_pool.aln",
		"src/xa_acr_reactor.aln",
		"src/xa_acr_reactor_uring.aln",
		"src/xa_acr_reactor_core.aln",
		"src/xa_acr_reactor_net.aln",
		"src/xa_acr_reactor_node.aln",
		"src/xa_acr_reactor_tcp.aln",
		"src/xa_acr_uring_pbuf.aln",
		"src/xa_acr_par.aln",
		"src/xa_acr_pass.aln",
		"src/xa_acr_compile.aln",
		"src/xa_acr_compile_a64.aln",
	}
}

// Populate stub compiler module files under temp-dir/src for assemble atomicity verification.
// !caps: !fs
func xrtWriteStubModules(dir any, mods any) any {
	if (mods == nil) {
		return nil
	} else {
		m := alHead(mods)
		writeFile(sh.pathJoin(dir, m), alCat(";; ", m, "\n"))
		return xrtWriteStubModules(dir, alTail(mods))
	}
}

// Compare two regular files byte-for-byte without nesting xa-try (caller provides error boundary).
// !caps: !fs-ro
func xrtFilesEqRaw(p1 any, p2 any) any {
	return alAnd(
		sh.fileP(p1),
		func() any {
			return alAnd(sh.fileP(p2), func() any { return alEqual(readFile(p1), readFile(p2)) })
		},
	)
}

// Run optional Makefile assemble stale-rebuild, failure-preservation, and SIGTERM interruption checks.
// !caps: (!fs !exec)
func xrtAssembleMakeChecks(repoRoot string, d string, out string, expected string, last string, makeParts XrtStrList, makeResolved string, toResolved string, augPath string) XrtCmdRes {
	envp := []any{
		alCons("PATH", augPath),
		alCons("MAKEFLAGS", nil),
		alCons("MFLAGS", nil),
		alCons("MAKELEVEL", nil),
	}
	mkArgv := append(
		alCons(makeResolved, alTail(makeParts)),
		[]any{"--no-print-directory", "-s", "-C", d, "assemble"},
	)
	cpOk := sh.cpFile(sh.pathJoin(repoRoot, "Makefile"), sh.pathJoin(d, "Makefile"))
	if (!alTruthy(cpOk)) {
		return []any{1, "", "assemble-atomicity: failed to copy Makefile\n"}
	} else {
		r1 := xrtAsCmdRes(sh.execEnv(envp, mkArgv, ""))
		if (!(alAt(r1, 0) == 0)) {
			return r1
		} else if (!(alTruthy(xrtFilesEqRaw(out, expected)))) {
			return []any{1, "", "assemble-atomicity: make assemble output mismatch\n"}
		} else {
			writeFile(out, "stale\n")
			r2 := xrtAsCmdRes(sh.execEnv(envp, mkArgv, ""))
			if (!(alAt(r2, 0) == 0)) {
				return r2
			} else if (!(alTruthy(xrtFilesEqRaw(out, expected)))) {
				return []any{1, "", "assemble-atomicity: make assemble failed to rebuild stale output\n"}
			} else {
				lastBak := sh.pathJoin(d, "last-module")
				if (!(alTruthy(sysRename(last, lastBak)) && alTruthy(sysMkdir(last)))) {
					return []any{1, "", "assemble-atomicity: failed to replace last module with directory\n"}
				} else {
					r3 := xrtAsCmdRes(sh.execEnv(envp, mkArgv, ""))
					if (alAt(r3, 0) == 0) {
						return []any{1, "", "make assemble unexpectedly succeeded on directory module\n"}
					} else if (!(alTruthy(xrtFilesEqRaw(out, expected)))) {
						return []any{1, "", "assemble-atomicity: make assemble clobbered output on error\n"}
					} else {
						sh.rmRf(last)
						sigSh := alCat("set -eu; d=\"$1\"; last=\"$2\"; out=\"$3\"; exp=\"$4\"; to_bin=\"$5\"; shift 5; ", "writer=\"\"; cleanup_sig() { [ -z \"$writer\" ] || { kill -TERM \"$writer\" 2>/dev/null || true; wait \"$writer\" 2>/dev/null || true; }; rm -f -- \"$last\"; }; ", "trap 'cleanup_sig' EXIT; trap 'cleanup_sig; trap - EXIT; exit 1' HUP INT TERM; ", "mkfifo \"$last\"; ", "\"$to_bin\" 10s \"$@\" > \"$d/interruption\" 2>&1 & writer=$!; ", "while :; do set -- \"$d/src\"/.xa_compiler_all.*; [ ! -s \"$1\" ] || break; ", "if ! kill -0 \"$writer\" 2>/dev/null; then cat \"$d/interruption\"; exit 1; fi; ", "sleep 0.05 2>/dev/null || sleep 1; done; ", "kill -TERM \"$writer\"; if wait \"$writer\" 2>/dev/null; then exit 1; fi; writer=\"\"; ", "rm -f -- \"$last\"; cmp \"$out\" \"$exp\"")
						sigArgv := append([]any{"/bin/sh", "-c", sigSh, "_", d, last, out, expected, toResolved}, mkArgv)
						r4 := xrtAsCmdRes(sh.execEnv(envp, sigArgv, ""))
						sysRename(lastBak, last)
						return r4
					}
				}
			}
		}
	}
}

// Return the final element of a non-empty list, or nil if empty.
// local
func xrtLastItem(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xrtLastItem(alTail(xs))
	}
}

// Port of assemble_atomicity_check: test build/alien --assemble atomicity + optional make assemble checks.
// !caps: (!fs !exec)
func xrtAssembleAtomicityCheck(repoRoot string, makeCmd any, augPath string) XrtCmdRes {
	d := sh.mktempDir("alien-asm")
	if (d == nil) {
		return []any{1, "", "assemble-atomicity: failed to create temp dir\n"}
	} else {
		srcDir := sh.pathJoin(d, "src")
		alienBin := sh.pathJoin(repoRoot, "build/alien")
		out := sh.pathJoin(d, "src/xa_compiler_all.aln")
		expected := sh.pathJoin(d, "expected")
		mods := xrtCompilerModules()
		lastMod := xrtLastItem(mods)
		last := sh.pathJoin(d, lastMod)
		lastBak := sh.pathJoin(d, "last-module")
		oldLink := sh.pathJoin(d, "old")
		if (!alTruthy(sysMkdir(srcDir))) {
			sh.rmRf(d)
			return []any{1, "", "assemble-atomicity: failed to create src dir\n"}
		} else {
			xrtWriteStubModules(d, mods)
			r0 := xrtAsCmdRes(sh.execCmd([]any{alienBin, "--assemble", srcDir}, ""))
			if (!(alAt(r0, 0) == 0)) {
				sh.rmRf(d)
				return r0
			} else if (!alTruthy(sh.fileP(out))) {
				sh.rmRf(d)
				return []any{1, "", "assemble-atomicity: build/alien --assemble produced no output\n"}
			} else {
				writeFile(expected, readFile(out))
				if (!(alTruthy(sysRename(last, lastBak)) && alTruthy(sysMkdir(last)))) {
					sh.rmRf(d)
					return []any{1, "", "assemble-atomicity: failed to stage directory module\n"}
				} else {
					r1 := xrtAsCmdRes(sh.execCmd([]any{alienBin, "--assemble", srcDir}, ""))
					if (alAt(r1, 0) == 0) {
						sh.rmRf(d)
						return []any{1, "", "build/alien --assemble unexpectedly succeeded on directory module\n"}
					} else if (!(alTruthy(xrtFilesEqRaw(out, expected)))) {
						sh.rmRf(d)
						return []any{1, "", "assemble-atomicity: build/alien --assemble clobbered output on error\n"}
					} else {
						sh.rmRf(last)
						if (!(alTruthy(sysRename(lastBak, last)))) {
							sh.rmRf(d)
							return []any{1, "", "assemble-atomicity: failed to restore last module\n"}
						} else {
							writeFile(out, "previous\n")
							hlOk := sh.hardlink(out, oldLink)
							r2 := func() any { if alTruthy(hlOk) { return xrtAsCmdRes(sh.execCmd([]any{alienBin, "--assemble", srcDir}, "")) }; return []any{1, "", "assemble-atomicity: hardlink failed\n"} }()
							if (!(alAt(r2, 0) == 0)) {
								sh.rmRf(d)
								return r2
							} else if ((!alTruthy(sh.fileP(oldLink))) || (!(alEqual(readFile(oldLink), "previous\n")))) {
								sh.rmRf(d)
								return []any{1, "", "assemble-atomicity: build/alien --assemble overwrote hardlink in place\n"}
							} else if (!(alTruthy(xrtFilesEqRaw(out, expected)))) {
								sh.rmRf(d)
								return []any{1, "", "assemble-atomicity: hardlink replacement output mismatch\n"}
							} else {
								mp0 := s.splitWs(func() any { if stringp(makeCmd) { return makeCmd }; return "" }())
								mp := func() any { if (mp0 == nil) { return []any{"make"} }; return mp0 }()
								mbin := alHead(mp)
								mres := xrtResolveBinInPath(mbin, augPath)
								tres := xrtWhichInPath("timeout", augPath)
								if ((!(mres == nil)) && (!(tres == nil))) {
									rm := xrtAssembleMakeChecks(repoRoot, d, out, expected, last, mp, mres, tres, augPath)
									sh.rmRf(d)
									return rm
								} else {
									sk := alCat(func() any { if (mres == nil) { return alCat("[SKIP] assemble-atomicity (make assemble checks): ", mbin, " not found\n") }; return "" }(), func() any { if (tres == nil) { return "[SKIP] assemble-atomicity (make assemble checks): timeout not found\n" }; return "" }())
									sh.rmRf(d)
									return []any{0, sk, ""}
								}
							}
						}
					}
				}
			}
		}
	}
}

// Build argv invoking a ported executable Alien script through build/alien-run.
func xrtAlnScript(repoRoot any, alnRel any, extraArgs any) any {
	return alCons(sh.pathJoin(repoRoot, "build/alien-run"), alCons(alnRel, extraArgs))
}

// Build argv invoking one of the kept POSIX shell scripts through /bin/sh.
func xrtShScript(shRel any, extraArgs any) any {
	return alCons("/bin/sh", alCons(shRel, extraArgs))
}

// Execute argv inside repo-root with env-pairs, skipping the cd shell wrapper when already in repo-root.
// !caps: !exec
func xrtExecInRepo(repoRoot string, needCd bool, envPairs any, argv XrtStrList) XrtCmdRes {
	return xrtAsCmdRes(func() any { if alTruthy(needCd) { return sh.execInDir(repoRoot, envPairs, argv, "") }; return sh.execEnv(envPairs, argv, "") }())
}

// Run bench/verify/run_verify.aln --summary-selftest directly via build/alien-run (zero bash dependency).
// !caps: (!fs-ro !exec)
func xrtVerifySummarySelftest(repoRoot string, needCd bool, scriptPath string) XrtCmdRes {
	alnAbs := sh.pathJoin(repoRoot, "bench/verify/run_verify.aln")
	envp := []any{alCons("PATH", scriptPath)}
	if (!alTruthy(sh.fileP(alnAbs))) {
		return []any{1, "", "[FAIL] bench/verify/run_verify.aln: file not found\n"}
	} else {
		return xrtExecInRepo(
			repoRoot,
			needCd,
			envp,
			xrtAlnScript(repoRoot, "bench/verify/run_verify.aln", []any{"--summary-selftest"}),
		)
	}
}

// Run bench/verify/run_verify.aln directly via build/alien-run (zero bash dependency; fails closed if missing).
// extra-env pairs are appended after PATH, e.g. UPDATE_BENCH_DOCS=0 so gate runs never rewrite tracked results or docs.
// !caps: (!fs-ro !exec)
func xrtRunVerifyCmd(repoRoot string, needCd bool, scriptPath string, extraArgs XrtStrList, extraEnv any) XrtCmdRes {
	alnAbs := sh.pathJoin(repoRoot, "bench/verify/run_verify.aln")
	envp := alCons(alCons("PATH", scriptPath), extraEnv)
	if (!alTruthy(sh.fileP(alnAbs))) {
		return []any{1, "", "[FAIL] bench/verify/run_verify.aln: file not found\n"}
	} else {
		return xrtExecInRepo(
			repoRoot,
			needCd,
			envp,
			xrtAlnScript(repoRoot, "bench/verify/run_verify.aln", extraArgs),
		)
	}
}

// Build the pure-Alien raw-socket TCP wire/auth harness (tests/act_tcp_check.aln or tests/act_auth_check.aln) with
// build/alien --acr into a private temp dir and run it for target be; the harness prints its own [SKIP] lines.
// !caps: (!fs-ro !exec)
func xrtTcpCheck(repoRoot string, needCd bool, scriptPath string, kind string, be string) XrtCmdRes {
	isWire := alEqual(kind, "wire")
	labelBase := func() any { if alTruthy(isWire) { return "tcp-wire-and-mailbox-cap" }; return "tcp-handshake-negative-auth" }()
	srcRel := func() any { if alTruthy(isWire) { return "tests/act_tcp_check.aln" }; return "tests/act_auth_check.aln" }()
	pfx := func() any { if alTruthy(isWire) { return "acttcp" }; return "actauth" }()
	td := sh.mktempDir(pfx)
	if (td == nil) {
		return []any{1, "", alCat(labelBase, ": failed to create temp dir\n")}
	} else {
		bin := sh.pathJoin(td, "harness")
		envp := []any{alCons("PATH", scriptPath), alCons("TARGET", be)}
		cres := xrtExecInRepo(
			repoRoot,
			needCd,
			envp,
			[]any{
				sh.pathJoin(repoRoot, "build/alien"),
				"--acr",
				"--lib-dir",
				"lib",
				"--file",
				srcRel,
				"--out-elf",
				bin,
			},
		)
		res := func() any {
			if (alAt(cres, 0) == 0) {
				return xrtExecInRepo(repoRoot, needCd, envp, []any{bin, "--target", be, td})
			} else {
				return []any{
					alAt(cres, 0),
					alAt(cres, 1),
					alCat(labelBase, " (", be, "): failed to build ", srcRel, "\n", alAt(cres, 2)),
				}
			}
		}()
		sh.rmRf(td)
		return res
	}
}

// Run a script inside a private temp dir passed as its final argument, removing the temp dir afterward.
// !caps: (!fs-ro !exec)
func xrtTempCmd(repoRoot string, needCd bool, pfx string, argvPrefix XrtStrList, envPairs any) XrtCmdRes {
	td := sh.mktempDir(pfx)
	if (td == nil) {
		return []any{1, "", alCat(pfx, ": failed to create temp dir\n")}
	} else {
		res := xrtExecInRepo(repoRoot, needCd, envPairs, append(argvPrefix, []any{td}))
		sh.rmRf(td)
		return res
	}
}

// Run the ELF showcase after delaying the compiler beyond the old fixed startup wait.
// !caps: (!fs !exec !try)
func xrtRunRemoteJitElf(repoRoot string, needCd bool, scriptPath string, bin string, work string) XrtCmdRes {
	ck := sh.randHex(24)
	env := []any{alCons("PATH", scriptPath), alCons("ALIEN_NODE_COOKIE", ck)}
	sleepBin := sh.sysWhich("sleep")
	if (sleepBin == nil) {
		r := xrtExecInRepo(
			repoRoot,
			needCd,
			env,
			[]any{bin, "--call", "demo", "--args", "(\"build/alien-compiler\")"},
		)
		return []any{
			alAt(r, 0),
			alCat("[SKIP] delayed remote JIT startup: sleep not found\n", alAt(r, 1)),
			alAt(r, 2),
		}
	} else {
		comp := sh.pathJoin(work, "remote_jit_delayed_compiler")
		wrapper := alCat("#!/bin/sh\n", sleepBin, " 1 || exit $?\nexec build/alien-compiler \"$@\"\n")
		if alTruthy(sh.writeAtomic(comp, wrapper, 448)) {
			return xrtExecInRepo(
				repoRoot,
				needCd,
				env,
				[]any{bin, "--call", "demo", "--args", formatSexp([]any{comp})},
			)
		} else {
			return []any{1, "", "remote_jit_tcp: failed to stage delayed compiler\n"}
		}
	}
}

// Check that a server launch failure reports the child exit and leaves no staged files behind.
// !caps: (!fs-ro !exec)
func xrtExRemoteJitCleanup(repoRoot string, needCd bool, scriptPath string, bin string) XrtCmdRes {
	td := sh.mktempDir("rjitfail")
	if (td == nil) {
		return []any{1, "", "remote_jit_tcp cleanup: failed to create temp dir"}
	} else {
		env := []any{
			alCons("PATH", scriptPath),
			alCons("TMPDIR", td),
			alCons("ALIEN_NODE_BIND", "127.0.0.1"),
			alCons("ALIEN_NODE_COOKIE", sh.randHex(24)),
		}
		r := xrtExecInRepo(
			repoRoot,
			needCd,
			env,
			[]any{bin, "--call", "demo", "--args", formatSexp([]any{sh.pathJoin(td, "missing-compiler")})},
		)
		left := sysReaddir(td)
		cleaned := sh.rmRf(td)
		if (!((alAt(r, 0) == 1) && alTruthy(s.contains(alAt(r, 2), "Remote JIT server exited (rc=127):")))) {
			return []any{
				1,
				alAt(r, 1),
				alCat("remote_jit_tcp cleanup: expected the server's launch failure: ", alAt(r, 2)),
			}
		} else if alTruthy(left) {
			return []any{1, "", alCat("remote_jit_tcp cleanup: staging directory leaked: ", formatSexp(left))}
		} else if (cleaned == nil) {
			return []any{1, "", "remote_jit_tcp cleanup: failed to remove test temp dir"}
		} else {
			return []any{0, "", ""}
		}
	}
}

// Compile examples/remote_jit_tcp.aln into the runner's private work directory and run it against a delayed
// build/alien-compiler JIT server, requiring the exact shipped-AST reply.
// !caps: (!fs !exec !try)
func xrtExRemoteJit(repoRoot string, needCd bool, scriptPath string, work string) XrtCmdRes {
	want := "(remote-jit-ok #<pid:1.1> (shipped-ast 2000000000000000000000000000000 4))"
	bin := sh.pathJoin(work, "ex_remote_jit")
	env0 := []any{alCons("PATH", scriptPath)}
	r1 := xrtExecInRepo(
		repoRoot,
		needCd,
		env0,
		[]any{"build/alien", "--file", "examples/remote_jit_tcp.aln", "--out-elf", bin},
	)
	if (!(alAt(r1, 0) == 0)) {
		return r1
	} else {
		r2 := xrtRunRemoteJitElf(repoRoot, needCd, scriptPath, bin, work)
		out2 := s.rstripNl(alAt(r2, 1))
		baseOut := xrtCombineOutput(alAt(r1, 1), alCat(out2, "\n"))
		baseErr := xrtCombineOutput(alAt(r1, 2), alAt(r2, 2))
		if (!(alAt(r2, 0) == 0)) {
			return []any{alAt(r2, 0), xrtCombineOutput(alAt(r1, 1), alAt(r2, 1)), baseErr}
		} else if (!(alTruthy(s.endsWith(out2, want)))) {
			return []any{
				1,
				xrtCombineOutput(alAt(r1, 1), alCat("FAIL: remote_jit_tcp unexpected output: ", out2, "\n")),
				baseErr,
			}
		} else {
			r3 := xrtExRemoteJitCleanup(repoRoot, needCd, scriptPath, bin)
			return []any{
				alAt(r3, 0),
				xrtCombineOutput(baseOut, alAt(r3, 1)),
				xrtCombineOutput(baseErr, alAt(r3, 2)),
			}
		}
	}
}

// Compile and run the loopback exchange in both a native binary and two evaluator processes.
// !caps: (!fs-ro !exec)
func xrtExTcpActors(repoRoot string, needCd bool, scriptPath string, work string) XrtCmdRes {
	bin := sh.pathJoin(work, "ex_tcp_actors")
	env0 := []any{alCons("PATH", scriptPath)}
	r1 := xrtExecInRepo(
		repoRoot,
		needCd,
		env0,
		[]any{"build/alien", "--file", "examples/tcp_actors.aln", "--out-elf", bin},
	)
	if (!(alAt(r1, 0) == 0)) {
		return r1
	} else {
		env := alCons(alCons("ALIEN_NODE_BIND", "127.0.0.1"), alCons(alCons("ALIEN_NODE_COOKIE", sh.randHex(24)), env0))
		r2 := xrtExecInRepo(repoRoot, needCd, env, []any{bin, "--call", "demo"})
		if (!(alAt(r2, 0) == 0)) {
			return r2
		} else {
			r3 := xrtExecInRepo(
				repoRoot,
				needCd,
				env,
				[]any{
					"build/alien-eval",
					"--eval-file",
					"examples/tcp_actors.aln",
					"--call",
					"demo-with-server",
					"--args",
					"((\"build/alien-eval\" \"--eval-file\" \"examples/tcp_actors.aln\"))",
				},
			)
			want := "(tcp-actors-ok 2000000000000000000000000000000 4)"
			if (!(alAt(r3, 0) == 0)) {
				return r3
			} else if (!(alEqual(s.rstripNl(alAt(r2, 1)), want) && alEqual(s.rstripNl(alAt(r3, 1)), want))) {
				return []any{
					1,
					xrtCombineOutput(alAt(r2, 1), alAt(r3, 1)),
					"TCP actor exchange returned an unexpected result",
				}
			} else {
				return []any{0, xrtCombineOutput(alAt(r1, 1), alAt(r2, 1)), xrtCombineOutput(alAt(r1, 2), alAt(r2, 2))}
			}
		}
	}
}

// Construct a tagged job spec vector #(kind label log-save payload).
func xrtMkJob(kind AlSym, label string, logSave string, payload any) XrtJob {
	return []any{kind, label, logSave, payload}
}

// Construct a plain external command job spec #(cmd label log-save #(argv env-pairs cwd timeout-secs)).
func xrtCmdJob(label string, logSave string, argv XrtStrList, envPairs any, cwd any, timeoutSecs any) XrtJob {
	return xrtMkJob(alSym("cmd"), label, logSave, []any{argv, envPairs, cwd, timeoutSecs})
}

// Return the first n elements of xs in order.
// local
func xrtTakeN(xs any, n int64, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xrtTakeN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Drop the first n elements of xs and return the remaining tail.
// local
func xrtDropN(xs any, n int64) any {
	if ((xs == nil) || (n <= 0)) {
		return xs
	} else {
		return xrtDropN(alTail(xs), alWrap((n - 1)))
	}
}

// Run build/alien-fmt --check in bounded argv batches so large shard counts never overflow sys-exec argv limits.
// local
// !caps: !exec
func xrtFmtCheckBatched(files any, envp any, dir any, outAcc string, errAcc string, rcAcc int64) XrtCmdRes {
	if (files == nil) {
		return []any{rcAcc, outAcc, errAcc}
	} else {
		batch := xrtTakeN(files, 100, nil)
		rest := xrtDropN(files, 100)
		argv := alCons("build/alien-fmt", alCons("--check", batch))
		r := xrtAsCmdRes(func() any { if (dir == nil) { return sh.execEnv(envp, argv, "") }; return sh.execInDir(dir, envp, argv, "") }())
		rc2 := func() any { if (!(alAt(r, 0) == 0)) { return alAt(r, 0) }; return rcAcc }()
		return xrtFmtCheckBatched(
			rest,
			envp,
			dir,
			xrtCombineOutput(outAcc, alAt(r, 1)),
			xrtCombineOutput(errAcc, alAt(r, 2)),
			rc2,
		)
	}
}

// Execute one tagged job; the caller owns the outer error boundary for reporting unhandled failures.
// !caps: (!io !fs !exec !try)
func xrtExecJob(job XrtJob) XrtJobRes {
	kind := alAt(job, 0)
	pay := alAt(job, 3)
	t0 := sysTimeNs()
	res := func() any {
		if alEq(kind, alSym("cmd")) {
			argv := alAt(pay, 0)
			envp := alAt(pay, 1)
			dir := alAt(pay, 2)
			tsecs := alAt(pay, 3)
			return xrtAsCmdRes(
				func() any {
					if ((dir == nil) && (tsecs == nil)) {
						return sh.execEnv(envp, argv, "")
					} else if (dir == nil) {
						return sh.execTimeout(tsecs, envp, argv, "")
					} else if (tsecs == nil) {
						return sh.execInDir(dir, envp, argv, "")
					} else {
						shArgv := alCons("/bin/sh", alCons("-c", alCons("CDPATH=; d=\"$1\"; case \"$d\" in -) d=\"./-\";; esac; cd -- \"$d\" && shift && exec -- \"$@\"", alCons("_", alCons(dir, argv)))))
						return sh.execTimeout(tsecs, envp, shArgv, "")
					}
				}(),
			)
		} else if alEq(kind, alSym("temp-cmd")) {
			return xrtTempCmd(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), alAt(pay, 3), alAt(pay, 4))
		} else if alEq(kind, alSym("dup-defs")) {
			return xrtDupDefsCheck(pay)
		} else if alEq(kind, alSym("stage0-map")) {
			return xrtStage0MapCheck(pay)
		} else if alEq(kind, alSym("stage0-vm")) {
			return xrtStage0VmSelftest(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2))
		} else if alEq(kind, alSym("assemble-atomicity")) {
			return xrtAssembleAtomicityCheck(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2))
		} else if alEq(kind, alSym("fmt-check")) {
			return xrtFmtCheckBatched(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), "", "", 0)
		} else if alEq(kind, alSym("verify-selftest")) {
			return xrtVerifySummarySelftest(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2))
		} else if alEq(kind, alSym("verify-cmd")) {
			return xrtRunVerifyCmd(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), alAt(pay, 3), alAt(pay, 4))
		} else if alEq(kind, alSym("tcp-check")) {
			return xrtTcpCheck(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), alAt(pay, 3), alAt(pay, 4))
		} else if alEq(kind, alSym("ex-remote-jit")) {
			return xrtExRemoteJit(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), alAt(pay, 3))
		} else if alEq(kind, alSym("ex-tcp-actors")) {
			return xrtExTcpActors(alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), alAt(pay, 3))
		} else {
			return []any{1, "", alCat("alien-runner: unknown job kind: ", alStr(kind))}
		}
	}()
	t1 := sysTimeNs()
	ms := func() any { if (t1 > t0) { return alDiv((t1 - t0), 1000000) }; return 0 }()
	return []any{alAt(res, 0), alAt(res, 1), alAt(res, 2), ms}
}

// Execute one job spec guarded by a single-depth xa-try boundary, returning #(rc out err elapsed-ms).
// !caps: (!io !fs !exec !try)
func xrtExecJobSafe(job XrtJob) XrtJobRes {
	t0 := sysTimeNs()
	tr := xaTry(
		func() XrtJobRes {
			return xrtExecJob(job)
		},
	)
	if alEq(alAt(tr, 0), alSym("ok")) {
		return alAt(tr, 1)
	} else {
		t1 := sysTimeNs()
		ms := func() any { if (t1 > t0) { return alDiv((t1 - t0), 1000000) }; return 0 }()
		return []any{1, "", alCat("alien-runner: unhandled step error: ", alStr(alAt(tr, 1)), "\n"), ms}
	}
}

// Run one job serially and record its output and verdict in runner state (no duration suffix on serial runs).
// !caps: (!io !fs !exec !try)
func xrtRunSerialStep(st XrtState, job XrtJob) XrtState {
	res := xrtExecJobSafe(job)
	comb := xrtCombineOutput(alAt(res, 1), alAt(res, 2))
	return xrtRecordStep(st, alAt(job, 1), comb, alAt(res, 0), "", alAt(job, 2))
}

// Run a list of jobs serially in order, threading runner state.
// !caps: (!io !fs !exec !try)
func xrtRunSerialList(st XrtState, jobs []XrtJob) XrtState {
	if (jobs == nil) {
		return st
	} else {
		return xrtRunSerialList(xrtRunSerialStep(st, alHead(jobs)), alTail(jobs))
	}
}

// Test whether every job in jobs has kind 'cmd so the wave can delegate directly to sh/run-parallel.
func xrtAllCmdJobsP(jobs []XrtJob) bool {
	if (jobs == nil) {
		return true
	} else if alEq(alAt(alHead(jobs), 0), alSym("cmd")) {
		return xrtAllCmdJobsP(alTail(jobs))
	} else {
		return nil
	}
}

// Convert a list of 'cmd jobs into sh/run-parallel 5-element spec vectors #(id argv env-pairs cwd timeout-secs).
func xrtJobsToShSpecs(jobs []XrtJob, acc any) any {
	if (jobs == nil) {
		return reverse(acc)
	} else {
		j := alHead(jobs)
		pay := alAt(j, 3)
		return xrtJobsToShSpecs(
			alTail(jobs),
			alCons([]any{alAt(j, 1), alAt(pay, 0), alAt(pay, 1), alAt(pay, 2), alAt(pay, 3)}, acc),
		)
	}
}

// Replay ordered subprocess results; missing or mismatched records must never turn into a passing wave.
// !caps: (!io !fs !try)
func xrtRecordShResults(st XrtState, jobs []XrtJob, results any) XrtState {
	if (jobs == nil) {
		if (results == nil) {
			return st
		} else {
			return xrtRecordStep(st, "unexpected extra wave result", "", 1, "", "")
		}
	} else {
		j := alHead(jobs)
		label := alAt(j, 1)
		r := alHead(results)
		st2 := func() any {
			if (results == nil) {
				return xrtRecordStep(st, label, "[FAIL] wave job produced no result\n", 1, "", alAt(j, 2))
			} else if (!(alEqual(alAt(r, 0), label))) {
				return xrtRecordStep(st, label, "[FAIL] wave result does not match its job\n", 1, "", alAt(j, 2))
			} else {
				comb := xrtCombineOutput(alAt(r, 2), alAt(r, 3))
				secStr := alCat(alStr(alDiv(alAt(r, 4), 1000)), "s")
				return xrtRecordStep(st, label, comb, alAt(r, 1), secStr, alAt(j, 2))
			}
		}()
		return xrtRecordShResults(st2, alTail(jobs), alTail(results))
	}
}

// OS-thread worker actor loop executing heterogeneous wave jobs until receiving a nil shutdown sentinel.
// !caps: (!io !fs !exec !actors !try)
func xrtWaveWorkerLoop(parent AlPid[any]) any {
	msg := recv()
	if (msg == nil) {
		return nil
	} else {
		idx := alAt(msg, 0)
		job := alAt(msg, 1)
		res := xrtExecJobSafe(job)
		send(parent, []any{alSym("xrt-done"), self(), idx, res})
		return xrtWaveWorkerLoop(parent)
	}
}

// Tag each job with its 0-based submission index, returning (values total indexed-items).
func xrtIndexJobs(jobs []XrtJob, idx int64, acc []XrtIdxJob) (int64, []XrtIdxJob) {
	if (jobs == nil) {
		return idx, reverse(acc)
	} else {
		return xrtIndexJobs(alTail(jobs), alWrap((idx + 1)), alCons([]any{idx, alHead(jobs)}, acc))
	}
}

// Spawn and monitor nw bounded OS-thread worker actors reporting back to parent.
// !caps: (!io !fs !exec !actors !try)
func xrtSpawnWorkers(parent AlPid[any], nw int64, acc []AlPid[any]) []AlPid[any] {
	if (nw <= 0) {
		return acc
	} else {
		pid := spawn(xrtWaveWorkerLoop, []any{parent})
		monitor(pid)
		return xrtSpawnWorkers(parent, alWrap((nw - 1)), alCons(pid, acc))
	}
}

// Build a HAMT membership set tracking monitored worker PIDs whose DOWN notices have not yet been drained.
func xrtInitLive(pids []AlPid[any], acc XrtPidSet) XrtPidSet {
	if (pids == nil) {
		return acc
	} else {
		return xrtInitLive(alTail(pids), alPut(acc, alHead(pids), true))
	}
}

// Dispatch one initial job to each worker actor and return (values rem-jobs pending active-map).
// !caps: !actors
func xrtDispatchInit(pids []AlPid[any], items []XrtIdxJob, pending int64, active XrtActiveMap) ([]XrtIdxJob, int64, XrtActiveMap) {
	if ((pids == nil) || (items == nil)) {
		return items, pending, active
	} else {
		wpid := alHead(pids)
		item := alHead(items)
		send(wpid, item)
		return xrtDispatchInit(alTail(pids), alTail(items), alWrap((pending + 1)), alPut(active, wpid, item))
	}
}

// Synthesize failure results for queued items if every monitored worker crashes unexpectedly.
func xrtFailRemaining(remItems []XrtIdxJob, reason any, results XrtResMap) XrtResMap {
	if (remItems == nil) {
		return results
	} else {
		item := alHead(remItems)
		idx := alAt(item, 0)
		errRes := []any{
			1,
			"",
			alCat("[FAIL] wave job wrapper died without reporting a result: ", alStr(reason), "\n"),
			0,
		}
		return xrtFailRemaining(alTail(remItems), reason, alPut(results, idx, errRes))
	}
}

// Coordinator loop collecting OS-thread worker results and monitor DOWN notices while feeding queued jobs.
// !caps: !actors
func xrtWaveCoordLoop(remItems []XrtIdxJob, pending int64, results XrtResMap, active XrtActiveMap, live XrtPidSet) (XrtResMap, XrtPidSet) {
	if (pending <= 0) {
		return results, live
	} else {
		ev := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 4) && (alAt(__xar_msg, 0) == alSym("xrt-done")) && true && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				res := alAt(__xar_msg, 3)
				_ = res
				if alHas(live, wpid) {
					return []any{alSym("done"), wpid, idx, res}
				}
			}
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				wpid := alHead(alTail(__xar_msg))
				_ = wpid
				reason := alHead(alTail(alTail(__xar_msg)))
				_ = reason
				if alHas(live, wpid) {
					return []any{alSym("down"), wpid, reason}
				}
			}
			return nil
		}()
		if alEq(alAt(ev, 0), alSym("done")) {
			wpid := alAt(ev, 1)
			idx := alAt(ev, 2)
			res := alAt(ev, 3)
			results1 := alPut(results, idx, res)
			active1 := func() any { if alHas(active, wpid) { return alDel(active, wpid) }; return active }()
			if (remItems == nil) {
				send(wpid, nil)
				return xrtWaveCoordLoop(nil, alWrap((pending - 1)), results1, active1, live)
			} else {
				nxt := alHead(remItems)
				send(wpid, nxt)
				return xrtWaveCoordLoop(alTail(remItems), pending, results1, alPut(active1, wpid, nxt), live)
			}
		} else {
			wpid := alAt(ev, 1)
			reason := alAt(ev, 2)
			live1 := alDel(live, wpid)
			if (!(alHas(active, wpid))) {
				return xrtWaveCoordLoop(remItems, pending, results, active, live1)
			} else {
				item := alGet(active, wpid)
				idx := alAt(item, 0)
				errRes := []any{
					1,
					"",
					alCat("[FAIL] wave job wrapper died without reporting a result: ", alStr(reason), "\n"),
					0,
				}
				results1 := alPut(results, idx, errRes)
				active1 := alDel(active, wpid)
				pending1 := alWrap((pending - 1))
				if ((pending1 <= 0) && pairp(remItems)) {
					return xrtFailRemaining(remItems, reason, results1), live1
				} else {
					return xrtWaveCoordLoop(remItems, pending1, results1, active1, live1)
				}
			}
		}
	}
}

// Drain remaining worker monitor DOWN notices so none leak into subsequent wave calls.
// !caps: !actors
func xrtDrainDowns(live XrtPidSet) any {
	if (alLen(live) <= 0) {
		return nil
	} else {
		wpid := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				p := alHead(alTail(__xar_msg))
				_ = p
				if alHas(live, p) {
					return p
				}
			}
			return nil
		}()
		return xrtDrainDowns(alDel(live, wpid))
	}
}

// Replay indexed actor-pool results 0..total-1 in deterministic submission order into runner state.
// !caps: (!io !fs !try)
func xrtRecordActorResults(st XrtState, jobs []XrtJob, idx int64, results XrtResMap) XrtState {
	if (jobs == nil) {
		return st
	} else {
		j := alHead(jobs)
		raw := func() any { if alHas(results, idx) { return alGet(results, idx) }; return nil }()
		r := func() any { if (!(raw == nil)) { return raw }; return []any{1, "", "[FAIL] wave job produced no result\n", 0} }()
		comb := xrtCombineOutput(alAt(r, 1), alAt(r, 2))
		secStr := alCat(alStr(alDiv(alAt(r, 3), 1000)), "s")
		st2 := xrtRecordStep(st, alAt(j, 1), comb, alAt(r, 0), secStr, alAt(j, 2))
		return xrtRecordActorResults(st2, alTail(jobs), alWrap((idx + 1)), results)
	}
}

// Clamp a wave worker count to 1..64 so high -j values are not artificially capped to 16 on Wave 1.
func xrtClampWaveJobs(n any) int64 {
	if (!numberp(n)) {
		return 1
	} else if (n < 1) {
		return 1
	} else if (n > 64) {
		return 64
	} else {
		return n
	}
}

// Identify known multi-second Wave 1 and example jobs so LPT scheduling dispatches them first to minimize straggler tails.
// local
func xrtHeavyJobP(label string) bool {
	return (alEqual(label, "air-m6-selfhost") ||
		alEqual(label, "air-m4b-selftest") ||
		alEqual(label, "air-m5b-selftest") ||
		alEqual(label, "alien-fmt --check") ||
		alEqual(label, "alien-ir-verify --self-test") ||
		alEqual(label, "cli-flag-handling") ||
		alEqual(label, "air-m3-selftest") ||
		alEqual(label, "air-m4b-jit-selftest") ||
		alEqual(label, "air-m6-features") ||
		alEqual(label, "alien-s-selftest") ||
		alEqual(label, "alien-s-num-selftest") ||
		alEqual(label, "sync-doc-links --check") ||
		alEqual(label, "stage0_vm --self-test") ||
		alEqual(label, "alien-opt --self-test") ||
		alEqual(label, "alien-render --self-test") ||
		alEqual(label, "alien-verify --self-test") ||
		alEqual(label, "run_sanitizers_test") ||
		alEqual(label, "fuzz_opt_parity (bounded)") ||
		alEqual(label, "p12-typefacts") ||
		alEqual(label, "example: remote_jit_tcp.aln") ||
		alEqual(label, "example: macros_demo.aln") ||
		alEqual(label, "example: tcp_actors.aln"))
}

// Partition indexed wave items into heavy-first LPT dispatch order while keeping original 0-based indices for deterministic replay.
// local
func xrtPrioritizeItems(items []XrtIdxJob, heavy []XrtIdxJob, light []XrtIdxJob) []XrtIdxJob {
	if (items == nil) {
		return append(reverse(heavy), reverse(light))
	} else {
		it := alHead(items)
		lbl := alAt(alAt(it, 1), 1)
		if alTruthy(xrtHeavyJobP(lbl)) {
			return xrtPrioritizeItems(alTail(items), alCons(it, heavy), light)
		} else {
			return xrtPrioritizeItems(alTail(items), heavy, alCons(it, light))
		}
	}
}

// Execute a wave of jobs using the monitored OS-thread actor pool with LPT dispatch and deterministic submission-order replay.
// !caps: (!io !fs !exec !actors !try)
func xrtRunWaveActors(st XrtState, maxJobs any, jobs []XrtJob) XrtState {
	if (jobs == nil) {
		return st
	} else {
		mj := xrtClampWaveJobs(maxJobs)
		total, items := xrtIndexJobs(jobs, 0, nil)
		dispatchItems := xrtPrioritizeItems(items, nil, nil)
		nw := func() any { if (mj < total) { return mj }; return total }()
		pids := xrtSpawnWorkers(self(), nw, nil)
		live0 := xrtInitLive(pids, map[any]any{})
		rem, pend, active := xrtDispatchInit(pids, dispatchItems, 0, map[any]any{})
		resMap, liveRem := xrtWaveCoordLoop(rem, pend, map[any]any{}, active, live0)
		_drain := xrtDrainDowns(liveRem)
		return xrtRecordActorResults(st, jobs, 0, resMap)
	}
}

// Execute a wave of jobs with bounded concurrency (delegating pure-cmd waves to sh/run-parallel).
// !caps: (!io !fs !exec !actors !try)
func xrtRunWave(st XrtState, maxJobs any, jobs []XrtJob) XrtState {
	if (jobs == nil) {
		return st
	} else if alTruthy(xrtAllCmdJobsP(jobs)) {
		mj := xrtCap16(func() any { if numberp(maxJobs) { return maxJobs }; return 1 }())
		specs := xrtJobsToShSpecs(jobs, nil)
		results := sh.runParallel(mj, specs)
		return xrtRecordShResults(st, jobs, results)
	} else {
		return xrtRunWaveActors(st, maxJobs, jobs)
	}
}

// Collect xa_*.aln files from tool shard subdirectories under tools/ (excluding cli, scripts, bootstrap, ci).
// local
// !caps: !fs-ro
func xrtToolShardFilesLoop(repoRoot any, toolsAbs any, entries any, acc any) any {
	if (entries == nil) {
		return acc
	} else {
		e := alHead(entries)
		if (alEqual(e, ".") ||
			alEqual(e, "..") ||
			alTruthy(s.startsWith(e, ".")) ||
			alEqual(e, "cli") ||
			alEqual(e, "scripts") ||
			alEqual(e, "bootstrap") ||
			alEqual(e, "ci")) {
			return xrtToolShardFilesLoop(repoRoot, toolsAbs, alTail(entries), acc)
		} else {
			subAbs := sh.pathJoin(toolsAbs, e)
			if alTruthy(sh.dirP(subAbs)) {
				relDir := alCat("tools/", e)
				return xrtToolShardFilesLoop(
					repoRoot,
					toolsAbs,
					alTail(entries),
					append(acc, xrtListMatchingFiles(repoRoot, relDir, "xa_", ".aln", nil)),
				)
			} else {
				return xrtToolShardFilesLoop(repoRoot, toolsAbs, alTail(entries), acc)
			}
		}
	}
}

// Discover all xa_*.aln tool shard files across tools/<subdir>/ (excluding tools/cli/).
// local
// !caps: !fs-ro
func xrtToolShardFiles(repoRoot any) any {
	toolsAbs := sh.pathJoin(repoRoot, "tools")
	if (!alTruthy(sh.dirP(toolsAbs))) {
		return nil
	} else {
		return xrtToolShardFilesLoop(repoRoot, toolsAbs, s.sortStrings(sysReaddir(toolsAbs)), nil)
	}
}

// Collect all source files checked by alien-fmt --check (excluding the generated src/xa_compiler_all.aln). The
// stack pillar lib dirs and tool entrypoints listed here are already formatter-clean; lib/dw is not yet.
// !caps: !fs-ro
func xrtFmtCheckFiles(repoRoot any) any {
	srcFs := xrtListMatchingFiles(repoRoot, "src", "xa_", ".aln", "xa_compiler_all.aln")
	toolFs := xrtListMatchingFiles(repoRoot, "tools", "xa_", ".aln", nil)
	toolShardFs := xrtToolShardFiles(repoRoot)
	toolMainFs := []any{
		"tools/cli/xa_compiler_main.aln",
		"tools/mvc/alien_mvc.aln",
		"tools/ml/alien_serve.aln",
		"tools/os_lean_extract.aln",
	}
	libFs := xrtListMatchingFiles(repoRoot, "lib", "", ".aln", nil)
	mlFs := xrtListMatchingFiles(repoRoot, "lib/ml", "", ".aln", nil)
	pillarFs := append(
		xrtListMatchingFiles(repoRoot, "lib/db", "", ".aln", nil),
		xrtListMatchingFiles(repoRoot, "lib/mvc", "", ".aln", nil),
		xrtListMatchingFiles(repoRoot, "lib/web", "", ".aln", nil),
		xrtListMatchingFiles(repoRoot, "lib/browser", "", ".aln", nil),
		xrtListMatchingFiles(repoRoot, "lib/touch", "", ".aln", nil),
	)
	exFs := xrtListMatchingFiles(repoRoot, "examples", "", ".aln", nil)
	benchFs := expManifest.xrtFmtCheckBenchFiles()
	scriptFs := xrtListMatchingFiles(repoRoot, "tools/scripts", "", ".aln", nil)
	testFs := expManifest.xrtFmtCheckTestFiles()
	return append(
		srcFs,
		toolFs,
		toolShardFs,
		toolMainFs,
		libFs,
		mlFs,
		pillarFs,
		exFs,
		benchFs,
		scriptFs,
		testFs,
	)
}

// Turn pure library rows into ordinary runner command jobs, keeping submission order.
// local
func xrtLibCmdJobs(repo string, envPairs any, cwd any, specs []expManifest.Xrtlibjobspec, acc []XrtJob) []XrtJob {
	if (specs == nil) {
		return reverse(acc)
	} else {
		spec := alHead(specs)
		job := xrtCmdJob(
			alAt(spec, 0),
			"",
			xrtAlnScript(repo, alAt(spec, 1), alAt(spec, 2)),
			envPairs,
			cwd,
			nil,
		)
		return xrtLibCmdJobs(repo, envPairs, cwd, alTail(specs), alCons(job, acc))
	}
}

// Add the library compression gates after the regular test wave.
func xrtCompressionJobs(cfg any) any {
	repo := alGet(cfg, "repo")
	wd := func() any { if alTruthy(alGet(cfg, "need-cd")) { return repo }; return nil }()
	env := []any{alCons("PATH", alGet(cfg, "script-path"))}
	return xrtLibCmdJobs(repo, env, wd, expManifest.xrtCompressionManifest(), nil)
}

// Adds P10-MT1/P11-MT1 multi-target ML and P12-C3 wasm32 optimization checks.
func xrtMtMlJobs(cfg any) any {
	repo := alGet(cfg, "repo")
	wd := func() any { if alTruthy(alGet(cfg, "need-cd")) { return repo }; return nil }()
	env := []any{alCons("PATH", alGet(cfg, "script-path"))}
	return []any{
		xrtCmdJob(
			"p10-mt-apple-android-ml",
			"",
			xrtAlnScript(repo, "tests/multi_target/p10_mt_apple_android_ml_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"p11-mt-gpu-fp16-wasm",
			"",
			xrtAlnScript(repo, "tests/multi_target/p11_mt_gpu_fp16_wasm_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"p12-wasm32-opt-w2",
			"",
			xrtAlnScript(repo, "tests/multi_target/p12_wasm32_opt_w2_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"p2b-wasm-diet-speed",
			"",
			xrtAlnScript(repo, "tests/multi_target/p2b_wasm_diet_speed_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"p3-wasm-cfg-loop",
			"",
			xrtAlnScript(repo, "tests/multi_target/p3_wasm_cfg_loop_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"p4-wasm-quotes-dwarf",
			"",
			xrtAlnScript(repo, "tests/multi_target/p4_wasm_quotes_dwarf_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"p5-wasm-par-size",
			"",
			xrtAlnScript(repo, "tests/multi_target/p5_wasm_par_size_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"p6-wasm-exact-liveness-size",
			"",
			xrtAlnScript(repo, "tests/multi_target/p6_wasm_exact_liveness_size_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"p7-wasm-loadx-memlim",
			"",
			xrtAlnScript(repo, "tests/multi_target/p7_wasm_loadx_memlim_test.aln", nil),
			env,
			wd,
			120,
		),
		xrtCmdJob(
			"wasm32-rt-diet",
			"",
			xrtAlnScript(repo, "tests/multi_target/wasm32_rt_diet_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"wasm32-codegen-opt",
			"",
			xrtAlnScript(repo, "tests/multi_target/wasm32_codegen_opt_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"wasm32-simd-2x128",
			"",
			xrtAlnScript(repo, "tests/multi_target/wasm32_simd_2x128_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"native-elf-diet",
			"",
			xrtAlnScript(repo, "tests/multi_target/native_elf_diet_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"wasm32-serial-par-r6",
			"",
			xrtAlnScript(repo, "tests/multi_target/wasm32_serial_par_r6_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"r2-r3-crc32-adler32",
			"",
			xrtAlnScript(repo, "tests/multi_target/r2_r3_crc32_adler32_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"w13a-csp-targets",
			"",
			xrtAlnScript(repo, "tests/multi_target/w13a_csp_targets_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"a64-neon-autovec",
			"",
			xrtAlnScript(repo, "tests/multi_target/a64_neon_autovec_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"a64-scalar-codegen",
			"",
			xrtAlnScript(repo, "tests/multi_target/a64_scalar_codegen_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"a64-branch-mulovf-pairing",
			"",
			xrtAlnScript(repo, "tests/multi_target/a64_branch_mulovf_pairing_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"a64-wasm32-codegen-opt",
			"",
			xrtAlnScript(repo, "tests/multi_target/a64_wasm32_codegen_opt_test.aln", nil),
			env,
			wd,
			300,
		),
		xrtCmdJob(
			"r1-u8-vec-word-copy-fill",
			"",
			xrtAlnScript(repo, "tests/multi_target/r1_u8_vec_word_copy_fill_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"gc-los-nonmoving",
			"",
			xrtAlnScript(repo, "tests/multi_target/gc_los_nonmoving_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"rt-hamt-str-perf",
			"",
			xrtAlnScript(repo, "tests/multi_target/rt_hamt_str_perf_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"rt-gc-num-perf",
			"",
			xrtAlnScript(repo, "tests/multi_target/rt_gc_num_perf_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"rt-scan-strbuf-gc-fastpath",
			"",
			xrtAlnScript(repo, "tests/multi_target/rt_scan_strbuf_gc_fastpath_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"rt-gc-hamt-pvec-speed",
			"",
			xrtAlnScript(repo, "tests/multi_target/rt_gc_hamt_pvec_speed_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"r2-ext-bytes",
			"",
			xrtAlnScript(repo, "tests/multi_target/r2_ext_bytes_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"lib-bss-gc-cap",
			"",
			xrtAlnScript(repo, "tests/multi_target/lib_bss_gc_cap_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"p5-a64-leaf-export",
			"",
			xrtAlnScript(repo, "tests/multi_target/p5_a64_leaf_export_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"p7-leaf-export-parity",
			"",
			xrtAlnScript(repo, "tests/multi_target/p7_leaf_export_parity_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"leaf-cabi",
			"",
			xrtAlnScript(repo, "tests/multi_target/leaf_cabi_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"export-c-zerocopy-cstr",
			"",
			xrtAlnScript(repo, "tests/multi_target/export_c_zerocopy_cstr_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"export-c-mut-bytes",
			"",
			xrtAlnScript(repo, "tests/multi_target/export_c_mut_bytes_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"lib-thread-trim",
			"",
			xrtAlnScript(repo, "tests/multi_target/lib_thread_trim_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"a64-os-size-and-tramp",
			"",
			xrtAlnScript(repo, "tests/multi_target/a64_os_size_and_tramp_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"alien-s-freestanding-core",
			"",
			xrtAlnScript(repo, "tests/multi_target/alien_s_freestanding_core_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"alien-s-freestanding-e2e",
			"",
			xrtAlnScript(repo, "tests/multi_target/alien_s_freestanding_e2e_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"lib-cold-attach-syscall",
			"",
			xrtAlnScript(repo, "tests/multi_target/lib_cold_attach_syscall_test.aln", nil),
			env,
			wd,
			180,
		),
		xrtCmdJob(
			"lib-tc-r15-borrow",
			"",
			xrtAlnScript(repo, "tests/multi_target/lib_tc_r15_borrow_test.aln", nil),
			env,
			wd,
			180,
		),
	}
}

// Build Wave 1 DWARF debug-info and compiler-maturation jobs in deterministic order.
// local
func xrtWave1DwarfJobs(repo any, needCd any, envS any) any {
	return []any{
		xrtMkJob(
			alSym("temp-cmd"),
			"dwarf-debuginfo (-g)",
			"",
			[]any{repo, needCd, "dwarf", xrtAlnScript(repo, "tests/dwarf_debuginfo_test.aln", nil), envS},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p3-dwarf-a64-macho (-g)",
			"",
			[]any{
				repo,
				needCd,
				"p3dwarf",
				xrtAlnScript(repo, "tests/compiler/p3_dwarf_a64_macho_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p4-dwarf-locals-inlined (-g)",
			"",
			[]any{
				repo,
				needCd,
				"p4dwarf",
				xrtAlnScript(repo, "tests/compiler/p4_dwarf_locals_inlined_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p5-high-arity-leaf-inline",
			"",
			[]any{
				repo,
				needCd,
				"p5arity",
				xrtAlnScript(repo, "tests/compiler/p5_high_arity_leaf_inline_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p6-a64-x64-ovf-mv",
			"",
			[]any{
				repo,
				needCd,
				"p6ovfmv",
				xrtAlnScript(repo, "tests/compiler/p6_a64_x64_ovf_mv_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p5-dwarf-10target-structs (-g)",
			"",
			[]any{
				repo,
				needCd,
				"p5dwarf",
				xrtAlnScript(repo, "tests/compiler/p5_dwarf_10target_structs_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p6-dwarf-param-ffi-cfi (-g)",
			"",
			[]any{
				repo,
				needCd,
				"p6dwarf",
				xrtAlnScript(repo, "tests/compiler/p6_dwarf_param_ffi_cfi_test.aln", nil),
				envS,
			},
		),
	}
}

// Build Wave 1 core, actor, TLS, Alien-S, and AIR selftest jobs in deterministic order.
// local
func xrtWave1CoreJobs(repo any, needCd any, wd any, selfExe any, scriptPath any, envS any, envM5b any) any {
	return append(
		xrtWave1DwarfJobs(repo, needCd, envS),
		[]any{
			xrtCmdJob(
				"alien-runner summary-selftest",
				"",
				[]any{selfExe, "summary-selftest"},
				[]any{alCons("PATH", scriptPath), alCons("ALIEN_TEST_JOBS", nil)},
				wd,
				nil,
			),
			xrtMkJob(
				alSym("verify-selftest"),
				"run_verify --summary-selftest",
				"",
				[]any{repo, needCd, scriptPath},
			),
			xrtMkJob(alSym("dup-defs"), "no-duplicate-toplevel-defs", "", repo),
			xrtCmdJob(
				"cli-flag-handling",
				"",
				xrtAlnScript(repo, "tests/t2_cli_flags.aln", nil),
				envS,
				wd,
				nil,
			),
			xrtMkJob(
				alSym("tcp-check"),
				"tcp-wire-and-mailbox-cap",
				"",
				[]any{repo, needCd, scriptPath, "wire", "x86-64"},
			),
			xrtMkJob(
				alSym("tcp-check"),
				"tcp-wire-and-mailbox-cap (aarch64)",
				"",
				[]any{repo, needCd, scriptPath, "wire", "aarch64"},
			),
			xrtMkJob(
				alSym("tcp-check"),
				"tcp-handshake-negative-auth",
				"",
				[]any{repo, needCd, scriptPath, "auth", "x86-64"},
			),
			xrtMkJob(
				alSym("tcp-check"),
				"tcp-handshake-negative-auth (aarch64)",
				"",
				[]any{repo, needCd, scriptPath, "auth", "aarch64"},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"actor-oom-isolation",
				"",
				[]any{
					repo,
					needCd,
					"actoom",
					xrtAlnScript(repo, "tests/act2_oom_check.aln", nil),
					[]any{alCons("PATH", scriptPath), alCons("TARGET", "x86-64")},
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"actor-oom-isolation (aarch64)",
				"",
				[]any{
					repo,
					needCd,
					"actoom",
					xrtAlnScript(repo, "tests/act2_oom_check.aln", nil),
					[]any{alCons("PATH", scriptPath), alCons("TARGET", "aarch64")},
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"tls-layout-sandbox",
				"",
				[]any{repo, needCd, "tlschk", xrtAlnScript(repo, "tests/rt3_tls_check.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"alien-s-selftest",
				"",
				[]any{repo, needCd, "alien-s", xrtAlnScript(repo, "tests/run_alien_s_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"alien-s-s2-mmio-test",
				"",
				[]any{
					repo,
					needCd,
					"alien-s-mmio",
					xrtAlnScript(repo, "tests/run_alien_s_s2_mmio_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"alien-s-s2-atomics-test",
				"",
				[]any{
					repo,
					needCd,
					"alien-s-atomics",
					xrtAlnScript(repo, "tests/run_alien_s_s2_atomics_test.aln", nil),
					envS,
				},
			),
			xrtCmdJob(
				"alien-s-num-selftest",
				"",
				xrtAlnScript(
					repo,
					"tests/run_alien_s_num_selftest.aln",
					[]any{"--use-compiler", "build/alien-compiler"},
				),
				envS,
				wd,
				nil,
			),
			xrtCmdJob(
				"alien-s-lean-extract",
				"",
				xrtAlnScript(repo, "tests/run_alien_s_lean_extract_test.aln", nil),
				envS,
				wd,
				180,
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-selftest",
				"",
				[]any{repo, needCd, "air-st", xrtAlnScript(repo, "tests/run_air_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m1-selftest",
				"",
				[]any{repo, needCd, "air-m1", xrtAlnScript(repo, "tests/run_air_m1_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m2-selftest",
				"",
				[]any{repo, needCd, "air-m2", xrtAlnScript(repo, "tests/run_air_m2_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m3-selftest",
				"",
				[]any{repo, needCd, "air-m3", xrtAlnScript(repo, "tests/run_air_m3_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m4b-selftest",
				"",
				[]any{repo, needCd, "air-m4b", xrtAlnScript(repo, "tests/run_air_m4b_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m4b-jit-selftest",
				"",
				[]any{
					repo,
					needCd,
					"air-m4b-jit",
					xrtAlnScript(repo, "tests/run_air_m4b_jit_selftest.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m5a-selftest",
				"",
				[]any{repo, needCd, "air-m5a", xrtAlnScript(repo, "tests/run_air_m5a_selftest.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m5b-selftest",
				"",
				[]any{
					repo,
					needCd,
					"air-m5b",
					xrtAlnScript(repo, "tests/run_air_m5b_selftest.aln", nil),
					envM5b,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m6-features",
				"",
				[]any{repo, needCd, "air-m6f", xrtAlnScript(repo, "tests/air_m6_features_test.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"air-m6-selfhost",
				"",
				[]any{repo, needCd, "air-m6s", xrtAlnScript(repo, "tests/air_m6_selfhost.aln", nil), envS},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p10-autovec-v3",
				"",
				[]any{
					repo,
					needCd,
					"p10-autovec-v3",
					xrtAlnScript(repo, "tests/compiler/p10_autovec_v3_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p10-phi-clo-sroa",
				"",
				[]any{
					repo,
					needCd,
					"p10pcs",
					xrtAlnScript(repo, "tests/compiler/p10_phi_clo_sroa_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p11-ipa-ret-sroa",
				"",
				[]any{
					repo,
					needCd,
					"p11ipa",
					xrtAlnScript(repo, "tests/compiler/p11_ipa_ret_sroa_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p11-autovec-v4-wasm-simd",
				"",
				[]any{
					repo,
					needCd,
					"p11-autovec-v4",
					xrtAlnScript(repo, "tests/compiler/p11_autovec_v4_wasm_simd_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p11-ra-loop-opt",
				"",
				[]any{
					repo,
					needCd,
					"p11rlo",
					xrtAlnScript(repo, "tests/compiler/p11_ra_loop_opt_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p13-slp-divsqrt",
				"",
				[]any{
					repo,
					needCd,
					"p13sds",
					xrtAlnScript(repo, "tests/compiler/p13_slp_divsqrt_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"r16-f64vec-raw-entries",
				"",
				[]any{
					repo,
					needCd,
					"r16fre",
					xrtAlnScript(repo, "tests/compiler/r16_f64vec_raw_entries_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p13-simd-lane-emul",
				"",
				[]any{
					repo,
					needCd,
					"p13sle",
					xrtAlnScript(repo, "tests/compiler/p13_simd_lane_emul_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"x64-sib-vec",
				"",
				[]any{
					repo,
					needCd,
					"x64sibvec",
					xrtAlnScript(repo, "tests/compiler/x64_sib_vec_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"avx2-v4f64",
				"",
				[]any{
					repo,
					needCd,
					"avx2v4f64",
					xrtAlnScript(repo, "tests/compiler/avx2_v4f64_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13-x64-edge-table",
				"",
				[]any{
					repo,
					needCd,
					"w13edge",
					xrtAlnScript(repo, "tests/compiler/w13_x64_edge_table_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"avx2-wide-map",
				"",
				[]any{
					repo,
					needCd,
					"avx2wide",
					xrtAlnScript(repo, "tests/compiler/avx2_wide_map_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13a-a64-cold-call",
				"",
				[]any{
					repo,
					needCd,
					"w13acsp",
					xrtAlnScript(repo, "tests/compiler/w13a_a64_cold_call_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13c-wproof-airl",
				"",
				[]any{
					repo,
					needCd,
					"w13cwp",
					xrtAlnScript(repo, "tests/compiler/w13c_wproof_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13c-abi-entry",
				"",
				[]any{
					repo,
					needCd,
					"w13cae",
					xrtAlnScript(repo, "tests/compiler/w13c_abi_entry_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13d-sdot",
				"",
				[]any{
					repo,
					needCd,
					"w13dsdot",
					xrtAlnScript(repo, "tests/compiler/w13d_sdot_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13d-builtins",
				"",
				[]any{
					repo,
					needCd,
					"w13dbi",
					xrtAlnScript(repo, "tests/compiler/w13d_builtins_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13d-contract",
				"",
				[]any{
					repo,
					needCd,
					"w13dfpc",
					xrtAlnScript(repo, "tests/compiler/w13d_contract_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13d-fpre-verify",
				"",
				[]any{
					repo,
					needCd,
					"w13dfpre",
					xrtAlnScript(repo, "tests/compiler/w13d_fpre_verify_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p2-rt-shake",
				"",
				[]any{
					repo,
					needCd,
					"p2rtshake",
					xrtAlnScript(repo, "tests/compiler/p2_rt_shake_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p2b-compile-speed-quote",
				"",
				[]any{
					repo,
					needCd,
					"p2bcsq",
					xrtAlnScript(repo, "tests/compiler/p2b_compile_speed_quote_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p2b-native-diet",
				"",
				[]any{
					repo,
					needCd,
					"p2bdiet",
					xrtAlnScript(repo, "tests/compiler/p2b_native_diet_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p3-a64-static-quote",
				"",
				[]any{
					repo,
					needCd,
					"p3a64qs",
					xrtAlnScript(repo, "tests/compiler/p3_a64_static_quote_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13b-layout-sites",
				"",
				[]any{
					repo,
					needCd,
					"w13bsite",
					xrtAlnScript(repo, "tests/compiler/w13b_layout_sites_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"w13b-mv-f64-abi",
				"",
				[]any{
					repo,
					needCd,
					"w13bmv",
					xrtAlnScript(repo, "tests/multi_target/w13b_mv_f64_abi_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p12-typefacts",
				"",
				[]any{
					repo,
					needCd,
					"p12tf",
					xrtAlnScript(repo, "tests/compiler/p12_typefacts_debug_compat_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p12-scalar-fp-los",
				"",
				[]any{
					repo,
					needCd,
					"p12sfl",
					xrtAlnScript(repo, "tests/compiler/p12_scalar_fp_los_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p12-compile-speed-inliner",
				"",
				[]any{
					repo,
					needCd,
					"p12csi",
					xrtAlnScript(repo, "tests/compiler/p12_compile_speed_inliner_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"mt6-licm-remat",
				"",
				[]any{
					repo,
					needCd,
					"mt6lr",
					xrtAlnScript(repo, "tests/compiler/mt6_licm_remat_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p8-struct-inline",
				"",
				[]any{
					repo,
					needCd,
					"p8si",
					xrtAlnScript(repo, "tests/compiler/p8_struct_inline_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p9-sroa-inline",
				"",
				[]any{
					repo,
					needCd,
					"p9si",
					xrtAlnScript(repo, "tests/compiler/p9_sroa_inline_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"r16-fbip-if-join-airl",
				"",
				[]any{
					repo,
					needCd,
					"r16fbip",
					xrtAlnScript(repo, "tests/compiler/r16_fbip_if_join_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"t14-vecn-bce-airl",
				"",
				[]any{
					repo,
					needCd,
					"t14bce",
					xrtAlnScript(repo, "tests/compiler/t14_vecn_bce_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"t18c-fbip-join-airl",
				"",
				[]any{
					repo,
					needCd,
					"t18cfb",
					xrtAlnScript(repo, "tests/compiler/t18c_fbip_join_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"t21c-bce-airl",
				"",
				[]any{
					repo,
					needCd,
					"t21cbce",
					xrtAlnScript(repo, "tests/compiler/t21c_bce_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p8-loop-opt",
				"",
				[]any{
					repo,
					needCd,
					"p8lo",
					xrtAlnScript(repo, "tests/compiler/p8_loop_opt_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p9-loop-v2",
				"",
				[]any{
					repo,
					needCd,
					"p9lv2",
					xrtAlnScript(repo, "tests/compiler/p9_loop_v2_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"r16-bce-window-airl",
				"",
				[]any{
					repo,
					needCd,
					"r16bw",
					xrtAlnScript(repo, "tests/compiler/r16_bce_window_airl_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"u8-vec-blit-2d",
				"",
				[]any{
					repo,
					needCd,
					"u8blit2d",
					xrtAlnScript(repo, "tests/compiler/u8_vec_blit_2d_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"bytes-find-html-special",
				"",
				[]any{
					repo,
					needCd,
					"htmlspc",
					xrtAlnScript(repo, "tests/compiler/bytes_find_html_special_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p3-par-o2-a64-xao",
				"",
				[]any{
					repo,
					needCd,
					"p3t4",
					xrtAlnScript(repo, "tests/compiler/p3_par_o2_a64_xao_test.aln", nil),
					envS,
				},
			),
			xrtMkJob(
				alSym("temp-cmd"),
				"p4-modcache-macho",
				"",
				[]any{
					repo,
					needCd,
					"p4t3",
					xrtAlnScript(repo, "tests/compiler/p4_modcache_macho_test.aln", nil),
					envS,
				},
			),
		},
	)
}

// Build Wave 1 tail compiler hardening and microarchitecture verification jobs in deterministic order.
// local
func xrtWave1CoreTailJobs(repo any, needCd any, envS any) any {
	return []any{
		xrtMkJob(
			alSym("temp-cmd"),
			"p5-diag-macro-link",
			"",
			[]any{
				repo,
				needCd,
				"p5t4",
				xrtAlnScript(repo, "tests/compiler/p5_diag_macro_link_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p6-warn-zero-waiver-xao-dbg",
			"",
			[]any{
				repo,
				needCd,
				"p6t4",
				xrtAlnScript(repo, "tests/compiler/p6_warn_zero_waiver_xao_dbg_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p7-alien-link-dbg-parity",
			"",
			[]any{
				repo,
				needCd,
				"p7t3",
				xrtAlnScript(repo, "tests/multi_target/p7_alien_link_dbg_parity_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p7-headroom-warn-unreach",
			"",
			[]any{
				repo,
				needCd,
				"p7t4",
				xrtAlnScript(repo, "tests/compiler/p7_headroom_warn_unreach_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"m8-opt-diff-fuzz",
			"",
			[]any{
				repo,
				needCd,
				"m8t2",
				xrtAlnScript(repo, "tests/compiler/m8_opt_diff_fuzz_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"m8-irv-parity-wasm",
			"",
			[]any{
				repo,
				needCd,
				"m8t1",
				xrtAlnScript(repo, "tests/compiler/m8_irv_parity_wasm_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"m8-xao-wasm-stack-warn",
			"",
			[]any{
				repo,
				needCd,
				"m8t3",
				xrtAlnScript(repo, "tests/multi_target/m8_xao_wasm_stack_warn_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"cache-conc-elf-parity",
			"",
			[]any{
				repo,
				needCd,
				"ccelf",
				xrtAlnScript(repo, "tests/multi_target/cache_concurrency_elf_parity_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p9-a64-lib-simd-ffi",
			"",
			[]any{
				repo,
				needCd,
				"p9a64lib",
				xrtAlnScript(repo, "tests/multi_target/p9_a64_lib_simd_ffi_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"p9-wasm-frame-f64-acr-obj",
			"",
			[]any{
				repo,
				needCd,
				"p9t1",
				xrtAlnScript(repo, "tests/multi_target/p9_wasm_frame_f64_acr_obj_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"m8-simd-copy-bce-a64",
			"",
			[]any{
				repo,
				needCd,
				"m8t4",
				xrtAlnScript(repo, "tests/compiler/m8_simd_copy_bce_a64_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-licm-loopsroa-soundness",
			"",
			[]any{
				repo,
				needCd,
				"o2licmsroa",
				xrtAlnScript(repo, "tests/multi_target/o2_licm_loopsroa_soundness_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-gvn-shl3-gcd-opt",
			"",
			[]any{
				repo,
				needCd,
				"o2gvnshl3",
				xrtAlnScript(repo, "tests/multi_target/o2_gvn_shl3_gcd_opt_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-air-midlevel-opt",
			"",
			[]any{
				repo,
				needCd,
				"o2airmid",
				xrtAlnScript(repo, "tests/multi_target/o2_air_midlevel_opt_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-air-rel-bce-uiv",
			"",
			[]any{
				repo,
				needCd,
				"o2airrelbce",
				xrtAlnScript(repo, "tests/multi_target/o2_air_rel_bce_uiv_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-raw-i64vec-unbox",
			"",
			[]any{
				repo,
				needCd,
				"o2rawi64u",
				xrtAlnScript(repo, "tests/multi_target/o2_raw_i64vec_unbox_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-multi-latch-iv-bce",
			"",
			[]any{
				repo,
				needCd,
				"o2mlivbce",
				xrtAlnScript(repo, "tests/multi_target/o2_multi_latch_iv_bce_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"x64-uarch-codegen",
			"",
			[]any{
				repo,
				needCd,
				"x64uarch",
				xrtAlnScript(repo, "tests/multi_target/x64_uarch_codegen_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"zero-gap-codegen",
			"",
			[]any{
				repo,
				needCd,
				"zerogapcg",
				xrtAlnScript(repo, "tests/multi_target/zero_gap_codegen_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"x64-avx2-u64-loop-vec",
			"",
			[]any{
				repo,
				needCd,
				"x64avx2u64",
				xrtAlnScript(repo, "tests/multi_target/x64_avx2_u64_loop_vec_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-loop-vec-fma-mv",
			"",
			[]any{
				repo,
				needCd,
				"o2lvfmamv",
				xrtAlnScript(repo, "tests/multi_target/o2_loop_vec_fma_mv_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o2-a64-w256-u64peel-r1w",
			"",
			[]any{
				repo,
				needCd,
				"o2w256u64r1",
				xrtAlnScript(repo, "tests/multi_target/o2_a64_w256_u64peel_r1w_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"r434-frontend-soundness-hygiene",
			"",
			[]any{
				repo,
				needCd,
				"r434fe",
				xrtAlnScript(repo, "tests/compiler/r434_frontend_soundness_hygiene_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o0-target-gating",
			"",
			[]any{
				repo,
				needCd,
				"o0tgt",
				xrtAlnScript(repo, "tests/compiler/o0_target_gating_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"o1-mv-leaf-abi-r4",
			"",
			[]any{
				repo,
				needCd,
				"o1mvleaf",
				xrtAlnScript(repo, "tests/multi_target/o1_mv_leaf_and_abi_r4_test.aln", nil),
				envS,
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"ra-coalesce-loop-spills",
			"",
			[]any{
				repo,
				needCd,
				"racoal",
				xrtAlnScript(repo, "tests/multi_target/ra_coalesce_loop_spills_test.aln", nil),
				envS,
			},
		),
	}
}

// Build Wave 1 tool self-test, stage0, sanitizer, bounded fuzz, formatting, hygiene, and doc-link check jobs in
// deterministic order; alien-ir-verify gets an explicit worker count so it does not oversubscribe the wave.
// local
func xrtWave1ToolJobs(cfg any, repo any, needCd any, wd any, augPath any, scriptPath any, envS any, irvLog any, fmtFiles any) any {
	return []any{
		xrtCmdJob("alien-run --self-test", "", []any{"build/alien-run", "--self-test"}, envS, wd, nil),
		xrtCmdJob(
			"alien-air-eval --self-test",
			"",
			[]any{"build/alien-air-eval", "--self-test"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"tooling-harness-check",
			"",
			xrtAlnScript(repo, "tests/tooling_harness_check.aln", nil),
			envS,
			wd,
			nil,
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"node-auth-negative",
			"",
			[]any{
				repo,
				needCd,
				"nodeauth",
				xrtShScript("tests/node_auth_check.sh", nil),
				[]any{alCons("PATH", scriptPath), alCons("TARGET", "x86-64")},
			},
		),
		xrtMkJob(
			alSym("temp-cmd"),
			"node-auth-negative (aarch64)",
			"",
			[]any{
				repo,
				needCd,
				"nodeauth",
				xrtShScript("tests/node_auth_check.sh", nil),
				[]any{alCons("PATH", scriptPath), alCons("TARGET", "aarch64")},
			},
		),
		xrtMkJob(
			alSym("assemble-atomicity"),
			"assemble-atomicity",
			"",
			[]any{repo, alGet(cfg, "make"), augPath},
		),
		xrtMkJob(alSym("stage0-map"), "stage0-map-vs-vm", "", repo),
		xrtMkJob(
			alSym("stage0-vm"),
			"stage0_vm --self-test",
			"",
			[]any{repo, alGet(cfg, "cc"), augPath},
		),
		xrtCmdJob("alien-opt --self-test", "", []any{"build/alien-opt", "--self-test"}, envS, wd, nil),
		xrtCmdJob(
			"alien-render --self-test",
			"",
			[]any{"build/alien-render", "--self-test"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"alien --reader-self-test",
			"",
			[]any{"build/alien", "--reader-self-test"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"alien-ir-verify --self-test",
			irvLog,
			[]any{"build/alien-ir-verify", "--self-test", "--jobs", "4"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"loop-bce-eq-ct-o2 (x64)",
			"",
			[]any{
				"build/alien-ir-verify",
				"--compiler",
				"build/alien-compiler",
				"--file",
				"tests/regress/loop_bce_eq_ct_o2.aln",
				"--ct-check",
				"ct-load-fold:0s",
				"--ct-check",
				"ct-load-fold-ne:0s",
				"--ct-check",
				"ct-load-fold-swap:0s",
			},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"loop-bce-eq-ct-o2 (a64)",
			"",
			[]any{
				"build/alien-ir-verify",
				"--arch",
				"aarch64",
				"--compiler",
				"build/alien-compiler",
				"--file",
				"tests/regress/loop_bce_eq_ct_o2.aln",
				"--ct-check",
				"ct-load-fold:0s",
				"--ct-check",
				"ct-load-fold-ne:0s",
				"--ct-check",
				"ct-load-fold-swap:0s",
			},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"alien-verify --self-test",
			"",
			[]any{"build/alien-verify", "--self-test"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob("alien-fmt --self-test", "", []any{"build/alien-fmt", "--self-test"}, envS, wd, nil),
		xrtMkJob(alSym("fmt-check"), "alien-fmt --check", "", []any{fmtFiles, envS, wd}),
		xrtCmdJob(
			"run_sanitizers_test",
			"",
			xrtAlnScript(repo, "tests/run_sanitizers_test.aln", nil),
			envS,
			wd,
			600,
		),
		xrtCmdJob(
			"fuzz_opt_parity (bounded)",
			"",
			xrtAlnScript(repo, "tests/fuzz_opt_parity.aln", []any{"--per-area", "2", "--batch", "2"}),
			envS,
			wd,
			300,
		),
		xrtCmdJob(
			"check-test-hygiene",
			"",
			xrtAlnScript(repo, "tools/scripts/check-test-hygiene.aln", nil),
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"render_iteration_gif --check",
			"",
			xrtAlnScript(repo, "bench/touch/render_iteration_gif.aln", []any{"--check"}),
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"sync-doc-links --check",
			"",
			xrtAlnScript(repo, "tools/scripts/sync-doc-links.aln", []any{"--check"}),
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"update-bench-docs --check",
			"",
			xrtAlnScript(repo, "tools/scripts/update-bench-docs.aln", []any{"--check"}),
			envS,
			wd,
			nil,
		),
	}
}

// Build the complete Wave 1 fast-check job list with exact parity plus Wave 1/2 scripting suites.
// !caps: !fs-ro
func xrtWave1Jobs(cfg any, irvLog any) any {
	repo := alGet(cfg, "repo")
	needCd := alGet(cfg, "need-cd")
	wd := func() any { if alTruthy(needCd) { return repo }; return nil }()
	selfExe := alGet(cfg, "self-exe")
	augPath := alGet(cfg, "aug-path")
	scriptPath := alGet(cfg, "script-path")
	envS := []any{alCons("PATH", scriptPath)}
	envM5b := []any{alCons("PATH", scriptPath), alCons("FULL_A64_COMPILER", alGet(cfg, "full-a64"))}
	fmtFiles := xrtFmtCheckFiles(repo)
	return append(
		xrtWave1CoreJobs(repo, needCd, wd, selfExe, scriptPath, envS, envM5b),
		append(
			xrtWave1CoreTailJobs(repo, needCd, envS),
			append(
				xrtLibCmdJobs(repo, envS, wd, expManifest.xrtWave1LibJobs(), nil),
				xrtWave1ToolJobs(cfg, repo, needCd, wd, augPath, scriptPath, envS, irvLog, fmtFiles),
			),
		),
	)
}

// Build the Wave 2 heavy suite job list (alien-test, alien-lean, alien-fuzz) with per-suite sub-job counts and a fresh cookie.
// !caps: !fs-ro
func xrtWave2Jobs(cfg any, testConfig any, testJobs any, leanJobs any, fuzzJobs any, leanLog any) any {
	repo := alGet(cfg, "repo")
	wd := func() any { if alTruthy(alGet(cfg, "need-cd")) { return repo }; return nil }()
	scriptPath := alGet(cfg, "script-path")
	tjStr := alStr(xrtCap64(testJobs))
	ljStr := alStr(xrtCap16(leanJobs))
	fjStr := alStr(xrtCap16(fuzzJobs))
	envS := []any{alCons("PATH", scriptPath)}
	envTest := []any{
		alCons("PATH", scriptPath),
		alCons("XDG_CONFIG_HOME", testConfig),
		alCons("ALIEN_XAO_KEY_FILE", ""),
		alCons("ALIEN_NODE_COOKIE", sh.randHex(24)),
	}
	return []any{
		xrtCmdJob(
			"alien-test",
			"",
			[]any{
				"build/alien-test",
				"--jobs",
				tjStr,
				"--dir",
				"src",
				"--compiler",
				"build/alien-compiler",
				"--eval",
				"build/alien-eval",
				"--linker",
				"build/alien-link",
				"--cli",
				"build/alien",
			},
			envTest,
			wd,
			nil,
		),
		xrtCmdJob(
			"alien-lean --self-test",
			leanLog,
			[]any{"build/alien-lean", "--self-test", "--jobs", ljStr},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"alien-fuzz --self-test --ir-verify",
			"",
			[]any{"build/alien-fuzz", "--self-test", "--ir-verify", "--jobs", fjStr},
			envS,
			wd,
			nil,
		),
	}
}

// Select native Mach-O tests only on the host for which the compiler and tools are built as Mach-O.
// local
// !caps: !exec
func xrtDarwinArm64P() bool {
	r := sysExec([]any{"/usr/bin/uname", "-sm"}, "")
	return ((alHead(r) == 0) && alEqual(alHead(alTail(r)), "Darwin arm64\n"))
}

// Run the native phases, the host-independent tool self-tests, and source hygiene instead of executing Linux ELF
// test drivers; the lean and ir-verify logs feed the same verified log reuse as the Linux suite.
// local
// !caps: (!io !fs !exec !try)
func xrtDarwinTestBody(st XrtState, cfg any, leanLog string, irvLog string) XrtState {
	repo := alGet(cfg, "repo")
	wd := func() any { if alTruthy(alGet(cfg, "need-cd")) { return repo }; return nil }()
	envp := []any{alCons("PATH", alGet(cfg, "script-path"))}
	return xrtRunSerialList(
		st,
		[]any{
			xrtCmdJob("alien-test (native Mach-O phases)", "", []any{"build/alien-test"}, envp, wd, nil),
			xrtCmdJob(
				"alien-ir-verify --self-test",
				irvLog,
				[]any{"build/alien-ir-verify", "--self-test", "--jobs", "4"},
				envp,
				wd,
				nil,
			),
			xrtCmdJob(
				"alien-verify --self-test",
				"",
				[]any{"build/alien-verify", "--self-test"},
				envp,
				wd,
				nil,
			),
			xrtCmdJob(
				"alien-lean --self-test",
				leanLog,
				[]any{"build/alien-lean", "--self-test", "--jobs", "4"},
				envp,
				wd,
				nil,
			),
			xrtCmdJob(
				"check-test-hygiene",
				"",
				xrtAlnScript(repo, "tools/scripts/check-test-hygiene.aln", nil),
				envp,
				wd,
				nil,
			),
			xrtMkJob(alSym("fmt-check"), "alien-fmt --check", "", []any{xrtFmtCheckFiles(repo), envp, wd}),
			xrtCmdJob(
				"sync-doc-links --check",
				"",
				xrtAlnScript(repo, "tools/scripts/sync-doc-links.aln", []any{"--check"}),
				envp,
				wd,
				nil,
			),
			xrtCmdJob(
				"update-bench-docs --check",
				"",
				xrtAlnScript(repo, "tools/scripts/update-bench-docs.aln", []any{"--check"}),
				envp,
				wd,
				nil,
			),
		},
	)
}

// Run Wave 1 and Wave 2 test suites with CPU partitioning (3-way Wave 2 concurrency when jobs >= 6), returning updated runner state.
// !caps: (!io !fs !exec !actors !try)
func xrtDoLinuxTestBody(st any, cfg any, jobs any, leanLog any, irvLog any) any {
	testConfig := sh.mktempDir("alien-tcfg")
	if (testConfig == nil) {
		return xrtRecordStep(st, "test-config", "failed to create temp XDG_CONFIG_HOME dir\n", 1, "", "")
	} else {
		w1 := append(xrtWave1Jobs(cfg, irvLog), append(xrtCompressionJobs(cfg), xrtMtMlJobs(cfg)))
		st1 := func() any { if (jobs > 1) { return xrtRunWave(st, jobs, w1) }; return xrtRunSerialList(st, w1) }()
		st2 := func() any {
			if (jobs >= 6) {
				q := alDiv(jobs, 4)
				lj := func() any { if (q < 2) { return 2 }; return q }()
				fj := lj
				r := (jobs - (lj + fj))
				tj := func() any { if (r < 2) { return 2 }; return r }()
				return xrtRunWave(st1, 3, xrtWave2Jobs(cfg, testConfig, tj, lj, fj, leanLog))
			} else if (jobs >= 4) {
				sj := alDiv(jobs, 2)
				return xrtRunWave(st1, 2, xrtWave2Jobs(cfg, testConfig, sj, sj, sj, leanLog))
			} else if (jobs >= 2) {
				return xrtRunWave(st1, 1, xrtWave2Jobs(cfg, testConfig, jobs, jobs, jobs, leanLog))
			} else {
				return xrtRunSerialList(st1, xrtWave2Jobs(cfg, testConfig, 1, 1, 1, leanLog))
			}
		}()
		sh.rmRf(testConfig)
		return st2
	}
}

// Ordered list of evicted compiler selftest modules matching Makefile COMPILER_SELFTEST_MODULES.
// local
func xrtCompilerSelftestModules() any {
	return []any{
		"tests/compiler/selftest/xa_air_selftest.aln",
		"tests/compiler/selftest/xa_air_opt_selftest_a.aln",
		"tests/compiler/selftest/xa_air_opt_selftest_b.aln",
		"tests/compiler/selftest/xa_air_opt_selftest_c.aln",
		"tests/compiler/selftest/xa_air_opt_selftest_d.aln",
		"tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
		"tests/compiler/selftest/xa_be_x64_selftest_a.aln",
		"tests/compiler/selftest/xa_be_x64_selftest_b.aln",
		"tests/compiler/selftest/xa_be_a64_selftest_a.aln",
		"tests/compiler/selftest/xa_be_a64_selftest_b.aln",
		"tests/compiler/selftest/xa_be_wasm_selftest.aln",
		"tests/compiler/selftest/xa_be_misc_selftest.aln",
		"tests/compiler/selftest/xa_be_leaf_fixtures.aln",
		"tests/compiler/selftest/xa_be_leaf_tests.aln",
		"tests/compiler/selftest/xa_be_leaf_tests_b.aln",
		"tests/compiler/selftest/xa_be_leaf_tests_c.aln",
		"tests/compiler/selftest/xa_acr_selftest.aln",
	}
}

// Concatenate `files` relative to `repo` with newline separators into one string.
// local
// !caps: !fs-ro
func xrtConcatFilesLoop(repo any, files any, acc any) any {
	if (files == nil) {
		joined := stringJoin(reverse(acc), "\n")
		n := alLen(joined)
		if ((n > 0) && (alAt(joined, alWrap((n - 1))) == 10)) {
			return joined
		} else {
			return alCat(joined, "\n")
		}
	} else {
		return xrtConcatFilesLoop(repo, alTail(files), alCons(readFile(sh.pathJoin(repo, alHead(files))), acc))
	}
}

// Return the mtime (seconds) of `path` via sys-stat, or -1 if absent/unreadable.
// local
// !caps: (!fs-ro !try)
func xrtPathMtime(path any) any {
	r := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	st := func() any { if alEq(alAt(r, 0), alSym("ok")) { return alAt(r, 1) }; return nil }()
	if (st == nil) {
		return -1
	} else {
		return nth(1, st)
	}
}

// True when every repo-relative path in `inputs` exists and has mtime strictly older than `bin-mt`.
// local
// !caps: (!fs-ro !try)
func xrtInputsOlderP(repo any, inputs any, binMt any) any {
	if (inputs == nil) {
		return true
	} else {
		mt := xrtPathMtime(sh.pathJoin(repo, alHead(inputs)))
		if ((mt < 0) || (mt >= binMt)) {
			return nil
		} else {
			return xrtInputsOlderP(repo, alTail(inputs), binMt)
		}
	}
}

// True when `st-bin` exists, is executable, and is strictly newer than the compiler and all selftest sources.
// local
// !caps: (!fs-ro !try)
func xrtSelftestFreshP(repo any, stBin any) any {
	if (!(alTruthy(sh.fileP(stBin)) && alTruthy(sh.execP(stBin)))) {
		return nil
	} else {
		binMt := xrtPathMtime(stBin)
		inputs := alCons("build/alien-compiler", alCons("src/xa_compiler_all.aln", xrtCompilerSelftestModules()))
		return alAnd((binMt > 0), func() any { return xrtInputsOlderP(repo, inputs, binMt) })
	}
}

// Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory).
// local
// !caps: (!fs !try)
func xrtRenameExact(src any, dst any) any {
	r := xaTry(
		func() any {
			return sysRename(src, dst)
		},
	)
	return alAnd(alEq(alAt(r, 0), alSym("ok")), func() any { return alAt(r, 1) })
}

// Ensure build/alien-compiler-selftest exists and is fresh before compiler selftest waves (atomic Make-free build).
// local
// !caps: (!io !fs !exec !try)
func xrtEnsureSelftestCompiler(st any, cfg any) any {
	repo := alGet(cfg, "repo")
	stBin := sh.pathJoin(repo, "build/alien-compiler-selftest")
	if alTruthy(xrtSelftestFreshP(repo, stBin)) {
		return st
	} else {
		bdir := sh.pathJoin(repo, "build")
		allSrc := sh.pathJoin(repo, "build/xa_compiler_selftest_all.aln")
		tmpSrc := sh.mktempFile(bdir, ".st_all")
		tmpBin := sh.mktempFile(bdir, ".st_bin")
		comp := sh.pathJoin(repo, "build/alien-compiler")
		files := alCons("src/xa_compiler_all.aln", xrtCompilerSelftestModules())
		if ((tmpSrc == nil) || (tmpBin == nil)) {
			if (!(tmpSrc == nil)) {
				sh.rmRf(tmpSrc)
			}
			if (!(tmpBin == nil)) {
				sh.rmRf(tmpBin)
			}
			return xrtRecordStep(
				st,
				"build alien-compiler-selftest",
				alCat("failed to create temp files under ", bdir),
				1,
				"",
				"",
			)
		} else {
			_ = writeFile(tmpSrc, xrtConcatFilesLoop(repo, files, nil))
			res := xrtExecInRepo(
				repo,
				alGet(cfg, "need-cd"),
				[]any{alCons("PATH", alGet(cfg, "script-path"))},
				[]any{
					comp,
					"--call",
					"xa-compile-air-m4b-elf-packed",
					"--aln-file-arg",
					tmpSrc,
					"--out-elf",
					tmpBin,
				},
			)
			if (!(alAt(res, 0) == 0)) {
				sh.rmRf(tmpSrc)
				sh.rmRf(tmpBin)
				return xrtRecordStep(
					st,
					"build alien-compiler-selftest",
					alCat("failed to build ", stBin, "\n", alAt(res, 1), alAt(res, 2)),
					alAt(res, 0),
					"",
					"",
				)
			} else {
				cm := sh.execCmd([]any{"chmod", "0755", tmpBin}, "")
				okCm := (alAt(cm, 0) == 0)
				okS := func() any { if alTruthy(okCm) { return xrtRenameExact(tmpSrc, allSrc) }; return nil }()
				okB := func() any { if alTruthy(okS) { return xrtRenameExact(tmpBin, stBin) }; return nil }()
				if alTruthy(okB) {
					return st
				} else {
					sh.rmRf(tmpSrc)
					sh.rmRf(tmpBin)
					return xrtRecordStep(
						st,
						"build alien-compiler-selftest",
						alCat("failed to install ", stBin, " (exact rename refused or chmod failed)\n", alAt(cm, 1), alAt(cm, 2)),
						1,
						"",
						"",
					)
				}
			}
		}
	}
}

// Use the native phase dispatcher on Darwin and retain the full Linux suite elsewhere.
// !caps: (!io !fs !exec !actors !try)
func xrtDoTestBody(st any, cfg any, jobs any, leanLog any, irvLog any) any {
	st0 := func() any { if alTruthy(xrtDarwinArm64P()) { return st }; return xrtEnsureSelftestCompiler(st, cfg) }()
	if alTruthy(xrtDarwinArm64P()) {
		return xrtDarwinTestBody(st0, cfg, leanLog, irvLog)
	} else {
		return xrtDoLinuxTestBody(st0, cfg, jobs, leanLog, irvLog)
	}
}

// Build and execute the six showcase jobs inside a caller-owned private run directory, parallelizing when jobs > 1.
// !caps: (!io !fs !exec !actors !try)
func xrtRunExamplesWork(st any, cfg any, work any, jobs any) any {
	repo := alGet(cfg, "repo")
	needCd := alGet(cfg, "need-cd")
	wd := func() any { if alTruthy(needCd) { return repo }; return nil }()
	scriptPath := alGet(cfg, "script-path")
	envS := []any{alCons("PATH", scriptPath)}
	exJobs := []any{
		xrtCmdJob(
			"example: hello_pure.aln",
			"",
			[]any{"build/alien", "--strict-types", "--file", "examples/hello_pure.aln", "--run", "demo"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"example: macros_demo.aln",
			"",
			[]any{"build/alien", "--lib-dir", "lib", "--file", "examples/macros_demo.aln", "--run", "demo"},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"example: traits_demo.aln",
			"",
			[]any{
				"build/alien",
				"--strict-types",
				"--caps",
				"none",
				"--file",
				"examples/traits_demo.aln",
				"--run",
				"main",
			},
			envS,
			wd,
			nil,
		),
		xrtCmdJob(
			"example: multicore_actors.aln",
			"",
			[]any{
				"build/alien",
				"--strict-types",
				"--file",
				"examples/multicore_actors.aln",
				"--run",
				"demo",
			},
			envS,
			wd,
			nil,
		),
		xrtMkJob(
			alSym("ex-remote-jit"),
			"example: remote_jit_tcp.aln",
			"",
			[]any{repo, needCd, scriptPath, work},
		),
		xrtMkJob(
			alSym("ex-tcp-actors"),
			"example: tcp_actors.aln",
			"",
			[]any{repo, needCd, scriptPath, work},
		),
	}
	if (jobs > 1) {
		return xrtRunWave(st, jobs, exJobs)
	} else {
		return xrtRunSerialList(st, exJobs)
	}
}

// Clean example binaries on both passing and failing steps, keeping concurrent runs independent.
// !caps: (!io !fs !exec !actors !try)
func xrtDoExamplesBody(st any, cfg any, jobs any) any {
	work := sh.mktempDir("alien-examples")
	if (work == nil) {
		return xrtRecordStep(st, "examples workspace", "failed to create temp dir", 1, "", "")
	} else {
		out := xrtRunExamplesWork(st, cfg, work, jobs)
		if alTruthy(sh.rmRf(work)) {
			return out
		} else {
			return xrtRecordStep(out, "examples workspace", alCat("could not clean ", work), 1, "", "")
		}
	}
}

// Validate that a string is a decimal number matching ^[0-9]+(\.[0-9]+)?$.
func xrtDecNumStrP(txt any) any {
	dot := s.indexOf(txt, ".")
	if (dot < 0) {
		return s.digitsP(txt)
	} else {
		return alAnd(
			s.digitsP(alSub(txt, 0, dot)),
			func() any {
				return s.digitsP(alSub(txt, alWrap((dot + 1)), alLen(txt)))
			},
		)
	}
}

// Match anchored `^SELF-TEST ALL PASSED in [0-9]+(\.[0-9]+)? ms$` in an alien-lean log.
func xrtLeanAllPassedLineP(ln any) any {
	pfx := "SELF-TEST ALL PASSED in "
	sfx := " ms"
	return alAnd(
		s.startsWith(ln, pfx),
		func() any {
			return alAnd(
				s.endsWith(ln, sfx),
				func() any {
					return func() any {
						start := alLen(pfx)
						end := alWrap((alLen(ln) - alLen(sfx)))
						return alAnd((end > start), func() any { return xrtDecNumStrP(alSub(ln, start, end)) })
					}()
				},
			)
		},
	)
}

// Scan lines to check whether any line satisfies xrt-lean-all-passed-line-p.
func xrtAnyLeanAllPassedP(lines any) any {
	if (lines == nil) {
		return nil
	} else if alTruthy(xrtLeanAllPassedLineP(alHead(lines))) {
		return true
	} else {
		return xrtAnyLeanAllPassedP(alTail(lines))
	}
}

// Verify that a saved alien-lean log represents a complete, skip-free, passing run eligible for reuse in `all`.
// !caps: (!fs-ro !try)
func xrtLeanLogReusableP(logPath any) any {
	rcPath := alCat(logPath, ".rc")
	if (!(alTruthy(xrtPlainRegFileP(logPath)) && alTruthy(xrtPlainRegFileP(rcPath)))) {
		return nil
	} else {
		rcRaw := sh.readFileOr(rcPath, nil)
		if ((rcRaw == nil) || (!(alEqual(s.trim(rcRaw), "0")))) {
			return nil
		} else {
			body := sh.readFileOr(logPath, nil)
			return alAnd(
				stringp(body),
				func() any {
					return alAnd(
						xrtAnyLeanAllPassedP(s.splitLines(body)),
						func() any {
							return ((!(alTruthy(s.contains(body, "[SKIP]")))) &&
								(!(alTruthy(s.contains(body, "[FAIL]")))) &&
								(!(alTruthy(s.contains(body, "SELF-TEST FAILED")))) &&
								(!(alTruthy(s.contains(body, "SKIPPED CHECKS")))))
						},
					)
				},
			)
		}
	}
}

// Verify that a saved alien-ir-verify log represents a clean passing run eligible for reuse in `all`.
// !caps: (!fs-ro !try)
func xrtIrvLogReusableP(logPath any) any {
	rcPath := alCat(logPath, ".rc")
	if (!(alTruthy(xrtPlainRegFileP(logPath)) && alTruthy(xrtPlainRegFileP(rcPath)))) {
		return nil
	} else {
		rcRaw := sh.readFileOr(rcPath, nil)
		if ((rcRaw == nil) || (!(alEqual(s.trim(rcRaw), "0")))) {
			return nil
		} else {
			body := sh.readFileOr(logPath, nil)
			return (stringp(body) &&
				(!(alTruthy(s.contains(body, "IR-VERIFY FAIL")))) &&
				(!(alTruthy(s.contains(body, "[FAIL]")))))
		}
	}
}

// Run deps preflight unless ALIEN_DEPS_DONE is set, returning 0 on success or 1 on fatal missing binaries.
// !caps: (!io !fs-ro !exec)
func xrtEnsureDeps(cfg any) any {
	if alTruthy(alGet(cfg, "deps-done")) {
		return 0
	} else {
		return xrtRunDeps(alGet(cfg, "repo"), alGet(cfg, "aug-path"))
	}
}

// Run the `test` command: deps preflight, Wave 1 + Wave 2 test suites, and summary.
// !caps: (!io !fs !exec !actors !try)
func xrtCmdTest(cfg any, jobs any) any {
	drc := xrtEnsureDeps(cfg)
	if (!(drc == 0)) {
		return drc
	} else {
		st := xrtDoTestBody(xrtNewState(nil), cfg, jobs, "", "")
		return alHead(xrtSummary(st))
	}
}

// Delegate the opt-in web gate without requiring the compiler self-test or proof tools.
// local
// !caps: (!io !fs-ro !exec)
func xrtCmdWeb(cfg any, jobs any, opts any) any {
	repo := alGet(cfg, "repo")
	runner := sh.pathJoin(repo, "build/alien-run")
	script := "tests/web/run_web_tests.aln"
	args := append(
		[]any{"--lib-dir", "lib", script, "--jobs", alStr(xrtCap16(jobs))},
		func() any { if alTruthy(alGet(opts, "fast")) { return []any{"--fast"} }; return nil }(),
		func() any { if alTruthy(alGet(opts, "full")) { return []any{"--full"} }; return nil }(),
	)
	if (!(alTruthy(sh.fileP(runner)) && alTruthy(sh.execP(runner)))) {
		printErr("[FAIL] web: build/alien-run not found or not executable")
		return 1
	} else {
		r := xrtExecInRepo(
			repo,
			alGet(cfg, "need-cd"),
			[]any{alCons("PATH", alGet(cfg, "script-path"))},
			alCons(runner, args),
		)
		xrtWriteStdout(alAt(r, 1))
		xrtWriteStderr(alAt(r, 2))
		return alAt(r, 0)
	}
}

// Run the `examples` command: deps preflight, all examples (parallel when jobs > 1), and summary.
// !caps: (!io !fs !exec !actors !try)
func xrtCmdExamples(cfg any, jobs any) any {
	drc := xrtEnsureDeps(cfg)
	if (!(drc == 0)) {
		return drc
	} else {
		st := xrtDoExamplesBody(xrtNewState(nil), cfg, jobs)
		return alHead(xrtSummary(st))
	}
}

// Run the `verify` command: deps preflight, bench/verify/run_verify, verify-alien-s-extract, and summary.
// !caps: (!io !fs !exec !try)
func xrtCmdVerify(cfg any) any {
	drc := xrtEnsureDeps(cfg)
	if (!(drc == 0)) {
		return drc
	} else {
		job := xrtMkJob(
			alSym("verify-cmd"),
			"bench/verify/run_verify",
			"",
			[]any{alGet(cfg, "repo"), alGet(cfg, "need-cd"), alGet(cfg, "script-path"), nil, nil},
		)
		st1 := xrtRunSerialStep(xrtNewState(nil), job)
		asJob := xrtMkJob(
			alSym("verify-cmd"),
			"verify-alien-s-extract",
			"",
			[]any{
				alGet(cfg, "repo"),
				alGet(cfg, "need-cd"),
				alGet(cfg, "script-path"),
				[]any{"--alien-s-extract"},
				nil,
			},
		)
		st2 := func() any {
			if (sh.findLean() == nil) {
				return xrtRecordStep(
					st1,
					"verify-alien-s-extract",
					"",
					0,
					"[SKIP] verify-alien-s-extract: lean not found\n",
					"",
				)
			} else {
				return xrtRunSerialStep(st1, asJob)
			}
		}()
		return alHead(xrtSummary(st2))
	}
}

// Run the `all` command: deps once, test + examples + verify with verified log reuse, and summary. Verify runs in
// gate mode (UPDATE_BENCH_DOCS=0) so `make check` never rewrites verif_results.json, SVGs, or Markdown.
// !caps: (!io !fs !exec !actors !try)
func xrtCmdAll(cfg any, jobs any) any {
	drc := xrtEnsureDeps(cfg)
	if (!(drc == 0)) {
		return drc
	} else {
		vdir := sh.mktempDir("alien-vlogs")
		if (vdir == nil) {
			printErr("FATAL: failed to create verify logs temp dir")
			return 1
		} else {
			leanLog := sh.pathJoin(vdir, "alien_lean_selftest.log")
			irvLog := sh.pathJoin(vdir, "alien_ir_verify_selftest.log")
			st1 := xrtDoTestBody(xrtNewState(nil), cfg, jobs, leanLog, irvLog)
			st2 := xrtDoExamplesBody(st1, cfg, jobs)
			vargs1 := func() any { if alTruthy(xrtLeanLogReusableP(leanLog)) { return []any{"--lean-selftest-log", leanLog} }; return nil }()
			vargs2 := func() any { if alTruthy(xrtIrvLogReusableP(irvLog)) { return append(vargs1, []any{"--ir-verify-log", irvLog}) }; return vargs1 }()
			vjob := xrtMkJob(
				alSym("verify-cmd"),
				"bench/verify/run_verify",
				"",
				[]any{
					alGet(cfg, "repo"),
					alGet(cfg, "need-cd"),
					alGet(cfg, "script-path"),
					vargs2,
					[]any{alCons("UPDATE_BENCH_DOCS", "0")},
				},
			)
			st3 := xrtRunSerialStep(st2, vjob)
			asJob := xrtMkJob(
				alSym("verify-cmd"),
				"verify-alien-s-extract",
				"",
				[]any{
					alGet(cfg, "repo"),
					alGet(cfg, "need-cd"),
					alGet(cfg, "script-path"),
					[]any{"--alien-s-extract"},
					nil,
				},
			)
			st4 := func() any {
				if (sh.findLean() == nil) {
					return xrtRecordStep(
						st3,
						"verify-alien-s-extract",
						"",
						0,
						"[SKIP] verify-alien-s-extract: lean not found\n",
						"",
					)
				} else {
					return xrtRunSerialStep(st3, asJob)
				}
			}()
			sh.rmRf(vdir)
			return alHead(xrtSummary(st4))
		}
	}
}

// Run the `fuzz` command: deps preflight, alien-fuzz --self-test --lean-oracle --ir-verify, and summary.
// !caps: (!io !fs !exec !try)
func xrtCmdFuzz(cfg any, jobs any) any {
	drc := xrtEnsureDeps(cfg)
	if (!(drc == 0)) {
		return drc
	} else {
		wd := func() any { if alTruthy(alGet(cfg, "need-cd")) { return alGet(cfg, "repo") }; return nil }()
		envS := []any{alCons("PATH", alGet(cfg, "script-path"))}
		job := xrtCmdJob(
			"alien-fuzz --self-test --lean-oracle --ir-verify",
			"",
			[]any{
				"build/alien-fuzz",
				"--self-test",
				"--lean-oracle",
				"--ir-verify",
				"--jobs",
				alStr(xrtCap16(jobs)),
			},
			envS,
			wd,
			nil,
		)
		st := xrtRunSerialStep(xrtNewState(nil), job)
		return alHead(xrtSummary(st))
	}
}

// Scan lines to test whether any line equals exact-str.
func xrtHasExactLineP(lines any, exactStr any) any {
	if (lines == nil) {
		return nil
	} else if alEqual(alHead(lines), exactStr) {
		return true
	} else {
		return xrtHasExactLineP(alTail(lines), exactStr)
	}
}

// Scan lines to test whether any line starts with pfx.
func xrtHasPrefixLineP(lines any, pfx any) any {
	if (lines == nil) {
		return nil
	} else if alTruthy(s.startsWith(alHead(lines), pfx)) {
		return true
	} else {
		return xrtHasPrefixLineP(alTail(lines), pfx)
	}
}

// Test whether line matches `[PASS] <label> (<digits>s)`.
func xrtPassDurLineP(ln any, label any) any {
	pfx := alCat("[PASS] ", label, " (")
	return alAnd(
		s.startsWith(ln, pfx),
		func() any {
			return alAnd(
				s.endsWith(ln, "s)"),
				func() any {
					return func() any {
						mid := alSub(ln, alLen(pfx), alWrap((alLen(ln) - 2)))
						return s.digitsP(mid)
					}()
				},
			)
		},
	)
}

// Scan lines to test whether any line matches `[PASS] <label> (<digits>s)`.
func xrtHasPassDurLineP(lines any, label any) any {
	if (lines == nil) {
		return nil
	} else if alTruthy(xrtPassDurLineP(alHead(lines), label)) {
		return true
	} else {
		return xrtHasPassDurLineP(alTail(lines), label)
	}
}

// Test whether line matches `[FAIL] <label> (rc=<positive-int>)`.
func xrtFailPosRcLineP(ln any, label any) any {
	pfx := alCat("[FAIL] ", label, " (rc=")
	return alAnd(
		s.startsWith(ln, pfx),
		func() any {
			return alAnd(
				s.endsWith(ln, ")"),
				func() any {
					return func() any {
						mid := alSub(ln, alLen(pfx), alWrap((alLen(ln) - 1)))
						v := s.parsePosInt(mid)
						return (!(v == nil))
					}()
				},
			)
		},
	)
}

// Scan lines to test whether any line matches `[FAIL] <label> (rc=<positive-int>)`.
func xrtHasFailPosRcLineP(lines any, label any) any {
	if (lines == nil) {
		return nil
	} else if alTruthy(xrtFailPosRcLineP(alHead(lines), label)) {
		return true
	} else {
		return xrtHasFailPosRcLineP(alTail(lines), label)
	}
}

// Return the 0-based line index of exact-str in lines, or -1 if not found.
func xrtLineIndex(lines any, exactStr any, idx any) any {
	if (lines == nil) {
		return -1
	} else if alEqual(alHead(lines), exactStr) {
		return idx
	} else {
		return xrtLineIndex(alTail(lines), exactStr, alWrap((idx + 1)))
	}
}

// Assert condition ok in summary-selftest, printing a [FAIL] line on mismatch and returning updated fail count.
// !caps: !io
func xrtStCheck(ok any, desc any, fail any) any {
	if alTruthy(ok) {
		return fail
	} else {
		print(alCat("[FAIL] summary-selftest: ", desc))
		return alWrap((fail + 1))
	}
}

// Run all invalid CLI flag tests against self-exe, verifying exit code 2 and zero arithmetic noise.
// !caps: (!io !exec)
func xrtStBadCliLoop(selfExe any, cases any, fail any) any {
	if (cases == nil) {
		return fail
	} else {
		c := alHead(cases)
		desc := alHead(c)
		argv := alCons(selfExe, alTail(c))
		res := sh.execCmd(argv, "")
		rc := alAt(res, 0)
		comb := xrtCombineOutput(alAt(res, 1), alAt(res, 2))
		__th_1 := fail
		__th_2 := xrtStCheck((rc == 2), alCat("'", desc, "' must exit 2 (got ", alStr(rc), ")"), __th_1)
		__th_3 := xrtStCheck(
			((!(alTruthy(s.contains(comb, "Illegal number")))) &&
				(!(alTruthy(s.contains(comb, "integer expression"))))),
			alCat("no arithmetic noise for '", desc, "'"),
			__th_2,
		)
		return xrtStBadCliLoop(selfExe, alTail(cases), __th_3)
	}
}

// Run summary-selftest Cases 1-3 covering serial clean, skip-aware, and failing step accounting.
// local
// !caps: (!io !fs !exec !try)
func xrtStSerialCases(f any) any {
	s1a := xrtRunSerialStep(
		xrtNewState(true),
		xrtCmdJob("fake-clean", "", []any{"/bin/sh", "-c", "echo ok"}, nil, nil, nil),
	)
	r1 := xrtSummary(s1a)
	l1 := s.splitLines(xrtCapturedText(alTail(r1)))
	f0 := xrtStCheck(xrtHasExactLineP(l1, "[PASS] fake-clean"), "case1 clean PASS", f)
	f1 := xrtStCheck(
		xrtHasExactLineP(l1, "all steps passed (0 checks skipped)"),
		"case1 clean headline",
		f0,
	)
	f2 := xrtStCheck((alHead(r1) == 0), "case1 clean rc", f1)
	s2a := xrtRunSerialStep(
		xrtNewState(true),
		xrtCmdJob(
			"fake-ir",
			"",
			[]any{"/bin/sh", "-c", "echo \"IR-VERIFY PASS (1 ms): elf_vs_gas=SKIPPED(objdump not found)\""},
			nil,
			nil,
			nil,
		),
	)
	s2b := xrtRunSerialStep(
		s2a,
		xrtCmdJob(
			"fake-skip",
			"",
			[]any{
				"/bin/sh",
				"-c",
				"echo \"  [SKIP] a check: node not found\"; echo \"  [SKIP] b check: as not found\"",
			},
			nil,
			nil,
			nil,
		),
	)
	r2 := xrtSummary(s2b)
	l2 := s.splitLines(xrtCapturedText(alTail(r2)))
	f3 := xrtStCheck(
		xrtHasPrefixLineP(l2, "[PASS-WITH-SKIPS] fake-ir (1 skipped: objdump"),
		"case2 ir skip not PASS",
		f2,
	)
	f4 := xrtStCheck(
		(!(alTruthy(xrtHasPrefixLineP(l2, "[PASS] fake-ir")))),
		"case2 ir plain PASS absent",
		f3,
	)
	f5 := xrtStCheck(
		xrtHasPrefixLineP(l2, "[PASS-WITH-SKIPS] fake-skip (2 skipped: as, node"),
		"case2 count and tools",
		f4,
	)
	f6 := xrtStCheck(
		xrtHasPrefixLineP(l2, "SKIPPED: 3 skipped check(s) in 2 step(s)"),
		"case2 SKIPPED list",
		f5,
	)
	f7 := xrtStCheck(xrtHasPrefixLineP(l2, "PASSED-WITH-SKIPS: "), "case2 final headline", f6)
	f8 := xrtStCheck(
		(!(alTruthy(xrtHasPrefixLineP(l2, "all steps passed")))),
		"case2 no plain all-passed",
		f7,
	)
	f9 := xrtStCheck((alHead(r2) == 0), "case2 skip rc must stay 0", f8)
	s3a := xrtRunSerialStep(
		xrtNewState(true),
		xrtCmdJob("fake-bad", "", []any{"/bin/sh", "-c", "exit 3"}, nil, nil, nil),
	)
	r3 := xrtSummary(s3a)
	l3 := s.splitLines(xrtCapturedText(alTail(r3)))
	f10 := xrtStCheck(xrtHasExactLineP(l3, "[FAIL] fake-bad (rc=3)"), "case3 fail line", f9)
	return xrtStCheck((alHead(r3) == 1), "case3 fail rc", f10)
}

// Run summary-selftest Cases 3b-3e covering dup-defs-check on clean, duplicate, multiline-literal, and unterminated trees.
// local
// !caps: (!io !fs)
func xrtStDupDefsCases(ddRoot any, ddTools any, ddSrc any, f any) any {
	_m1 := sh.mkdirP(ddTools)
	_m2 := sh.mkdirP(ddSrc)
	_w1 := writeFile(sh.pathJoin(ddTools, "t.aln"), "(def a (x) 1)\n(defun b () 1)\n")
	_w2 := writeFile(sh.pathJoin(ddSrc, "xa_a.aln"), "(def q () 1)\n")
	_w3 := writeFile(sh.pathJoin(ddSrc, "xa_b.aln"), "(def r () 2)\n")
	_w4 := writeFile(sh.pathJoin(ddSrc, "xa_compiler_all.aln"), "(def q () 1)\n(def r () 2)\n")
	dd1 := xrtDupDefsCheck(ddRoot)
	f12 := xrtStCheck((alAt(dd1, 0) == 0), "case3b dup_defs_check rejected a clean tree", f)
	_w5 := writeFile(sh.pathJoin(ddTools, "t.aln"), "(def a (x) 1)\n(defun b () 1)\n(defmacro a (y) 2)\n")
	dd2 := xrtDupDefsCheck(ddRoot)
	f13 := xrtStCheck(
		(!(alAt(dd2, 0) == 0)),
		"case3b dup_defs_check missed a def/defmacro repeat in tools/",
		f12,
	)
	_w6 := writeFile(sh.pathJoin(ddTools, "t.aln"), "(def (g a) ((x a)) -> a x)\n(defun-local g (x) x)\n")
	dd2b := xrtDupDefsCheck(ddRoot)
	f13b := xrtStCheck(
		(!(alAt(dd2b, 0) == 0)),
		"case3b dup_defs_check missed generic def / defun-local repeat in tools/",
		f13,
	)
	_w6b := writeFile(sh.pathJoin(ddTools, "t.aln"), "(def (g a) ((x a)) -> a x)\n")
	_w7 := writeFile(sh.pathJoin(ddSrc, "xa_b.aln"), "(def r () 2)\n(defun q () 2)\n")
	dd3 := xrtDupDefsCheck(ddRoot)
	f14a := xrtStCheck(
		(!(alAt(dd3, 0) == 0)),
		"case3b dup_defs_check missed a cross-module repeat in src/",
		f13b,
	)
	_w7b := writeFile(sh.pathJoin(ddSrc, "xa_b.aln"), "(def (q a) ((x a)) -> a x)\n")
	dd3b := xrtDupDefsCheck(ddRoot)
	f14 := xrtStCheck(
		(!(alAt(dd3b, 0) == 0)),
		"case3b dup_defs_check missed a generic cross-module repeat in src/",
		f14a,
	)
	_w7c := writeFile(sh.pathJoin(ddSrc, "xa_b.aln"), "(def r () 2)\n")
	ddEmbed := alCat(";; payload whose column-0 lines are string bytes\n", "(def xa-c-embed () -> str\n", "  \"(def q () 1)\n", "(defun r () \\\"x\\\")\n", "(def s () \\\"(\\\")\")\n", ";; |bar| in a comment: \"quote\n", "(def xa-c-sym () '|a\n", "(def q () 2)|)\n", "(def xa-c-after () 1)\n")
	_w7d := writeFile(sh.pathJoin(ddSrc, "xa_c.aln"), ddEmbed)
	dd3c := xrtDupDefsCheck(ddRoot)
	f14c := xrtStCheck(
		(alAt(dd3c, 0) == 0),
		"case3c dup_defs_check counted text inside a multi-line literal",
		f14,
	)
	_w7e := writeFile(sh.pathJoin(ddSrc, "xa_c.aln"), alCat(ddEmbed, "(def q () 9)\n"))
	dd3d := xrtDupDefsCheck(ddRoot)
	f14d := xrtStCheck(
		alAnd((!(alAt(dd3d, 0) == 0)), func() any { return s.contains(alAt(dd3d, 1), "\nq\n") }),
		"case3d dup_defs_check missed a repeat after a multi-line literal",
		f14c,
	)
	_w7f := writeFile(sh.pathJoin(ddSrc, "xa_c.aln"), "(def xa-c-bad () \"never closed\n(def q () 1)\n")
	dd3e := xrtDupDefsCheck(ddRoot)
	f14e := xrtStCheck(
		alAnd(
			(!(alAt(dd3e, 0) == 0)),
			func() any {
				return s.contains(alAt(dd3e, 1), "unterminated string")
			},
		),
		"case3e dup_defs_check accepted a file that ends inside a string literal",
		f14d,
	)
	_w7g := writeFile(sh.pathJoin(ddSrc, "xa_c.aln"), ddEmbed)
	return f14e
}

// Run summary-selftest Cases 4-6b covering parallel wave throttling, ordering, LOG_SAVE_PATH, failures, SIGKILL, and mixed actors.
// local
// !caps: (!io !fs !exec !actors !try)
func xrtStWaveCases(tdir any, ddRoot any, ddSrc any, f any) any {
	p4Log := sh.pathJoin(tdir, "p4.log")
	s4a := xrtRunWave(
		xrtNewState(true),
		2,
		[]any{
			xrtCmdJob(
				"fake-p1",
				"",
				[]any{"/bin/sh", "-c", "sleep 0.25 2>/dev/null || true; echo ok1"},
				nil,
				nil,
				nil,
			),
			xrtCmdJob(
				"fake-p2",
				"",
				[]any{
					"/bin/sh",
					"-c",
					"sleep 0.1 2>/dev/null || true; echo \"IR-VERIFY PASS (1 ms): elf_vs_gas=SKIPPED(objdump not found)\"",
				},
				nil,
				nil,
				nil,
			),
			xrtCmdJob(
				"fake-p3",
				"",
				[]any{
					"/bin/sh",
					"-c",
					"echo \"  [SKIP] a check: node not found\"; echo \"  [SKIP] b check: as not found\"",
				},
				nil,
				nil,
				nil,
			),
			xrtCmdJob("fake-p4", p4Log, []any{"/bin/sh", "-c", "echo saved-line; exit 0"}, nil, nil, nil),
		},
	)
	r4 := xrtSummary(s4a)
	l4 := s.splitLines(xrtCapturedText(alTail(r4)))
	i4a := xrtLineIndex(l4, ">>> fake-p1", 0)
	i4b := xrtLineIndex(l4, ">>> fake-p2", 0)
	i4c := xrtLineIndex(l4, ">>> fake-p3", 0)
	i4d := xrtLineIndex(l4, ">>> fake-p4", 0)
	f15 := xrtStCheck(xrtHasPassDurLineP(l4, "fake-p1"), "case4 wave clean PASS", f)
	f16 := xrtStCheck(
		xrtHasPrefixLineP(l4, "[PASS-WITH-SKIPS] fake-p2 (1 skipped: objdump"),
		"case4 wave ir skip",
		f15,
	)
	f17 := xrtStCheck(
		xrtHasPrefixLineP(l4, "[PASS-WITH-SKIPS] fake-p3 (2 skipped: as, node"),
		"case4 wave two skips",
		f16,
	)
	f18 := xrtStCheck(xrtHasPassDurLineP(l4, "fake-p4"), "case4 wave throttled 4th job", f17)
	f19 := xrtStCheck(
		xrtHasPrefixLineP(l4, "SKIPPED: 3 skipped check(s) in 2 step(s)"),
		"case4 wave SKIPPED list",
		f18,
	)
	f20 := xrtStCheck(xrtHasPrefixLineP(l4, "PASSED-WITH-SKIPS: "), "case4 wave final headline", f19)
	f21 := xrtStCheck(
		(!(alTruthy(xrtHasPrefixLineP(l4, "all steps passed")))),
		"case4 wave no plain all-passed",
		f20,
	)
	f22 := xrtStCheck((alHead(r4) == 0), "case4 wave skip rc must stay 0", f21)
	f23 := xrtStCheck(
		((i4a >= 0) && (i4b > i4a) && (i4c > i4b) && (i4d > i4c)),
		"case4 wave ordering broken",
		f22,
	)
	p4Body := sh.readFileOr(p4Log, nil)
	p4Rc := sh.readFileOr(alCat(p4Log, ".rc"), nil)
	p4Ok := alAnd(
		stringp(p4Body),
		func() any {
			return alAnd(
				stringp(p4Rc),
				func() any {
					return alAnd(
						xrtHasExactLineP(s.splitLines(p4Body), "saved-line"),
						func() any {
							return alEqual(s.trim(p4Rc), "0")
						},
					)
				},
			)
		},
	)
	f24 := xrtStCheck(p4Ok, "case4 wave LOG_SAVE_PATH not captured", f23)
	s5a := xrtRunWave(
		xrtNewState(true),
		3,
		[]any{
			xrtCmdJob(
				"fake-ok1",
				"",
				[]any{"/bin/sh", "-c", "sleep 0.2 2>/dev/null || true; echo ok1"},
				nil,
				nil,
				nil,
			),
			xrtCmdJob(
				"fake-bad2",
				"",
				[]any{"/bin/sh", "-c", "sleep 0.05 2>/dev/null || true; echo boom; exit 3"},
				nil,
				nil,
				nil,
			),
			xrtCmdJob("fake-ok3", "", []any{"/bin/sh", "-c", "echo ok3"}, nil, nil, nil),
		},
	)
	r5 := xrtSummary(s5a)
	l5 := s.splitLines(xrtCapturedText(alTail(r5)))
	i5a := xrtLineIndex(l5, ">>> fake-ok1", 0)
	i5b := xrtLineIndex(l5, ">>> fake-bad2", 0)
	i5c := xrtLineIndex(l5, ">>> fake-ok3", 0)
	f25 := xrtStCheck(xrtHasPassDurLineP(l5, "fake-ok1"), "case5 ok1", f24)
	f26 := xrtStCheck(xrtHasExactLineP(l5, "[FAIL] fake-bad2 (rc=3)"), "case5 bad2", f25)
	f27 := xrtStCheck(xrtHasPassDurLineP(l5, "fake-ok3"), "case5 ok3", f26)
	f28 := xrtStCheck(xrtHasExactLineP(l5, "FAILED steps:"), "case5 failed headline", f27)
	f29 := xrtStCheck((alHead(r5) == 1), "case5 wave fail rc must be 1", f28)
	f30 := xrtStCheck(((i5a >= 0) && (i5b > i5a) && (i5c > i5b)), "case5 wave ordering broken", f29)
	s6a := xrtRunWave(
		xrtNewState(true),
		0,
		[]any{
			xrtCmdJob("fake-killed", "", []any{"/bin/sh", "-c", "kill -9 $$"}, nil, nil, nil),
			xrtCmdJob("fake-ok6", "", []any{"/bin/sh", "-c", "echo ok6"}, nil, nil, nil),
		},
	)
	r6 := xrtSummary(s6a)
	l6 := s.splitLines(xrtCapturedText(alTail(r6)))
	f31 := xrtStCheck(xrtHasFailPosRcLineP(l6, "fake-killed"), "case6 killed FAIL", f30)
	f32 := xrtStCheck(xrtHasPassDurLineP(l6, "fake-ok6"), "case6 ok PASS", f31)
	f33 := xrtStCheck((alHead(r6) == 1), "case6 SIGKILLed job rc must be 1", f32)
	_w8 := writeFile(sh.pathJoin(ddSrc, "xa_b.aln"), "(def r () 2)\n")
	s6b := xrtRunWave(
		xrtNewState(true),
		2,
		[]any{
			xrtCmdJob(
				"actor-cmd1",
				"",
				[]any{"/bin/sh", "-c", "sleep 0.1 2>/dev/null || true; echo a1"},
				nil,
				nil,
				nil,
			),
			xrtMkJob(alSym("dup-defs"), "actor-dup-clean", "", ddRoot),
			xrtCmdJob("actor-cmd2", "", []any{"/bin/sh", "-c", "echo a2"}, nil, nil, nil),
		},
	)
	r6b := xrtSummary(s6b)
	l6b := s.splitLines(xrtCapturedText(alTail(r6b)))
	i6a := xrtLineIndex(l6b, ">>> actor-cmd1", 0)
	i6b := xrtLineIndex(l6b, ">>> actor-dup-clean", 0)
	i6c := xrtLineIndex(l6b, ">>> actor-cmd2", 0)
	return xrtStCheck(
		alAnd(
			(alHead(r6b) == 0),
			func() any {
				return alAnd(
					xrtHasPassDurLineP(l6b, "actor-dup-clean"),
					func() any {
						return ((i6a >= 0) && (i6b > i6a) && (i6c > i6b))
					},
				)
			},
		),
		"case6b heterogeneous actor wave",
		f33,
	)
}

// Run summary-selftest Cases 7-8 covering invalid CLI flags, empty ALIEN_TEST_JOBS, cap16, and result-list mismatches.
// local
// !caps: (!io !fs !exec !try)
func xrtStCliAndAccountingCases(selfExe any, f any) any {
	badCases := []any{
		alCons("-j ''", []any{"-j", "", "deps"}),
		alCons("--jobs ''", []any{"--jobs", "", "deps"}),
		alCons("-j 0", []any{"-j", "0", "deps"}),
		alCons("-j0", []any{"-j0", "deps"}),
		alCons("-j abc", []any{"-j", "abc", "deps"}),
		alCons("-j huge", []any{"-j", "100000000000000000000", "deps"}),
		alCons("--jobs=", []any{"--jobs=", "deps"}),
		alCons("--jobs 10000", []any{"--jobs", "10000", "deps"}),
		alCons("-j missing", []any{"-j"}),
		alCons("--jobs missing", []any{"--jobs"}),
		alCons("--gc-size abc", []any{"--gc-size", "abc", "deps"}),
		alCons("--gc-thresh -1", []any{"--gc-thresh", "-1", "deps"}),
		alCons("--gc-size=65536", []any{"--gc-size=65536", "deps"}),
	}
	f35 := xrtStBadCliLoop(selfExe, badCases, f)
	r7Env := sh.execEnv([]any{alCons("ALIEN_TEST_JOBS", "")}, []any{selfExe, "deps"}, "")
	f36 := xrtStCheck(
		(alAt(r7Env, 0) == 2),
		alCat("case7 empty ALIEN_TEST_JOBS must exit 2 (got ", alStr(alAt(r7Env, 0)), ")"),
		f35,
	)
	f37 := xrtStCheck(
		((xrtCap16(34) == 16) && (xrtCap16(3) == 3) && (xrtCap16(0) == 1) && (xrtCap16(-5) == 1)),
		"case7 cap16 broken",
		f36,
	)
	probeJobs := []any{xrtCmdJob("expected", "", nil, nil, nil, nil)}
	probeResults := []any{[]any{"wrong", 0, "", "", 0}}
	probeState := xrtNewState(true)
	return xrtStCheck(
		((alHead(xrtSummary(xrtRecordShResults(probeState, probeJobs, nil))) == 1) &&
			(alHead(xrtSummary(xrtRecordShResults(probeState, probeJobs, probeResults))) == 1) &&
			(alHead(xrtSummary(xrtRecordShResults(probeState, nil, probeResults))) == 1)),
		"case8 missing, mismatched, or extra results must fail",
		f37,
	)
}

// Comprehensive regression test of serial/parallel accounting, dup_defs, SIGKILL, LOG_SAVE_PATH, and CLI exit 2.
// !caps: (!io !fs !exec !actors !try)
func xrtCmdSummarySelftest(cfg any) any {
	tdir := sh.mktempDir("alien-sst")
	if (tdir == nil) {
		print("[FAIL] summary-selftest: failed to create temp dir")
		return 1
	} else {
		selfExe := alGet(cfg, "self-exe")
		ddRoot := sh.pathJoin(tdir, "dd")
		ddTools := sh.pathJoin(ddRoot, "tools")
		ddSrc := sh.pathJoin(ddRoot, "src")
		f1 := xrtStSerialCases(0)
		f2 := xrtStDupDefsCases(ddRoot, ddTools, ddSrc, f1)
		f3 := xrtStWaveCases(tdir, ddRoot, ddSrc, f2)
		f4 := xrtStCliAndAccountingCases(selfExe, f3)
		sh.rmRf(tdir)
		if (f4 == 0) {
			print("[PASS] alien-runner summary-selftest (serial+parallel clean/skip/fail/throttle/SIGKILL/CLI accounting)")
			return 0
		} else {
			return 1
		}
	}
}

// Standalone entrypoint supporting both build/alien-run invocation and native ELF64 compilation.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() any {
	argv := sysArgv()
	prog := func() any { if (argv == nil) { return "alien-runner" }; return alHead(argv) }()
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	gcEqRes := xrtCheckRawGcEq(args)
	if (!alTruthy(cli.okP(gcEqRes))) {
		printErr(alTail(gcEqRes))
		printErr(xrtUsageText(prog))
		return 2
	} else {
		parsed := cli.parseArgs(args, xrtCliSpecs())
		if (!alTruthy(cli.okP(parsed))) {
			printErr(alCat("ERROR: ", alTail(parsed)))
			printErr(xrtUsageText(prog))
			return 2
		} else {
			opts := alTail(parsed)
			if alTruthy(alGet(opts, "help")) {
				print(xrtUsageText(prog))
				return 0
			} else {
				gcSzRes := xrtValidateGcOpt("--gc-size", alGet(opts, "gc-size"))
				gcThRes := xrtValidateGcOpt("--gc-thresh", alGet(opts, "gc-thresh"))
				if (!alTruthy(cli.okP(gcSzRes))) {
					printErr(alTail(gcSzRes))
					return 2
				} else if (!alTruthy(cli.okP(gcThRes))) {
					printErr(alTail(gcThRes))
					return 2
				} else {
					pos := alGet(opts, "_pos")
					if (pairp(pos) && (!(alTail(pos) == nil))) {
						printErr(alCat("ERROR: unexpected extra argument '", alHead(alTail(pos)), "'"))
						printErr(xrtUsageText(prog))
						return 2
					} else {
						cmd := func() any { if (pos == nil) { return "test" }; return alHead(pos) }()
						if (!alTruthy(xrtValidCmdP(cmd))) {
							printErr(alCat("ERROR: unknown command '", cmd, "'"))
							printErr(xrtUsageText(prog))
							return 2
						} else {
							cfg := xrtBuildConfig(prog)
							cliJobs := alGet(opts, "jobs")
							jobsRes := func() any {
								if (!(cliJobs == nil)) {
									return xrtValidateJobs(cliJobs)
								} else if alTruthy(alGet(cfg, "has-env-jobs")) {
									return xrtValidateJobs(alGet(cfg, "env-jobs"))
								} else {
									return cli.ok(xrtDetectJobsWith(alGet(cfg, "has-omp-env")))
								}
							}()
							if (!alTruthy(cli.okP(jobsRes))) {
								printErr(alTail(jobsRes))
								return 2
							} else {
								jobs := alTail(jobsRes)
								if alEqual(cmd, "web") {
									return xrtCmdWeb(cfg, jobs, opts)
								} else if (alTruthy(alGet(opts, "fast")) || alTruthy(alGet(opts, "full"))) {
									printErr("ERROR: --fast and --full are only supported by web")
									return 2
								} else if alEqual(cmd, "deps") {
									return xrtRunDeps(alGet(cfg, "repo"), alGet(cfg, "aug-path"))
								} else if alEqual(cmd, "summary-selftest") {
									return xrtCmdSummarySelftest(cfg)
								} else if alEqual(cmd, "test") {
									return xrtCmdTest(cfg, jobs)
								} else if alEqual(cmd, "examples") {
									return xrtCmdExamples(cfg, jobs)
								} else if alEqual(cmd, "verify") {
									return xrtCmdVerify(cfg)
								} else if alEqual(cmd, "all") {
									return xrtCmdAll(cfg, jobs)
								} else if alEqual(cmd, "fuzz") {
									return xrtCmdFuzz(cfg, jobs)
								} else {
									printErr(xrtUsageText(prog))
									return 2
								}
							}
						}
					}
				}
			}
		}
	}
}

